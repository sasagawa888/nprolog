#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "npl.h"

//#define CHECK   1 //for parser debug check



/*
operator precedence parser

priority of operator: smaller is stronger. ( ) or simple term is 0.
xfx: both arguments must be less than priority of operator.
xfy: right argument may be same priority.
yfx: left argument may be same priority.
argmode 0= comma is operator, 1= comma is separator of argument or list
*/
int prefix_weight(int op)
{
    int opt;

    if (!singlep(op))
	return (0);
    opt = GET_OPT(op);
    if (opt == FX || opt == FY)
	return (GET_CDR(op));
    else if (mixturep(op))
	return (get_1st_weight(op));
    else
	return (0);
}

int infix_weight(int op)
{
    int opt;

    if (!singlep(op))
	return (0);
    opt = GET_OPT(op);
    if (opt == XFX || opt == XFY || opt == YFX || opt == XF || opt == YF)
	return (GET_CDR(op));
    else if (mixturep(op))
	return (get_2nd_weight(op));
    else
	return (0);
}

// current token is end of term
static int endtokenp(int argmode)
{
    return (stok.type == PERIOD || stok.type == RPAREN
	    || stok.type == RBRACKET || stok.type == RCURL
	    || stok.type == FILEEND
	    || (stok.type == VERTICAL && (argmode || !virtical_flag))
	    || (stok.type == COMMA && argmode));
}

// current token -> infix or postfix operator. if it is not operator return NIL
static int infix_token(void)
{
    int i, op;
    int property[4] = { OPE, USER, SYS, COMP };

    switch (stok.type) {
    case COMMA:
	return (AND);
    case SEMICOLON:
	return (OR);
    case VERTICAL:
	strcpy(stok.buf, "|");
	break;
    case OPERATOR:
    case BUILTIN:
    case COMPILED:
    case ATOMOBJ:
	break;
    default:
	return (NIL);
    }
    for (i = 0; i < 4; i++) {
	op = getatom(stok.buf, property[i], hash(stok.buf));
	if (op != 0 && infix_weight(op) > 0)
	    return (op);
    }
    return (NIL);
}

static int token_name(void)
{
    if (stok.type == ATOMOBJ || stok.type == VARIABLE
	|| stok.type == OPERATOR || stok.type == BUILTIN
	|| stok.type == COMPILED || stok.type == FUNCTION
	|| stok.type == INTEGER || stok.type == LONGNUM
	|| stok.type == BIGNUM || stok.type == FLOATN)
	return (makeconst(stok.buf));
    else
	return (NIL);
}

// read operand or prefix notation. weight is set to priority of term
static int parse_operand(int max, int argmode, int *weight, int th)
{
    int item, op, arg, w, argmax, numflag;

    *weight = 0;
    gettoken(th);
    if (stok.type == FILEEND)
	exception(SYNTAX_ERR, makestr("expected period"), NIL, th);
    if (stok.type == LPAREN) {
	item = parse_term(1200, 0, th);
	gettoken(th);
	if (stok.type != RPAREN && infix_token() != NIL)
	    exception(SYNTAX_ERR, makestr("illegal priority of operator"),
		      token_name(), th);
	else if (stok.type != RPAREN)
	    exception(SYNTAX_ERR, makestr("not enough right paren"), NIL,
		      th);
	return (item);
    }
    if (endtokenp(argmode))
	exception(SYNTAX_ERR, makestr("expected operand"), NIL, th);

    stok.flag = BACK;
    item = readitem(th);
    if (!singlep(item) || (prefix_weight(item) == 0
			   && infix_weight(item) == 0))
	return (item);

    // item is operator
    gettoken(th);
    if (stok.type == LPAREN && stok.space != SKIP)	// e.g. +(1,2)
	return (cons(item, readparen(th)));
    numflag = (stok.type == INTEGER || stok.type == LONGNUM
	       || stok.type == BIGNUM || stok.type == FLOATN
	       || stok.type == HEXNUM || stok.type == OCTNUM
	       || stok.type == BINNUM);
    op = NIL;
    if (!endtokenp(argmode)) {
	op = infix_token();
	if (op != NIL && prefix_weight(op) > 0)
	    op = NIL;
    }
    // operator as an atom. e.g. [+,-] , (*) = X
    if (endtokenp(argmode) || op != NIL || prefix_weight(item) == 0) {
	stok.flag = BACK;
	return (item);
    }
    stok.flag = BACK;

    //prefix operator
    w = prefix_weight(item);
    argmax = (GET_OPT(item) & FX) ? w - 1 : w;
    if (w > max) {		// e.g. X = \+ a
	w = max;
	if (argmax > max)
	    argmax = max;
    }
    arg = parse_term(argmax, argmode, th);
    *weight = w;
    if (item == makeope("-") && numflag && numberp(arg)) {	// -1
	*weight = 0;
	arg = mult(arg, makeint(-1), 0);
	if (open_flag && bignump(arg))
	    arg = bigx_to_parmanent(arg);
	return (arg);
    }
    return (list2(item, arg));
}

