#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <termios.h>
#include <unistd.h>
#include "npl.h"


//----editor----
void setcolor(int n)
{
    switch (n) {
    case 0:
	ESCFBLACK;
	break;
    case 1:
	ESCFRED;
	break;
    case 2:
	ESCFGREEN;
	break;
    case 3:
	ESCFYELLOW;
	break;
    case 4:
	ESCFBLUE;
	break;
    case 5:
	ESCFMAGENTA;
	break;
    case 6:
	ESCFCYAN;
	break;
    case 7:
	ESCFWHITE;
	break;
    default:
	ESCFWHITE;
	break;
    }
    return;
}


int n_getch()
{
    struct termios oldt, newt;
    int ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return (ch);
}

//------------REPL read-line-----------------
void display_buffer()
{
    int col, type, length;

    ESCMVLEFT(left_margin);
    ESCCLSL;
    col = 0;

    while (buffer[col][0] != EOL && buffer[col][0] != NUL) {

	if (ed_incomment != -1 && line >= ed_incomment) {	//comment #|...|#
	    ESCBOLD;
	    setcolor(ed_comment_color);
	    while (buffer[col][0] != EOL && buffer[col][0] != NUL) {
		printf("%c", buffer[col][0]);
		col++;
		if (buffer[col - 2][0] == '|' && buffer[col - 1][0] == '#') {
		    ed_incomment = -1;
		    ESCRST;
		    ESCFORG;
		    break;
		}
	    }
	    ESCRST;
	    ESCFORG;
	} else if (buffer[col][0] == ' ' ||
		   buffer[col][0] == '(' ||
		   buffer[col][0] == ')' ||
		   buffer[col][0] == '[' ||
		   buffer[col][0] == ']' ||
		   buffer[col][0] == '{' ||
		   buffer[col][0] == '}' ||
		   buffer[col][0] == ',' ||
		   buffer[col][0] == ';' || buffer[col][0] == '.') {
	    printf("%c", buffer[col][0]);
	    col++;
	} else {
	    check_token_buffer(col);
	    type = rtok.type;
	    length = rtok.length;
	    if (type == 1) {	//operator
		ESCBOLD;
		setcolor(ed_operator_color);
		while (length > 0) {
		    printf("%c", buffer[col][0]);
		    col++;
		    length--;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 2) {	//builtin
		ESCBOLD;
		setcolor(ed_builtin_color);
		while (length > 0) {
		    printf("%c", buffer[col][0]);
		    col++;
		    length--;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 3) {	// '...'
		ESCBOLD;
		setcolor(ed_quote_color);
		printf("%c", buffer[col][0]);
		col++;
		while (buffer[col][0] != NUL && buffer[col][0] != EOL) {
		    printf("%c", buffer[col][0]);
		    col++;
		    if (buffer[col - 1][0] == '\'')
			break;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 9) {	// $...$
		ESCBOLD;
		setcolor(ed_quote_color);
		printf("%c", buffer[col][0]);
		col++;
		while (buffer[col][0] != NUL && buffer[col][0] != EOL) {
		    printf("%c", buffer[col][0]);
		    col++;
		    if (buffer[col - 1][0] == '$'
			&& buffer[col - 2][0] != '\\')
			break;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 11) {	// "..."
		ESCBOLD;
		setcolor(ed_quote_color);
		printf("%c", buffer[col][0]);
		col++;
		while (buffer[col][0] != NUL && buffer[col][0] != EOL) {
		    printf("%c", buffer[col][0]);
		    col++;
		    if (buffer[col - 1][0] == '"'
			&& buffer[col - 2][0] != '\\')
			break;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 4) {	// comment %
		ESCBOLD;
		setcolor(ed_comment_color);
		while (buffer[col][0] != NUL && buffer[col][0] != EOL) {
		    printf("%c", buffer[col][0]);
		    col++;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 5) {	// extened 
		ESCBOLD;
		setcolor(ed_extended_color);
		while (length > 0) {
		    printf("%c", buffer[col][0]);
		    col++;
		    length--;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 6) {	//function
		ESCBOLD;
		setcolor(ed_function_color);
		while (length > 0) {
		    printf("%c", buffer[col][0]);
		    col++;
		    length--;
		}
		ESCRST;
		ESCFORG;
	    } else if (type == 7) {	//comment /*...*/
		ESCBOLD;
		setcolor(ed_function_color);
		ed_incomment = line;
		while (buffer[col][0] != EOL && buffer[col][0] != NUL) {
		    printf("%c", buffer[col][0]);
		    col++;
		    if (buffer[col - 2][0] == '/'
			&& buffer[col - 1][0] == '*') {
			ed_incomment = -1;
			ESCRST;
			ESCFORG;
			break;
		    }
		}
	    } else if (type == 8) {	//number
		while (length > 0) {
		    printf("%c", buffer[col][0]);
		    col++;
		    length--;
		}
	    } else if (type == 10) {	//normal atom
		while (length > 0) {
		    printf("%c", buffer[col][0]);
		    col++;
		    length--;
		}
	    } else {
		while (buffer[col][0] != ' ' &&
		       buffer[col][0] != '(' &&
		       buffer[col][0] != ')' &&
		       buffer[col][0] != ',' &&
		       buffer[col][0] != ';' &&
		       buffer[col][0] != '.' &&
		       buffer[col][0] != NUL && buffer[col][0] != EOL) {
		    printf("%c", buffer[col][0]);
		    col++;
		}
	    }
	}
    }
    ESCRST;
    return;
}

/*
assign rtok structure
rtok.type 
  1 operator token
  2 builtin or compiled token
  3 quoted token
  4 coment token
  5 extened token
  6 function token
  7 comment token
  8 number token
  9 string token
  10 normal token
  11 double quote string token
*/
void check_token_buffer(int col)
{
    char str[BUFSIZE];
    int pos, i;

    pos = 0;
    rtok.type = 0;
    rtok.length = -1;
    if (buffer[col][0] == '\'') {
	rtok.type = 3;
	rtok.length = -1;
	return;			//quote token
    } else if (buffer[col][0] == '%') {
	rtok.type = 4;
	rtok.length = -1;
	return;			//comment token
    } else if (buffer[col][0] == '$') {
	rtok.type = 9;
	rtok.length = -1;
	return;			//double quote string token
    } else if (buffer[col][0] == '"') {
	rtok.type = 11;
	rtok.length = -1;
	return;			//string token
    } else if (isdigit(buffer[col][0])) {	//number
	while (isdigit(buffer[col][0]) ||
	       buffer[col][0] == 'e' ||
	       buffer[col][0] == '.' ||
	       buffer[col][0] == 'x' ||
	       buffer[col][0] == 'o' || buffer[col][0] == 'b') {
	    str[pos] = buffer[col][0];
	    col++;
	    pos++;

	}
	str[pos] = NUL;
	rtok.type = 8;
	rtok.length = strlen(str);
	return;
    } else if (isalpha(buffer[col][0])) {	//atom
	while (isalpha(buffer[col][0]) ||
	       buffer[col][0] == '_' || isdigit(buffer[col][0])) {
	    str[pos] = buffer[col][0];
	    col++;
	    pos++;
	}
	str[pos] = NUL;
    } else if (buffer[col][0] == '_') {	//variable atom
	while (isalpha(buffer[col][0]) ||
	       buffer[col][0] == '_' || isdigit(buffer[col][0])) {
	    str[pos] = buffer[col][0];
	    col++;
	    pos++;
	}
	str[pos] = NUL;
    } else if (isatomch(buffer[col][0])) {	//operator
	while (isatomch(buffer[col][0])) {
	    str[pos] = buffer[col][0];
	    col++;
	    pos++;
	}
	str[pos] = NUL;
	if (str[0] == '/' && str[1] == '*') {
	    rtok.type = 7;
	    rtok.length = strlen(str);
	    return;		//comment /*...*/
	}
    }
    str[pos] = NUL;
    if (pos == 0)		//null token
	return;

    for (i = 0; i < OPERATOR_NUMBER; i++) {
	if (strcmp(operator[i], str) == 0) {
	    rtok.type = 1;
	    rtok.length = strlen(str);
	    return;		//operator token
	}
    }
    for (i = 0; i < BUILTIN_NUMBER; i++) {
	if (strcmp(builtin[i], str) == 0) {
	    rtok.type = 2;
	    rtok.length = strlen(str);
	    return;		//builtin token
	}
    }
    for (i = 0; i < EXTENDED_NUMBER; i++) {
	if (strcmp(extended[i], str) == 0) {
	    rtok.type = 5;
	    rtok.length = strlen(str);
	    return;		//extended token
	}
    }
    for (i = 0; i < FUNCTION_NUMBER; i++) {
	if (strcmp(function[i], str) == 0) {
	    rtok.type = 6;
	    rtok.length = strlen(str);
	    return;		//function token
	}
    }
    //normal token
    rtok.type = 10;
    rtok.length = strlen(str);
    return;
}



int findlparen_buffer(int col)
{
    int nest;

    col--;
    nest = 0;
    while (col >= 0) {
	if (buffer[col][0] == '(' && nest == 0)
	    break;
	else if (buffer[col][0] == ')')
	    nest++;
	else if (buffer[col][0] == '(')
	    nest--;

	col--;
    }
    return (col);
}

int findrparen_buffer(int col)
{
    int nest, limit;

    col++;
    nest = 0;
    for (limit = 0; limit < BUFSIZE; limit++)
	if (buffer[limit][0] == 0)
	    break;

    while (col <= limit) {
	if (buffer[col][0] == ')' && nest == 0)
	    break;
	else if (buffer[col][0] == '(')
	    nest++;
	else if (buffer[col][0] == ')')
	    nest--;

	col++;
    }
    if (col > limit)
	return (-1);
    else
	return (col);
}

int findlbracket_buffer(int col)
{
    int nest;

    col--;
    nest = 0;
    while (col >= 0) {
	if (buffer[col][0] == '[' && nest == 0)
	    break;
	else if (buffer[col][0] == ']')
	    nest++;
	else if (buffer[col][0] == '[')
	    nest--;

	col--;
    }
    return (col);
}

int findrbracket_buffer(int col)
{
    int nest, limit;

    col++;
    nest = 0;
    for (limit = 0; limit < BUFSIZE; limit++)
	if (buffer[limit][0] == 0)
	    break;

    while (col <= limit) {
	if (buffer[col][0] == ']' && nest == 0)
	    break;
	else if (buffer[col][0] == '[')
	    nest++;
	else if (buffer[col][0] == ']')
	    nest--;

	col++;
    }
    if (col > limit)
	return (-1);
    else
	return (col);
}


void emphasis_rparen_buffer(int col)
{
    int pos;

    if (buffer[col][0] != '(')
	return;
    pos = findrparen_buffer(col);
    if (pos < 0)
	return;

    ESCMVLEFT(count_col_buffer(col) + left_margin);
    ESCBCYAN;
    printf("(");
    ESCBORG;
    ESCMVLEFT(count_col_buffer(pos) + left_margin);
    ESCBCYAN;
    printf(")");
    ESCBORG;
    ed_rparen_col = pos;
    ed_lparen_col = col;
    ESCMVLEFT(count_col_buffer(col) + left_margin);
}


void emphasis_lparen_buffer(int col)
{
    int pos;

    if (buffer[col][0] != ')')
	return;

    pos = findlparen_buffer(col);
    if (pos < 0)
	return;

    ESCMVLEFT(count_col_buffer(col) + left_margin);
    ESCBCYAN;
    printf(")");
    ESCBORG;
    ESCMVLEFT(count_col_buffer(pos) + left_margin);
    ESCBCYAN;
    printf("(");
    ESCBORG;
    ed_rparen_col = col;
    ed_lparen_col = pos;
    ESCMVLEFT(count_col_buffer(col) + left_margin);
}


void emphasis_rbracket_buffer(int col)
{
    int pos;

    if (buffer[col][0] != '[')
	return;
    pos = findrbracket_buffer(col);
    if (pos < 0)
	return;

    ESCMVLEFT(count_col_buffer(col) + left_margin);
    ESCBCYAN;
    printf("[");
    ESCBORG;
    ESCMVLEFT(count_col_buffer(pos) + left_margin);
    ESCBCYAN;
    printf("]");
    ESCBORG;
    ed_rbracket_col = pos;
    ed_lbracket_col = col;
    ESCMVLEFT(count_col_buffer(col) + left_margin);
}


void emphasis_lbracket_buffer(int col)
{
    int pos;

    if (buffer[col][0] != ']')
	return;

    pos = findlbracket_buffer(col);
    if (pos < 0)
	return;

    ESCMVLEFT(count_col_buffer(col) + left_margin);
    ESCBCYAN;
    printf("]");
    ESCBORG;
    ESCMVLEFT(count_col_buffer(pos) + left_margin);
    ESCBCYAN;
    printf("[");
    ESCBORG;
    ed_rbracket_col = col;
    ed_lbracket_col = pos;
    ESCMVLEFT(count_col_buffer(col) + left_margin);
}

void reset_paren_bracket_buffer()
{
    ed_lparen_col = -1;
    ed_rparen_col = -1;
    ed_lbracket_col = -1;
    ed_rbracket_col = -1;
}

void restore_paren_buffer(int col)
{

    if (ed_lparen_col != -1) {
	ESCMVLEFT(count_col_buffer(ed_lparen_col) + left_margin);
	ESCBORG;
	printf("(");
	ed_lparen_col = -1;
    }
    if (ed_rparen_col != -1) {
	ESCMVLEFT(count_col_buffer(ed_rparen_col) + left_margin);
	ESCBORG;
	printf(")");
	ed_rparen_col = -1;
    }
    ESCMVLEFT(count_col_buffer(col) + left_margin);
}


void restore_bracket_buffer(int col)
{

    if (ed_lbracket_col != -1) {
	ESCMVLEFT(count_col_buffer(ed_lbracket_col) + left_margin);
	ESCBORG;
	printf("[");
	ed_lbracket_col = -1;
    }
    if (ed_rbracket_col != -1) {
	ESCMVLEFT(count_col_buffer(ed_rbracket_col) + left_margin);
	ESCBORG;
	printf("]");
	ed_rbracket_col = -1;
    }
    ESCMVLEFT(count_col_buffer(col) + left_margin);
}


static int is_fragment_char(char c)
{
    return (c > ' ' && c != DEL && c != '(' && c != ')' && c != ',');
}

char *get_fragment_buffer(int col)
{
    static char str[80];
    int pos;

    while (col > 0 && is_fragment_char(buffer[col - 1][0]))
	col--;
    pos = 0;
    while (is_fragment_char(buffer[col][0])
	   && pos < (int) sizeof(str) - 1) {
	str[pos] = buffer[col][0];
	col++;
	pos++;
    }
    str[pos] = NUL;
    return (str);
}


void find_candidate_buffer(int col)
{
    char *str;
    int i;

    str = get_fragment_buffer(col);
    ed_candidate_pt = 0;
    if (str[0] == NUL)
	return;
    for (i = 0; i < OPERATOR_NUMBER; i++) {
	if (strstr(operator[i], str) != NULL && operator[i][0] == str[0]) {
	    strcpy(ed_candidate[ed_candidate_pt], operator[i]);
	    ed_candidate_pt++;
	}
    }
    for (i = 0; i < BUILTIN_NUMBER; i++) {
	if (strstr(builtin[i], str) != NULL && builtin[i][0] == str[0]) {
	    strcpy(ed_candidate[ed_candidate_pt], builtin[i]);
	    ed_candidate_pt++;
	}
    }
    for (i = 0; i < COMPILED_NUMBER; i++) {
	if (strstr(compiled[i], str) != NULL && compiled[i][0] == str[0]) {
	    strcpy(ed_candidate[ed_candidate_pt], compiled[i]);
	    ed_candidate_pt++;
	}
    }
    for (i = 0; i < EXTENDED_NUMBER; i++) {
	if (strstr(extended[i], str) != NULL && extended[i][0] == str[0]) {
	    strcpy(ed_candidate[ed_candidate_pt], extended[i]);
	    ed_candidate_pt++;
	}
    }
    for (i = 0; i < FUNCTION_NUMBER; i++) {
	if (strstr(function[i], str) != NULL && function[i][0] == str[0]) {
	    strcpy(ed_candidate[ed_candidate_pt], function[i]);
	    ed_candidate_pt++;
	}
    }
    return;
}

int replace_fragment_buffer(char *newstr, int col)
{
    char *oldstr;
    int m, n;

    oldstr = get_fragment_buffer(col);
    m = strlen(oldstr);
    n = strlen(newstr);
    while (is_fragment_char(buffer[col][0]))	// end of fragment
	col++;
    col--;
    while (m > 0) {
	backspace_buffer(col);
	m--;
	col--;
    }
    col++;
    while (n > 0) {
	insertcol_buffer(col);
	buffer[col][0] = *newstr;
	col++;
	newstr++;
	n--;
    }

    return (col);
}

void backspace_buffer(int col)
{
    int i;

    for (i = col; i < BUFSIZE - 1; i++)
	buffer[i][0] = buffer[i + 1][0];
}

void insertcol_buffer(int col)
{
    int i;

    for (i = BUFSIZE - 1; i > col; i--)
	buffer[i][0] = buffer[i - 1][0];
}

int count_col_buffer(int x)
{
    int pysical_col, logical_col;

    pysical_col = 0;
    logical_col = 0;
    while (pysical_col < x) {
	if (isUni2(buffer[pysical_col][0])) {
	    pysical_col = pysical_col + 2;
	    logical_col = logical_col + 2;
	} else if (isUni3(buffer[pysical_col][0])) {
	    pysical_col = pysical_col + 3;
	    logical_col = logical_col + 2;
	} else if (isUni4(buffer[pysical_col][0])) {
	    pysical_col = pysical_col + 4;
	    logical_col = logical_col + 2;
	} else if (isUni5(buffer[pysical_col][0])) {
	    pysical_col = pysical_col + 5;
	    logical_col = logical_col + 2;
	} else if (isUni6(buffer[pysical_col][0])) {
	    pysical_col = pysical_col + 6;
	    logical_col = logical_col + 2;
	} else {
	    pysical_col++;
	    logical_col++;
	}
    }
    return (logical_col);
}


int check_balance_period(void)
{
    int col, paren, bracket, c, quote, last;

    paren = bracket = 0;
    last = 0;
    for (col = 0; (c = buffer[col][0]) != NUL && c != EOL; col++) {
	if (c == '%')		// comment
	    break;
	else if (c == '/' && buffer[col + 1][0] == '*') {
	    col = col + 2;
	    while (!(buffer[col][0] == '*' && buffer[col + 1][0] == '/')) {
		if (buffer[col][0] == NUL || buffer[col][0] == EOL)
		    return 0;
		col++;
	    }
	    col++;
	    continue;
	} else if (c == '0' && buffer[col + 1][0] == '\''
		   && buffer[col + 2][0] != NUL && buffer[col + 2][0] != EOL
		   && (col == 0 || !isalnum((unsigned char)
					    buffer[col - 1][0]))) {
	    // character code 0'c
	    if (buffer[col + 2][0] == '\\'
		|| (buffer[col + 2][0] == '\'' && buffer[col + 3][0] == '\''))
		col++;
	    col = col + 2;
	    last = '0';
	    continue;
	} else if (c == '\'' || c == '"' || c == '$') {
	    quote = c;
	    col++;
	    while (buffer[col][0] != quote) {
		if (buffer[col][0] == '\\')
		    col++;
		if (buffer[col][0] == NUL || buffer[col][0] == EOL)
		    return 0;
		col++;
	    }
	} else if (c == '(')
	    paren++;
	else if (c == ')')
	    paren--;
	else if (c == '[')
	    bracket++;
	else if (c == ']')
	    bracket--;
	if (c != ' ' && c != TAB)
	    last = c;
    }
    return (paren == 0 && bracket == 0 && last == '.');
}


/* move to previous/next character (UTF-8) */
static int prev_col_buffer(int j)
{
    if (j > 0)
	j--;
    while (j > 0 && (buffer[j][0] & 0xc0) == 0x80)
	j--;
    return (j);
}

static int next_col_buffer(int j)
{
    if (buffer[j][0] == NUL || buffer[j][0] == EOL)
	return (j);
    j++;
    while ((buffer[j][0] & 0xc0) == 0x80)
	j++;
    return (j);
}

static void delete_char_buffer(int j)
{
    int n;

    for (n = next_col_buffer(j) - j; n > 0; n--)
	backspace_buffer(j);
}


/* flag = -1, backward
 * flag = -2, clear_buffer
*/
int read_line(int flag)
{
    int c, i, j, k, line;
    static int pos = 0, limit = 0;

    /* backward */
    if (flag == -1) {
	pos--;
	return (-1);
    }

    /* clear buffer */
    if (flag == -2) {
	buffer[BUFSIZE - 1][0] = 0;
	pos = BUFSIZE - 1;
	return (-2);
    }


    if (buffer[pos][0] == 0) {
	for (i = 9; i > 0; i--)
	    for (j = 0; j < BUFSIZE; j++)
		buffer[j][i] = buffer[j][i - 1];

	limit++;
	if (limit >= 10)
	    limit = 9;

	for (j = 0; j < BUFSIZE; j++)
	    buffer[j][0] = 0;

	line = 0;
	ed_lparen_col = -1;
	ed_rparen_col = -1;
	ed_lbracket_col = -1;
	ed_rbracket_col = -1;
	j = 0;
	c = n_getch();
      loop:
	switch (c) {
	case EOF:
	    return (EOF);
	case EOL:
	    if (!check_balance_period()) {
		printf
		    ("\n() [] '' $$ unbalance or lack of '.' --- enter any key ---");
		n_getch();
		ESCMVLEFT(1);
		ESCCLSL;
		ESCMVU;
		ESCMVLEFT(left_margin);
		display_buffer();
		ESCMVLEFT(count_col_buffer(j) + left_margin);
		break;
	    }
	    for (j = 0; j < BUFSIZE; j++) {
		if (buffer[j][0] == 0)
		    break;
	    }
	    if (j == BUFSIZE) {
		// buffer is full
		fprintf(stderr, "buffer overflow!\n");
		goto exit;
	    }
	    buffer[j][0] = c;
	    restore_paren_buffer(j);
	    printf("%c", c);
	    pos = 0;
	    goto exit;
	case DEL:
	    if (j <= 0)
		break;
	    j = prev_col_buffer(j);
	    delete_char_buffer(j);
	    display_buffer();
	    reset_paren_bracket_buffer();
	    ESCMVLEFT(count_col_buffer(j) + left_margin);
	    break;
	case 25:		//ctrl+Y
	  up_history:
	    if (limit <= 1)
		break;
	    if (line >= limit - 1)
		line = limit - 2;
	    for (j = 0; j < BUFSIZE; j++)
		buffer[j][0] = buffer[j][line + 1];

	    for (j = 0; j < BUFSIZE; j++)
		if (buffer[j][0] == EOL)
		    break;
	    line++;
	    pos = 0;
	    ed_rparen_col = -1;
	    ed_lparen_col = -1;
	    display_buffer();
	    break;
	case 22:		//ctrl+V
	  down_history:
	    if (line <= 0)
		break;		// no newer history
	    for (j = 0; j < BUFSIZE; j++)
		buffer[j][0] = buffer[j][line - 1];
	    for (j = 0; j < BUFSIZE; j++)
		if (buffer[j][0] == EOL)
		    break;
	    line--;
	    pos = 0;
	    ed_rparen_col = -1;
	    ed_lparen_col = -1;
	    display_buffer();
	    break;
	case ESC:
	    c = n_getch();
	    switch (c) {
	    case TAB:
		find_candidate_buffer(j);	//completion
		if (ed_candidate_pt == 0) {
		    c = n_getch();
		    goto loop;
		}
		else if (ed_candidate_pt == 1) {
		    j = replace_fragment_buffer(ed_candidate[0], j);
		    display_buffer();
		    ESCMVLEFT(count_col_buffer(j) + left_margin);
		} else {
		    k = 0;
		    ESCSCR;
		    ESCMVLEFT(1);
		  next:
		    ESCREV;
		    for (i = 0; i < 5; i++) {
			if (i + k >= ed_candidate_pt)
			    break;
			printf("%d:%s ", i + 1, ed_candidate[i + k]);
		    }
		    if (ed_candidate_pt > k + 5)
			printf("6:more");
		    ESCRST;
		  retry:
		    c = n_getch();
		    if (c == ESC)
			goto escape;
		    i = c - '1';
		    if (ed_candidate_pt > k + 5 && i == 5) {	//more
			k = k + 5;
			ESCMVLEFT(1);
			ESCCLSL;
			goto next;
		    }
		    if (i + k >= ed_candidate_pt || i < 0)
			goto retry;
		    if (c == EOL)
			goto retry;
		    j = replace_fragment_buffer(ed_candidate[i + k], j);
		  escape:
		    ESCMVLEFT(1);
		    ESCCLSL;
		    ESCMVU;
		    ESCMVLEFT(left_margin);
		    display_buffer();
		    ESCMVLEFT(count_col_buffer(j) + left_margin);
		}
		c = n_getch();
		goto loop;
	    }
	    c = n_getch();
	    switch (c) {
	    case UP:
		goto up_history;
	    case DOWN:
		goto down_history;
	    case LEFT:
		if (j <= 0)
		    break;
		j = prev_col_buffer(j);
		restore_paren_buffer(j);
		restore_bracket_buffer(j);
		emphasis_lparen_buffer(j);
		emphasis_rparen_buffer(j);
		emphasis_lbracket_buffer(j);
		emphasis_rbracket_buffer(j);
		ESCMVLEFT(count_col_buffer(j) + left_margin);
		break;

	    case RIGHT:
		j = next_col_buffer(j);
		restore_paren_buffer(j);
		restore_bracket_buffer(j);
		emphasis_lparen_buffer(j);
		emphasis_rparen_buffer(j);
		emphasis_lbracket_buffer(j);
		emphasis_rbracket_buffer(j);
		ESCMVLEFT(count_col_buffer(j) + left_margin);
		break;

	    default:		// Delete, Home, End ...  ESC [ n ~
		k = c;
		while (c >= '0' && c <= '9')
		    c = n_getch();
		if (k == '3' && c == '~') {
		    delete_char_buffer(j);
		    display_buffer();
		    reset_paren_bracket_buffer();
		    ESCMVLEFT(count_col_buffer(j) + left_margin);
		}
		break;
	    }
	    break;

	default:
	    //limit terminal width
	    if (ed_width > 6 && buffer[ed_width - 6][0] != 0) {
		c = n_getch();
		goto loop;
	    }

	    if (isUni2(c)) {
		for (k = BUFSIZE - 1; k >= j + 2; k--)
		    buffer[k][0] = buffer[k - 2][0];
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		display_buffer();
		reset_paren_bracket_buffer();
		if (ed_rparen_col >= j - 2)
		    ed_rparen_col = ed_rparen_col + 2;
		if (ed_lparen_col >= j - 2)
		    ed_lparen_col = ed_rparen_col + 2;
		if (ed_rbracket_col >= j - 2)
		    ed_rbracket_col = ed_rbracket_col + 2;
		if (ed_lbracket_col >= j - 2)
		    ed_lbracket_col = ed_rbracket_col + 2;
	    } else if (isUni3(c)) {
		for (k = BUFSIZE - 1; k >= j + 3; k--)
		    buffer[k][0] = buffer[k - 3][0];
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		display_buffer();
		reset_paren_bracket_buffer();
		if (ed_rparen_col >= j - 3)
		    ed_rparen_col = ed_rparen_col + 3;
		if (ed_lparen_col >= j - 3)
		    ed_lparen_col = ed_rparen_col + 3;
		if (ed_rbracket_col >= j - 3)
		    ed_rbracket_col = ed_rbracket_col + 3;
		if (ed_lbracket_col >= j - 3)
		    ed_lbracket_col = ed_rbracket_col + 3;
	    } else if (isUni4(c)) {
		for (k = BUFSIZE - 1; k >= j + 4; k--)
		    buffer[k][0] = buffer[k - 4][0];
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		display_buffer();
		reset_paren_bracket_buffer();
		if (ed_rparen_col >= j - 4)
		    ed_rparen_col = ed_rparen_col + 4;
		if (ed_lparen_col >= j - 4)
		    ed_lparen_col = ed_rparen_col + 4;
		if (ed_rbracket_col >= j - 4)
		    ed_rbracket_col = ed_rbracket_col + 4;
		if (ed_lbracket_col >= j - 4)
		    ed_lbracket_col = ed_rbracket_col + 4;
	    } else if (isUni5(c)) {
		for (k = BUFSIZE - 1; k >= j + 5; k--)
		    buffer[k][0] = buffer[k - 5][0];
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		display_buffer();
		reset_paren_bracket_buffer();
		if (ed_rparen_col >= j - 5)
		    ed_rparen_col = ed_rparen_col + 5;
		if (ed_lparen_col >= j - 5)
		    ed_lparen_col = ed_rparen_col + 5;
		if (ed_rbracket_col >= j - 5)
		    ed_rbracket_col = ed_rbracket_col + 5;
		if (ed_lbracket_col >= j - 5)
		    ed_lbracket_col = ed_rbracket_col + 5;
	    } else if (isUni6(c)) {
		for (k = BUFSIZE - 1; k >= j + 6; k--)
		    buffer[k][0] = buffer[k - 6][0];
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		c = n_getch();
		buffer[j++][0] = c;
		display_buffer();
		reset_paren_bracket_buffer();
		if (ed_rparen_col >= j - 6)
		    ed_rparen_col = ed_rparen_col + 6;
		if (ed_lparen_col >= j - 6)
		    ed_lparen_col = ed_rparen_col + 6;
		if (ed_rbracket_col >= j - 6)
		    ed_rbracket_col = ed_rbracket_col + 6;
		if (ed_lbracket_col >= j - 6)
		    ed_lbracket_col = ed_rbracket_col + 6;
	    } else {
		for (k = BUFSIZE - 1; k > j; k--)
		    buffer[k][0] = buffer[k - 1][0];
		buffer[j++][0] = c;
		display_buffer();
		reset_paren_bracket_buffer();
		if (c == '(' || c == ')' || c == '[' || c == ']') {
		    emphasis_lparen_buffer(j - 1);
		    emphasis_rparen_buffer(j - 1);
		    emphasis_lbracket_buffer(j - 1);
		    emphasis_rbracket_buffer(j - 1);
		} else {
		    if (ed_rparen_col >= j - 1)
			ed_rparen_col++;
		    if (ed_lparen_col >= j - 1)
			ed_lparen_col++;
		    if (ed_rbracket_col >= j - 1)
			ed_rbracket_col++;
		    if (ed_lbracket_col >= j - 1)
			ed_lbracket_col++;
		}
	    }
	    ESCMVLEFT(count_col_buffer(j) + left_margin);

	}
	c = n_getch();
	goto loop;
	pos = 0;
    }
  exit:
    return (buffer[pos++][0]);
}
