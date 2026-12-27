/*
*     CLPFD builtin predicates 
*/
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "npl.h"

#define UNBOUND -1
#define FD_VARS 32		// limit of declared variables
#define FD_IDXS 256		// limit of declared + free variables
#define FD_QUEUES 2048		// limit of arcs
#define FD_FREE 999999999	// free variable is in -FD_FREE..FD_FREE
#define FD_BIG 4000000000000000000LL	// saturation of the interval calculation

typedef long long int fdint;

/* fd_sets is the list of posted constraints and fd_doms is the list of
 * [Var|Min..Max]. The variables are kept as they are (not converted), so that
 * n_label sees the bindings that are done after posting.
 */
static int fd_exprs;		// constraints under labeling (converted)
static int fd_label_max;	// number of labeled variables 
static int fd_epoch;		// changes when other label used the tables
static int fd_owner;		// thread which posted constraints

/* copy term to heap, variables are not changed */
static int fd_copy(int x, int th)
{
    int res;

    if (nullp(x) || !structurep(x))
	return (x);
    res = cons(fd_copy(car(x), th), fd_copy(cdr(x), th));
    SET_AUX(res, GET_AUX(x));
    return (res);
}

static int fd_groundp(int x)
{
    if (nullp(x))
	return (1);
    else if (structurep(x))
	return (fd_groundp(car(x)) && fd_groundp(cdr(x)));
    else
	return (!variablep(x));
}

int fd_satisfiable(int expr);

/* Element of fd_sets and fd_doms is [stamp|term]. The stamp is the stack 
 * pointer after pushing a dummy binding. When backtracking returns to a point
 * before the post, unbind() calls fd_undo() and the element is removed. 
 */
static int fd_post(int term, int lst, int th)
{
    bindsym(makevariant(th), NIL, th);
    fd_owner = th;
    return (cons(cons(makeint(sp[th]), term), lst));
}

void fd_undo(int bindings, int th)
{
    if (th != fd_owner)
	return;
    while (!nullp(fd_sets) && GET_INT(car(car(fd_sets))) > bindings)
	fd_sets = cdr(fd_sets);
    while (!nullp(fd_doms) && GET_INT(car(car(fd_doms))) > bindings)
	fd_doms = cdr(fd_doms);
}