int parse_term(int max, int argmode, int th)
{
    int left, left_weight, op, opt, w, leftmax, rightmax;

    CHECK_STACK;
    left = parse_operand(max, argmode, &left_weight, th);
    while (1) {
	gettoken(th);
	if (endtokenp(argmode))
	    break;
	op = infix_token();
	if (op == NIL)
	    exception(SYNTAX_ERR, makestr("expected operator"),
		      token_name(), th);
	w = infix_weight(op);
	opt = GET_OPT(op);
	leftmax = (opt & (YFX | YF)) ? w : w - 1;
	rightmax = (opt & XFY) ? w : w - 1;
	if (w > max || left_weight > leftmax)
	    break;
	if (opt & (XF | YF))
	    left = list2(op, left);
	else
	    left = list3(op, left, parse_term(rightmax, argmode, th));
	left_weight = w;
    }
    stok.flag = BACK;
    return (left);
}

// read one argument of predicate or one element of list
static int parse_argument(int th)
{
    int res;

    res = parse_term(1199, 1, th);
    gettoken(th);
    if (!endtokenp(1)) {
	if (infix_weight(infix_token()) >= 1200)	// e.g. foo(a :- b)
	    exception(SYNTAX_ERR, makestr("expected ( )"), res, th);
	exception(SYNTAX_ERR, makestr("illegal priority of operator"),
		  token_name(), th);
    }
    return (res);
}

int readparse(int th)
{
    int res;

    gettoken(th);
    if (stok.type == FILEEND)
	return (FEND);
    stok.flag = BACK;
    res = parse_term(1200, 0, th);
    gettoken(th);
    if (stok.type == RPAREN)
	exception(SYNTAX_ERR, makestr("extra paren"), NIL, th);
    else if (stok.type == FILEEND)
	exception(SYNTAX_ERR, makestr("expected period"), NIL, th);
    else if (stok.type != PERIOD) {
	if (operationp(res) && car(res) == NECK && infix_token() == NECK)
	    exception(SYNTAX_ERR, makestr("require period"), res, th);
	else if (infix_token() != NIL)
	    exception(SYNTAX_ERR, makestr("illegal priority of operator"),
		      token_name(), th);
	exception(SYNTAX_ERR, makestr("expected operator"), token_name(),
		  th);
    }
    return (res);
}


//-------readitem()--------

int readc(void)
{
    int c;

    if (dialog_flag == 1)
	return (read_string_term(1));
    else if (input_stream == standard_input && repl_flag)
	c = read_line(0);
    else
	c = getc(GET_PORT(input_stream));

    if (c == EOL) {
	line++;
	column = 0;
    } else
	column++;

    return (c);
}

void unreadc(char c)
{
    if (dialog_flag == 1) {
	read_string_term(-1);
	return;
    }

    if (c == EOL)
	line--;
    else
	column--;
    if (input_stream == standard_input && repl_flag)
	c = read_line(-1);
    else
	ungetc(c, GET_PORT(input_stream));
}

#define SETBUF(c) {                        \
	if(pos >= BUFSIZE-1)                     \
	exception(RESOURCE_ERR, makestr("gettoken"), NIL,0); \
	stok.buf[pos++] = c;                   \
}

#define SETBUFEND(c) {                        \
	if(pos >= BUFSIZE-1)                     \
	exception(RESOURCE_ERR, makestr("gettoken"), NIL,0); \
	stok.buf[pos] = c;                   \
}



// back slash of quoted atom is stored as two characters.
// but '\\+' must be same as operator \+
static void unescape_operator(void)
{
    char str[8];
    int i, j;

    if (strchr(stok.buf, '\\') == NULL)
	return;
    for (i = 0, j = 0; stok.buf[i] != NUL && j < 7; i++) {
	if (stok.buf[i] == '\\') {
	    i++;
	    if (stok.buf[i] != '\\')
		return;
	}
	str[j++] = stok.buf[i];
    }
    str[j] = NUL;
    if (stok.buf[i] == NUL
	&& (getatom(str, OPE, hash(str)) || getatom(str, SYS, hash(str))
	    || getatom(str, USER, hash(str))))
	strcpy(stok.buf, str);
}

