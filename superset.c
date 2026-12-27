/*
*     superset builtin predicates 
*/
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <ctype.h>
#include "npl.h"

extern int bag_stack;

int b_atom_concat(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, atom;
    char str1[STRSIZE];

    n = length(arglist);
    ind = makeind("atom_concat", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);
	if (!wide_variable_p(arg3) && !atomp(arg3))
	    exception(NOT_ATOM, ind, arg3, th);
	if (strlen(ATOM_TEXT(arg1)) + strlen(ATOM_TEXT(arg2)) >= STRSIZE)
	    exception(RESOURCE_ERR, ind, makestr("strsize"), th);

	strcpy(str1, ATOM_TEXT(arg1));
	strcat(str1, ATOM_TEXT(arg2));
	atom = makeconst(str1);

	if (unify(arg3, atom, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_select(int arglist, int rest, int th)
{
    int arg1, arg2, arg3, varYs, varY, varZs, varX, varXs, n, ind, body,
	save1, save2;
    save2 = sp[th];
    n = length(arglist);
    ind = makeind("select", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	varX = makevariant(th);
	varXs = makevariant(th);
	save1 = get_wp(th);
	if (unify_var(arg1, varX, th) == YES
	    && unify(wlistcons(varX, varXs, th), arg2, th) == YES
	    && unify_var(arg3, varXs, th) == YES)
	    if (prove_all(rest, sp[th], th) == YES)
		return (YES);
	unbind(save2, th);
	wp[th] = save1;
	varX = makevariant(th);
	varYs = makevariant(th);
	varY = makevariant(th);
	varZs = makevariant(th);
	save1 = wp[th];
	if (unify_var(arg1, varX, th) == YES
	    && unify(wlistcons(varY, varYs, th), arg2, th) == YES
	    && unify(wlistcons(varY, varZs, th), arg3, th) == YES) {
	    body =
		wcons(makesys("select"),
		      wcons(varX, wcons(varYs, wcons(varZs, NIL, th), th),
			    th), th);
	    if (prove_all(addtail_body(rest, body, th), sp[th], th) == YES)
		return (YES);
	    unbind(save2, th);
	    set_wp(save1, th);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_succ(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("succ", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arglist, th);
	if (!wide_integer_p(arg1) && !wide_variable_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!wide_integer_p(arg2) && !wide_variable_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	if (negativep(arg2))
	    exception(LESS_THAN_ZERO, ind, arg2, th);

	if (wide_integer_p(arg1)) {
	    if (unify(arg2, plus(arg1, makeint(1), th), th) == YES) {
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
		else
		    return (NO);
	    }
	} else if (wide_integer_p(arg2) && !zerop(arg2)) {
	    if (unify(arg1, minus(arg2, makeint(1), th), th) == YES) {
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
		else
		    return (NO);
	    }
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/* Goal + extra arguments -> new goal.  succ(1) + [X] -> succ(1,X) */
static int add_arguments(int goal, int args, int th)
{
    if (atom_constant_p(goal))
	goal = makepred(GET_NAME(goal));	// same as once/1
    if (atomp(goal))
	return (wcons(goal, args, th));
    else
	return (wcons(car(goal), wappend(cdr(goal), args, th), th));
}

int b_maplist(int arglist, int rest, int th)
{
    int arg1, arg2, arg3, n, ind, result;

    n = length(arglist);
    ind = makeind("maplist", n, th);
    if (n == 2 || n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!callablep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);
	if (!listp(arg2) || length(arg2) < 0)
	    exception(NOT_LIST, ind, arg2, th);
	if (n == 3) {
	    arg3 = caddr(arglist);
	    if (!wide_variable_p(arg3) && !listp(arg3))
		exception(NOT_VAR, ind, arg3, th);
	    // arg3 = [V1,V2,...]
	    result = NIL;
	    for (n = length(arg2); n > 0; n--)
		result = wlistcons(makevariant(th), result, th);
	    if (unify(arg3, result, th) != YES)
		return (NO);
	    while (!nullp(arg2)) {
		if (prove_goal(add_arguments
			       (arg1, wlist2(car(arg2), car(result), th),
				th), th) != YES)
		    return (NO);
		arg2 = cdr(arg2);
		result = cdr(result);
	    }
	} else {
	    while (!nullp(arg2)) {
		if (prove_goal(add_arguments
			       (arg1, wlist1(car(arg2), th), th),
			       th) != YES)
		    return (NO);
		arg2 = cdr(arg2);
	    }
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_once(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("once", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!callablep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (atom_constant_p(arg1))
	    arg1 = makeatom(GET_NAME(arg1), PRED);

	if (prove_goal(arg1, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_compound(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("compound", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (compoundp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ground(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("ground", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (groundp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_member(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, x, y, l, save1, save2, body, res;

    save2 = sp[th];
    res = NIL;
    n = length(arglist);
    ind = makeind("member", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);


	if (nullp(arg2))
	    return (NO);
	
	
	save1 = wp[th];
	x = makevariant(th);
	l = makevariant(th);
	if (unify(arg1, x, th) == YES
	    && unify(arg2, wlistcons(x, l, th), th) == YES) {
	    if ((res = prove(NIL, sp[th], rest, th)) == YES)
		return (YES);
	}

	wp[th] = save1;
	unbind(save2, th);
	if (cut_pending[th] != 0)
	    return (NO);

	save1 = wp[th];
	x = makevariant(th);
	y = makevariant(th);
	l = makevariant(th);
	if (unify(arg1, x, th) == YES
	    && unify(arg2, wlistcons(y, l, th), th) == YES) {
	    body = wlist3(makeatom("member", SYS), x, l, th);
	    if ((res = prove(body, sp[th], rest, th)) == YES)
		return (YES);
	}
	wp[th] = save1;
	unbind(save2, th);
	return (res);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

//---------extention--------

/*
	append([],X,X).
	append([X|Ls],Ys,[X|Zs]):-
        	append(Ls,Ys,Zs).
*/

int wappend1(int x, int y, int th);
int wappend1(int x, int y, int th){
	if(nullp(x))
		return(y);
	else{
		proof[th]++;
		return(wlistcons(car(x),wappend1(cdr(x),y,th),th));
	} 

}

int properp(int x);
int properp(int x){
	if(nullp(x))
		return(1);
	else if(atomicp(x))
		return(0);
	else if(wide_variable_p(x))
		return(0);
	else 
		return(properp(cdr(x)));

}



int b_append(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, x, ls, ys, zs, save1, save2, body;

    save2 = sp[th];
    body = NIL;
    n = length(arglist);
    ind = makeind("append", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (!listp(arg1) && !nullp(arg1) && !wide_variable_p(arg1))
	    exception(NOT_LIST, ind, arg1, th);
	if (!listp(arg2) && !nullp(arg2) && !wide_variable_p(arg2))
	    exception(NOT_LIST, ind, arg2, th);
	if (!listp(arg3) && !nullp(arg3) && !wide_variable_p(arg3))
	    exception(NOT_LIST, ind, arg3, th);

	
	if (properp(arg1) && !wide_variable_p(arg2) && wide_variable_p(arg3)){
		unify(arg3,wappend1(arg1,arg2,th),th);
		if (prove_all(rest, sp[th], th) == YES)
		return (YES);
		else 
		return (NO);
	}
	

	save1 = wp[th];
	if (unify_nil(arg1, th) == YES && unify(arg2, arg3, th) == YES) {
	    if (prove_all(rest, sp[th], th) == YES)
		return (YES);
	}
	wp[th] = save1;
	unbind(save2, th);

	save1 = wp[th];
	x = makevariant(th);
	ls = makevariant(th);
	ys = makevariant(th);
	zs = makevariant(th);
	if (unify_pair(arg1, wlistcons(x, ls, th), th) == YES &&
	    unify_var(arg2, ys, th) == YES
	    && unify(arg3, wlistcons(x, zs, th), th) == YES) {
	    body = wlist4(makeatom("append", SYS), ls, ys, zs, th);
	    return (prove_all(addtail_body(rest, body, th), sp[th], th));
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_between(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, save1, save2, save3;
    long long int low, high, val;

    n = length(arglist);
    ind = makeind("between", n, th);
    if (n == 3) {
	arg1 = car(arglist);	//low
	arg2 = cadr(arglist);	//high
	arg3 = caddr(arglist);	//variable
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!integerp(arg1) && !longnump(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!integerp(arg2) && !longnump(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!wide_variable_p(arg3) && !wide_integer_p(arg3))
	    exception(NOT_INT, ind, arg3, th);

	if (!wide_variable_p(arg3)) {
	    if (!smallerp(arg3, arg1) && !greaterp(arg3, arg2))
		return (prove_all(rest, sp[th], th));
	    return (NO);
	}

	save1 = wp[th];
	save2 = sp[th];
	save3 = ac[th];
	low = integerp(arg1) ? GET_INT(arg1) : GET_LONG(arg1);
	high = integerp(arg2) ? GET_INT(arg2) : GET_LONG(arg2);
	while (low <= high && cut_pending[th] == 0) {
	    if (low > -1000000000 && low < 1000000000)
		val = makeint((int) low);
	    else
		val = makelong(low);
	    unify(arg3, val, th);
	    if (prove_all(rest, sp[th], th) == YES)
		return (YES);

	    low++;
	    wp[th] = save1;
	    unbind(save2, th);
	    ac[th] = save3;
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/*
prove goal and collect all instances of template.
bag_list and nonfree_list are saved for nested call (findall in findall).
outer bag is linked from bag_stack for GC.
*/
int bag_stack = NIL;

static int collect_bag(int template, int goal, int nonfree, int th)
{
    int save1, save2, save3, save_bag, save_nonfree, save_stack, res;

    save1 = wp[th];
    save2 = sp[th];
    save3 = ac[th];
    save_bag = bag_list;
    save_nonfree = nonfree_list;
    save_stack = bag_stack;
    bag_stack = cons(bag_list, cons(nonfree_list, bag_stack));

    bag_list = NIL;
    nonfree_list = nonfree;
    goal = addtail_body(list2(makesys("%bagofhelper"), template), goal, th);
    prove_goal(goal, th);
    unbind(save2, th);
    wp[th] = save1;
    ac[th] = save3;

    res = reverse(bag_list);
    bag_list = save_bag;
    nonfree_list = save_nonfree;
    bag_stack = save_stack;
    return (res);
}

static int bagof_setof(int arglist, int rest, int th, int setof)
{
    int arg1, arg2, arg3, save1, save2, free, vars, nonfree, lis, data;

    arg1 = car(arglist);
    arg2 = cadr(arglist);
    arg3 = caddr(arglist);

    vars = listreverse(unique(varslist(arg2)));
    free = append(varslist(arg1), varslist(get_free(arg2)));
    nonfree = get_nonfree(vars, free, arg1);
    // copy to working area (GC during rest does not collect it)
    lis = deref(collect_bag(arg1, get_goal(arg2), nonfree, th), th);
    save1 = wp[th];
    save2 = sp[th];
    while (!nullp(lis)) {
	apply_unify(caar(lis));
	if (setof)
	    data = sort(cdar(lis));
	else
	    data = listreverse(cdar(lis));
	if (unify(arg3, data, th) == YES
	    && prove_all(rest, sp[th], th) == YES)
	    return (YES);

	wp[th] = save1;
	unbind(save2, th);
	lis = cdr(lis);
    }
    return (NO);
}

int b_bagof(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("bagof", n, th);
    if (n == 3)
	return (bagof_setof(arglist, rest, th, 0));
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_setof(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("setof", n, th);
    if (n == 3)
	return (bagof_setof(arglist, rest, th, 1));
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_findall(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, lis;

    n = length(arglist);
    ind = makeind("findall", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!callablep(get_goal(arg2)))
	    exception(NOT_CALLABLE, ind, arg2, th);

	lis = collect_bag(arg1, get_goal(arg2), NIL, th);
	if (unify(arg3, nullp(lis) ? NIL : listreverse(cdar(lis)), th) ==
	    YES)
	    return (prove_all(rest, sp[th], th));
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/*
X^Y^foo(Z) == ^(X,^(Y,foo(Z)))  -> [X,Y]
*/
int get_free(int x)
{
    if (structurep(x) && !nullp(x) && car(x) == makeope("^"))
	return (listcons(cadr(x), get_free(caddr(x))));
    else
	return (NIL);
}

/*
X^Y^foo(Z) == ^(X,^(Y,foo(Z)))  -> foo(Z)
*/
int get_goal(int x)
{
    if (structurep(x) && !nullp(x) && car(x) == makeope("^"))
	return (get_goal(caddr(x)));
    else
	return (x);
}

/*
x = [A,B,C]  y = [C] -> [A,B]
*/
int get_nonfree(int x, int y, int z)
{
    CHECK_STACK;
    if (nullp(x))
	return (NIL);
    else if (eqlp(car(x), z))
	return (get_nonfree(cdr(x), y, z));
    else if (memq(car(x), y))
	return (get_nonfree(cdr(x), y, z));
    else
	return (listcons(car(x), get_nonfree(cdr(x), y, z)));
}

/*
key = ((A.1)(B.2)) -> unify(A,1) unify(B,2)
*/
void apply_unify(int x)
{
    int lis;

    lis = x;
    while (!nullp(lis)) {
	unify(caar(lis), cdar(lis), 0);
	lis = cdr(lis);
    }
}

int b_bagofhelper(int arglist, int rest, int th)
{
    int n, arg1, nonfree, key;

    n = length(arglist);
    if (n == 1) {
	arg1 = car(arglist);	//target var  

	nonfree = nonfree_list;
	key = NIL;
	while (!nullp(nonfree)) {
	    key =
		cons(cons
		     (car(nonfree), copy_heap(deref(car(nonfree), th))),
		     key);
	    nonfree = cdr(nonfree);
	}
	putinbag(key, copy_heap(deref(arg1, th)));
	return (NO);
    }
    return (NO);
}


/*
bag data structure
((key1 . data1)(key2 . data2)...)
key = ((var1 . val1)(var2 . val2)...)
data = [a,b,a,d...]
*/
void putinbag(int key, int data)
{
    int lis;

    lis = bag_list;
    while (!nullp(lis)) {
	if (equalp(key, caar(lis))) {
	    SET_CDR(car(lis), listcons(data, cdar(lis)));
	    return;
	}
	lis = cdr(lis);
    }
    bag_list = cons(cons(key, listcons(data, NIL)), bag_list);
}

int takeoutbug(int key)
{
    int lis;

    lis = bag_list;
    while (!nullp(lis)) {
	if (equalp(key, caar(lis))) {
	    return (cdar(lis));
	}
	lis = cdr(lis);
    }
    return (NIL);
}



/* read one character (UTF-8) to str. return first byte or EOF */
static int read_char(FILE * fp, char *str)
{
    int c, i, n;

    c = getc(fp);
    str[0] = NUL;
    if (c == EOF)
	return (EOF);
    n = isUni2(c) ? 2 : isUni3(c) ? 3 : isUni4(c) ? 4 : 1;
    str[0] = c;
    for (i = 1; i < n; i++) {
	if ((c = getc(fp)) == EOF)
	    break;
	str[i] = c;
    }
    str[i] = NUL;
    return ((unsigned char) str[0]);
}

static void unread_char(FILE * fp, char *str)
{
    int i;

    for (i = strlen(str) - 1; i >= 0; i--)
	ungetc((unsigned char) str[i], fp);
}

int b_atom_length(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("atom_length", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	if (unify(arg2, makeint(atom_length(arg1)), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_get_code(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, c, i, res;
    char str[10];

    n = length(arglist);
    ind = makeind("get_code", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto get_code;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      get_code:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	c = getc(GET_PORT(arg1));
	if (isUni2(c)) {
	    str[0] = c;
	    str[1] = getc(GET_PORT(arg1));
	    str[2] = NUL;
	    i = utf8_to_ucs4(str);
	} else if (isUni3(c)) {
	    str[0] = c;
	    str[1] = getc(GET_PORT(arg1));
	    str[2] = getc(GET_PORT(arg1));
	    str[3] = NUL;
	    i = utf8_to_ucs4(str);
	} else if (isUni4(c)) {
	    str[0] = c;
	    str[1] = getc(GET_PORT(arg1));
	    str[2] = getc(GET_PORT(arg1));
	    str[3] = getc(GET_PORT(arg1));
	    str[4] = NUL;
	    i = utf8_to_ucs4(str);
	} else if (isUni5(c)) {
	    str[0] = c;
	    str[1] = getc(GET_PORT(arg1));
	    str[2] = getc(GET_PORT(arg1));
	    str[3] = getc(GET_PORT(arg1));
	    str[4] = getc(GET_PORT(arg1));
	    str[5] = NUL;
	    i = utf8_to_ucs4(str);
	} else if (isUni6(c)) {
	    str[0] = c;
	    str[1] = getc(GET_PORT(arg1));
	    str[2] = getc(GET_PORT(arg1));
	    str[3] = getc(GET_PORT(arg1));
	    str[4] = getc(GET_PORT(arg1));
	    str[5] = getc(GET_PORT(arg1));
	    str[6] = NUL;
	    i = utf8_to_ucs4(str);
	} else {
	    i = c;
	}

	res = NIL;
	if (c == EOF)
	    res = unify(arg2, makeconst("end_of_file"), th);
	else
	    res = unify(arg2, makeint(i), th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_get_char(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, c, res;
    char str[10];

    n = length(arglist);
    ind = makeind("get_char", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto get_char;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      get_char:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	c = read_char(GET_PORT(arg1), str);
	if (c != EOF && c < ' ')
	    code_to_text(c, str);
	if (c == EOF)
	    res = unify(arg2, makeconst("end_of_file"), th);
	else
	    res = unify(arg2, makeconst(str), th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_get_byte(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, c, res;

    n = length(arglist);
    ind = makeind("get_byte", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto get_byte;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      get_byte:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	c = fgetc(GET_PORT(arg1));

	if (c == EOF)
	    res = unify(arg2, makeconst("end_of_file"), th);
	else
	    res = unify(arg2, makeint(c), th);

	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_put_char(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("put_char", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto put;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      put:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg1) && !characterp(arg2))
	    exception(NOT_CHAR, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	if (GET_NAME(arg2)[0] == '\\' && GET_NAME(arg2)[1] != NUL)
	    putc(GET_INT(ctrl_to_number(GET_NAME(arg2)[1])),
		 GET_PORT(arg1));
	else
	    fprintf(GET_PORT(arg1), "%s", GET_NAME(arg2));
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_put_code(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;
    char str[10];

    n = length(arglist);
    ind = makeind("put_code", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto put;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      put:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg1) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	if (GET_INT(arg2) < 0 || GET_INT(arg2) > 0x10ffff)
	    exception(ILLEGAL_ARGS, ind, arg2, th);
	if (GET_INT(arg2) < 0x80)
	    putc(GET_INT(arg2), GET_PORT(arg1));
	else {
	    ucs4_to_utf8(GET_INT(arg2), str);
	    fputs(str, GET_PORT(arg1));
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_put_byte(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("put_byte", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto put;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      put:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg1) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	if (GET_INT(arg2) < 0 || GET_INT(arg2) > 255)
	    exception(ILLEGAL_ARGS, ind, arg2, th);
	putc(GET_INT(arg2), GET_PORT(arg1));
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_peek_code(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, c, res;
    char str[10];

    n = length(arglist);
    ind = makeind("peek_code", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto peek_code;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      peek_code:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	c = read_char(GET_PORT(arg1), str);
	if (c == EOF) {
	    clearerr(GET_PORT(arg1));
	    res = unify(arg2, makeconst("end_of_file"), th);
	} else {
	    unread_char(GET_PORT(arg1), str);
	    res = unify(arg2, makeint(utf8_to_ucs4(str)), th);
	}
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_peek_char(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, c, res;
    char str[10];

    n = length(arglist);
    ind = makeind("peek_char", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto peek_char;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      peek_char:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_CHAR, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	c = read_char(GET_PORT(arg1), str);
	if (c == EOF) {
	    clearerr(GET_PORT(arg1));
	    res = unify(arg2, makeconst("end_of_file"), th);
	} else {
	    unread_char(GET_PORT(arg1), str);
	    if (c < ' ')
		code_to_text(c, str);
	    res = unify(arg2, makeconst(str), th);
	}
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_peek_byte(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, c, res;

    n = length(arglist);
    ind = makeind("peek_byte", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto peek_byte;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      peek_byte:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	c = fgetc(GET_PORT(arg1));
	ungetc(c, GET_PORT(arg1));

	if (c == EOF) {
	    clearerr(GET_PORT(arg1));
	    res = unify(arg2, makeconst("end_of_file"), th);
	} else
	    res = unify(arg2, makeint(c), th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_flush_output(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("flush_output", n, th);
    if (n == 0) {
	fflush(GET_PORT(output_stream));
	return (prove_all(rest, sp[th], th));
    } else if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	fflush(GET_PORT(arg1));
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_atom_codes(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("atom_codes", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (!wide_variable_p(arg1)) {
	    res = unify(arg2, text_to_list(ATOM_TEXT(arg1), 0), th);
	} else {
	    list_to_text(arg2, str, ind, th);
	    res = unify(arg1, makeconst(str), th);
	}
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_atom_chars(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("atom_chars", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (!wide_variable_p(arg1)) {
	    res = unify(arg2, text_to_list(ATOM_TEXT(arg1), 1), th);
	} else {
	    list_to_text(arg2, str, ind, th);
	    res = unify(arg1, makeconst(str), th);
	}
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}




int b_number_codes(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("number_codes", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !numberp(arg1))
	    exception(NOT_NUM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (!wide_variable_p(arg1)) {
	    number_to_text(arg1, str);
	    res = unify(arg2, text_to_list(str, 0), th);
	} else {
	    list_to_text(arg2, str, ind, th);
	    res = text_to_number(str);
	    if (nullp(res))
		exception(SYNTAX_ERR, makestr("illegal number"), arg2, th);
	    res = unify(arg1, res, th);
	}
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_number_chars(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("number_chars", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !numberp(arg1))
	    exception(NOT_NUM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (!wide_variable_p(arg1)) {
	    number_to_text(arg1, str);
	    res = unify(arg2, text_to_list(str, 1), th);
	} else {
	    list_to_text(arg2, str, ind, th);
	    res = text_to_number(str);
	    if (nullp(res))
		exception(SYNTAX_ERR, makestr("illegal number"), arg2, th);
	    res = unify(arg1, res, th);
	}
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


// end of Goal of catch/3. catch is not active while proving rest,
// and it becomes active again when backtracking to Goal
int b_catch_exit(int arglist, int rest, int th)
{
    int pt, i, save_cp, save_data[4], res;
    jmp_buf save_buf;

    pt = GET_INT(car(arglist));
    save_cp = cp[th];
    for (i = 0; i < 4; i++)
	save_data[i] = catch_data[pt][i][th];
    memcpy(&save_buf, &catch_buf[pt][th], sizeof(jmp_buf));
    cp[th] = pt;
    res = prove_all(rest, sp[th], th);
    if (res == YES)
	return (YES);
    cp[th] = save_cp;
    for (i = 0; i < 4; i++)
	catch_data[pt][i][th] = save_data[i];
    memcpy(&catch_buf[pt][th], &save_buf, sizeof(jmp_buf));
    return (res);
}

int b_catch(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, ret, body;
    int pt, save_bag, save_nonfree, save_stack, save_nest;
    flag_state state;

    n = length(arglist);
    ind = makeind("catch", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!callablep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);

	pt = cp[th];
	if (pt >= CTRLSTK)
	    exception(RESOURCE_ERR, ind, makestr("ctrlstk"), th);

	body = wlist2(makesys("%catch_exit"), makeint(pt), th);
	body = addtail_body(rest, body, th);
	catch_data[pt][0][th] = arg2;	//tag
	catch_data[pt][1][th] = sp[th];	//sp for restore catch
	catch_data[pt][2][th] = wp[th];
	catch_data[pt][3][th] = ac[th];
	save_bag = bag_list;
	save_nonfree = nonfree_list;
	save_stack = bag_stack;
	save_nest = nest;
	save_state(&state);

	if (setjmp(catch_buf[pt][th]) == 0) {
	    cp[th] = pt + 1;
	    ret = prove_call(arg1, body, th);
	    if (ret != YES)
		cp[th] = pt;
	} else {
	    // throw/2 already did unbind and unify catcher
	    cp[th] = pt;
	    stack_limit = stack_limit_save;
	    wp_margin = WPMARGIN;
	    bag_list = save_bag;
	    nonfree_list = save_nonfree;
	    bag_stack = save_stack;
	    nest = save_nest;
	    restore_state(&state);
	    cut_pending[th] = 0;
	    ret = prove_call(arg3, rest, th);
	}
	return (ret);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

void throw(int tag, int th)
{
    int i, save;

    tag = copy_heap(deref(tag, th));
    for (i = cp[th] - 1; i >= 0; i--) {
	save = sp[th];
	if (unify(catch_data[i][0][th], copy_term(tag, th), th) == YES) {
	    // undo bindings made in Goal, and bind only Catcher
	    unbind(catch_data[i][1][th], th);
	    wp[th] = catch_data[i][2][th];
	    ac[th] = catch_data[i][3][th];
	    unify(catch_data[i][0][th], copy_term(tag, th), th);
	    longjmp(catch_buf[i][th], 1);
	}
	unbind(save, th);
    }
}

int b_throw(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("throw", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	throw(arg1, th);
	//if not exist unified tag, execute rest
	return (prove_all(rest, sp[th], th));

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int occursp(int x, int y)
{
    CHECK_STACK;
    if (nullp(y))
	return (0);
    else if (variablep(y))
	return (eqlp(x, y));
    else if (structurep(y))
	return (occursp(x, car(y)) || occursp(x, cdr(y)));
    else
	return (0);
}

static int unify_occurs(int x, int y, int th)
{
    CHECK_STACK;
    x = deref(x, th);
    y = deref(y, th);
    if (variablep(x) && variablep(y))
	return (unify(x, y, th));
    else if (variablep(x))
	return (occursp(x, y) ? NO : unify(x, y, th));
    else if (variablep(y))
	return (occursp(y, x) ? NO : unify(y, x, th));
    else if (structurep(x) && !nullp(x) && structurep(y) && !nullp(y)) {
	if (listp(x) != listp(y))
	    return (NO);
	if (unify_occurs(car(x), car(y), th) == NO)
	    return (NO);
	return (unify_occurs(cdr(x), cdr(y), th));
    } else
	return (unify(x, y, th));
}

int b_unify_with_occurs_check(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("unify_with_occurs_check", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (unify_occurs(arg1, arg2, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_current_input(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("current_input", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (!wide_variable_p(arg1) && !streamp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (unify(arg1, input_stream, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_current_output(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("current_output", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (!wide_variable_p(arg1) && !streamp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	if (unify(arg1, output_stream, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_set_input(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("set_input", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	if (!streamp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	input_stream = arg1;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_set_output(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("set_output", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	if (!streamp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	output_stream = arg1;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_use_module(int arglist, int rest, int th)
{
    int n, ind, arg1;
    char str[STRSIZE];
    FILE *fp;

    n = length(arglist);
    ind = makeind("use_module", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	snprintf(str, STRSIZE, "library/%s.o", GET_NAME(arg1));
	fp = fopen(prolog_file_name(str), "r");
	if (fp != NULL) {
	    fclose(fp);
	    b_reconsult(list1(makeconst(str)), NIL, 0);
	    return (prove_all(rest, sp[th], th));
	}
	snprintf(str, STRSIZE, "library/%s.pl", GET_NAME(arg1));
	fp = fopen(prolog_file_name(str), "r");
	if (fp != NULL) {
	    fclose(fp);
	    b_reconsult(list1(makeconst(str)), NIL, 0);
	    line = 1;
	    column = 0;
	    return (prove_all(rest, sp[th], th));
	}

	exception(CANT_OPEN, ind, arglist, th);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_module(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("module", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!listp(arg2) && !nullp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	module_flag = 1;
	module_name = arg1;
	export_pt = 0;
	while (!nullp(arg2)) {
	    if (!indicatorp(car(arg2)))
		exception(NOT_INDICATOR, ind, car(arg2), th);
	    export_data[export_pt][0] = cadr(car(arg2));
	    export_data[export_pt][1] = GET_INT(caddr(car(arg2)));
	    arg2 = cdr(arg2);
	    export_pt++;
	    if (export_pt >= 256)
		exception(RESOURCE_ERR, NIL, ind, th);
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_copy_term(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("copy_term", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (unify(arg2, copy_term(arg1, th), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_at_end_of_stream(int arglist, int rest, int th)
{
    int n, ind, arg1, c;

    n = length(arglist);
    ind = makeind("at_end_of_stream", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	if (!streamp(arg1))
	    exception(NOT_STREAM, ind, arglist, th);

	if (arg1 == standard_input || arg1 == standard_output)
	    return (NO);
	// see next character. e.g. empty file
	c = getc(GET_PORT(arg1));
	if (c == EOF)
	    return (prove_all(rest, sp[th], th));
	ungetc(c, GET_PORT(arg1));
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_stream_property(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, prop, save;

    n = length(arglist);
    ind = makeind("stream_property", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	arg2 = cadr(arglist);

	if (!streamp(arg1))
	    exception(NOT_STREAM, ind, arglist, th);

	if (GET_OPT(arg1) == NPL_INPUT)
	    prop = list2(makepred("mode"), makeconst("input"));
	else if (GET_OPT(arg1) == NPL_OUTPUT)
	    prop = list2(makepred("mode"), makeconst("output"));
	else {			// input and output
	    save = sp[th];
	    prop = list2(makepred("mode"), makeconst("input"));
	    if (unify(arg2, prop, th) == YES
		&& prove_all(rest, sp[th], th) == YES)
		return (YES);
	    unbind(save, th);
	    if (cut_pending[th] != 0)
		return (NO);
	    prop = list2(makepred("mode"), makeconst("output"));
	}

	if (unify(arg2, prop, th) == YES) {
	    return (prove_all(rest, sp[th], th));
	}

	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



//-----------TCP/IP--------------------

int b_create_client_socket(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, res, sock;

    n = length(arglist);
    ind = makeind("create_client_socket", n, th);
    if (n == 3) {
	arg1 = car(arglist);	//socket
	arg2 = cadr(arglist);	//port number
	arg3 = caddr(arglist);	//IP address

	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!atomp(arg3))
	    exception(NOT_ATOM, ind, arg3, th);
	if (!wide_variable_p(arg1) && !socketp(arg1))
	    exception(NOT_SOCKET, ind, arg1, th);


	sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0) {
	    exception(SYSTEM_ERR, ind, NIL, th);
	}

	memset((char *) &client_addr, 0, sizeof(client_addr));
	client_addr.sin_family = AF_INET;
	client_addr.sin_port = htons(GET_INT(arg2));

	if (inet_pton(AF_INET, GET_NAME(arg3), &client_addr.sin_addr) <= 0) {
	    close(sock);
	    exception(SYSTEM_ERR, ind, NIL, th);
	}


	if (connect
	    (sock, (struct sockaddr *) &client_addr,
	     sizeof(client_addr)) < 0) {
	    close(sock);
	    exception(SYSTEM_ERR, ind, NIL, th);
	}

	res = makesocket(sock, NPL_SOCKET, "client", NIL);
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_create_server_socket(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, sock0, sock1, res;

    n = length(arglist);
    ind = makeind("create_server_socket", n, th);
    if (n == 2) {
	arg1 = car(arglist);	// socket
	arg2 = cadr(arglist);	// port number

	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!wide_variable_p(arg1) && !socketp(arg1))
	    exception(NOT_SOCKET, ind, arg1, th);

	sock0 = socket(AF_INET, SOCK_STREAM, 0);
	if (sock0 < 0) {
	    exception(SYSTEM_ERR, ind, NIL, th);
	    return (0);
	}

	memset((char *) &server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(GET_INT(arg2));

	if (bind
	    (sock0, (struct sockaddr *) &server_addr,
	     sizeof(server_addr)) < 0) {
	    close(sock0);
	    exception(SYSTEM_ERR, ind, NIL, th);
	}

	listen(sock0, 5);
	parent_len = sizeof(server_addr);
	sock1 =
	    accept(sock0, (struct sockaddr *) &server_addr, &parent_len);
	if (sock1 < 0) {
	    close(sock0);
	    exception(SYSTEM_ERR, ind, NIL, th);
	}

	res = makesocket(sock1, NPL_SOCKET, "server", sock0);
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_send_socket(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, m;

    n = length(arglist);
    ind = makeind("send_socket", n, th);
    if (n == 2) {
	arg1 = car(arglist);	//socket
	arg2 = cadr(arglist);	//message atom

	if (!socketp(arg1))
	    exception(NOT_SOCKET, ind, arg1, th);
	if (!atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);

	// NUL is the end of message
	m = write(GET_SOCKET(arg1), GET_NAME(arg2),
		  strlen(GET_NAME(arg2)) + 1);
	if (m < 0)
	    exception(SYSTEM_ERR, ind, NIL, th);

	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_recv_socket(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, sock, m;
    char buf[STRSIZE];

    n = length(arglist);
    ind = makeind("recv_socket", n, th);
    if (n == 2) {
	arg1 = car(arglist);	//socket
	arg2 = cadr(arglist);	//receive var

	if (!socketp(arg1))
	    exception(NOT_SOCKET, ind, arg1, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_ATOM, ind, arg1, th);

	sock = GET_SOCKET(arg1);
	memset(buf, 0, sizeof(buf));
	// take one message. following messages stay in the socket
	m = recv(sock, buf, sizeof(buf) - 1, MSG_PEEK);
	if (m > 0) {
	    if (memchr(buf, 0, m) != NULL)
		m = strlen(buf) + 1;
	    m = read(sock, buf, m);
	}
	if (m < 0) {
	    exception(SYSTEM_ERR, ind, NIL, 0);
	}
	if (unify(arg2, makeconst(buf), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_close_socket(int arglist, int rest, int th)
{
    int n, ind, arg1, sock0, sock1;

    n = length(arglist);
    ind = makeind("close_socket", n, th);
    if (n == 1) {
	arg1 = car(arglist);	//socket
	if (!socketp(arg1))
	    exception(NOT_SOCKET, ind, arg1, th);

	sock0 = GET_SOCKET(arg1);
	sock1 = GET_CDR(arg1);
	close(sock0);
	if (!nullp(sock1)) {
	    close(sock1);
	}

	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dynamic(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("dynamic", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!indicatorp(arg1))
	    exception(NOT_INDICATOR, ind, arg1, th);

	dynamic_list = cons(cadr(arg1), dynamic_list);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_cinline(int arglist, int rest, int th)
{
    int n, arg1, ind;

    n = length(arglist);
    ind = makeind("cinline", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!stringp(arg1))
	    exception(NOT_STR, ind, arg1, th);

	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int format_obj(int x, int ind, int th)
{
    char obj[STRSIZE];

    if (stringp(x))
	return (x);
    else if (atomp(x))
	return (makestr(ATOM_TEXT(x)));
    else if (floatp(x))
	sprintf(obj, "%g", GET_FLT(x));
    else if (numberp(x))
	number_to_text(x, obj);
    else
	exception(NOT_ATOMIC, ind, x, th);

    return (makestr(obj));
}

void to_binary_any(unsigned int n, char *buf, int width)
{
    char temp[128];
    int i = 0;

    // generate from lsb
    do {
	temp[i++] = (n % 2) ? '1' : '0';
	n /= 2;
    } while (n > 0);

    // fill 0
    while (i < width) {
	temp[i++] = '0';
    }

    // reverse copy
    int j = 0;
    while (i > 0) {
	buf[j++] = temp[--i];
    }
    buf[j] = '\0';
}

/* append text to output of n_format */
static int format_add(char *output, int len, const char *str, int ind,
		      int th)
{
    int n;

    n = strlen(str);
    if (len + n >= STRSIZE)
	exception(RESOURCE_ERR, ind, makestr("strsize"), th);
    strcpy(output + len, str);
    return (len + n);
}

int b_n_format(int arglist, int rest, int th)
{
    int n, arg1, arg2, arg3, ind, j, save, arg, width;
    char c, *format, output[STRSIZE], *text, buf[STRSIZE];

    n = length(arglist);
    ind = makeind("format", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (!wide_variable_p(arg1) && !streamp(arg1) && !aliasp(arg1))
	    exception(NOT_VAR, ind, arg1, th);
	if (!stringp(arg2))
	    exception(NOT_STR, ind, arg2, th);
	if (!listp(arg3))
	    exception(NOT_LIST, ind, arg3, th);

	output[0] = NUL;
	format = GET_NAME(arg2);
	j = 0;
	while ((c = *format++) != NUL) {
	    if (c != '~') {
		buf[0] = c;
		buf[1] = NUL;
		j = format_add(output, j, buf, ind, th);
		continue;
	    }
	    c = *format++;
	    text = buf;
	    arg = NIL;
	    if (c != NUL && strchr("OASDXBF", c) != NULL) {
		if (!listp(arg3) || nullp(arg3))	// lack of argument
		    exception(ILLEGAL_ARGS, ind, arg2, th);
		arg = deref(car(arg3), th);
		arg3 = cdr(arg3);
	    }
	    switch (c) {
	    case 'O':
		text = GET_NAME(format_obj(arg, ind, th));
		break;
	    case 'A':
		if (!atomp(arg))
		    exception(NOT_ATOM, ind, arg, th);
		text = ATOM_TEXT(arg);
		break;
	    case 'S':
		if (!stringp(arg))
		    exception(NOT_STR, ind, arg, th);
		text = GET_NAME(arg);
		break;
	    case 'D':
		if (!wide_integer_p(arg))
		    exception(NOT_INT, ind, arg, th);
		text = GET_NAME(format_obj(arg, ind, th));
		break;
	    case 'X':
		if (integerp(arg))
		    sprintf(buf, "%x", GET_INT(arg));
		else if (longnump(arg))
		    sprintf(buf, "%llx", GET_LONG(arg));
		else
		    exception(NOT_INT, ind, arg, th);
		break;
	    case 'B':
		//parse digits
		width = 0;
		while (isdigit((unsigned char) *format)) {
		    width = width * 10 + (*format++ - '0');
		    if (width > 64)
			exception(ILLEGAL_ARGS, ind, arg2, th);
		}
		if (width == 0)
		    width = 16;
		if (!integerp(arg))
		    exception(NOT_INT, ind, arg, th);
		to_binary_any((unsigned int) GET_INT(arg), buf, width);
		break;
	    case 'F':
		if (!numberp(arg))
		    exception(NOT_NUM, ind, arg, th);
		sprintf(buf, "%g", GET_FLT(exact_to_inexact(arg)));
		break;
	    case 'n':
		strcpy(buf, "\n");
		break;
	    case 't':
		strcpy(buf, "\t");
		break;
	    case '~':
		strcpy(buf, "~");
		break;
	    default:
		exception(ILLEGAL_ARGS, ind, arg2, th);
	    }
	    j = format_add(output, j, text, ind, th);
	}
	if (wide_variable_p(arg1)) {
	    if (unify(arg1, makestr(output), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else {
	    save = output_stream;
	    if (aliasp(arg1))
		output_stream = GET_CAR(arg1);
	    else
		output_stream = arg1;
	    quoted_flag = 0;
	    print(makestr(output));
	    quoted_flag = 1;
	    output_stream = save;
	    return (prove_all(rest, sp[th], th));
	}
    }

    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_string_atom(int arglist, int rest, int th)
{
    int n, arg1, arg2, ind;

    n = length(arglist);
    ind = makeind("string_atom", n, th);

    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!(stringp(arg1) || wide_variable_p(arg1)))
	    exception(NOT_STR, ind, arg1, th);
	if (!(atomp(arg2) || wide_variable_p(arg2)))
	    exception(NOT_ATOM, ind, arg1, th);

	if (stringp(arg1)) {
	    if (unify(arg2, makeconst(GET_NAME(arg1)), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (atomp(arg2)) {
	    if (unify(arg1, makestr(GET_NAME(arg2)), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_initialization(int arglist, int rest, int th)
{
    int n, arg1, ind;

    n = length(arglist);
    ind = makeind("initialization", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	execute_list = listcons(copy_heap(arg1), execute_list);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_version(int arglist, int rest, int th)
{
    int n, arg1, ind;

    n = length(arglist);
    ind = makeind("version", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if(unify(arg1,makeflt(VERSION),th) == YES)
		return (prove_all(rest, sp[th], th));
	else 
		return(NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}