int b_n_add_constraint(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("add_constraint", n, th);
    if (n == 1) {
	arg1 = deref(car(arglist), th);
	if (fd_groundp(arg1)) {
	    if (fd_satisfiable(arg1) == NO)
		return (NO);
	    return (prove_all(rest, sp[th], th));
	}
	fd_sets = fd_post(fd_copy(arg1, th), fd_sets, th);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_constraint_set(int arglist, int rest, int th)
{
    int n, ind, arg1, sets, res;

    n = length(arglist);
    ind = makeind("constraint_set", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	res = NIL;
	for (sets = fd_sets; !nullp(sets); sets = cdr(sets))
	    res = wlistcons(cdr(car(sets)), res, th);
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));

	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

/* check Min..Max */
static void fd_check_range(int range, int ind, int th)
{
    if (!structurep(range) || !eqlp(car(range), makeconst(".."))
	|| length(range) != 3)
	exception(ILLEGAL_ARGS, ind, range, th);
    if (variablep(cadr(range)) || variablep(caddr(range)))
	exception(INSTANTIATION_ERR, ind, range, th);
    if (!integerp(cadr(range)))
	exception(NOT_INT, ind, cadr(range), th);
    if (!integerp(caddr(range)))
	exception(NOT_INT, ind, caddr(range), th);
}

static int fd_add_domain(int lst, int range, int ind, int rest, int th)
{
    int elt;

    while (!nullp(lst)) {
	elt = car(lst);
	if (integerp(elt)) {
	    if (GET_INT(elt) < GET_INT(cadr(range))
		|| GET_INT(elt) > GET_INT(caddr(range)))
		return (NO);
	} else if (!variablep(elt))
	    exception(NOT_INT, ind, elt, th);
	else
	    fd_doms =
		fd_post(cons(elt, fd_copy(range, th)), fd_doms, th);
	lst = cdr(lst);
    }
    return (prove_all(rest, sp[th], th));
}

int b_n_constraint_var(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("constraint_var", n, th);
    if (n == 2) {
	arg1 = deref(car(arglist), th);
	arg2 = deref(cadr(arglist), th);
	fd_check_range(arg2, ind, th);
	return (fd_add_domain(wlist1(arg1, th), arg2, ind, rest, th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_constraint_vars(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("constraint_vars", n, th);
    if (n == 2) {
	arg1 = deref(car(arglist), th);
	arg2 = deref(cadr(arglist), th);
	if (!nullp(arg1) && (!listp(arg1) || length(arg1) < 0))
	    exception(NOT_LIST, ind, arg1, th);
	fd_check_range(arg2, ind, th);
	return (fd_add_domain(arg1, arg2, ind, rest, th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/* all_different(Xs) is kept as a constraint */
int b_all_different(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("all_different", n, th);
    if (n == 1) {
	arg1 = deref(car(arglist), th);
	if (nullp(arg1))
	    return (prove_all(rest, sp[th], th));
	if (!listp(arg1) || length(arg1) < 0)
	    exception(NOT_LIST, ind, arg1, th);
	arg1 = cons(makeconst("all_different"), cons(fd_copy(arg1, th), NIL));
	fd_sets = fd_post(arg1, fd_sets, th);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/* 1 if x is the structure whose functor is op */
static int fd_functor(int x, char *op)
{
    return (strcmp(GET_NAME(car(x)), op) == 0);
}

static int fd_removed_p(int idx, int x)
{
    int i;

    for (i = 0; i < fd_rem_idx[idx]; i++) {
	if (fd_removed[idx][i] == x)
	    return (1);
    }
    return (0);
}

/*
*  interval calculation
*/

static fdint fd_sat(__int128 x)
{
    if (x > FD_BIG)
	return (FD_BIG);
    else if (x < -FD_BIG)
	return (-FD_BIG);
    else
	return ((fdint) x);
}

static fdint fd_min2(fdint x, fdint y)
{
    return (x < y ? x : y);
}

static fdint fd_max2(fdint x, fdint y)
{
    return (x > y ? x : y);
}

static void fd_mult(fdint a, fdint b, fdint c, fdint d, fdint * lo,
		    fdint * hi)
{
    fdint p, q, r, s;

    p = fd_sat((__int128) a * c);
    q = fd_sat((__int128) a * d);
    r = fd_sat((__int128) b * c);
    s = fd_sat((__int128) b * d);
    *lo = fd_min2(fd_min2(p, q), fd_min2(r, s));
    *hi = fd_max2(fd_max2(p, q), fd_max2(r, s));
}

/* extend lo..hi with a..b // d */
static void fd_div(fdint a, fdint b, fdint d, fdint * lo, fdint * hi)
{
    *lo = fd_min2(*lo, fd_min2(a / d, b / d));
    *hi = fd_max2(*hi, fd_max2(a / d, b / d));
}

/* y >= 0 */
static fdint fd_expt(fdint x, fdint y)
{
    fdint res = 1;

    if (x == 0 || x == 1)
	return (y == 0 ? 1 : x);
    if (x == -1)
	return (y % 2 == 0 ? 1 : -1);
    while (y > 0 && res != FD_BIG && res != -FD_BIG) {
	res = fd_sat((__int128) res * x);
	y--;
    }
    if (y > 0 && y % 2 == 1 && x < 0)
	res = -res;
    return (res);
}

/* calculate the interval of form. 
 * return 0 if form has no value (e.g. X // 0) 
 */
static int fd_range(int form, fdint * lo, fdint * hi)
{
    fdint a, b, c, d;
    int idx;

    if (integerp(form)) {
	*lo = *hi = GET_INT(form);
	return (1);
    } else if (longnump(form)) {
	*lo = *hi = GET_LONG(form);
	return (1);
    } else if (nullp(form) || numberp(form) || stringp(form))
	exception(NOT_INT, makestr("clpfd"), form, 0);
    else if (!structurep(form)) {
	if (!compiler_variable_p(form) || GET_VAR(form) == 0)
	    exception(NOT_INT, makestr("clpfd"), form, 0);
	idx = GET_ARITY(form);
	if (fd_domain[idx] != UNBOUND)
	    *lo = *hi = (fdint) fd_min[idx] + fd_domain[idx];
	else {
	    *lo = fd_min[idx];
	    *hi = fd_max[idx];
	}
	return (1);
    }

    if (length(form) == 2 && fd_functor(form, "-")) {
	if (!fd_range(cadr(form), &a, &b))
	    return (0);
	*lo = -b;
	*hi = -a;
	return (1);
    }

    if (length(form) != 3)
	exception(ILLEGAL_ARGS, makestr("clpfd"), form, 0);
    if (!fd_range(cadr(form), &a, &b) || !fd_range(caddr(form), &c, &d))
	return (0);

    if (fd_functor(form, "+")) {
	*lo = fd_sat((__int128) a + c);
	*hi = fd_sat((__int128) b + d);
    } else if (fd_functor(form, "-")) {
	*lo = fd_sat((__int128) a - d);
	*hi = fd_sat((__int128) b - c);
    } else if (fd_functor(form, "*")) {
	fd_mult(a, b, c, d, lo, hi);
    } else if (fd_functor(form, "//")) {
	if (c == 0 && d == 0)
	    return (0);
	*lo = FD_BIG;
	*hi = -FD_BIG;
	if (c < 0) {		// divisor is c..min(d,-1) 
	    fd_div(a, b, c, lo, hi);
	    fd_div(a, b, fd_min2(d, -1), lo, hi);
	}
	if (d > 0) {		// divisor is max(c,1)..d
	    fd_div(a, b, fd_max2(c, 1), lo, hi);
	    fd_div(a, b, d, lo, hi);
	}
    } else if (fd_functor(form, "mod")) {
	if (c == 0 && d == 0)
	    return (0);
	if (a == b && c == d) {
	    a = a % c;
	    if (a != 0 && (a < 0) != (c < 0))
		a = a + c;
	    *lo = *hi = a;
	} else {		// mod is not monotonic
	    *lo = (c < 0 ? c + 1 : 0);
	    *hi = (d > 0 ? d - 1 : 0);
	    if (a >= 0 && c > 0)
		*hi = fd_min2(*hi, b);
	}
    } else if (fd_functor(form, "^") || fd_functor(form, "**")) {
	if (a == b && c == d) {
	    if (c < 0) {	// 1 ^ -1 = 1, 2 ^ -1 is not integer 
		if (a != 1 && a != -1)
		    return (0);
		c = -c;
	    }
	    *lo = *hi = fd_expt(a, c);
	} else {
	    fdint m, e;
	    m = fd_max2(a < 0 ? -a : a, b < 0 ? -b : b);
	    e = fd_max2(d, 1);
	    *hi = fd_max2(fd_expt(m, e), 1);
	    if (a < 0)
		*lo = -*hi;
	    else if (a > 0 && c >= 0)
		*lo = fd_expt(a, c);
	    else
		*lo = 0;
	}
    } else
	exception(ILLEGAL_ARGS, makestr("clpfd"), form, 0);
    return (1);
}


/* no two elements which have the same value */
static int fd_different(int lst)
{
    int rest;
    fdint a, b, c, d;

    while (!nullp(lst)) {
	if (!fd_range(car(lst), &a, &b))
	    return (NO);
	if (a == b) {
	    rest = cdr(lst);
	    while (!nullp(rest)) {
		if (!fd_range(car(rest), &c, &d) || (c == d && a == c))
		    return (NO);
		rest = cdr(rest);
	    }
	}
	lst = cdr(lst);
    }
    return (YES);
}

/* YES: always true, NO: always false, UNKNOWN: depends on unbound variables */
int fd_satisfiable(int expr)
{
    fdint a, b, c, d;

    proof[0]++;
    if (fd_functor(expr, "all_different"))
	return (fd_different(cadr(expr)));

    if (!fd_range(cadr(expr), &a, &b) || !fd_range(caddr(expr), &c, &d))
	return (NO);

    if (fd_functor(expr, "#=")) {
	if (b < c || d < a)
	    return (NO);
	else if (a == b && c == d)
	    return (YES);
    } else if (fd_functor(expr, "#\\=")) {
	if (b < c || d < a)
	    return (YES);
	else if (a == b && c == d)
	    return (NO);
    } else if (fd_functor(expr, "#<")) {
	if (b < c)
	    return (YES);
	else if (a >= d)
	    return (NO);
    } else if (fd_functor(expr, "#<=")) {
	if (b <= c)
	    return (YES);
	else if (a > d)
	    return (NO);
    } else if (fd_functor(expr, "#>")) {
	if (a > d)
	    return (YES);
	else if (b <= c)
	    return (NO);
    } else if (fd_functor(expr, "#>=")) {
	if (a >= d)
	    return (YES);
	else if (b < c)
	    return (NO);
    }
    return (UNKNOWN);
}


/*
*  free variables (not declared with in, ins)
*/

/* the value of form must be in lo..hi. narrow free variables in form.
 * return 0 if there is no value 
 */
static int fd_narrow(int form, fdint lo, fdint hi, int *changed)
{
    fdint a, b, c, d;
    int idx;

    if (!structurep(form)) {
	if (numberp(form) || GET_VAR(form) != 2)
	    return (1);
	idx = GET_ARITY(form);
	if (lo > fd_min[idx]) {
	    fd_min[idx] = (int) fd_min2(lo, FD_FREE + 1);
	    *changed = 1;
	}
	if (hi < fd_max[idx]) {
	    fd_max[idx] = (int) fd_max2(hi, -FD_FREE - 1);
	    *changed = 1;
	}
	return (fd_min[idx] <= fd_max[idx]);
    }
    if (length(form) == 2)
	return (fd_narrow(cadr(form), -hi, -lo, changed));

    if (!fd_range(cadr(form), &a, &b) || !fd_range(caddr(form), &c, &d))
	return (0);
    if (fd_functor(form, "+"))
	return (fd_narrow
		(cadr(form), fd_sat((__int128) lo - d),
		 fd_sat((__int128) hi - c), changed)
		&& fd_narrow(caddr(form), fd_sat((__int128) lo - b),
			     fd_sat((__int128) hi - a), changed));
    else if (fd_functor(form, "-"))
	return (fd_narrow
		(cadr(form), fd_sat((__int128) lo + c),
		 fd_sat((__int128) hi + d), changed)
		&& fd_narrow(caddr(form), fd_sat((__int128) a - hi),
			     fd_sat((__int128) b - lo), changed));
    else if (fd_functor(form, "*")) {
	int x = cadr(form);

	if (a == b) {		// constant * form
	    x = caddr(form);
	    c = a;
	} else if (c != d)
	    return (1);
	if (c == 0)
	    return (1);
	if (c < 0) {
	    a = -hi;
	    b = -lo;
	    c = -c;
	} else {
	    a = lo;
	    b = hi;
	}
	// ceiling(a/c) .. floor(b/c)
	a = (a > 0 ? (a + c - 1) / c : a / c);
	b = (b < 0 ? -((-b + c - 1) / c) : b / c);
	return (fd_narrow(x, a, b, changed));
    }
    return (1);
}

static void fd_unbind_free(void)
{
    int i;

    for (i = fd_var_max; i < fd_var_max + fd_var_free; i++) {
	fd_domain[i] = UNBOUND;
	fd_min[i] = -FD_FREE;
	fd_max[i] = FD_FREE;
    }
}

/* test all constraints. free variables get their values here. */
static int fd_generate(int rounds)
{
    int sets, changed;
    fdint a, b, c, d;

    fd_unbind_free();
    do {
	changed = 0;
	for (sets = fd_exprs; !nullp(sets); sets = cdr(sets)) {
	    int expr = car(sets);

	    if (fd_satisfiable(expr) == NO)
		return (NO);
	    if (fd_var_free > 0 && fd_functor(expr, "#=")) {
		if (!fd_range(cadr(expr), &a, &b)
		    || !fd_range(caddr(expr), &c, &d)
		    || !fd_narrow(cadr(expr), c, d, &changed)
		    || !fd_range(cadr(expr), &a, &b)
		    || !fd_narrow(caddr(expr), a, b, &changed))
		    return (NO);
	    }
	}
    } while (changed && --rounds > 0);
    return (YES);
}


/*
 * search. increment variable i, and go on until all variables are bound.
 * i is -1 when there is no more domain. 
 */
static int fd_solve(int i)
{
    while (i >= 0) {
	do {
	    fd_domain[i]++;
	} while (fd_domain[i] <= fd_len[i]
		 && fd_removed_p(i, fd_domain[i]));
	if (fd_domain[i] > fd_len[i]) {
	    // all incremented, then back to the previous variable
	    fd_domain[i] = UNBOUND;
	    i--;
	} else if (i < fd_var_max - 1) {
	    if (fd_generate(2) == YES)
		i++;
	} else if (fd_generate(100) == YES)
	    return (YES);
    }
    return (NO);
}


/*
*  AC-3 
*/

// each element [var1,var2,expr]
static void fd_enqueue(int x)
{
    // arcs are only for efficiency. if the queue is full, fd_solve does all.
    if (fd_enque_idx < FD_QUEUES)
	fd_queue[fd_enque_idx++] = x;
}

static void fd_add_removed(int idx, int x)
{
    if (fd_rem_idx[idx] >= 256 || fd_removed_p(idx, x))
	return;

    fd_removed[idx][fd_rem_idx[idx]] = x;
    fd_rem_idx[idx]++;

    if (fd_trace)
	printf("remove val=%d\n", fd_min[idx] + x);
}

/* list of declared variables in expr */
static int fd_find_variables(int expr, int th)
{
    if (nullp(expr))
	return (NIL);
    else if (structurep(expr))
	return (append(fd_find_variables(cadr(expr), th),
		       length(expr) ==
		       3 ? fd_find_variables(caddr(expr), th) : NIL));
    else if (!numberp(expr) && compiler_variable_p(expr)
	     && GET_VAR(expr) == 1)
	return (wlist1(expr, th));
    else
	return (NIL);
}

static void fd_enqueue_arc(int expr, int th)
{
    int vars, rest;

    if (fd_functor(expr, "all_different"))
	return;
    vars = fd_find_variables(expr, th);
    while (!nullp(vars)) {
	rest = cdr(vars);
	while (!nullp(rest)) {
	    fd_enqueue(wlist3(car(vars), car(rest), expr, th));
	    fd_enqueue(wlist3(car(rest), car(vars), expr, th));
	    rest = cdr(rest);
	}
	vars = cdr(vars);
    }
}

static void fd_consistent(int c)
{
    int expr, idx1, i;

    if (fd_trace) {
	print(car(c));
	printf("->");
	print(cadr(c));
	printf(": ");
	print(caddr(c));
	printf("\n");
    }
    expr = caddr(c);
    idx1 = GET_ARITY(car(c));
    for (i = 0; i <= fd_len[idx1]; i++) {
	fd_domain[idx1] = i;
	if (fd_satisfiable(expr) == NO)
	    fd_add_removed(idx1, i);
    }
    fd_domain[idx1] = UNBOUND;
}


/*
*  label
*/

/* register variable. mark=1 declared, mark=2 free */
static void fd_register(int var, int mark, int ind, int th)
{
    int idx;

    idx = fd_var_max + fd_var_free;
    if (idx >= FD_IDXS || (mark == 1 && idx >= FD_VARS))
	exception(SYSTEM_ERR, ind, var, th);
    SET_ARITY(var, idx);
    SET_VAR(var, mark);
    fd_vars = cons(var, fd_vars);
    fd_min[idx] = -FD_FREE;
    fd_max[idx] = FD_FREE;
    if (mark == 1)
	fd_var_max++;
    else
	fd_var_free++;
}

/* find variables which are not declared */
static void fd_find_free(int x, int ind, int th)
{
    while (!nullp(x) && structurep(x)) {
	fd_find_free(car(x), ind, th);
	x = cdr(x);
    }
    if (!nullp(x) && !numberp(x) && !stringp(x) && compiler_variable_p(x)
	&& GET_VAR(x) == 0)
	fd_register(x, 2, ind, th);
}

static void fd_reset(void)
{
    int i;

    fd_exprs = NIL;
    fd_var_max = 0;
    fd_var_free = 0;
    fd_enque_idx = 0;
    for (i = 0; i < FD_IDXS; i++) {
	fd_domain[i] = UNBOUND;
	fd_rem_idx[i] = 0;
    }
    while (!nullp(fd_vars)) {
	SET_ARITY(car(fd_vars), 0);
	SET_VAR(car(fd_vars), 0);
	fd_vars = cdr(fd_vars);
    }
}

/* make the tables from fd_doms and fd_sets with the current bindings.
 * vars is the list to be labeled. return NO if there is no solution.
 */
static int fd_setup(int vars, int ind, int th)
{
    int doms, sets, dom, range, var, idx, free, i;

    fd_epoch++;
    fd_reset();

    // collect [var|Min..Max]
    doms = NIL;
    for (dom = fd_doms; !nullp(dom); dom = cdr(dom)) {
	range = cdr(cdr(car(dom)));
	var = deref(car(cdr(car(dom))), th);
	if (integerp(var)) {
	    if (GET_INT(var) < GET_INT(cadr(range))
		|| GET_INT(var) > GET_INT(caddr(range)))
		return (NO);
	} else if (!variablep(var))
	    return (NO);
	else {
	    var = variable_convert1(var);
	    SET_VAR(var, 3);	// declared, but no index yet 
	    fd_vars = cons(var, fd_vars);
	    doms = wcons(wcons(var, range, th), doms, th);
	}
    }

    // labeled variables come first
    free = 0;
    for (; !nullp(vars); vars = cdr(vars)) {
	if (integerp(car(vars)))
	    continue;
	if (!variablep(car(vars)))
	    exception(NOT_INT, ind, car(vars), th);
	var = variable_convert1(car(vars));
	if (GET_VAR(var) == 3)
	    fd_register(var, 1, ind, th);
	else if (GET_VAR(var) == 0)
	    free = 1;
    }
    fd_label_max = fd_var_max;
    for (dom = doms; !nullp(dom); dom = cdr(dom)) {
	var = car(car(dom));
	if (GET_VAR(var) == 3)
	    fd_register(var, 1, ind, th);
	idx = GET_ARITY(var);
	range = cdr(car(dom));
	if (GET_INT(cadr(range)) > fd_min[idx])
	    fd_min[idx] = GET_INT(cadr(range));
	if (GET_INT(caddr(range)) < fd_max[idx])
	    fd_max[idx] = GET_INT(caddr(range));
    }
    // labeled free variable depends on all variables
    if (free)
	fd_label_max = fd_var_max;
    for (i = 0; i < fd_var_max; i++) {
	if (fd_min[i] > fd_max[i])
	    return (NO);
	fd_len[i] = fd_max[i] - fd_min[i];
    }

    for (sets = fd_sets; !nullp(sets); sets = cdr(sets))
	fd_exprs =
	    wlistcons(variable_convert1(deref(cdr(car(sets)), th)), fd_exprs,
		      th);
    for (sets = fd_exprs; !nullp(sets); sets = cdr(sets))
	fd_find_free(cdr(car(sets)), ind, th);

    /* AC-3 */
    for (sets = fd_exprs; !nullp(sets); sets = cdr(sets))
	fd_enqueue_arc(car(sets), th);
    for (i = 0; i < fd_enque_idx; i++)
	fd_consistent(fd_queue[i]);
    fd_trace = 0;
    return (YES);
}

static int domain_to_value(int varlist, int ind, int th)
{
    int var, val, idx;

    if (nullp(varlist))
	return (NIL);
    val = car(varlist);
    if (!integerp(val)) {
	var = variable_convert1(val);
	idx = GET_ARITY(var);
	if (GET_VAR(var) == 0
	    || (fd_domain[idx] == UNBOUND && fd_min[idx] != fd_max[idx]))
	    exception(INSTANTIATION_ERR, ind, val, th);
	val = makeint(fd_min[idx] +
		      (fd_domain[idx] == UNBOUND ? 0 : fd_domain[idx]));
    }
    return (wlistcons(val, domain_to_value(cdr(varlist), ind, th), th));
}

int b_n_label(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save1, save2, save3, save4, res, epoch, i, max;
    int domain[FD_VARS];

    n = length(arglist);
    ind = makeind("label", n, th);
    if (n != 1 && n != 2)
	exception(ARITY_ERR, ind, arglist, th);

    arg1 = deref(car(arglist), th);
    if (!nullp(arg1) && (!listp(arg1) || length(arg1) < 0))
	exception(NOT_LIST, ind, arg1, th);
    fd_trace = 0;
    if (n == 2) {
	arg2 = cadr(arglist);
	if (!eqlp(arg2, makeconst("trace")))
	    exception(SYSTEM_ERR, ind, arg2, th);
	fd_trace = 1;
    }

    save1 = wp[th];
    save2 = sp[th];
    save3 = ac[th];
    if (fd_setup(arg1, ind, th) == NO) {
	fd_trace = 0;
	wp[th] = save1;
	return (NO);
    }
    epoch = fd_epoch;
    save4 = wp[th];

    /* generate and test */
    if (fd_var_max == 0)
	res = fd_generate(100);
    else if (fd_generate(2) == NO)
	res = NO;
    else
	res = fd_solve(0);

    while (res == YES) {
	max = fd_var_max;
	for (i = 0; i < max; i++)
	    domain[i] = fd_domain[i];

	unify(arg1, domain_to_value(arg1, ind, th), th);
	res = prove_all(rest, sp[th], th);
	if (res != NO)
	    return (res);

	wp[th] = save4;
	unbind(save2, th);
	ac[th] = save3;
	if (epoch != fd_epoch) {
	    // other label was called in rest. make the tables again
	    wp[th] = save1;
	    fd_setup(arg1, ind, th);
	    epoch = fd_epoch;
	    for (i = 0; i < max; i++)
		fd_domain[i] = domain[i];
	}
	// next value of the labeled variables
	for (i = fd_label_max; i < fd_var_max; i++)
	    fd_domain[i] = UNBOUND;
	res = fd_solve(fd_label_max - 1);
    }
    wp[th] = save1;
    return (NO);
}