void gettoken(int th)
{
    int c, c1, pos, i;

    if (stok.flag == BACK) {
	stok.flag = GO;
	return;
    }
    stok.space = NOTSKIP;

    if (stok.ch == ')') {
	stok.type = RPAREN;
	stok.ch = NUL;
	stok.ahead = NUL;
	return;
    }

    if (stok.ch == '(') {
	stok.type = LPAREN;
	stok.ch = NUL;
	stok.ahead = NUL;
	return;
    }

    if (stok.ch == '[') {
	stok.type = LBRACKET;
	stok.ch = NUL;
	stok.ahead = NUL;
	return;
    }

    if (stok.ch == ']') {
	stok.type = RBRACKET;
	stok.ch = NUL;
	stok.ahead = NUL;
	return;
    }

    if (stok.ch == '|') {
	stok.type = VERTICAL;
	stok.ch = NUL;
	stok.ahead = NUL;
	return;
    }


    if (stok.ch == '.') {
	c = readc();
	if (c <= ' ' || c == '%') {
	    stok.type = PERIOD;
	    unreadc(c);
	    stok.ch = NUL;
	    stok.ahead = NUL;
	    return;
	} else if (c == '.') {
	    stok.buf[0] = '.';
	    stok.buf[1] = '.';
	    stok.buf[2] = NUL;
	    stok.type = ATOMOBJ;
	    stok.ch = NUL;
	    stok.ahead = NUL;
	    return;
	} else {
	    unreadc(c);
	}
    }


    if (stok.ch != NUL) {
	c = stok.ch;
	stok.ch = NUL;
	stok.ahead = NUL;
    } else {
	c = readc();
    }


  skip:
    while (c == SPACE || c == EOL || c == TAB || c == RET) {
	c = readc();
	stok.space = SKIP;
    }
    //skip comment line
    //when EOF is at line end, return FILEEND object
    if (c == '%') {
	while (!(c == EOL)) {
	    c = readc();
	    if (c == EOF) {
		stok.type = FILEEND;
		return;
	    }
	}
	stok.ch = NUL;
	goto skip;
    }
    //comment /*    */
    if (c == '/') {
	c = readc();
	if (c == '*') {
	    // skip to end of comment. e.g. /* abc **/ 
	    c1 = readc();
	    c = readc();
	    while (!(c1 == '*' && c == '/')) {
		if (c == EOF || c1 == EOF) {
		    stok.type = FILEEND;
		    exception(SYNTAX_ERR, makestr("not exist */ in file"),
			      NIL, th);
		}
		c1 = c;
		c = readc();
	    }
	    c = readc();
	    goto skip;
	} else {
	    unreadc(c);
	    c = '/';
	}
    }
    //when end of file, return FILEEND object
    if (c == EOF) {
	stok.type = FILEEND;
	return;
    }

    switch (c) {
    case '(':
	stok.type = LPAREN;
	return;
    case ')':
	stok.type = RPAREN;
	return;
    case '[':
	stok.type = LBRACKET;
	return;
    case ']':
	stok.type = RBRACKET;
	return;
    case '|':
	stok.type = VERTICAL;
	return;
    case '{':
	c1 = readc();
	if (c1 == '}') {
	    stok.buf[0] = '{';
	    stok.buf[1] = '}';
	    stok.buf[2] = NUL;
	    stok.type = ATOMOBJ;
	    return;
	}
	unreadc(c1);
	stok.type = LCURL;
	return;
    case '}':
	stok.type = RCURL;
	return;
    case ',':
	stok.type = COMMA;
	return;
    case ';':
	stok.type = SEMICOLON;
	return;
    case '.':
	c = readc();
	if (c <= ' ' || c == '%') {
	    stok.type = PERIOD;
	    unreadc(c);
	    return;
	} else {
	    stok.type = DOT;
	    unreadc(c);
	    return;
	}
    }
    //variant
    pos = 0;
    if (c == 'v') {
	c = readc();
	if (c == '_') {
	    c = readc();
	    while (isdigit(c)) {
		SETBUF(c) c = readc();
	    }
	    if (pos > 0 && !(isalpha(c) || c == '_' || unicodep(c))) {
		SETBUFEND(NUL) stok.type = VARIANT;
		stok.ch = c;
		stok.ahead = c;
		return;
	    }
	    // it is atom. e.g. v_abc
	    if (pos + 2 >= BUFSIZE)
		exception(RESOURCE_ERR, makestr("gettoken"), NIL, 0);
	    memmove(stok.buf + 2, stok.buf, pos);
	    stok.buf[0] = 'v';
	    stok.buf[1] = '_';
	    pos = pos + 2;
	} else {
	    unreadc(c);
	    c = 'v';
	}
    }
    //constant-atom in Unicode
    if (pos > 0 || islower(c) || unicodep(c)) {
	while ((isalpha(c) || isdigit(c) || c == '_' ||
		unicodep(c)) && !isatomch(c)) {

	    SETBUF(c) if (isUni2(c)) {
		c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni3(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni4(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni5(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni6(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else
		c = readc();
	}
	SETBUFEND(NUL) stok.ch = c;
	stok.ahead = c;
	for (i = 0; i < OPERATOR_NUMBER; i++) {
	    if (strcmp(operator[i], stok.buf) == 0) {
		stok.type = OPERATOR;
		return;
	    }
	}
	for (i = 0; i < FUNCTION_NUMBER; i++) {
	    if (strcmp(function[i], stok.buf) == 0) {
		stok.type = FUNCTION;
		return;
	    }
	}
	for (i = 0; i < BUILTIN_NUMBER; i++) {
	    if (strcmp(builtin[i], stok.buf) == 0) {
		stok.type = BUILTIN;
		return;
	    }
	}
	for (i = 0; i < COMPILED_NUMBER; i++) {
	    if (strcmp(compiled[i], stok.buf) == 0) {
		stok.type = BUILTIN;
		return;
	    }
	}
	stok.type = ATOMOBJ;
	return;
    }
    //variable
    if (isupper(c)) {
	pos = 0;
	SETBUF(c) c = readc();
	while (isalpha(c) || isdigit(c) || c == '_') {
	    SETBUF(c) c = readc();
	}
	SETBUFEND(NUL) stok.type = VARIABLE;
	stok.ch = c;
	stok.ahead = c;
	return;
    }
    //cut operator
    if (c == '!') {
	pos = 0;
	SETBUF(c) SETBUFEND(NUL) stok.type = BUILTIN;
	stok.ch = NUL;
	stok.ahead = NUL;
	return;
    }
    //variable in Unicode 
    if (c == '_') {
	pos = 0;
	SETBUF(c) c = readc();
	while (isalpha(c) || isdigit(c) || c == '_' || unicodep(c)) {
	    SETBUF(c) if (isUni2(c)) {
		c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni3(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni4(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni5(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else if (isUni6(c)) {
		c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
		SETBUF(c) c = readc();
	    } else
		c = readc();
	}
	SETBUFEND(NUL) if (pos == 1) {
	    stok.type = ANOYMOUS;
	    stok.ch = c;
	    stok.ahead = c;
	    return;
	} else {
	    stok.type = VARIABLE;
	    stok.ch = c;
	    stok.ahead = c;
	    return;
	}
    }
    //special atom
    if (c == '\'') {
	pos = 0;
      redo:
	c = readc();
	while (c != '\'') {
	    if (c == EOL)
		exception(SYNTAX_ERR,
			  makestr("unexpected EOL in quoted atom"), NIL,
			  th);

	    if (c == EOF)
		exception(SYNTAX_ERR,
			  makestr("unexpected EOF in quoted atom"), NIL,
			  th);

	    if (c == '\\') {
		c = readc();
		if (c == EOL) {
		    //skip eol
		    goto redo;
		} else if (c == '\"' || c == '\\' || c == '\'' || c == '`')
		    stok.buf[pos++] = '\\';
		else if (c == 'a' || c == 'b' || c == 'f' ||
			 c == 'n' || c == 'r' || c == 't' || c == 'v') {
		    stok.buf[pos++] = '\\';
		} else if (c == 'x') {	// e.g. "\x3042\"
		    SETBUF('\\') SETBUF(c) c = readc();
		    while (ishexch(c)) {
			SETBUF(c) c = readc();
		    }
		    if (c != '\\')
			exception(SYNTAX_ERR, makestr("illegal hex char"),
				  NIL, th);
		} else {
		    exception(SYNTAX_ERR,
			      makestr("illegal token in quoted atom"), NIL,
			      th);
		}
	    }

	    SETBUF(c) c = readc();
	}
	c = readc();
	if (c == '\'') {	// case ex 'let''s' -> let's
	    SETBUF(c) goto redo;
	} else
	    unreadc(c);

	SETBUFEND(NUL) stok.ch = NUL;
	stok.ahead = c;
	unescape_operator();
	for (i = 0; i < FUNCTION_NUMBER; i++) {
	    if (strcmp(function[i], stok.buf) == 0) {
		stok.type = FUNCTION;
		return;
	    }
	}
	for (i = 0; i < BUILTIN_NUMBER; i++) {
	    if (strcmp(builtin[i], stok.buf) == 0) {
		stok.type = BUILTIN;
		return;
	    }
	}

	for (i = 0; i < COMPILED_NUMBER; i++) {
	    if (strcmp(compiled[i], stok.buf) == 0) {
		stok.type = COMPILED;
		return;
	    }
	}
	stok.type = ATOMOBJ;
	return;
    }
    //string
    //ARITY/PROLOG style
    if (c == '$') {
	pos = 0;
	c = readc();
	while (c != '$') {
	    if (c == '\\') {
		SETBUF(c)
		    c = readc();
		SETBUF(c);
	    } else if (c == EOF)
		exception(SYNTAX_ERR, makestr("not exist right $ in file"),
			  NIL, th);
	    else {
		SETBUF(c)
	    }
	    c = readc();
	}
	SETBUFEND(NUL) stok.type = STRING;
	stok.ch = NUL;
	stok.ahead = c;
	return;
    }
    //ISO-Prolog style
    if (c == '"') {
	pos = 0;
	c = readc();
	while (c != '"') {
	    if (c == '\\') {
		SETBUF(c);
		c = readc();
		SETBUF(c);
	    } else if (c == EOF)
		exception(SYNTAX_ERR,
			  makestr("not exist right \" in file"), NIL, th);
	    else {
		SETBUF(c)
	    }
	    c = readc();
	}
	SETBUFEND(NUL) stok.type = STRING;
	stok.ch = NUL;
	stok.ahead = c;
	return;
    }

    if (c == '`')
	exception(SYNTAX_ERR, makestr("illegal token back quote"), NIL,
		  th);


    //number octal ex 0o12345
    //number binaly ex 0b10110101
    //number hexadecimal ex 0x89ABC
    if (c == '0') {
	c = readc();
	if (c == 'o') {
	    pos = 0;
	    c = readc();
	    while (isoctch(c)) {
		SETBUF(c) c = readc();
	    }
	    SETBUFEND(NUL) stok.type = OCTNUM;
	    stok.ch = c;
	    return;
	} else if (c == 'b') {
	    pos = 0;
	    c = readc();
	    while (isbinch(c)) {
		SETBUF(c) c = readc();
	    }
	    SETBUFEND(NUL) stok.type = BINNUM;
	    stok.ch = c;
	    return;
	} else if (c == 'x') {
	    pos = 0;
	    c = readc();
	    while (ishexch(c)) {
		SETBUF(c) c = readc();
	    }
	    SETBUFEND(NUL) stok.type = HEXNUM;
	    stok.ch = c;
	    return;
	} else if (c == '\'') {
	    c = readc();
	    if (c != '\\') {
		if (c == '\'') {	// 0''' is code of quote
		    c1 = readc();
		    if (c1 != '\'')
			unreadc(c1);
		}
		// UTF-8 -> code point
		i = 0;
		if (c >= 0xf0) {
		    c = c & 0x07;
		    i = 3;
		} else if (c >= 0xe0) {
		    c = c & 0x0f;
		    i = 2;
		} else if (c >= 0xc0) {
		    c = c & 0x1f;
		    i = 1;
		}
		while (i > 0) {
		    c = (c << 6) | (readc() & 0x3f);
		    i--;
		}
		sprintf(stok.buf, "%d", c);
		stok.type = INTEGER;
		return;
	    } else {		/* ex 0'\141\ or 0'\x97\ */
		c = readc();
		if (c == 'n') {
		    stok.buf[0] = EOL;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 't') {
		    stok.buf[0] = TAB;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 'f') {
		    stok.buf[0] = FF;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 'r') {
		    stok.buf[0] = CR;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 'v') {
		    stok.buf[0] = VT;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 'a') {
		    stok.buf[0] = BEL;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 'b') {
		    stok.buf[0] = BS;
		    stok.type = CHARCODE;
		    return;
		} else if (c == '\\' || c == '\'' || c == '"' || c == '`') {
		    stok.buf[0] = c;
		    stok.type = CHARCODE;
		    return;
		} else if (c == 'x') {
		    i = 0;
		    c = readc();
		    while (c != '\\') {
			if (!ishexch(c))
			    exception(SYNTAX_ERR,
				      makestr("illegal hex char"), NIL,
				      th);
			stok.buf[i] = c;
			c = readc();
			if (c == EOL)
			    exception(SYNTAX_ERR,
				      makestr("unexpected EOL"), NIL, th);
			i++;
		    }
		    stok.buf[i] = NUL;
		    stok.type = HEXNUM;
		    return;
		} else if (isdigit(c)) {
		    i = 0;
		    while (c != '\\') {
			if (!isoctch(c))
			    exception(SYNTAX_ERR,
				      makestr("illegal oct char"), NIL,
				      th);
			stok.buf[i] = c;
			c = readc();
			if (c == EOL)
			    exception(SYNTAX_ERR,
				      makestr
				      ("unexpected EOL in oct char"), NIL,
				      th);
			i++;
		    }
		    stok.buf[i] = NUL;
		    stok.type = OCTNUM;
		    return;
		} else
		    exception(SYNTAX_ERR, makestr("illegal number token"),
			      NIL, th);
	    }
	} else {
	    unreadc(c);
	    c = '0';
	    unreadc(c);
	}
    }
    //number
    if (isdigit(c)) {
	pos = 0;
	SETBUF(c) c = readc();
	while (isdigit(c)) {
	    SETBUF(c) c = readc();
	}
	if (c == '.') {
	    c = readc();
	    if (c == '.') {
		unreadc(c);
		c = '.';
		goto integer1;
	    } else {
		unreadc(c);
		c = '.';
		goto float1;
	    }
	}
	if (c == 'E' || c == 'e')
	    exception(SYNTAX_ERR, makestr("float number expected dot"),
		      NIL, th);

      integer1:
	SETBUFEND(NUL)
	    if (strlen(stok.buf) <= 9)
	    stok.type = INTEGER;
	else if (strlen(stok.buf) <= 18)
	    stok.type = LONGNUM;
	else
	    stok.type = BIGNUM;
	stok.ch = c;
	return;

      float1:
	SETBUF(c) c = readc();
	if (!isdigit(c)) {	//2. -> 2(integer) + .DOT
	    pos--;
	    SETBUFEND(NUL)
		if (strlen(stok.buf) <= 9)
		stok.type = INTEGER;
	    else if (strlen(stok.buf) <= 18)
		stok.type = LONGNUM;
	    else
		stok.type = BIGNUM;
	    unreadc(c);
	    stok.ch = '.';
	    stok.ahead = '.';
	    return;
	}

	while (isdigit(c)) {
	    SETBUF(c) c = readc();
	}
	if (c == 'E' || c == 'e')
	    goto float2;

	SETBUFEND(NUL) stok.type = FLOATN;
	stok.ch = c;
	stok.ahead = c;
	return;

      float2:
	SETBUF(c) c = readc();
	if (c != '+' && c != '-' && !isdigit(c)) {
	    SETBUF(c)
		SETBUFEND(NUL)
		exception(SYNTAX_ERR, makestr("illegal float token"),
			  NIL, th);
	}
	SETBUF(c) c = readc();
	while (isdigit(c)) {
	    SETBUF(c) c = readc();
	}
	SETBUFEND(NUL) stok.type = FLOATN;
	stok.ch = c;
	stok.ahead = c;
	return;
    }
    //operator
    if (isatomch(c)) {
	pos = 0;
	while (isatomch(c)) {
	    SETBUF(c) c = readc();
	}
	SETBUFEND(NUL) stok.ch = c;
	stok.ahead = c;

	for (i = 0; i < OPERATOR_NUMBER; i++) {
	    if (strcmp(operator[i], stok.buf) == 0) {
		stok.type = OPERATOR;
		return;
	    }
	}
	for (i = 0; i < FUNCTION_NUMBER; i++) {
	    if (strcmp(function[i], stok.buf) == 0) {
		stok.type = FUNCTION;
		return;
	    }
	}
	for (i = 0; i < BUILTIN_NUMBER; i++) {
	    if (strcmp(builtin[i], stok.buf) == 0) {
		stok.type = BUILTIN;
		return;
	    }
	}
	for (i = 0; i < COMPILED_NUMBER; i++) {
	    if (strcmp(compiled[i], stok.buf) == 0) {
		stok.type = COMPILED;
		return;
	    }
	}

	stok.type = ATOMOBJ;
	return;

    }
    exception(SYNTAX_ERR, makestr("illegal token"), makestr(stok.buf), th);
}


int isoctch(char c)
{
    switch (c) {
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
	return (1);
    default:
	return (0);

    }
}

int isbinch(char c)
{
    switch (c) {
    case '0':
    case '1':
	return (1);
    default:
	return (0);
    }
}

int ishexch(char c)
{
    switch (c) {
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case 'A':
    case 'B':
    case 'C':
    case 'D':
    case 'E':
    case 'F':
    case 'a':
    case 'b':
    case 'c':
    case 'd':
    case 'e':
    case 'f':
	return (1);
    default:
	return (0);
    }
}

int isatomch(char c)
{
    switch (c) {
    case '#':
	//case '$':
    case '&':
    case '*':
    case '+':
    case '-':
    case '/':
    case ':':
    case '.':
    case '<':
    case '=':
    case '>':
    case '?':
    case '@':
    case '^':
    case '~':
    case '\\':
	return (1);
    default:
	return (0);
    }
}

int readitem(int th)
{
    int res;
    res = readitem1(th);
    // '.'(1,'.'(2,[])) -> [1,2]
    if (operationp(res) && car(res) == DOTOBJ)
	res = operate(res, 0);

    return (res);
}

int readitem1(int th)
{
    int temp, temp1;
    char *e, str[ATOMSIZE];

    gettoken(th);
#if CHECK
    printf("call gettoken from readitem and catch %s\n", stok.buf);
#endif
    switch (stok.type) {
    case COMMA:
	return (AND);
    case SEMICOLON:
	return (OR);
    case LPAREN:
	return (LEFTPAREN);
    case RPAREN:
	return (RIGHTPAREN);
    case LCURL:
	return (list2(NCURL, readcurl(th)));
    case OPERATOR:
	return (makeatom(stok.buf, OPE));
    case DOT:
	gettoken(th);
	if (stok.type == LPAREN) {
	    temp = readparen(th);
	    return (cons(DOTOBJ, temp));
	} else {
	    stok.flag = BACK;
	    return (DOTOBJ);
	}
    case BUILTIN:
	temp = makeatom(stok.buf, SYS);
	if (temp == makesys("="))
	    return (temp);
	gettoken(th);
	if (stok.type == LPAREN) {
	    if (stok.space == SKIP) {
		stok.flag = BACK;
		return (temp);
	    }

	    temp1 = readparen(th);
	    return (cons(temp, temp1));
	} else {
	    stok.flag = BACK;
	    return (temp);
	}
    case COMPILED:
	temp = makeatom(stok.buf, COMP);
	gettoken(th);
	if (stok.type == LPAREN) {
	    if (stok.space == SKIP)
		exception(SYNTAX_ERR,
			  makestr("illegal compiled predicate"), temp, th);

	    temp1 = readparen(th);
	    return (cons(temp, temp1));
	} else {
	    stok.flag = BACK;
	    return (temp);
	}
    case FUNCTION:
	temp = makeatom(stok.buf, FUNC);
	gettoken(th);
	if (stok.type == LPAREN) {
	    if (stok.space == SKIP)
		exception(SYNTAX_ERR, makestr("illegal function"), temp,
			  th);

	    temp1 = readparen(th);
	    return (cons(temp, temp1));
	} else {
	    stok.flag = BACK;
	    return (temp);
	}
    case VERTICAL:
	if (!virtical_flag)
	    return (makeatom("|", SIMP));
	else
	    return (makeatom("|", USER));
    case INTEGER:
	return (makeint(atoi(stok.buf)));
    case OCTNUM:
	if (strtol(stok.buf, &e, 8) < 1000000000)
	    return (makeint(strtol(stok.buf, &e, 8)));
	else
	    return (makeoctbigx(stok.buf));
    case BINNUM:
	if (strtol(stok.buf, &e, 2) < 1000000000)
	    return (makeint(strtol(stok.buf, &e, 2)));
	else
	    return (makebinbigx(stok.buf));
    case HEXNUM:
	if (strtol(stok.buf, &e, 16) < 1000000000)
	    return (makeint(strtol(stok.buf, &e, 16)));
	else
	    return (makehexbigx(stok.buf));
    case FLOATN:
	return (makeflt(atof(stok.buf)));
    case LONGNUM:
	return (makelong(atol(stok.buf)));
    case BIGNUM:
	if (open_flag)
	    return (bigx_to_parmanent(makebigx(stok.buf)));
	else
	    return (makebigx(stok.buf));
    case CHARCODE:
	return (makeint(stok.buf[0]));
    case ATOMOBJ:
	if (strlen(stok.buf) >= STRSIZE)
	    exception(RESOURCE_ERR, NIL, makestr("strsize"), th);
	strcpy(str, stok.buf);
	if (stok.ch == EOL || stok.ch == CR)
	    goto elseexit1;

	gettoken(th);
	if (stok.type == LPAREN) {
	    if (getatom(str, SYS, hash(str)))
		temp = makeatom(str, SYS);
	    else if (getatom(str, COMP, hash(str))) {
		if (compiler_flag)
		    temp = makeatom(str, PRED);
		else
		    temp = makeatom(str, COMP);
	    } else if (getatom(str, OPE, hash(str)))
		temp = makeatom(str, OPE);
	    else if (getatom(str, USER, hash(str)))
		goto elseexit;
	    else
		temp = makeatom(str, PRED);

	    if (stok.space == SKIP)
		exception(SYNTAX_ERR, makestr("illegal predicate"), temp,
			  th);

	    temp1 = readparen(th);
	    return (cons(temp, temp1));
	} else if (stok.type == OPERATOR && strcmp(stok.buf, "/") == 0) {
	    // e.g. foo/2
	    if (getatom(str, SYS, hash(str)))
		temp = makeatom(str, SYS);
	    else if (getatom(str, COMP, hash(str)))
		temp = makeatom(str, COMP);
	    else if (getatom(str, OPE, hash(str)))
		temp = makeatom(str, OPE);
	    else if (getatom(str, USER, hash(str)))
		temp = makeatom(str, USER);
	    else
		temp = makeatom(str, PRED);

	    stok.flag = BACK;
	    return (temp);
	} else {
	  elseexit:
	    stok.flag = BACK;
	  elseexit1:
	    if (getatom(str, COMP, hash(str)))
		temp = makeatom(str, COMP);
	    else if (getatom(str, PRED, hash(str)))
		temp = makeatom(str, PRED);
	    else if (getatom(str, SYS, hash(str)))
		temp = cons(makeatom(str, SYS), NIL);
	    else if (getatom(str, USER, hash(str)))
		temp = makeatom(str, USER);
	    else
		temp = makeatom(str, SIMP);
	    return (temp);
	}
    case VARIABLE:
	temp = makeatom(stok.buf, VAR);
	if (!break_flag) {
	    SET_CAR(temp, UNBIND);	//value
	    SET_CDR(temp, UNBIND);	//alpha variable
	} else if (break_flag && !memberp(temp, variables[0])) {
	    /* In the execution of break/0, 
	     * the unification of the variables up to that point must be maintained. 
	     * However, the values of the new variables generated in break/0 should not be retained.
	     */
	    SET_CAR(temp, UNBIND);	//value
	    SET_CDR(temp, UNBIND);	//alpha variable
	}
	SET_VAR(temp, NIL);
	return (temp);
    case ANOYMOUS:
	return (makeatom(stok.buf, ANONY));
    case VARIANT:
	temp = atoi(stok.buf);
	if (temp < 0 || temp >= variant_max - cell_size)
	    exception(SYNTAX_ERR, makestr("illegal variant"), NIL, th);
	temp = temp + cell_size;
	return (temp);
    case STRING:
	return (makestr(stok.buf));
    case LBRACKET:
	temp = readlist(th);
	if (!nullp(temp))
	    SET_AUX(temp, LIST);
	return (temp);
	/*
	   case DBLQUOTE:
	   temp = readdouble(th);
	   if (!nullp(temp))
	   SET_AUX(temp, LIST);
	   return (temp);
	 */
    case FILEEND:
	return (FEND);
    default:
	break;
    }
    exception(SYSTEM_ERR, makestr(stok.buf), NIL, th);
    return (0);
}


// read arguments. '(' is already read.
int readparen(int th)
{
    int res;

    gettoken(th);
    if (stok.type == RPAREN)
	return (NIL);
    stok.flag = BACK;

    res = NIL;
    while (1) {
	res = cons(parse_argument(th), res);
	if (stok.type == RPAREN)
	    return (reverse(res));
	else if (stok.type == PERIOD || stok.type == FILEEND)
	    exception(SYNTAX_ERR, makestr("not enough right paren"), NIL,
		      th);
	else if (stok.type != COMMA)
	    exception(SYNTAX_ERR, makestr("illegal paren"), NIL, th);
    }
    return (NIL);
}

// read elements of list. '[' is already read.
int readlist(int th)
{
    int elements, res, temp;

    gettoken(th);
    if (stok.type == RBRACKET)
	return (NIL);
    stok.flag = BACK;

    elements = NIL;
    res = NIL;
    while (1) {
	elements = cons(parse_argument(th), elements);
	if (stok.type == RBRACKET)
	    break;
	else if (stok.type == VERTICAL) {
	    res = parse_argument(th);
	    if (stok.type != RBRACKET)
		exception(SYNTAX_ERR, makestr("illegal partial list"), NIL,
			  th);
	    break;
	} else if (stok.type != COMMA)
	    exception(SYNTAX_ERR, makestr("illegal list"), NIL, th);
    }
    while (!nullp(elements)) {
	temp = car(elements);
	elements = cdr(elements);
	res = listcons(temp, res);
    }
    return (res);
}

// read inside of {}. '{' is already read.
int readcurl(int th)
{
    int res;

    gettoken(th);
    if (stok.type == RCURL)
	return (NIL);
    stok.flag = BACK;
    res = parse_term(1200, 0, th);
    gettoken(th);
    if (stok.type != RCURL)
	exception(SYNTAX_ERR, makestr("illegal curl {}"), NIL, th);
    return (res);
}




int readdouble(int th)
{
    int temp;

    temp = readc();
    if (temp == '"')
	return (NIL);
    else if (temp == EOF)
	exception(SYNTAX_ERR, makestr("expected double quote"), NIL, th);
    else
	return (listcons(makeint(temp), readdouble(th)));

    return (NIL);
}


//--------------debug tool----------
void monitor(int x)
{
    static int y;
    int z;

    z = GET_AUX(x);
    if (y != z) {
	printf("monitor %d -> %d\n", y, z);
	y = z;
    }
}

void report_atom(int x)
{
    printf("aux= %d\n", GET_AUX(x));
    printf("opt= %d\n", GET_OPT(x));
    printf("cdr= %d\n", GET_CDR(x));
}

void report_token(void)
{
    printf("stok.type=%d\n", stok.type);
    printf("stok.ch=%c\n", stok.ch);
    printf("stok.ahead=%c\n", stok.ahead);
    printf("stok.buf=%s\n", stok.buf);
}
