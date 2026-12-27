#ifndef __APPLE__
#include <stdio_ext.h>
#endif
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <dirent.h>
#include <pthread.h>
#include "npl.h"

void init_builtin(void)
{
    definfix(">", b_n_greater, 700, XFX);
    definfix("<", b_n_smaller, 700, XFX);
    definfix("=<", b_n_eqsmaller, 700, XFX);
    definfix(">=", b_n_eqgreater, 700, XFX);
    definfix("=:=", b_n_numeq, 700, XFX);
    definfix("=\\=", b_n_notnumeq, 700, XFX);
    definfix("=/=", b_n_notnumeq, 700, XFX);
    definfix("@<", b_n_atsmaller, 700, XFX);
    definfix("@=<", b_n_ateqsmaller, 700, XFX);
    definfix("@>", b_n_atgreater, 700, XFX);
    definfix("@>=", b_n_ateqgreater, 700, XFX);
    definfix("is", b_is, 700, XFX);
    definfix("=", b_n_unify, 700, XFX);
    definfix("==", b_n_equalp, 700, XFX);
    definfix("\\==", b_n_notequalp, 700, XFX);
    definfix("\\=", b_n_notunify, 700, XFX);
    definfix("=..", b_n_univ, 700, XFX);
    definfix("->", b_ifthen, 1050, XFY);
    definfix("not", b_not, 850, FY);

    defbuiltin("!", b_n_cut, 0);
    defbuiltin("%cut", b_cut_to, 1);
    defbuiltin("%catch_exit", b_catch_exit, 1);
    defbuiltin("%ask", b_n_ask, -1);
    defbuiltin("abolish", b_abolish, 1);
    defbuiltin("abort", b_abort, 0);
    defbuiltin("ansi_cup", b_ansi_cup, 2);
    defbuiltin("ansi_cuu", b_ansi_cuu, 1);
    defbuiltin("ansi_cud", b_ansi_cud, 1);
    defbuiltin("ansi_cuf", b_ansi_cuf, 1);
    defbuiltin("ansi_cub", b_ansi_cub, 1);
    defbuiltin("ansi_sgr", b_ansi_sgr, 1);
    defbuiltin("ansi_cpr", b_ansi_cpr, 2);
    defbuiltin("ansi_scp", b_ansi_scp, 0);
    defbuiltin("ansi_rcp", b_ansi_rcp, 0);
    defbuiltin("ansi_ed", b_ansi_ed, 0);
    defbuiltin("ansi_el", b_ansi_el, 0);
    defbuiltin("arg", b_arg, 3);
    defbuiltin("arg0", b_arg0, 3);
    defbuiltin("assert", b_assert, 1);
    defbuiltin("asserta", b_asserta, 1);
    defbuiltin("assertz", b_assert, 1);
    defbuiltin("atom", b_atom, 1);
    defbuiltin("atom_string", b_atom_string, 2);
    defbuiltin("atomic", b_atomic, 1);
    defbuiltin("bagof", b_bagof, 3);
    defbuiltin("%bagofhelper", b_bagofhelper, -1);
    defbuiltin("break", b_break, 0);
    defbuiltin("call", b_call, 1);
    defbuiltin("chdir", b_chdir, 1);
    defbuiltin("close", b_close, 1);
    defbuiltin("clause", b_clause, 2);
    defbuiltin("compare", b_compare, 2);
    defbuiltin("concat", b_concat, 3);
    defbuiltin("consult", b_consult, list2(1, 2));
    defbuiltin("create", b_create, 2);
    defbuiltin("ctr_set", b_ctr_set, 2);
    defbuiltin("ctr_dec", b_ctr_dec, 2);
    defbuiltin("ctr_inc", b_ctr_inc, 2);
    defbuiltin("ctr_is", b_ctr_is, 2);
    defbuiltin("current_op", b_current_op, 3);
    defbuiltin("current_predicate", b_current_predicate, 1);
    defbuiltin("date", b_date, 1);
    defbuiltin("date_day", b_date_day, 1);
    defbuiltin("dec", b_dec, 2);
    defbuiltin("delete", b_delete, 1);
    defbuiltin("display", b_display, 1);
    defbuiltin("directory", b_directory, 6);
    defbuiltin("debug", b_debug, 0);
    defbuiltin("dup", b_dup, 2);
    defbuiltin("edit", b_edit, 1);
    defbuiltin("end_of_file", b_end_of_file, 0);
    defbuiltin("eq", b_eq, 2);
    defbuiltin("errcode", b_errcode, 1);
    defbuiltin("erase", b_erase, 1);
    defbuiltin("eraseall", b_eraseall, 1);
    defbuiltin("fail", b_fail, 0);
    defbuiltin("fileerrors", b_fileerrors, 2);
    defbuiltin("findall", b_findall, 3);
    defbuiltin("flush", b_flush_output, list2(0, 1));
    defbuiltin("float", b_real, 1);
    defbuiltin("float_text", b_float_text, 3);
    defbuiltin("functor", b_functor, 3);
    defbuiltin("gc", b_gbc, 0);
    defbuiltin("get", b_get, list2(1, 2));
    defbuiltin("get0", b_get0, list2(1, 2));
    defbuiltin("get0_noecho", b_get0_noecho, 1);
    defbuiltin("halt", b_halt, 0);
    defbuiltin("heapd", b_heapdump, 2);
    defbuiltin("ifthen", b_ifthen, 2);
    defbuiltin("ifthenelse", b_ifthenelse, 3);
    defbuiltin("case", b_case, 1);
    defbuiltin("inc", b_inc, 2);
    defbuiltin("instance", b_instance, 2);
    defbuiltin("integer", b_integer, 1);
    defbuiltin("int_text", b_int_text, 3);
    defbuiltin("key", b_key, list2(1, 2));
    defbuiltin("keysort", b_keysort, 2);
    defbuiltin("leash", b_leash, 1);
    defbuiltin("length", b_length, 2);
    defbuiltin("listing", b_listing, list3(0, 1, 2));
    defbuiltin("list", b_list, 1);
    defbuiltin("list_text", b_list_text, 2);
    defbuiltin("mkdir", b_mkdir, 1);
    defbuiltin("measure", b_measure, 1);
    defbuiltin("name", b_name, 2);
    defbuiltin("nl", b_nl, list2(0, 1));
    defbuiltin("nonvar", b_nonvar, 1);
    defbuiltin("nospy", b_nospy, 1);
    defbuiltin("notrace", b_notrace, 0);
    defbuiltin("nref", b_nref, 2);
    defbuiltin("nth_ref", b_nth_ref, 3);
    defbuiltin("number", b_number, 1);
    defbuiltin("nth_char", b_nth_char, 3);
    defbuiltin("op", b_op, 3);
    defbuiltin("open", b_open, 3);
    defbuiltin("predicate_property", b_predicate_property, 2);
    defbuiltin("pref", b_pref, 2);
    defbuiltin("put", b_put, 1);
    defbuiltin("reconsult", b_reconsult, list2(1, 2));
    defbuiltin("read", b_read, list2(1, 2));
    defbuiltin("read_line", b_read_line, 2);
    defbuiltin("read_string", b_read_string, list2(2, 3));
    defbuiltin("real", b_real, 1);
    defbuiltin("record_after", b_record_after, 3);
    defbuiltin("recorda", b_recorda, 3);
    defbuiltin("recordz", b_recordz, 3);
    defbuiltin("recorded", b_recorded, 3);
    defbuiltin("recordh", b_recordh, 4);
    defbuiltin("ref", b_ref, 1);
    defbuiltin("retract", b_retract, 1);
    defbuiltin("retractall", b_retractall, 1);
    defbuiltin("retrieveh", b_retrieveh, 3);
    defbuiltin("removeh", b_removeh, 3);
    defbuiltin("removeallh", b_removeallh, 2);
    defbuiltin("rename", b_rename, 2);
    defbuiltin("replace", b_replace, 2);
    defbuiltin("reset_op", b_reset_op, 0);
    defbuiltin("rmdir", b_rmdir, 1);
    defbuiltin("save", b_save, list2(0, 1));
    defbuiltin("see", b_see, 1);
    defbuiltin("seeing", b_seeing, 1);
    defbuiltin("seen", b_seen, 0);
    defbuiltin("setof", b_setof, 3);
    defbuiltin("shell", b_shell, 1);
    defbuiltin("skip", b_skip, 1);
    defbuiltin("sort", b_sort, 2);
    defbuiltin("statistics", b_statistics, 2);
    defbuiltin("stdin", b_stdin, 2);
    defbuiltin("stdinout", b_stdinout, 3);
    defbuiltin("stdout", b_stdout, 2);
    defbuiltin("string", b_string, 1);
    defbuiltin("string_length", b_string_length, 2);
    defbuiltin("string_term", b_string_term, 2);
    defbuiltin("spy", b_spy, 1);
    defbuiltin("substring", b_substring, 3);
    defbuiltin("syntaxerrors", b_syntaxerrors, 2);
    defbuiltin("system", b_system, 1);
    defbuiltin("tab", b_tab, list2(1, 2));
    defbuiltin("tell", b_tell, 1);
    defbuiltin("telling", b_telling, 1);
    defbuiltin("time", b_time, 1);
    defbuiltin("told", b_told, 0);
    defbuiltin("trace", b_trace, 0);
    defbuiltin("true", b_true, 0);
    defbuiltin("var", b_var, 1);
    defbuiltin("write", b_write, list2(1, 2));
    defbuiltin("writeq", b_writeq, list2(1, 2));

    defbuiltin("repeat", b_repeat, 0);
    defbuiltin("append", b_append, 3);
    defbuiltin("member", b_member, 2);
    defbuiltin("between", b_between, 3);
    defbuiltin("select", b_select, 3);
    defbuiltin("succ", b_succ, 2);
    defbuiltin("maplist", b_maplist, list2(2,3));
    defbuiltin("compound", b_compound, 1);
    defbuiltin("ground", b_ground, 1);
    defbuiltin("once", b_once, 1);
    defbuiltin("atom_codes", b_atom_codes, 2);
    defbuiltin("atom_chars", b_atom_chars, 2);
    defbuiltin("char_code", b_char_code, 2);
    defbuiltin("number_codes", b_number_codes, 2);
    defbuiltin("number_chars", b_number_chars, 2);
    defbuiltin("write_canonical", b_display, list2(1, 2));
    defbuiltin("atom_length", b_atom_length, 2);
    defbuiltin("atom_concat", b_atom_concat, 3);
    defbuiltin("get_code", b_get_code, list2(1, 2));
    defbuiltin("get_char", b_get_char, list2(1, 2));
    defbuiltin("get_byte", b_get_byte, list2(1, 2));
    defbuiltin("put_char", b_put_char, list2(1, 2));
    defbuiltin("put_code", b_put_code, list2(1, 2));
    defbuiltin("put_byte", b_put_byte, list2(1, 2));
    defbuiltin("peek_code", b_peek_code, list2(1, 2));
    defbuiltin("peek_char", b_peek_char, list2(1, 2));
    defbuiltin("peek_byte", b_peek_byte, list2(1, 2));
    defbuiltin("flush_output", b_flush_output, list2(0, 1));
    defbuiltin("catch", b_catch, 3);
    defbuiltin("throw", b_throw, 1);
    defbuiltin("unify_with_occurs_check", b_unify_with_occurs_check, 2);
    defbuiltin("current_input", b_current_input, 1);
    defbuiltin("current_output", b_current_output, 1);
    defbuiltin("set_input", b_set_input, 1);
    defbuiltin("set_output", b_set_output, 1);
    defbuiltin("use_module", b_use_module, 1);
    defbuiltin("module", b_module, 2);
    defbuiltin("copy_term", b_copy_term, 2);
    defbuiltin("at_end_of_stream", b_at_end_of_stream, 1);
    defbuiltin("stream_property", b_stream_property, 2);
    defbuiltin("create_client_socket", b_create_client_socket, 3);
    defbuiltin("create_server_socket", b_create_server_socket, 2);
    defbuiltin("send_socket", b_send_socket, 2);
    defbuiltin("recv_socket", b_recv_socket, 2);
    defbuiltin("close_socket", b_close_socket, 1);
    defbuiltin("dynamic", b_dynamic, 1);
    defbuiltin("cinline", b_cinline, 1);
    defbuiltin("n_format", b_n_format, -1);
    defbuiltin("string_atom", b_string_atom, 2);
    defbuiltin("initialization", b_initialization, 1);
    defbuiltin("subsumes_term", b_subsumes_term, 2);
	defbuiltin("version", b_version,1);
    definfix("\\+", b_not, 850, FY);

    //-----Distributed parallel
    defbuiltin("dp_create", b_dp_create, 1);
    defbuiltin("dp_close", b_dp_close, 0);
    defbuiltin("dp_halt", b_dp_halt, 0);
    defbuiltin("dp_prove", b_dp_prove, 1);
    defbuiltin("dp_and", b_dp_and, 1);
    defbuiltin("dp_or", b_dp_or, 1);
    defbuiltin("dp_transfer", b_dp_transfer, 1);
    defbuiltin("dp_compile", b_dp_compile, 1);
    defbuiltin("dp_consult", b_dp_consult, 1);
    defbuiltin("dp_reconsult", b_dp_reconsult, 1);
    defbuiltin("dp_countup", b_dp_countup, -1);
    defbuiltin("dp_setid", b_dp_setid, -1);
    defbuiltin("dp_senderr", b_dp_senderr, -1);
    defbuiltin("dp_trace", b_dp_trace, 0);
    defbuiltin("dp_notrace", b_dp_notrace, 0);

    //------multi thread--------------------
    defbuiltin("mt_create", b_mt_create, 1);
    defbuiltin("mt_close", b_mt_close, 1);
    defbuiltin("mt_and", b_mt_and, 1);
    defbuiltin("mt_or", b_mt_or, 1);
    defbuiltin("mt_prove", b_mt_prove, 2);


    //------CLPFD--------------------------
    defbuiltin("n_add_constraint", b_n_add_constraint, -1);
    defbuiltin("n_constraint_set", b_n_constraint_set, -1);
    defbuiltin("n_constraint_var", b_n_constraint_var, -1);
    defbuiltin("n_constraint_vars", b_n_constraint_vars, -1);
    defbuiltin("n_label", b_n_label, -1);
    defbuiltin("all_different", b_all_different, 1);

    //------dev/fb0-------------------------
    defbuiltin("gr_open", b_gr_open, 0);
    defbuiltin("gr_close", b_gr_close, 0);
    defbuiltin("gr_cls", b_gr_cls, 0);
    defbuiltin("gr_pset", b_gr_pset, 3);
    defbuiltin("gr_circle", b_gr_circle, list2(4, 5));
    defbuiltin("gr_rect", b_gr_rect, list2(5, 6));
    defbuiltin("gr_line", b_gr_line, 5);


#ifdef __rpiwiring__
    defbuiltin("wiringpi_setup_gpio", b_wiringpi_setup_gpio, 2);
    defbuiltin("wiringpi_spi_setup_ch_speed",
	       b_wiringpi_spi_setup_ch_speed, 1);
    defbuiltin("pwm_set_mode", b_pwm_set_mode, 1);
    defbuiltin("pwm_set_range", b_pwm_set_range, 1);
    defbuiltin("pwm_set_clock", b_pwm_set_clock, 1);
    defbuiltin("pin_mode", b_pin_mode, 2);
    defbuiltin("digital_write", b_digital_write, 2);
    defbuiltin("digital_write_byte", b_digital_write_byte, 1);
    defbuiltin("pull_up_dn_control", b_pull_up_dn_control, 2);
    defbuiltin("digital_read", b_digital_read, 2);
    defbuiltin("delay", b_delay, 1);
    defbuiltin("delay_microseconds", b_delay_microseconds, 1);
    defbuiltin("timer_microseconds", b_timer_microseconds, 1);
#endif

#ifdef __rpigpio__
    defbuiltin("gpio_init", b_gpio_init, 0);
    defbuiltin("gpio_set_mode", b_gpio_set_mode, 2);
    defbuiltin("gpio_write", b_gpio_write, 2);
    defbuiltin("gpio_read", b_gpio_read, 1);
    defbuiltin("gpio_event_request", b_gpio_event_request, 2);
    defbuiltin("gpio_event_wait", b_gpio_event_wait, 2);
    defbuiltin("gpio_event_read", b_gpio_event_read, 2);
    defbuiltin("gpio_close", b_gpio_close, 0);
    defbuiltin("sleep", b_sleep, 1);
    defbuiltin("usleep", b_usleep, 1);
#endif


    //-----JUMP project---------
    defbuiltin("n_reconsult_predicate", b_n_reconsult_predicate, -1);
    defbuiltin("n_reconsult_abolish", b_n_reconsult_abolish, -1);
    defbuiltin("n_dynamic_predicate", b_n_dynamic_predicate, -1);
    defbuiltin("n_filename", b_n_filename, -1);
    defbuiltin("n_atom_convert", b_n_atom_convert, -1);
    defbuiltin("n_arity_count", b_n_arity_count, -1);
    defbuiltin("n_compiler_anonymous", b_n_compiler_anonymous, -1);
    defbuiltin("n_compiler_variable", b_n_compiler_variable, -1);
    defbuiltin("n_variable_convert", b_n_variable_convert, -1);
    defbuiltin("n_generate_all_variable", b_n_generate_all_variable, -1);
    defbuiltin("n_generate_variable", b_n_generate_variable, -1);
    defbuiltin("n_clause_with_arity", b_n_clause_with_arity, -1);
    defbuiltin("n_property", b_n_property, -1);
    defbuiltin("n_imported_predicate", b_n_imported_predicate, -1);
    defbuiltin("n_imported_userop", b_n_imported_userop, -1);
    defbuiltin("n_bignum", b_n_bignum, -1);
    defbuiltin("n_longnum", b_n_longnum, -1);
    defbuiltin("n_findatom", b_n_findatom, -1);
    defbuiltin("n_defined_predicate", b_n_defined_predicate, -1);
    defbuiltin("n_defined_userop", b_n_defined_userop, -1);
    defbuiltin("n_get_execute", b_n_get_execute, -1);
    defbuiltin("n_get_dynamic", b_n_get_dynamic, -1);
    defbuiltin("n_error", b_n_error, -1);
    defbuiltin("n_has_cut", b_n_has_cut, -1);
    defbuiltin("n_before_cut", b_n_before_cut, -1);
    defbuiltin("n_after_cut", b_n_after_cut, -1);
    defbuiltin("n_pair_list", b_n_pair_list, -1);
    defbuiltin("n_exec_no_operation", b_n_exec_no_operation, -1);


    builtins = reverse(builtins);

    return;
}

/* for compiled code runtime routin exec_all, exec*/
int exec_all(int goals, int bindings, int th)
{
    int res;

    // rest goals of compiled code is same as goals of interpreter
    res = prove_all(goals, bindings, th);
    if (res != YES && cut_pending[th] != 0)
	return (NFALSE);	// never try next clause
    return (res);
}

int exec(int goal, int bindings, int rest, int th)
{
    return (prove(goal, bindings, rest, th));
}


int b_length(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, i, j, k, ls, tail, save1, save2, save3;

    n = length(arglist);
    ind = makeind("length", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	// count elements. tail is rest of list
	i = 0;
	tail = arg1;
	while (!nullp(tail) && listp(tail)) {
	    tail = deref1(cdr(tail), th);
	    i++;
	}
	if (!nullp(tail) && !wide_variable_p(tail))
	    exception(NOT_LIST, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (integerp(arg2) && GET_INT(arg2) < 0)
	    exception(LESS_THAN_ZERO, ind, arg2, th);
	if (variablep(tail) && variablep(arg2) && eqp(tail, arg2))
	    exception(INSTANTIATION_ERR, ind, arglist, th);

	if (nullp(tail)) {
	    if (unify(arg2, makeint(i), th) == YES)
		return (prove_all(rest, sp[th], th));
	    return (NO);
	}

	save1 = wp[th];
	save2 = sp[th];
	save3 = ac[th];
	ls = NIL;
	if (integerp(arg2)) {
	    while (i < GET_INT(arg2)) {
		ls = wlistcons(makevariant(th), ls, th);
		i++;
	    }
	    if (i == GET_INT(arg2) && unify(tail, ls, th) == YES)
		return (prove_all(rest, sp[th], th));
	    return (NO);
	}
	// both are variable. longer list is made on backtrack
	for (j = 0; cut_pending[th] == 0; j++) {
	    ls = NIL;
	    for (k = 0; k < j; k++)
		ls = wlistcons(makevariant(th), ls, th);
	    unify(tail, ls, th);
	    unify(arg2, makeint(i + j), th);
	    if (prove_all(rest, sp[th], th) == YES)
		return (YES);
	    wp[th] = save1;
	    unbind(save2, th);
	    ac[th] = save3;
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//compiled predicate
int b_repeat(int arglist, int rest, int th)
{
    int n, ind, save1, save2, save3;

    save1 = wp[th];
    save2 = sp[th];
    save3 = ac[th];
    n = length(arglist);
    ind = makeind("repeat", n, th);
    if (n == 0) {
      loop:
	if (prove_all(rest, sp[th], th) == YES) {
	    return (YES);
	}
	wp[th] = save1;
	unbind(save2, th);
	ac[th] = save3;
	if (cut_pending[th] != 0)
	    return (NO);
	goto loop;
    }

    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_op(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, weight, type;

    n = length(arglist);
    ind = makeind("op", n, th);
    if (n == 3) {
	arg1 = car(arglist);	//priority
	arg2 = cadr(arglist);	//specifier
	arg3 = caddr(arglist);	//operator

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (listp(arg3) && length(arg3) == -1)
	    exception(INSTANTIATION_ERR, ind, arg3, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);
	if (!atomp(arg3) && !listp(arg3))
	    exception(NOT_ATOM, ind, arg3, th);
	weight = GET_INT(arg1);
	if (!(weight > 0 && weight <= 1200))
	    exception(OPE_PRIORITY_ERR, ind, arg1, th);
	if (arg3 == DOTOBJ)
	    exception(MODIFY_OPE_ERR, ind, arg3, th);
	if (arg3 == AND)
	    exception(MODIFY_OPE_ERR, ind, arg3, th);
	if (arg3 == makeatom("op", OPE))
	    exception(MODIFY_OPE_ERR, ind, arg3, th);

	type = NIL;
	if (eqlp(arg2, makeconst("xfx"))) {
	    type = XFX;

	} else if (eqlp(arg2, makeconst("yfx"))) {
	    if (GET_OPT(arg3) == XF || GET_OPT(arg3) == YF)
		exception(OPE_SPEC_ERR, ind, arg2, th);
	    type = YFX;
	} else if (eqlp(arg2, makeconst("xfy"))) {
	    if (GET_OPT(arg3) == XF || GET_OPT(arg3) == YF)
		exception(OPE_SPEC_ERR, ind, arg2, th);
	    type = XFY;
	} else if (eqlp(arg2, makeconst("fx")))
	    type = FX;
	else if (eqlp(arg2, makeconst("fy")))
	    type = FY;
	else if (eqlp(arg2, makeconst("xf"))) {
	    if (GET_OPT(arg3) == XFX || GET_OPT(arg3) == YFX ||
		GET_OPT(arg3) == XFY)
		exception(OPE_SPEC_ERR, ind, arg2, th);
	    type = XF;
	} else if (eqlp(arg2, makeconst("yf"))) {
	    if (GET_OPT(arg3) == XFX || GET_OPT(arg3) == YFX ||
		GET_OPT(arg3) == XFY)
		exception(OPE_SPEC_ERR, ind, arg2, th);
	    type = YF;
	} else
	    exception(OPE_SPEC_ERR, ind, arg2, th);

	if (singlep(arg3)) {
	    if (operatorp(arg3))
		defoperator(GET_NAME(arg3), NIL, weight, type, 0);
	    else if (builtinp(arg3))
		defoperator(GET_NAME(arg3), NIL, weight, type, 1);
	    else
		defoperator(GET_NAME(arg3), NIL, weight, type, 2);
	} else {
	    while (!nullp(arg3)) {
		if (wide_variable_p(car(arg3)))
		    exception(INSTANTIATION_ERR, ind, car(arg3), th);
		else if (!atomp(car(arg3)) && !operatorp(car(arg3)))
		    exception(NOT_ATOM, ind, car(arg3), th);
		else if (operatorp(car(arg3)))
		    defoperator(GET_NAME(car(arg3)), NIL, weight, type, 0);
		else if (builtinp(car(arg3)))
		    defoperator(GET_NAME(car(arg3)), NIL, weight, type, 1);
		else
		    defoperator(GET_NAME(car(arg3)), NIL, weight, type, 2);

		arg3 = cdr(arg3);
	    }
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int o_cons(int x, int y, int th)
{
    if (operationp(y))
	y = operate(y, th);
    return (listcons(x, y));
}

int b_n_ask(int arglist, int rest, int th)
{
    int n, ind, x1, x2, x3;
    char c;

    n = length(arglist);
    ind = makeind("ask", n, th);
    if (n == 0) {
	// main thread takes bindings of variables[th] after all goals ended
	if (thread_flag && th != 0)
	    return (YES);
	x1 = variables[th];
	if (child_flag)
	    memset(output_buffer, 0, sizeof(output_buffer));
	if (nullp(x1) || has_no_value_p(x1, th)) {
	    if (thread_flag)
		proof[0] = proof[0] + proof[th];
	    return (prove_all(rest, sp[th], th));
	    // ignore singleton e.g. X=X
	}
	x2 = NIL;
	while (!nullp(x1)) {
	    if (variablep(car(x1)) && car(x1) != deref(car(x1), th))
		x2 = cons(car(x1), x2);
	    x1 = cdr(x1);
	}
	x2 = reverse(x2);

	// if multi-thread mode unify variables and return YES.
	if (thread_flag && th != 0) {
	    while (!nullp(x2)) {
		x3 = convert_to_variant(car(x2), th);
		unify(x3, copy_work(deref(car(x2), th), 0), 0);
		x2 = cdr(x2);
	    }
	    proof[0] = proof[0] + proof[th];
	    return (YES);
	}

	if (child_flag) {
	    dialog_flag = 1;
	}
	/* if network-mode write to buffer e.g. X = 1,Y = 2,
	 * normal-mode write to termial 
	 * X = 1
	 * Y = 2
	 */
	while (!nullp(x2)) {
	    print(car(x2));
	    printstr(" = ");
	    printanswer(deref(car(x2), th));
	    if (child_flag)
		printc(',');
	    if (!nullp(cdr(x2)))
		printf("\n");
	    x2 = cdr(x2);
	}
	if (child_flag) {
	    dialog_flag = 0;
	    return (YES);
	}

	putchar(' ');

	fflush(stdout);

      loop:
	c = n_getch();

	if (c == '.' || c == EOL) {
	    fputs(".\n", stdout);
	    return (prove_all(rest, sp[th], th));
	} else if (c == ';' || c == ' ') {
	    fputs(";\n", stdout);
	    return (NO);
	} else
	    goto loop;
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_n_unify(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;

    n = length(arglist);
    ind = makeind("=", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	res = unify(arg1, arg2, th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_notunify(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res, save;

    n = length(arglist);
    ind = makeind("\\=", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	save = sp[th];
	res = unify(arg1, arg2, th);
	unbind(save, th);
	if (res == NO)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}




//input and output
int b_write(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save;

    n = length(arglist);
    ind = makeind("write", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto write;

    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      write:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	save = output_stream;
	if (aliasp(arg1))
	    output_stream = GET_CAR(arg1);
	else
	    output_stream = arg1;
	quoted_flag = 0;
	print(arg2);
	fflush(GET_PORT(output_stream));
	quoted_flag = 1;
	output_stream = save;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_display(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save;

    n = length(arglist);
    ind = makeind("display", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto display;

    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
      display:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	save = output_stream;
	if (aliasp(arg1))
	    output_stream = GET_CAR(arg1);
	else
	    output_stream = arg1;
	quoted_flag = 1;
	ignore_flag = 1;
	print(arg2);
	quoted_flag = 1;
	ignore_flag = 0;
	output_stream = save;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_writeq(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save;

    n = length(arglist);
    ind = makeind("writeq", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto writeq;

    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
      writeq:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	save = output_stream;
	if (aliasp(arg1))
	    output_stream = GET_CAR(arg1);
	else
	    output_stream = arg1;
	quoted_flag = 1;
	print(arg2);
	output_stream = save;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_nl(int arglist, int rest, int th)
{
    int n, ind, arg1, save;

    n = length(arglist);
    ind = makeind("nl", n, th);
    if (n == 0) {
	fprintf(GET_PORT(output_stream), "\n");
	fflush(GET_PORT(output_stream));
	return (prove_all(rest, sp[th], th));
    } else if (n == 1) {
	arg1 = car(arglist);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	save = output_stream;
	if (aliasp(arg1))
	    output_stream = GET_CAR(arg1);
	else
	    output_stream = arg1;
	fprintf(GET_PORT(output_stream), "\n");
	fflush(GET_PORT(output_stream));
	output_stream = save;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_put(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;
    char str[16];

    n = length(arglist);
    ind = makeind("put", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto put;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      put:

	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	if (GET_INT(arg2) < 256)
	    fputc(GET_INT(arg2), GET_PORT(arg1));
	else {
	    memset(str, NUL, sizeof(str));
	    ucs4_to_utf8(GET_INT(arg2), str);
	    fputs(str, GET_PORT(arg1));
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_get0(int arglist, int rest, int th)
{
    int n, ind, c, arg1, arg2, i, res;

    n = length(arglist);
    ind = makeind("get0", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto get0;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);


      get0:
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	if (n == 1)
	    c = n_getch();
	else
	    c = getc(GET_PORT(arg1));

	if (c == EOF)
	    return (NO);

	i = makeint((int) c);
	res = unify(arg2, i, th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_get(int arglist, int rest, int th)
{
    int n, ind, c, arg1, arg2, i, res;

    n = length(arglist);
    ind = makeind("get", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);

	goto get;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      get:
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
      loop:
	if (n == 1)
	    c = n_getch();
	else
	    c = getc(GET_PORT(arg1));


	if (c == EOF)
	    return (NO);

	i = (int) c;
	if (c == EOL)
	    goto exit;
	if (i < 33)
	    goto loop;

      exit:
	res = unify(arg2, makeint(i), th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_get0_noecho(int arglist, int rest, int th)
{
    int n, ind, c, arg1, i, res;

    n = length(arglist);
    ind = makeind("get0_noecho", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	c = n_getch();
	i = makeint((int) c);
	res = unify(arg1, i, th);
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_tab(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, count;

    n = length(arglist);
    ind = makeind("tab", n, th);
    if (n == 1) {
	arg1 = output_stream;
	arg2 = car(arglist);
	goto tab;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      tab:
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (integerp(arg2) && GET_INT(arg2) < 0)
	    exception(LESS_THAN_ZERO, ind, arg2, th);
	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);
	count = GET_INT(arg2);
	while (count > 0) {
	    fprintf(GET_PORT(arg1), " ");
	    count--;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//option for read_term [variable_names(X)]
int variable_name_p(int x)
{

    if (eqlp(car(x), makeconst("variable_names")) &&
	(wide_variable_p(cadr(x)) || listp(cadr(x))) && nullp(cddr(x)))
	return (1);
    else
	return (0);
}

//option for read_term [singletons(X)]
int singletonp(int x)
{

    if (eqlp(car(x), makeconst("singletons")) &&
	wide_variable_p(cadr(x)) && nullp(cddr(x)))
	return (1);
    else
	return (0);
}



/*
 read/1, stdin/2, consult/1 and so on change current stream temporarily.
 When error occurs in it, catch/3 (or top level) must restore them.
*/
static int stream_save[STREAMNEST][4];
int stream_nest = 0;

void push_stream(int ind, int th)
{
    if (stream_nest >= STREAMNEST)
	exception(RESOURCE_ERR, ind, makestr("stream nest"), th);
    stream_save[stream_nest][0] = input_stream;
    stream_save[stream_nest][1] = output_stream;
    stream_save[stream_nest][2] = repl_flag;
    stream_save[stream_nest][3] = open_flag;
    stream_nest++;
}

void pop_stream(void)
{
    stream_nest--;
    input_stream = stream_save[stream_nest][0];
    output_stream = stream_save[stream_nest][1];
    repl_flag = stream_save[stream_nest][2];
    open_flag = stream_save[stream_nest][3];
}

void save_state(flag_state * st)
{
    st->nest = stream_nest;
    st->module = module_flag;
    st->dynamic = dynamic_flag;
    st->assert = assert_flag;
    st->listing = listing_flag;
    st->ignore = ignore_flag;
    st->quoted = quoted_flag;
    st->simp = simp_flag;
    st->compiler = compiler_flag;
}

void restore_state(flag_state * st)
{
    while (stream_nest > st->nest) {
	// file which was reading by consult
	if (open_flag && !stream_save[stream_nest - 1][3]
	    && input_stream != stream_save[stream_nest - 1][0]
	    && GET_PORT(input_stream) != NULL)
	    fclose(GET_PORT(input_stream));
	pop_stream();
    }
    dialog_flag = 0;
    module_flag = st->module;
    dynamic_flag = st->dynamic;
    assert_flag = st->assert;
    listing_flag = st->listing;
    ignore_flag = st->ignore;
    quoted_flag = st->quoted;
    simp_flag = st->simp;
    compiler_flag = st->compiler;
}

int b_read(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, temp, res;

    n = length(arglist);
    ind = makeind("read", n, th);
    if (n == 1) {
	arg1 = input_stream;
	arg2 = car(arglist);
	goto read;

    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
      read:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	push_stream(ind, th);
	input_stream = arg1;
	if (aliasp(arg1))
	    input_stream = GET_CAR(arg1);
	repl_flag = 0;

	// variables in the term are not same as variables of query
	temp = copy_term(variable_to_call(readparse(th)), th);
	res = unify(arg2, temp, th);
	pop_stream();
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else {
	    if (repl_flag)
		clear_input_buffer();
	    return (NO);
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_read_line(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res, pos;
    char str[STRSIZE], c;

    n = length(arglist);
    ind = makeind("read_line", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (arg1 == makeint(0))
	    arg1 = standard_input;

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !stringp(arg2))
	    exception(NOT_STR, ind, arg2, th);

	push_stream(ind, th);
	input_stream = arg1;
	if (aliasp(arg1))
	    input_stream = GET_CAR(arg1);

	repl_flag = 0;

	c = readc();
	pos = 0;
	while (c != EOL && c != EOF) {
	    str[pos] = c;
	    pos++;
	    if (pos > STRSIZE - 1)
		exception(RESOURCE_ERR, ind, makestr("strsize"), th);
	    c = readc();
	}
	str[pos] = NUL;
	res = unify(arg2, makestr(str), th);
	pop_stream();
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_read_string(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, res, pos, maxlen;
    char str[STRSIZE], c;

    n = length(arglist);
    ind = makeind("read_string", n, th);
    if (n == 2) {
	arg1 = input_stream;
	arg2 = car(arglist);	// maxlen
	arg3 = cadr(arglist);	// string
	goto read_string;
    } else if (n == 3) {
	arg1 = car(arglist);	// stream
	arg2 = cadr(arglist);	// maxlen
	arg3 = caddr(arglist);	// string
      read_string:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (get_int(arg2) < 0 || get_int(arg2) > STRSIZE)
	    exception(RESOURCE_ERR, ind, makestr("strsize"), th);
	if (!wide_variable_p(arg3) && !stringp(arg3))
	    exception(NOT_STR, ind, arg3, th);

	push_stream(ind, th);
	input_stream = arg1;
	if (aliasp(arg1))
	    input_stream = GET_CAR(arg1);
	maxlen = GET_INT(arg2);
	repl_flag = 0;

	c = readc();
	pos = 0;
	while (c != EOL && c != EOF && pos < maxlen) {
	    str[pos] = c;
	    pos++;
	    if (pos > STRSIZE - 1)
		exception(RESOURCE_ERR, ind, makestr("strsize"), th);
	    c = readc();
	}
	str[pos] = NUL;
	res = unify(arg3, makestr(str), th);
	pop_stream();
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_skip(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;
    char c, str[STRSIZE];

    n = length(arglist);
    ind = makeind("skip", n, th);
    if (n == 1) {
	arg1 = standard_input;
	arg2 = car(arglist);
	goto skip;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
      skip:
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	push_stream(ind, th);
	input_stream = aliasp(arg1) ? GET_CAR(arg1) : arg1;

	do {
	    c = readc();
	    str[0] = c;
	    str[1] = 0;
	}
	while (strcmp(str, GET_NAME(arg2)) != 0 && c != EOF);

	pop_stream();
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_stdin(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save2;

    n = length(arglist);
    ind = makeind("stdin", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!callablep(arg2))
	    exception(NOT_CALLABLE, ind, arg2, th);

	push_stream(ind, th);
	input_stream = aliasp(arg1) ? GET_CAR(arg1) : arg1;
	save2 = sp[th];
	if (prove_goal(arg2, th) == YES) {
	    pop_stream();
	    return (prove_all(rest, sp[th], th));
	}
	unbind(save2, th);
	pop_stream();
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_stdout(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save2;

    n = length(arglist);
    ind = makeind("stdout", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!callablep(arg2))
	    exception(NOT_CALLABLE, ind, arg2, th);

	push_stream(ind, th);
	output_stream = aliasp(arg1) ? GET_CAR(arg1) : arg1;
	save2 = sp[th];
	if (prove_goal(arg2, th) == YES) {
	    pop_stream();
	    return (prove_all(rest, sp[th], th));
	}
	unbind(save2, th);
	pop_stream();
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_stdinout(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, save3;

    n = length(arglist);
    ind = makeind("stdinout", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (!streamp(arg2) && !aliasp(arg2))
	    exception(NOT_STREAM, ind, arg2, th);
	if (!callablep(arg3))
	    exception(NOT_CALLABLE, ind, arg3, th);

	push_stream(ind, th);
	input_stream = aliasp(arg1) ? GET_CAR(arg1) : arg1;
	output_stream = aliasp(arg2) ? GET_CAR(arg2) : arg2;
	save3 = sp[th];
	if (prove_goal(arg3, th) == YES) {
	    pop_stream();
	    return (prove_all(rest, sp[th], th));
	}
	unbind(save3, th);
	pop_stream();
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_create(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, stream;

    n = length(arglist);
    ind = makeind("create", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);

	if (eqp(arg1, makeconst("user"))) {
	    output_stream = standard_output;
	    return (prove_all(rest, sp[th], th));
	} else {
	    stream =
		makestream(fopen(GET_NAME(arg2), "w"), NPL_OUTPUT,
			   NPL_TEXT, NIL, arg2);

	    if (GET_PORT(stream) == NULL)
		exception(CANT_OPEN, ind, arg2, th);
	    unify(arg1, stream, th);
	    return (prove_all(rest, sp[th], th));
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}




int b_open(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, stream;

    n = length(arglist);
    ind = makeind("open", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);

	if (eqp(arg1, makeconst("user"))) {
	    output_stream = standard_output;
	    return (prove_all(rest, sp[th], th));
	} else {
	    if (eqlp(arg3, makeconst("w"))) {
		stream =
		    makestream(fopen(GET_NAME(arg2), "w"), NPL_OUTPUT,
			       NPL_TEXT, NIL, arg2);

		if (GET_PORT(stream) == NULL)
		    exception(CANT_OPEN, ind, arg2, th);
		unify(arg1, stream, th);
		return (prove_all(rest, sp[th], th));
	    } else if (eqlp(arg3, makeconst("wb"))) {
		stream =
		    makestream(fopen(GET_NAME(arg2), "wb"), NPL_OUTPUT,
			       NPL_BINARY, NIL, arg2);

		if (GET_PORT(stream) == NULL)
		    exception(CANT_OPEN, ind, arg2, th);
		unify(arg1, stream, th);
		return (prove_all(rest, sp[th], th));
	    } else if (eqlp(arg3, makeconst("r"))) {
		stream =
		    makestream(fopen(GET_NAME(arg2), "r"), NPL_INPUT,
			       NPL_TEXT, NIL, arg2);

		if (GET_PORT(stream) == NULL)
		    exception(CANT_OPEN, ind, arg2, th);
		unify(arg1, stream, th);
		return (prove_all(rest, sp[th], th));
	    } else if (eqlp(arg3, makeconst("rb"))) {
		stream =
		    makestream(fopen(GET_NAME(arg2), "rb"), NPL_INPUT,
			       NPL_BINARY, NIL, arg2);

		if (GET_PORT(stream) == NULL)
		    exception(CANT_OPEN, ind, arg2, th);
		unify(arg1, stream, th);
		return (prove_all(rest, sp[th], th));
	    } else if (eqlp(arg3, makeconst("rw"))) {
		stream =
		    makestream(fopen(GET_NAME(arg2), "r+"), NPL_INOUT,
			       NPL_TEXT, NIL, arg2);

		if (GET_PORT(stream) == NULL)
		    exception(CANT_OPEN, ind, arg2, th);
		unify(arg1, stream, th);
		return (prove_all(rest, sp[th], th));
	    } else if (eqlp(arg3, makeconst("a")) || eqlp(arg3, makeconst("ra"))) {
		stream =
		    makestream(fopen(GET_NAME(arg2), "a+"),
			       eqlp(arg3, makeconst("a")) ?
			       NPL_OUTPUT : NPL_INOUT,
			       NPL_TEXT, NIL, arg2);


		if (GET_PORT(stream) == NULL)
		    exception(CANT_OPEN, ind, arg2, th);
		unify(arg1, stream, th);
		return (prove_all(rest, sp[th], th));
	    }
	    exception(ILLEGAL_ARGS, ind, arg3, th);
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dup(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, addr;

    n = length(arglist);
    ind = makeind("dup", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!streamp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);

	addr = freshcell();
	SET_TAG(addr, STREAM);
	SET_PORT(addr, GET_PORT(arg1));
	SET_CDR(addr, GET_CDR(arg1));
	SET_OPT(addr, GET_OPT(arg1));	//input/output/inout
	SET_VAR(addr, GET_VAR(arg1));	//text/binary
	SET_AUX(addr, GET_AUX(arg1));	//for eof_action
	if (unify(arg2, addr, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_close(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("close", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!streamp(arg1) && !aliasp(arg1))
	    exception(NOT_STREAM, ind, arg1, th);
	if (aliasp(arg1))
	    arg1 = GET_CAR(arg1);

	// standard stream is not closed
	if (arg1 != standard_input && arg1 != standard_output
	    && arg1 != standard_error) {
	    if (GET_PORT(arg1) == GET_PORT(input_stream))
		input_stream = standard_input;
	    if (GET_PORT(arg1) == GET_PORT(output_stream))
		output_stream = standard_output;
	    fclose(GET_PORT(arg1));
	    SET_PORT(arg1, NULL);	// closed. see streamp
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_see(int arglist, int rest, int th)
{
    int n, ind, arg1, save;

    n = length(arglist);
    ind = makeind("see", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	if (eqp(arg1, makeconst("user"))) {
	    input_stream = standard_input;
	    return (prove_all(rest, sp[th], th));
	} else {
	    save = input_stream;
	    input_stream =
		makestream(fopen(GET_NAME(arg1), "r"), NPL_INPUT, NPL_TEXT,
			   NIL, arg1);

	    if (GET_PORT(input_stream) == NULL) {
		input_stream = save;
		exception(CANT_OPEN, ind, arg1, th);
	    }
	    return (prove_all(rest, sp[th], th));
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_seeing(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("seeing", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!wide_variable_p(arg1))
	    exception(NOT_VAR, ind, arg1, th);
	if (unify(arg1, GET_CDR(input_stream), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_seen(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("seen", n, th);
    if (n == 0) {
	if (input_stream != standard_input) {
	    fclose(GET_PORT(input_stream));
	    input_stream = standard_input;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_tell(int arglist, int rest, int th)
{
    int n, ind, arg1, save;

    n = length(arglist);
    ind = makeind("tell", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);

	if (eqp(arg1, makeconst("user"))) {
	    output_stream = standard_output;
	    return (prove_all(rest, sp[th], th));
	} else {
	    save = output_stream;
	    output_stream =
		makestream(fopen(GET_NAME(arg1), "w"), NPL_OUTPUT,
			   NPL_TEXT, NIL, arg1);

	    if (GET_PORT(output_stream) == NULL) {
		output_stream = save;
		exception(CANT_OPEN, ind, arg1, th);
	    }
	    return (prove_all(rest, sp[th], th));
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_telling(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("telling", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (unify(arg1, GET_CDR(output_stream), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_told(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("told", n, th);
    if (n == 0) {
	if (output_stream != standard_output) {
	    fclose(GET_PORT(output_stream));
	    output_stream = standard_output;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_flush(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("flush", n, th);
    if (n == 0) {
	fflush(stdout);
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


int b_consult(int arglist, int rest, int th)
{
    int n, ind, arg1, clause;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("consult", n, th);
    execute_list = NIL;
    compiler_flag = 0;
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);
	push_stream(ind, th);
	input_stream =
	    makestream(fopen(GET_NAME(arg1), "r"), NPL_INPUT, NPL_TEXT,
		       NIL, arg1);

	if (GET_PORT(input_stream) == NULL) {
	    pop_stream();
	    exception(CANT_OPEN, ind, arg1, th);
	}

	//object file ex "foo.o"
	n = strlen(GET_NAME(arg1));
	strcpy(str, GET_NAME(arg1));
	if (str[n - 1] == 'o' && str[n - 2] == '.') {
	    dynamic_link(arg1);
	    pop_stream();
	    goto exit;
	}

	open_flag = 1;
	line = 1;
	column = 0;
	reconsult_list = NIL;
	execute_list = NIL;
	dynamic_list = NIL;
	while (1) {
	  skip:
	    clause = readparse(th);
	    if (clause == FEND)
		break;

	    //e.g. :- op(...)
	    if (operationp(clause) && car(clause) == NECK
		&& length(clause) == 2) {
		clause = cadr(clause);
		prove_goal(clause, th);
		goto skip;
	    }
	    // DCG syntax e.g. a-->b.
	    if (dcgp(clause)) {
		operate(clause, th);
		goto skip;
	    }
	    //assert
	    b_assert(list1(clause), NIL, th);
	}
	fclose(GET_PORT(input_stream));
	pop_stream();

      exit:
	if (execute_list != NIL) {
	    execute_list = reverse(execute_list);
	    while (!nullp(execute_list)) {
		prove_goal(car(execute_list), th);
		execute_list = cdr(execute_list);
	    }
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_reconsult(int arglist, int rest, int th)
{
    int n, ind, arg1, clause, clause1, head, atom, lis;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("reconsult", n, th);
    execute_list = NIL;
    compiler_flag = 0;
    if (n == 1) {
      reconsult:
	arg1 = car(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);
	push_stream(ind, th);
	input_stream =
	    makestream(fopen(GET_NAME(arg1), "r"), NPL_INPUT, NPL_TEXT,
		       NIL, arg1);

	if (GET_PORT(input_stream) == NULL) {
	    pop_stream();
	    exception(CANT_OPEN, ind, arg1, th);
	}

	//object file ex "foo.o"
	n = strlen(GET_NAME(arg1));
	strcpy(str, GET_NAME(arg1));
	if (str[n - 1] == 'o' && str[n - 2] == '.') {
	    dynamic_link(arg1);
	    pop_stream();
	    goto exit;
	}

	open_flag = 1;
	line = 1;
	column = 0;
	reconsult_list = NIL;
	execute_list = NIL;
	dynamic_list = NIL;
	while (1) {
	  skip:
	    clause = readparse(th);
	    if (clause == FEND)
		break;

	    //e.g. :- op(...)
	    if (operationp(clause) && car(clause) == NECK
		&& length(clause) == 2) {
		clause = cadr(clause);
		prove_goal(clause, th);
		if (compiler_flag && builtinp(clause) && compoundp(clause)
		    && car(clause) == makesys("initialization"))
		    goto skip;

		if (compiler_flag && !module_flag
		    && car(clause) != makesys("op"))
		    execute_list = cons(clause, execute_list);
		goto skip;
	    }
	    // DCG syntax e.g. a-->b.
	    if (dcgp(clause)) {
		atom = cadr(clause);
		if (compoundp(atom))
		    atom = car(atom);

		if (!memberp(atom, reconsult_list) && !module_flag) {
		    reconsult_list = cons(atom, reconsult_list);
		    SET_CAR(atom, NIL);
		    SET_ARITY(atom, NIL);
		}
		operate(clause, th);
		goto skip;
	    }
	    // ignore compiled code
	    if (compiledp(clause)) {
		goto skip;
	    }
	    // error builtin in file
	    if (builtinp(clause))
		exception(BUILTIN_EXIST, ind, clause, th);
	    //delete old definition and consult
	    if (predicatep(clause) || user_operation_p(clause)) {
		clause1 = copy_heap(clause);
		if (atomp(clause1))
		    atom = clause1;
		else
		    atom = car(clause1);
	    } else {
		clause1 = copy_heap(clause);
		head = cadr(clause1);
		if (atomp(head))
		    atom = head;
		else
		    atom = car(head);
	    }
	    if (!memberp(atom, reconsult_list) && !module_flag) {
		reconsult_list = cons(atom, reconsult_list);
		SET_CAR(atom, NIL);
		SET_ARITY(atom, NIL);
	    }
	    //assert
	    b_assert(list1(clause), NIL, th);
	}
	fclose(GET_PORT(input_stream));
	pop_stream();
	module_flag = 0;

      exit:
	// goals of initialization/1
	if (!compiler_flag) {
	    lis = execute_list;
	    execute_list = NIL;
	    for (lis = reverse(lis); !nullp(lis); lis = cdr(lis))
		prove_all(car(lis), sp[th], th);
	}
	return (prove_all(rest, sp[th], th));
    } else if (n == 2) {
	arg1 = car(arglist);
	compiler_flag = 1;
	goto reconsult;
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

/*
X)->foo, foo(X) :- bar(X)->foo
 set CDR part of atom the arity. e.g. cdr(atom) = #[2,3]
*/
void memoize_arity(int clause, int atom)
{
    if (predicatep(clause) || user_operation_p(clause)) {
	if (atomp(clause) && !memq(makeint(0), GET_ARITY(atom))) {
	    SET_ARITY(atom, cons(makeint(0), GET_ARITY(atom)));
	} else if (!atomp(clause)
		   && !memq(makeint(length(cdr(clause))), GET_ARITY(atom))) {
	    SET_ARITY(atom,
		      cons(makeint(length(cdr(clause))), GET_ARITY(atom)));
	}
    } else {
	if (atomp(cadr(clause)) && !memq(makeint(0), GET_ARITY(atom))) {
	    SET_ARITY(atom, cons(makeint(0), GET_ARITY(atom)));
	} else if (!atomp(cadr(clause)) &&
		   !memq(makeint(length(cdr(cadr(clause)))),
			 GET_ARITY(atom))) {
	    SET_ARITY(atom,
		      cons(makeint(length(cdr(cadr(clause)))),
			   GET_ARITY(atom)));
	}
    }
}

int b_save(int arglist, int rest, int th)
{
    int n, ind, arg1, save;

    n = length(arglist);
    ind = makeind("save", n, th);
    if (n == 0 || n == 1) {
	if (n == 0)
	    arg1 = makeconst("library/startup.pl");
	else
	    arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);
	save = output_stream;
	output_stream =
	    makestream(fopen(GET_NAME(arg1), "w"), NPL_OUTPUT, NPL_TEXT,
		       NIL, arg1);
	if (GET_PORT(output_stream) == NULL) {
	    output_stream = save;
	    exception(CANT_OPEN, ind, arg1, th);
	}
	b_listing(NIL, NIL, th);
	fclose(GET_PORT(output_stream));
	output_stream = save;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_directory(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, arg4, arg5, arg6, save, save1, save2,
	mode, date, time, res;
    char path[STRSIZE * 2];
    DIR *dir;
    struct dirent *dp;
    struct stat stat_buf;
    struct tm *t_st;

    n = length(arglist);
    ind = makeind("directory", n, th);
    if (n == 6) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	arg4 = cadddr(arglist);
	arg5 = caddddr(arglist);
	arg6 = cadddddr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);
	if (!wide_variable_p(arg3) && !atomp(arg3))
	    exception(NOT_ATOM, ind, arg3, th);
	if (!wide_variable_p(arg4))
	    exception(NOT_VAR, ind, arg4, th);
	if (!wide_variable_p(arg5))
	    exception(NOT_VAR, ind, arg5, th);
	if (!wide_variable_p(arg6))
	    exception(NOT_VAR, ind, arg6, th);

	save = sp[th];
	save1 = wp[th];
	save2 = ac[th];
	dir = opendir(GET_NAME(arg1));
	if (dir == NULL) {
	    exception(SYSTEM_ERR, ind, makestr("opendir"), th);
	    return (0);
	}

	dp = readdir(dir);	// cppcheck-suppress readdirCalled

	while (dp != NULL) {
	    snprintf(path, sizeof(path), "%s/%s", GET_NAME(arg1),
		     dp->d_name);
	    // broken symbolic link is skipped
	    if (stat(path, &stat_buf) == 0) {
		if (S_ISREG(stat_buf.st_mode))
		    mode = makeconst("file");
		else if (S_ISDIR(stat_buf.st_mode))
		    mode = makeconst("directory");
		else
		    mode = makeconst("unknown");

		t_st = localtime(&stat_buf.st_mtime);
		date = NIL;
		time = NIL;
		time = cons(makeint(t_st->tm_sec), time);
		time = cons(makeint(t_st->tm_min), time);
		time = cons(makeint(t_st->tm_hour), time);
		time = cons(makeconst("time"), time);
		SET_AUX(car(time), PRED);
		date = cons(makeint(t_st->tm_mday), date);
		date = cons(makeint(t_st->tm_mon + 1), date);
		date = cons(makeint(t_st->tm_year + 1900), date);
		date = cons(makeconst("date"), date);
		SET_AUX(car(date), PRED);
		if (unify(arg2, makeconst(dp->d_name), th) == YES
		    && unify(arg3, mode, th) == YES
		    && unify(arg4, time, th) == YES
		    && unify(arg5, date, th) == YES
		    && unify(arg6, stat_buf.st_size > 999999999 ?
			 makelong(stat_buf.st_size) :
			 makeint(stat_buf.st_size), th) == YES) {
		    // next file is returned by backtracking
		    res = prove_all(rest, sp[th], th);
		    if (res != NO || cut_pending[th] != 0) {
			closedir(dir);
			return (res);
		    }
		}
	    }
	    wp[th] = save1;
	    ac[th] = save2;
	    unbind(save, th);
	    dp = readdir(dir);	// cppcheck-suppress readdirCalled
	}
	if (dir != NULL)
	    closedir(dir);

	unbind(save, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//arithmetic operation

int b_is(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;

    n = length(arglist);
    ind = makeind("is", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);


	eval_context = ind;
	arg2 = eval(arg2, th);
	res = unify(arg1, arg2, th);

	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_n_greater(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind(">", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);

	eval_context = ind;
	arg1 = eval(arg1, th);
	arg2 = eval(arg2, th);

	if (greaterp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_smaller(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("<", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);

	eval_context = ind;
	arg1 = eval(arg1, th);
	arg2 = eval(arg2, th);

	if (smallerp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_eqsmaller(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("=<", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);

	eval_context = ind;
	arg1 = eval(arg1, th);
	arg2 = eval(arg2, th);

	if (eqsmallerp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_eqgreater(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind(">=", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);

	eval_context = ind;
	arg1 = eval(arg1, th);
	arg2 = eval(arg2, th);

	if (eqgreaterp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_numeq(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("=:=", n, th);
    if (n == 2) {
	eval_context = ind;
	arg1 = eval(car(arglist), th);
	arg2 = eval(cadr(arglist), th);

	if (numeqp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_notnumeq(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("=\\=", n, th);
    if (n == 2) {
	eval_context = ind;
	arg1 = eval(car(arglist), th);
	arg2 = eval(cadr(arglist), th);

	if (!numeqp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_equalp(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("==", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (anonymousp(arg1) || anonymousp(arg2))
	    return (NO);
	else if (equalp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_notequalp(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("\\==", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (anonymousp(arg1) && anonymousp(arg2))
	    return (prove_all(rest, sp[th], th));
	else if (!equalp(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_eq(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("eq", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (arg1 == arg2)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_compare(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3;

    n = length(arglist);
    ind = makeind("compare", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg1) &&
	    !(eqlp(arg1, makeconst("<")) ||
	      eqlp(arg1, makeconst("=")) || eqlp(arg1, makeconst(">"))))
	    exception(NOT_ORDER, ind, arg1, th);

	if (equalp(arg2, arg3)) {
	    if (unify(arg1, makeconst("="), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else if (atsmaller(arg2, arg3)) {
	    if (unify(arg1, makeconst("<"), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else if (atsmaller(arg3, arg2)) {
	    if (unify(arg1, makeconst(">"), th) == YES)
		return (prove_all(rest, sp[th], th));
	}

	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_n_atsmaller(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("@<", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (atsmaller(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int atsmaller(int x, int y)
{
    return (compare_term(x, y) < 0);
}

int ateqsmaller(int x, int y)
{
    return (compare_term(x, y) <= 0);
}


int b_n_ateqsmaller(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("@=<", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (ateqsmaller(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_n_atgreater(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("@>", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!ateqsmaller(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_n_ateqgreater(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("@>=", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!atsmaller(arg1, arg2))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

//timer
int b_ctr_set(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("ctr_set", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (GET_INT(arg1) > 30 || GET_INT(arg1) < 0)
	    exception(RESOURCE_ERR, ind, makestr("max_timer"), th);
	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	counter[GET_INT(arg1)] = GET_INT(arg2);
	return (prove_all(rest, sp[th], th));

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ctr_dec(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, i;

    n = length(arglist);
    ind = makeind("ctr_dec", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (GET_INT(arg1) > 30 || GET_INT(arg1) < 0)
	    exception(RESOURCE_ERR, ind, makestr("max_timer"), th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);

	i = counter[GET_INT(arg1)];
	counter[GET_INT(arg1)] = i - 1;
	if (unify(arg2, makeint(i), th) == YES)
	    return (prove_all(rest, sp[th], th));

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ctr_inc(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, i;

    n = length(arglist);
    ind = makeind("ctr_inc", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (GET_INT(arg1) > 30 || GET_INT(arg1) < 0)
	    exception(RESOURCE_ERR, ind, makestr("max_timer"), th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);

	i = counter[GET_INT(arg1)];
	counter[GET_INT(arg1)] = i + 1;
	if (unify(arg2, makeint(i), th) == YES)
	    return (prove_all(rest, sp[th], th));

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ctr_is(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, i;

    n = length(arglist);
    ind = makeind("ctr_is", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (GET_INT(arg1) > 30 || GET_INT(arg1) < 0)
	    exception(RESOURCE_ERR, ind, makestr("max_timer"), th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);

	i = counter[GET_INT(arg1)];
	if (unify(arg2, makeint(i), th) == YES)
	    return (prove_all(rest, sp[th], th));

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

//true fail
int b_fail(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("fail", n, th);
    if (n == 0) {
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_call(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("call", n, th);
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

	return (prove_call(arg1, rest, th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_not(int arglist, int rest, int th)
{
    int n, ind, arg1, res;

    n = length(arglist);
    ind = makeind("not", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!callablep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);

	res = prove_goal(arg1, th);
	if (res == YES)
	    return (NO);
	else
	    return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_true(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("true", n, th);
    if (n == 0) {
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//database operation
int b_assert(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("assertz", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (singlep(arg1)) {
	    if (GET_AUX(arg1) == SIMP || GET_AUX(arg1) == NIL)
		arg1 = makepred(GET_NAME(arg1));
	}
	if (builtinp(arg1))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (functionp(arg1)) {
	    arg1 = cons(makeatom(GET_NAME(car(arg1)), PRED), cdr(arg1));
	}


	arg1 = variable_to_call(arg1);	//P -> call(P)
	if (!callablep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);
	arg1 = copy_heap(arg1);	//copy arg1 to heap area
	if (predicatep(arg1) || user_operation_p(arg1)) {
	    SET_VAR(arg1, unique(varslist(arg1)));
	    if (atomp(arg1))
		add_data(arg1, arg1);
	    else
		add_data(car(arg1), arg1);
	    checkgbc();
	    return (prove_all(rest, sp[th], th));
	} else if (clausep(arg1)) {
	    if (!callablep(cadr(arg1)))
		exception(NOT_CALLABLE, ind, arg1, th);
	    if (operationp(cadr(arg1)))
		exception(BUILTIN_EXIST, ind, arg1, th);

	    SET_VAR(arg1, unique(varslist(arg1)));
	    operate(arg1, th);
	    checkgbc();
	    return (prove_all(rest, sp[th], th));
	} else
	    exception(NOT_CALLABLE, ind, arg1, th);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_asserta(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("asserta", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (singlep(arg1)) {
	    if (GET_AUX(arg1) == SIMP || GET_AUX(arg1) == NIL)
		arg1 = makepred(GET_NAME(arg1));
	}
	if (builtinp(arg1))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (functionp(arg1)) {
	    arg1 = cons(makeatom(GET_NAME(car(arg1)), PRED), cdr(arg1));
	}

	arg1 = variable_to_call(arg1);	//P -> call(P)
	if (!callablep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);
	arg1 = copy_heap(arg1);	//copy arg1 to heap area
	if (predicatep(arg1) || user_operation_p(arg1)) {
	    SET_VAR(arg1, unique(varslist(arg1)));
	    if (atomp(arg1))
		insert_data(arg1, arg1);
	    else
		insert_data(car(arg1), arg1);
	    checkgbc();
	    return (prove_all(rest, sp[th], th));
	} else if (clausep(arg1)) {
	    if (!callablep(cadr(arg1)))
		exception(NOT_CALLABLE, ind, arg1, th);
	    if (operationp(cadr(arg1)))
		exception(BUILTIN_EXIST, ind, arg1, th);

	    SET_VAR(arg1, unique(varslist(arg1)));
	    assert_flag = 1;
	    operate(arg1, th);
	    assert_flag = 0;
	    checkgbc();
	    return (prove_all(rest, sp[th], th));
	}
	exception(NOT_CALLABLE, ind, arg1, th);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

// remove clause from predicate. return NO if clause has been already removed.
static int remove_clause(int pred, int clause)
{
    int clauses, new_clauses, res;

    new_clauses = NIL;
    res = NO;
    for (clauses = GET_CAR(pred); !nullp(clauses); clauses = cdr(clauses)) {
	if (car(clauses) == clause) {
	    res = YES;
	    break;
	}
	new_clauses = cons(car(clauses), new_clauses);
    }
    if (res == YES)
	SET_CAR(pred, append(listreverse(new_clauses), cdr(clauses)));
    return (res);
}

// unify clause with head and body
static int unify_clause(int head, int body, int clause, int th)
{
    clause = rename_clause(clause, th);
    if (clausep(clause))
	return (unify(head, cadr(clause), th) == YES
		&& unify(body, caddr(clause), th) == YES);
    else
	return (unify(head, clause, th) == YES
		&& unify(body, NTRUE, th) == YES);
}

int b_retract(int arglist, int rest, int th)
{
    int n, ind, arg1, clause, head, body, pred, clauses, save1, save2,
	save3;

    n = length(arglist);
    ind = makeind("retract", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (singlep(arg1))
	    arg1 = makepred(GET_NAME(arg1));
	head = arg1;
	body = NTRUE;
	if (clausep(arg1) && length(arg1) == 3) {
	    head = cadr(arg1);
	    body = caddr(arg1);
	    if (atom_constant_p(head))
		head = makepred(GET_NAME(head));
	}
	if (wide_variable_p(head))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (builtinp(head) || compiledp(head))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (!predicatep(head) && !user_operation_p(head))
	    exception(NOT_CALLABLE, ind, arg1, th);
	pred = singlep(head) ? head : car(head);

	clauses = GET_CAR(pred);
	save1 = wp[th];
	save2 = sp[th];
	save3 = ac[th];
	while (!nullp(clauses) && cut_pending[th] == 0) {
	    clause = car(clauses);
	    clauses = cdr(clauses);
	    if (unify_clause(head, body, clause, th)
		&& remove_clause(pred, clause) == YES) {
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
	    }
	    wp[th] = save1;
	    ac[th] = save3;
	    unbind(save2, th);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_retractall(int arglist, int rest, int th)
{
    int n, ind, arg1, clause, head, body, pred, clauses, save1, save2,
	save3;

    n = length(arglist);
    ind = makeind("retractall", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (singlep(arg1))
	    arg1 = makepred(GET_NAME(arg1));
	head = arg1;
	body = NTRUE;
	if (clausep(arg1) && length(arg1) == 3) {
	    head = cadr(arg1);
	    body = caddr(arg1);
	    if (atom_constant_p(head))
		head = makepred(GET_NAME(head));
	}
	if (wide_variable_p(head))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (builtinp(head) || compiledp(head))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (!predicatep(head) && !user_operation_p(head))
	    exception(NOT_CALLABLE, ind, arg1, th);
	pred = singlep(head) ? head : car(head);
	if (!clausep(arg1))
	    body = makeatom("_", ANONY);	// any body

	// predicate is defined even if it has no clause
	memoize_arity(head, pred);
	clauses = GET_CAR(pred);
	save1 = wp[th];
	save2 = sp[th];
	save3 = ac[th];
	while (!nullp(clauses)) {
	    clause = car(clauses);
	    clauses = cdr(clauses);
	    if (unify_clause(head, body, clause, th))
		remove_clause(pred, clause);
	    wp[th] = save1;
	    ac[th] = save3;
	    unbind(save2, th);
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_abolish(int arglist, int rest, int th)
{
    int n, ind, arg1, pred, clause, arity, clauses, new_clauses;

    clause = clauses = NIL;
    n = length(arglist);
    ind = makeind("abolish", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (structurep(arg1) &&
	    (wide_variable_p(cadr(arg1)) || wide_variable_p(caddr(arg1))))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!indicatorp(arg1))
	    exception(NOT_INDICATOR, ind, arg1, th);
	if (builtinp(cadr(arg1)))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (!atomp(cadr(arg1)))
	    exception(NOT_ATOM, ind, arg1, th);
	if (integerp(eval(caddr(arg1), th))
	    && GET_INT(eval(caddr(arg1), th)) < 0)
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	if (!integerp(caddr(arg1)))
	    exception(NOT_INT, ind, arg1, th);

	pred = makepred(GET_NAME(cadr(arg1)));
	clauses = GET_CAR(pred);
	arity = GET_INT(caddr(arg1));

	new_clauses = NIL;
	while (!nullp(clauses)) {
	    clause = car(clauses);

	    if (atom_predicate_p(clause) && arity == 0)
		goto abolish;
	    else if (predicatep(clause) && length(clause) - 1 == arity)
		goto abolish;
	    else if (clausep(clause) && atom_predicate_p(cadr(clause)) &&
		     arity == 0)
		goto abolish;
	    else if (clausep(clause) && length(cadr(clause)) - 1 == arity)
		goto abolish;

	    new_clauses = cons(clause, new_clauses);

	  abolish:
	    clauses = cdr(clauses);
	}
	SET_CAR(pred, listreverse(new_clauses));
	SET_ARITY(pred, listremove(makeint(arity), GET_ARITY(pred)));
	if (nullp(new_clauses))
	    predicates = listremove(pred, predicates);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_clause(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, clause, clauses, save1, save2;

    n = length(arglist);
    ind = makeind("clause", n, th);
    if (n == 2) {
	arg1 = car(arglist);	//head
	arg2 = cadr(arglist);	//body

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atom_predicate_p(arg1) && !predicatep(arg1))
	    exception(NOT_CALLABLE, ind, arg1, th);
	if (builtinp(arg1) || compiledp(arg1))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (!wide_variable_p(arg2) && !callablep(arg2))
	    exception(NOT_CALLABLE, ind, arg2, th);


	if (atom_predicate_p(arg1))
	    clauses = GET_CAR(arg1);
	else
	    clauses = GET_CAR(car(arg1));

	save1 = wp[th];
	save2 = sp[th];
	while (!nullp(clauses) && cut_pending[th] == 0) {
	    clause = rename_clause(car(clauses), th);
	    clauses = cdr(clauses);
	    if (clausep(clause) && unify(arg1, cadr(clause), th) == YES &&
		unify(arg2, caddr(clause), th) == YES) {
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
	    } else if (predicatep(clause) && unify(arg1, clause, th) == YES
		       && unify(arg2, NTRUE, th) == YES) {
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
	    }
	    wp[th] = save1;
	    unbind(save2, th);
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_nth_char(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, i, pos, code;
    char *str, buf[16];

    n = length(arglist);
    ind = makeind("nth_char", n, th);
    if (n == 3) {
	arg1 = car(arglist);	// Nth
	arg2 = cadr(arglist);	//string
	arg3 = caddr(arglist);	//Char
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!stringp(arg2))
	    exception(NOT_STR, ind, arg2, th);
	if (!wide_variable_p(arg3) && !integerp(arg3))
	    exception(NOT_INT, ind, arg3, th);

	str = GET_NAME(arg2);
	pos = code = 0;
	for (i = 0; i <= GET_INT(arg1); i++) {
	    if (str[pos] == NUL)
		return (NO);
	    code = get_text_char(str, &pos, buf);
	}
	if (i == 0)
	    return (NO);
	if (unify(arg3, makeint(code), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//transform
int b_name(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("name", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !atomp(arg1) && !numberp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (!wide_variable_p(arg1)) {
	    if (atomp(arg1))
		res = text_to_list(GET_NAME(arg1), 0);
	    else {
		number_to_text(arg1, str);
		res = text_to_list(str, 0);
	    }
	    res = unify(arg2, res, th);
	} else {
	    list_to_text(arg2, str, ind, th);
	    res = text_to_number(str);
	    if (nullp(res))
		res = makeconst(str);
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

int b_list_text(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, atom, index, res;
    char str1[STRSIZE];

    n = length(arglist);
    ind = makeind("list_text", n, th);
    if (n == 2) {
	arg1 = car(arglist);	//list
	arg2 = cadr(arglist);	//atomstring
	if (listp(arg1) && length(arg1) == -1 && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg1) && !listp(arg1))
	    exception(NOT_LIST, ind, arg1, th);
	if (wide_variable_p(arg1) && !atomp(arg2) && !stringp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);


	if (atomp(arg2) || stringp(arg2)) {
	    res = unify(arg1, text_to_list(GET_NAME(arg2), 0), th);
	    if (res == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);

	} else if (structurep(arg1)) {
	    list_to_text(arg1, str1, ind, th);

	    index = hash(str1);
	    if ((res = getatom(str1, SIMP, index)) != 0)
		atom = res;
	    else if ((res = getatom(str1, PRED, index)) != 0)
		atom = res;
	    else if ((res = getatom(str1, SYS, index)) != 0)
		atom = res;
	    else if ((res = getatom(str1, COMP, index)) != 0)
		atom = res;
	    else if ((res = getatom(str1, OPE, index)) != 0)
		atom = res;
	    else if ((res = getatom(str1, USER, index)) != 0)
		atom = res;
	    else
		atom = makestr(str1);

	    if (unify(arg2, atom, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_atom_string(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, temp;

    n = length(arglist);
    ind = makeind("atom_string", n, th);
    if (n == 2) {
	arg1 = car(arglist);	//atom
	arg2 = cadr(arglist);	//string

	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2) && !stringp(arg2))
	    exception(NOT_STR, ind, arg2, th);

	if (atomp(arg1)) {
	    temp = makestr(GET_NAME(arg1));
	    if (unify(arg2, temp, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (stringp(arg2)) {
	    temp = makeconst(GET_NAME(arg2));
	    if (unify(arg1, temp, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_char_code(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, pos, code, res;
    char str[16];

    n = length(arglist);
    ind = makeind("char_code", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg2), th);
	if (!wide_variable_p(arg1) && !characterp(arg1))
	    exception(NOT_CHAR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	if (!wide_variable_p(arg1)) {
	    pos = 0;
	    code = get_text_char(GET_NAME(arg1), &pos, str);
	    res = unify(arg2, makeint(code), th);
	} else {
	    code = GET_INT(arg2);
	    if (code < 1 || code > 0x10ffff)
		exception(ILLEGAL_ARGS, ind, arg2, th);
	    code_to_text(code, str);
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



//----------string transform-------------------

int b_concat(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, str;
    char str1[STRSIZE];

    n = length(arglist);
    ind = makeind("concat", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!listp(arg1))
	    exception(NOT_LIST, ind, arg1, th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);
	if (!stringp(car(arg1)))
	    exception(NOT_STR, ind, car(arg1), th);

	if (strlen(GET_NAME(car(arg1))) >= STRSIZE)
	    exception(RESOURCE_ERR, ind, makestr("strsize"), th);
	strcpy(str1, GET_NAME(car(arg1)));
	arg1 = cdr(arg1);
	while (!nullp(arg1)) {
	    if (!stringp(car(arg1)) && !atomp(car(arg1)))
		exception(NOT_STR, ind, car(arg1), th);
	    if (strlen(str1) + strlen(GET_NAME(car(arg1))) >= STRSIZE)
		exception(RESOURCE_ERR, ind, makestr("strsize"), th);

	    strcat(str1, GET_NAME(car(arg1)));
	    arg1 = cdr(arg1);
	}
	str = makestr(str1);

	if (unify(arg2, str, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    } else if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (!wide_variable_p(arg1) && !(atomp(arg1) || stringp(arg1)))
	    exception(NOT_STR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !(atomp(arg2) || stringp(arg2)))
	    exception(NOT_STR, ind, arg2, th);
	if (!wide_variable_p(arg3) && !stringp(arg3))
	    exception(NOT_VAR, ind, arg3, th);
	if (wide_variable_p(arg1) || wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arglist, th);
	if (strlen(GET_NAME(arg1)) + strlen(GET_NAME(arg2)) >= STRSIZE)
	    exception(RESOURCE_ERR, ind, makestr("strsize"), th);

	strcpy(str1, GET_NAME(arg1));
	strcat(str1, GET_NAME(arg2));
	str = makestr(str1);

	if (unify(arg3, str, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_string_length(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, val;

    n = length(arglist);
    ind = makeind("string_length", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!stringp(arg1))
	    exception(NOT_STR, ind, arg1, th);
	if (integerp(arg2) && GET_INT(arg2) < 0)
	    exception(LESS_THAN_ZERO, ind, arg2, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	val = makeint(string_length(arg1));
	if (unify(arg2, val, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_string_term(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, l, res;

    n = length(arglist);
    ind = makeind("string_term", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!wide_variable_p(arg1) && !stringp(arg1))
	    exception(NOT_STR, ind, arg1, th);

	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(ILLEGAL_ARGS, ind, arglist, th);

	if (wide_variable_p(arg2)) {
	    l = strlen(GET_NAME(arg1));
	    if (l + 3 > sizeof(input_buffer))
		exception(RESOURCE_ERR, ind, makestr("input_buffer"), th);
	    strcpy(input_buffer, GET_NAME(arg1));

	    input_buffer[l] = ' ';
	    input_buffer[l + 1] = '.';
	    input_buffer[l + 2] = 0;
	    read_string_term(0);	//initilize 
	    dialog_flag = 1;
	    res = copy_term(readparse(th), th);
	    dialog_flag = 0;
	    if (unify(arg2, res, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (wide_variable_p(arg1)) {
	    memset(output_buffer, '\0', sizeof(output_buffer));
	    dialog_flag = 1;
	    print(arg2);
	    dialog_flag = 0;
	    res = makestr(output_buffer);
	    if (unify(arg1, res, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int read_string_term(int flag)
{
    static int pos;
    int c;

    if (flag == 0) {
	pos = 0;
	return (0);
    } else if (flag == -1) {
	pos--;
	return (-1);
    }

    // end of string is EOF
    if (pos > strlen(input_buffer)) {
	pos++;
	return (EOF);
    }
    c = (unsigned char) input_buffer[pos++];
    return (c == 0 ? EOF : c);
}

int b_substring(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, arg4, i, pos, start, len, str;
    char *str1, str2[STRSIZE], buf[16];

    n = length(arglist);
    ind = makeind("substring", n, th);
    if (n == 4) {
	arg1 = car(arglist);	//instring
	arg2 = cadr(arglist);	//start
	arg3 = caddr(arglist);	//length
	arg4 = cadddr(arglist);	//outstring

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!stringp(arg1))
	    exception(NOT_STR, ind, arg1, th);
	if (!wide_variable_p(arg4) && !stringp(arg4))
	    exception(NOT_STR, ind, arg4, th);
	if (integerp(arg2) && GET_INT(arg2) < 0)
	    exception(LESS_THAN_ZERO, ind, arg2, th);
	if (integerp(arg3) && GET_INT(arg3) < 0)
	    exception(LESS_THAN_ZERO, ind, arg3, th);
	if (!wide_variable_p(arg2) && !wide_integer_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!wide_variable_p(arg3) && !wide_integer_p(arg3))
	    exception(NOT_INT, ind, arg3, th);



	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (wide_variable_p(arg3))
	    exception(INSTANTIATION_ERR, ind, arg3, th);

	start = GET_INT(arg2);
	len = GET_INT(arg3);
	if (start < 1 || string_length(arg1) < start + len - 1)
	    exception(RESOURCE_ERR, ind, makestr("strsize"), th);
	str1 = GET_NAME(arg1);
	str2[0] = NUL;
	pos = 0;
	for (i = 1; i < start + len; i++) {
	    get_text_char(str1, &pos, buf);
	    if (i >= start) {
		if (strlen(str2) + strlen(buf) >= STRSIZE)
		    exception(RESOURCE_ERR, ind, makestr("strsize"), th);
		strcat(str2, buf);
	    }
	}
	str = makestr(str2);
	if (unify(arg4, str, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_float_text(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3;
    char str[STRSIZE], format[STRSIZE];
    double flt;

    n = length(arglist);
    ind = makeind("float_text", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (!wide_variable_p(arg1) && !floatp(arg1))
	    exception(NOT_FLT, ind, arg1, th);
	if (!wide_variable_p(arg2) && !stringp(arg2))
	    exception(NOT_STR, ind, arg2, th);

	if (floatp(arg1)) {
	    int n, d;
	    n = makevariant(th);
	    if (unify(arg3, makeconst("general"), th) == YES) {
		sprintf(str, "%g", GET_FLT(arg1));
		if (unify(arg2, makestr(str), th) == YES)
		    return (prove_all(rest, sp[th], th));
		else
		    return (NO);
	    } else
		if (unify
		    (arg3, wcons(makepred("fixed"), wcons(n, NIL, th), th),
		     th) == YES) {
		d = GET_INT(deref(n, th));
		if (d > 15)
		    d = 15;
		else if (d < 0)
		    d = 0;
		sprintf(format, "%%-%d.%df", d, d);
		sprintf(str, format, GET_FLT(arg1));
		if (unify(arg2, makestr(str), th) == YES)
		    return (prove_all(rest, sp[th], th));
		else
		    return (NO);
	    } else
		if (unify
		    (arg3,
		     wcons(makepred("scientific"), wcons(n, NIL, th), th),
		     th)
		    == YES) {
		d = GET_INT(deref(n, th));
		if (d > 15)
		    d = 15;
		else if (d < 0)
		    d = 0;
		sprintf(format, "%%-.%de", d);
		sprintf(str, format, GET_FLT(arg1));
		if (unify(arg2, makestr(str), th) == YES)
		    return (prove_all(rest, sp[th], th));
		else
		    return (NO);
	    } else
		return (NO);

	} else if (stringp(arg2)) {
	    if (nullp(text_to_number(GET_NAME(arg2))))
		return (NO);
	    flt = atof(GET_NAME(arg2));
	    if (unify(arg1, makeflt(flt), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_int_text(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, i;
    char str[STRSIZE];

    n = length(arglist);
    ind = makeind("int_text", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!wide_variable_p(arg1) && !wide_integer_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!wide_variable_p(arg2) && !stringp(arg2))
	    exception(NOT_STR, ind, arg2, th);

	if (wide_integer_p(arg1)) {
	    number_to_text(arg1, str);
	    if (unify(arg2, makestr(str), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (stringp(arg2)) {
	    i = text_to_number(GET_NAME(arg2));
	    if (wide_integer_p(i) && unify(arg1, i, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//controle
int b_n_cut(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("!", n, th);
    if (n == 0) {
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ifthen(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save1;

    n = length(arglist);
    ind = makeind("ifthen", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	save1 = sp[th];
	if (variablep(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (variablep(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);

	if (prove_goal(arg1, th) == YES) {
	    return (prove_all(addtail_body(rest, arg2, th), sp[th], th));
	} else {
	    unbind(save1, th);
	    return (NO);
	}

	unbind(save1, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ifthenelse(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, save1;

    n = length(arglist);
    ind = makeind("ifthenelse", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	save1 = sp[th];

	if (variablep(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (variablep(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (variablep(arg3))
	    exception(INSTANTIATION_ERR, ind, arg3, th);

	if (prove_goal(arg1, th) == YES) {
	    return (prove_all(addtail_body(rest, arg2, th), sp[th], th));
	} else {
	    unbind(save1, th);
	    return (prove_all(addtail_body(rest, arg3, th), sp[th], th));
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int case_list_p(int x)
{

    int elt;
    if (predicatep(x) || builtinp(x) || compiledp(x) || conjunctionp(x) || disjunctionp(x))
	return (1);
    else if (nullp(x))
	return (0);
    else {
	elt = car(x);
	if (!(predicatep(elt) && car(elt) == IFTHEN))
	    return (case_list_p(cdr(x)));
	else
	    return 0;
    }
}

int b_case(int arglist, int rest, int th)
{
    int n, ind, arg1, save1, ifthen;

    n = length(arglist);
    ind = makeind("case", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	save1 = sp[th];

	if (!(listp(arg1) && case_list_p(arg1)))
	    exception(ILLEGAL_ARGS, ind, arg1, th);

	while (!
	       (predicatep(arg1) || builtinp(arg1) || compiledp(arg1)
		|| conjunctionp(arg1) || disjunctionp(arg1))) {
	    ifthen = car(arg1);
	    if (prove_goal(cadr(ifthen), th) == YES)
		return (prove_all
			(addtail_body(rest, caddr(ifthen), th), sp[th],
			 th));
	    arg1 = cdr(arg1);
	    unbind(save1, th);
	}

	return (prove_call(arg1, rest, th));

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


double getETime()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + (double) tv.tv_usec * 1e-6;
}

int b_measure(int arglist, int rest, int th)
{
    int n, ind, arg1;
    double start_time, end_time, time, lips;

    n = length(arglist);
    ind = makeind("measure", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	proof[th] = 0;
	start_time = getETime();	//time_flag on and it store start time
	prove_goal(arg1, th);
	end_time = getETime();
	time = end_time - start_time;
	lips = (double) proof[th] / time;
	ESCFGREEN;
	printf("Elapsed Time=%.6f (second)  %.0f(LIPS)\n", time, lips);
	ESCFORG;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_trace(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("trace", n, th);
    if (n == 0) {
	debug_flag = ON;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_notrace(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("notrace", n, th);
    if (n == 0) {
	debug_flag = OFF;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_spy(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("spy", n, th);
    if (n == 0) {
	print(spy_list);
	return (prove_all(rest, sp[th], th));
    } else if (n == 1) {
	arg1 = car(arglist);
	arg1 = copy_heap(arg1);

	if (!memberp(arg1, spy_list))
	    spy_list = cons(arg1, spy_list);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_nospy(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("nospy", n, th);
    if (n == 0) {
	while (!nullp(spy_list)) {
	    spy_list = cdr(spy_list);
	}
	return (prove_all(rest, sp[th], th));
    } else if (n == 1) {
	arg1 = car(arglist);
	arg1 = copy_heap(arg1);
	spy_list = listremove(arg1, spy_list);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_leash(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("leash", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (arg1 == makeatom("full", SIMP)) {
	    trace_flag = FULL;
	    return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("tight", SIMP)) {
	    trace_flag = TIGHT;
	    return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("half", SIMP)) {
	    trace_flag = HALF;
	    return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("off", SIMP)) {
	    trace_flag = OFF;
	    return (prove_all(rest, sp[th], th));
	} else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_debug(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("debug", n, th);
    if (n == 0) {
	printf("debug_flag=%d\n", debug_flag);
	printf("trace_flag=%d\n", trace_flag);
	printf("spy_list=");
	print(spy_list);
	printf("\n");
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_break(int arglist, int rest, int th)
{
    int n, ind, ret, save1, save2;

    n = length(arglist);
    ind = makeind("break", n, th);
    if (n == 0) {
	break_flag = 1;
	save1 = wp[th];
	save2 = sp[th];
      repl:
	ret = setjmp(buf2);
	stack_limit = stack_limit_save;
	wp_margin = WPMARGIN;
	if (ret == 0) {
	    while (1) {
		printf("?= ");
		fflush(stdout);
		query_break(variable_to_call(readparse(th)), th);
		fflush(stdout);
	    }
	} else if (ret == 1) {
	    ret = 0;
	    wp[th] = save1;
	    sp[th] = save2;
	    return (prove_all(rest, sp[th], th));
	} else {
	    goto repl;
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_end_of_file(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("end_of_file", n, th);
    if (n == 0) {
	if (break_flag) {
	    variables[th] = variables_save[th];
	    break_flag = 0;
	    longjmp(buf2, 1);
	} else if (!isatty(fileno(stdin))) {
	    longjmp(buf, 2);
	} else
	    return (YES);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_halt(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("halt", n, th);
    if (n == 0) {
	if (parent_flag)
	    exception(SYSTEM_ERR, ind,
		      makestr("Execute dp_halt before halting."), th);

	printf("- good bye -\n");
	longjmp(buf, 2);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_abort(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("abort", n, th);
    if (n == 0) {
	longjmp(buf, 1);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//check data type
int b_atom(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("atom", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (atomp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_integer(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("integer", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (integerp(arg1) || longnump(arg1) || bignump(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_real(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("real", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (floatp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_number(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("number", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (numberp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_system(int arglist, int rest, int th)
{
    int n, ind, arg1, save1, save2, syslist, pred;

    n = length(arglist);
    ind = makeind("system", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (!wide_variable_p(arg1) && !structurep(arg1))
	    exception(NOT_COMPOUND, ind, arg1, th);

	syslist = builtins;
	save1 = wp[th];
	save2 = sp[th];
	while (!nullp(syslist)) {
	    pred = car(syslist);
	    syslist = cdr(syslist);
	    if (unify(arg1, pred, th) == YES)
		if (prove(NIL, sp[th], rest, th) == YES)
		    return (YES);

	    wp[th] = save1;
	    unbind(save2, th);
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }

    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_var(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("var", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (variablep(arg1))
	    return (prove_all(rest, sp[th], th));
	else if (anonymousp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_nonvar(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("nonvar", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (variablep(arg1))
	    return (NO);
	else if (anonymousp(arg1))
	    return (NO);
	else
	    return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_atomic(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("atomic", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (atomicp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_list(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("list", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (listp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_string(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("string", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (stringp(arg1))
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



//-----structure------
int b_functor(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, res, name, i;

    n = length(arglist);
    ind = makeind("functor", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg2), th);
	if (wide_variable_p(arg1) && wide_variable_p(arg3))
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg3), th);
	if (wide_variable_p(arg1) && !atomicp(arg2)) {
	    exception(NOT_ATOMIC, ind, arg2, th);
	}
	if (wide_variable_p(arg1) && !integerp(arg3))
	    exception(NOT_INT, ind, arg3, th);
	if (wide_variable_p(arg1) && integerp(arg3) && GET_INT(arg3) < 0)
	    exception(LESS_THAN_ZERO, ind, arg3, th);
	if (wide_variable_p(arg1) && atomicp(arg2) &&
	    !atomp(arg2) && integerp(arg3) && GET_INT(arg3) > 0)
	    exception(NOT_ATOM, ind, arg2, th);


	if (!wide_variable_p(arg1)) {
	    if (atomicp(arg1) || stringp(arg1)) {	// atom number []
		name = arg1;
		i = 0;
	    } else if (listp(arg1)) {
		name = DOTOBJ;
		i = 2;
	    } else {
		name = car(arg1);
		i = length(cdr(arg1));
	    }
	    if (unify(arg2, name, th) == YES
		&& unify(arg3, makeint(i), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}
	// make structure
	i = GET_INT(arg3);
	res = NIL;
	if (i == 0)
	    res = arg2;
	else {
	    for (; i > 0; i--)
		res = listcons(makevariant(th), res);
	    res = list_to_term(listcons(arg2, res));
	}
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_arg(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, elt, i;

    n = length(arglist);
    ind = makeind("arg", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!compoundp(arg2))
	    exception(NOT_COMPOUND, ind, arg2, th);
	if (GET_INT(arg1) < 0)
	    exception(LESS_THAN_ZERO, ind, arg1, th);

	i = GET_INT(arg1);
	if (listp(arg2)) {	// [a,b] is '.'(a,[b])
	    if (i < 1 || i > 2)
		return (NO);
	    elt = (i == 1) ? car(arg2) : cdr(arg2);
	} else {
	    if (i < 1 || i >= length(arg2))
		return (NO);
	    elt = nth(cdr(arg2), i);
	}
	if (unify(arg3, elt, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_arg0(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, elt, i;

    n = length(arglist);
    ind = makeind("arg0", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!compoundp(arg2))
	    exception(NOT_COMPOUND, ind, arg2, th);
	if (integerp(eval(arg1, th)) && GET_INT(eval(arg1, th)) < 0)
	    exception(LESS_THAN_ZERO, ind, arg1, th);

	if (integerp(arg1) && structurep(arg2)) {
	    i = GET_INT(arg1) + 1;
	    if (i < 1 || i >= length(arg2))
		return (NO);
	    elt = nth(cdr(arg2), i);
	    if (unify(arg3, elt, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//-----other----
int b_listing(int arglist, int rest, int th)
{
    int n, ind, arg1, clauses, pred, list, temp;

    n = length(arglist);
    ind = makeind("listing", n, th);
    if (n == 0) {
	list = listreverse(predicates);
	listing_flag = 1;
	while (!nullp(list)) {
	    pred = car(list);
	    list = cdr(list);
	    clauses = GET_CAR(pred);
	    while (!nullp(clauses)) {
		print(car(clauses));
		fprintf(GET_PORT(output_stream), ".\n");
		clauses = cdr(clauses);
	    }
	}
	listing_flag = 0;
	return (prove_all(rest, sp[th], th));
    }
    if (n == 1) {
	arg1 = car(arglist);

	if (atomp(arg1)) {
	    if (builtinp(arg1)) {
		printf("%% builtin predicate: ");
		print(arg1);
		printf("\n");
		return (prove_all(rest, sp[th], th));
	    } else if (compiledp(arg1)) {
		printf("%% compiled predicate: ");
		print(arg1);
		printf("\n");
		return (prove_all(rest, sp[th], th));
	    }
	    clauses = GET_CAR(arg1);
	    listing_flag = 1;
	    while (!nullp(clauses)) {
		print(car(clauses));
		fprintf(GET_PORT(output_stream), ".\n");
		clauses = cdr(clauses);
	    }
	    listing_flag = 0;
	    return (prove_all(rest, sp[th], th));
	} else if (structurep(arg1) && eqlp(car(arg1), makeope("/")) &&
		   atomp(cadr(arg1)) && integerp(caddr(arg1))) {
	    if (builtinp(cadr(arg1))) {
		printf("%% builtin predicate: ");
		print(arg1);
		printf("\n");
		return (prove_all(rest, sp[th], th));
	    } else if (compiledp(cadr(arg1))) {
		printf("%% compiled predicate: ");
		print(arg1);
		printf("\n");
		return (prove_all(rest, sp[th], th));
	    }
	    clauses = GET_CAR(cadr(arg1));
	    listing_flag = 1;
	    while (!nullp(clauses)) {
		temp = car(clauses);
		if (predicatep(temp)
		    && length(cdr(temp)) == GET_INT(caddr(arg1))) {
		    print(temp);
		    fprintf(GET_PORT(output_stream), ".\n");
		} else if (clausep(temp)
			   && length(cdr(cadr(temp))) ==
			   GET_INT(caddr(arg1))) {
		    print(temp);
		    fprintf(GET_PORT(output_stream), ".\n");
		}
		clauses = cdr(clauses);
	    }
	    listing_flag = 0;
	    return (prove_all(rest, sp[th], th));
	} else {
	    exception(NOT_INDICATOR, ind, arglist, th);
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//transform bwtween predicate and data
int b_n_univ(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, name, res;

    n = length(arglist);
    ind = makeind("=..", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!wide_variable_p(arg1)) {
	    if (atomicp(arg1) || stringp(arg1))
		res = listcons(arg1, NIL);
	    else if (listp(arg1))	// [a,b] is '.'(a,[b])
		res = listcons(DOTOBJ,
			       listcons(car(arg1),
					listcons(cdr(arg1), NIL)));
	    else
		res = structure_to_list(arg1);
	    if (unify(arg2, res, th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}

	n = length(arg2);
	if (wide_variable_p(arg2) || n == -2)
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg2), th);
	if (!listp(arg2) || n == -1)
	    exception(NOT_LIST, ind, arg2, th);
	if (nullp(arg2))
	    exception(NON_EMPTY_LIST, ind, arg2, th);
	name = car(arg2);
	if (wide_variable_p(name))
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg2), th);
	if (n == 1) {
	    if (!atomicp(name) && !stringp(name))
		exception(NOT_ATOMIC, ind, name, th);
	    res = name;
	} else {
	    if (!atomp(name))
		exception(NOT_ATOM, ind, name, th);
	    res = list_to_term(arg2);
	}
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_current_predicate(int arglist, int rest, int th)
{
    int n, ind, arg1, save1, save2, predlist, pred, aritylist, arity;

    n = length(arglist);
    ind = makeind("current_predicate", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!indicatorp(arg1))
	    exception(NOT_INDICATOR, ind, arg1, th);

	predlist = reverse(predicates);
	save1 = wp[th];
	save2 = sp[th];
	while (!nullp(predlist)) {
	    pred = car(predlist);
	    predlist = cdr(predlist);
	    aritylist = GET_ARITY(pred);
	    while (!nullp(aritylist)) {
		arity = car(aritylist);
		aritylist = cdr(aritylist);
		if (unify(arg1, list3(makeatom("/", OPE), pred, arity), th)
		    == YES)
		    if (prove(NIL, sp[th], rest, th) == YES)
			return (YES);

		wp[th] = save1;
		unbind(save2, th);
	    }
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int specp(int x)
{
    if (x == makeatom("xfx", SIMP))
	return (1);
    else if (x == makeatom("yfx", SIMP))
	return (1);
    else if (x == makeatom("xfy", SIMP))
	return (1);
    else if (x == makeatom("fx", SIMP))
	return (1);
    else if (x == makeatom("fy", SIMP))
	return (1);
    else if (x == makeatom("xf", SIMP))
	return (1);
    else if (x == makeatom("yf", SIMP))
	return (1);
    else
	return (0);
}

int b_current_op(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, save1, save2, lis, weight, spec, op, w,
	s, o;

    n = length(arglist);
    ind = makeind("current_op", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (!wide_variable_p(arg1) && !integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (integerp(arg1) && (GET_INT(arg1) < 0 || GET_INT(arg1) > 1200))
	    exception(OPE_PRIORITY_ERR, ind, arg1, th);
	if (!wide_variable_p(arg2) && !specp(arg2))
	    exception(OPE_SPEC_ERR, ind, arg2, th);
	if (!wide_variable_p(arg3) && !atomp(arg3))
	    exception(NOT_ATOM, ind, arg3, th);


	/*
	   e.g. ',' ':-'  aux of operator is SIMP
	   beclause of parsing. so change to OPE from SIMP
	 */
	if (!wide_variable_p(arg3)
	    && getatom(GET_NAME(arg3), OPE, hash(GET_NAME(arg3))))
	    arg3 = makeatom(GET_NAME(arg3), OPE);

	lis = op_list;
	spec = NIL;
	save1 = wp[th];
	save2 = sp[th];
	while (!nullp(lis)) {
	    weight = car(car(lis));
	    spec = cadr(car(lis));
	    op = caddr(car(lis));

	    w = unify(arg1, weight, th);
	    s = unify(arg2, spec, th);
	    o = unify(arg3, op, th);
	    if (w == YES && s == YES && o == YES)
		if (prove(NIL, sp[th], rest, th) == YES)
		    return (YES);
	    lis = cdr(lis);
	    wp[th] = save1;
	    unbind(save2, th);
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_predicate_property(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("predicate_property", n, th);
    if (n == 2) {
	arg1 = car(arglist);	//term
	arg2 = cadr(arglist);	//prop

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);

	if (atomp(arg1) && GET_AUX(arg1) == SYS) {
	    if (unify(arg2, makeconst("built_in"), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (structurep(arg1) && GET_AUX(car(arg1)) == SYS) {
	    if (unify(arg2, makeconst("built_in"), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (atomp(arg1) && GET_AUX(arg1) == PRED &&
		   GET_CAR(arg1) != NIL) {
	    if (unify(arg2, makeconst("dynamic"), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (structurep(arg1) && GET_AUX(car(arg1)) == PRED &&
		   GET_CAR(car(arg1)) != NIL) {
	    if (unify(arg2, makeconst("dynamic"), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (atomp(arg1) && GET_AUX(arg1) == COMP) {
	    if (unify(arg2, makeconst("static"), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (structurep(arg1) && GET_AUX(car(arg1)) == COMP) {
	    if (unify(arg2, makeconst("static"), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);

}


int b_reset_op(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("reset_op", n, th);
    if (n == 0) {
	reset_operator();
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int o_define(int x, int y, int th)
{
    int clause, ind;

    ind = makeind("assertz", 1, th);
    if (!nullp(y)) {
	if (builtinp(x))
	    exception(BUILTIN_EXIST, ind, x, th);
	if (atomp(x))
	    SET_AUX(x, PRED);
	clause = list3(NECK, x, y);
	SET_AUX(clause, CLAUSE);
	SET_VAR(clause, reverse(unique(varslist(clause))));

	if (assert_flag) {
	    if (atomp(x))
		insert_data(cadr(clause), clause);
	    else
		insert_data(car(cadr(clause)), clause);
	} else {
	    if (atomp(x))
		add_data(cadr(clause), clause);
	    else
		add_data(car(cadr(clause)), clause);
	}

	return (YES);
    }
    // :- predicate.
    else {
	return (prove_all(x, sp[th], th));
    }
    return (NO);
}

int o_dcg(int x, int y, int th)
{
    int clause, res;

    clause = list2(makepred("dcg_expand"),
		   list3(makeatom("-->", OPE), x, y));

    res = prove_all(clause, sp[th], th);
    return (res);
}



int b_gbc(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("gc", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (eqlp(arg1, makeconst("full"))) {
	    markcell(rest);
	    gbc();
	    return (prove_all(rest, sp[th], th));
	} else if (eqlp(arg1, makeconst("on"))) {
	    gbc_flag = 1;
	    return (prove_all(rest, sp[th], th));
	} else if (eqlp(arg1, makeconst("off"))) {
	    gbc_flag = 0;
	    return (prove_all(rest, sp[th], th));
	} else {
	    exception(ILLEGAL_ARGS, ind, arglist, th);
	}
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int o_ignore(int nest, int n, int th)
{
    return (YES);
}


//-----------file system-------------------
int b_mkdir(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("mkdir", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	mkdir(GET_NAME(arg1), 0777);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_rmdir(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("rmdir", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	rmdir(GET_NAME(arg1));
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_chdir(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("chdir", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	if (chdir(GET_NAME(arg1)) != -1)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_delete(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("delete", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	remove(GET_NAME(arg1));
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_rename(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("rename", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);


	rename(GET_NAME(arg1), GET_NAME(arg2));
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

/* has the file name (after the last '/') an extension? */
static int has_extension(const char *name)
{
    const char *base = strrchr(name, '/');

    base = (base == NULL) ? name : base + 1;
    return (strchr(base, '.') != NULL);
}

char *prolog_file_name(char *name)
{
    static char str[STRSIZE];
    char *ext;

    const char *env_home = getenv("NPROLOG_HOME");
    const char *home = getenv("HOME");

    ext = has_extension(name) ? "" : ".pl";
    if (name[0] == '/' || strncmp(name, "./", 2) == 0
	|| strncmp(name, "../", 3) == 0)
	/* 0. absolute path or relative path */
	snprintf(str, STRSIZE, "%s%s", name, ext);
    else if (env_home)
	/* 1. exist $NPROLOG_HOME */
	snprintf(str, STRSIZE, "%s/%s%s", env_home, name, ext);
    else if (home)
	/* 2. exist $HOME */
	snprintf(str, STRSIZE, "%s/nprolog/%s%s", home, name, ext);
    else
	snprintf(str, STRSIZE, "%s%s", name, ext);
    return (str);
}

int b_edit(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;
    char str[STRSIZE];
    char *editor;

    n = length(arglist);
    ind = makeind("edit", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	arg2 = makeatom("r", SIMP);
	goto edit;
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

      edit:
	if (!singlep(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (arg2 != makeatom("r", SIMP) && arg2 != makeatom("c", SIMP))
	    exception(ILLEGAL_ARGS, ind, arg2, th);


	editor = getenv("EDITOR");
	snprintf(str, sizeof(str), "%s %s",
		 editor == NULL ? "edlog" : editor,
		 prolog_file_name(GET_NAME(arg1)));
	res = system(str);
	if (res == -1)
	    exception(SYSTEM_ERR, ind, arg1, th);

	if (arg2 == makeatom("r", SIMP))
	    b_reconsult(list1(arg1), NIL, th);
	else if (arg2 == makeatom("c", SIMP))
	    b_consult(list1(arg1), NIL, th);


	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_shell(int arglist, int rest, int th)
{
    int n, ind, arg1, res;

    n = length(arglist);
    ind = makeind("shell", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!singlep(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	res = system(GET_NAME(arg1));
	if (res == -1)
	    exception(SYSTEM_ERR, ind, arg1, th);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_syntaxerrors(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;

    n = length(arglist);
    ind = makeind("syntaxerrors", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (arg1 != YES && arg1 != NO && !wide_variable_p(arg1))
	    exception(ILLEGAL_ARGS, ind, arg1, th);
	if (arg2 != YES && arg2 != NO && !wide_variable_p(arg2))
	    exception(ILLEGAL_ARGS, ind, arg2, th);

	res = unify(arg1, syntax_flag, th);
	// syntaxerrors(X,X) only check the current setting
	arg2 = deref(arg2, th);
	if (res == YES && wide_variable_p(arg2))
	    res = unify(arg2, syntax_flag, th);
	else if (res == YES)
	    syntax_flag = arg2;
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_fileerrors(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res;

    n = length(arglist);
    ind = makeind("fileerrors", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (arg1 != YES && arg1 != NO && !wide_variable_p(arg1))
	    exception(ILLEGAL_ARGS, ind, arg1, th);
	if (arg2 != YES && arg2 != NO && !wide_variable_p(arg2))
	    exception(ILLEGAL_ARGS, ind, arg1, th);

	res = unify(arg1, fileerr_flag, th);
	fileerr_flag = arg2;
	if (res == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_statistics(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("statistics", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (arg1 == makeatom("free", SIMP)) {
	    if (unify(arg2, makeint(fc), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("wp", SIMP)) {
	    if (unify(arg2, makeint(wp[th]), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("sp", SIMP)) {
	    if (unify(arg2, makeint(sp[th]), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("gc", SYS)) {
	    if (unify(arg2, makeint(gc), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else if (arg1 == makeatom("ac", SIMP)) {
	    if (unify(arg2, makeint(ac[th]), th) == YES)
		return (prove_all(rest, sp[th], th));
	} else {
	    return (NO);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_sort(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("sort", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!listp(arg1) || length(arg1) < 0)
	    exception(NOT_LIST, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (unify(arg2, sort(arg1), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_keysort(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("keysort", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!listp(arg1) || length(arg1) < 0)
	    exception(NOT_LIST, ind, arg1, th);
	if (!wide_variable_p(arg2) && !listp(arg2))
	    exception(NOT_LIST, ind, arg2, th);

	if (unify(arg2, keysort(arg1), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_inc(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("inc", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg2), th);
	if (!wide_variable_p(arg1) && !wide_integer_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!wide_variable_p(arg2) && !wide_integer_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!wide_variable_p(arg1) && !wide_integer_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!wide_variable_p(arg2) && !wide_integer_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (wide_integer_p(arg1) && negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	if (wide_integer_p(arg2) && negativep(arg2))
	    exception(LESS_THAN_ZERO, ind, arg2, th);

	if (wide_variable_p(arg1)) {
	    if (unify(arg1, minus(arg2, makeint(1), th), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (wide_variable_p(arg2)) {
	    if (unify(arg2, plus(arg1, makeint(1), th), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else {
	    if (unify(arg2, plus(arg1, makeint(1), th), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dec(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("dec", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1) && wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, list2(arg1, arg2), th);
	if (!wide_variable_p(arg1) && !wide_integer_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!wide_variable_p(arg2) && !wide_integer_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!wide_variable_p(arg1) && !wide_integer_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!wide_variable_p(arg2) && !wide_integer_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (wide_integer_p(arg1) && negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	if (wide_integer_p(arg2) && negativep(arg2))
	    exception(LESS_THAN_ZERO, ind, arg2, th);

	if (wide_variable_p(arg1)) {
	    if (unify(arg1, plus(arg2, makeint(1), th), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else if (wide_variable_p(arg2)) {
	    if (unify(arg2, minus(arg1, makeint(1), th), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	} else {
	    if (unify(arg2, minus(arg1, makeint(1), th), th) == YES)
		return (prove_all(rest, sp[th], th));
	    else
		return (NO);
	}

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_cup(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, r, c;

    n = length(arglist);
    ind = makeind("ansi_cup", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !wide_integer_p(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (wide_integer_p(arg1) && negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg2) && !wide_integer_p(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (wide_integer_p(arg2) && negativep(arg2))
	    exception(LESS_THAN_ZERO, ind, arg2, th);

	r = get_int(arg1);
	c = get_int(arg2);
	ESCMOVE(r, c);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

// set stdin non canonical mode
void set_input_mode(struct termios *original)
{
    struct termios new_mode;
    tcgetattr(STDIN_FILENO, original);	// save original setting
    new_mode = *original;
    new_mode.c_lflag &= ~(ICANON | ECHO);	// set non canonical and echooff 
    tcsetattr(STDIN_FILENO, TCSANOW, &new_mode);	// apply new setting
}

// restore original setting.
void reset_input_mode(struct termios *original)
{
    tcsetattr(STDIN_FILENO, TCSANOW, original);
}

// get cursor position on terminal
cursor get_cursor(void)
{
    char buf[32];
    int row, col;
    int i = 0;
    struct termios original;

    set_input_mode(&original);

    printf("\033[6n");
    fflush(stdout);

    // read from stdin to buffer (e.g. \033[12;40R)
    while (i < sizeof(buf) - 1) {
	if (read(STDIN_FILENO, buf + i, 1) != 1) {
	    break;
	}
	if (buf[i] == 'R') {
	    break;
	}
	i++;
    }
    buf[i] = '\0';

    if (sscanf(buf, "\033[%d;%dR", &row, &col) != 2) {
	exception(SYSTEM_ERR, NIL, makestr("get_cursol"), 0);
    }
    // restore original setting
    reset_input_mode(&original);

    cursor position;
    position.row = row;
    position.col = col;

    return position;
}


int b_ansi_cpr(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, r, c, res1, res2;
    cursor position;

    n = length(arglist);
    ind = makeind("ansi_cpr", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!wide_variable_p(arg1))
	    exception(NOT_VAR, ind, arg1, th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);

	position = get_cursor();
	r = makeint(position.row);
	c = makeint(position.col);
	res1 = unify(arg1, r, 0);
	res2 = unify(arg2, c, 0);
	if (res1 == YES && res2 == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_scp(int arglist, int rest, int th)
{
    int n, ind;
    cursor position;

    n = length(arglist);
    ind = makeind("ansi_scp", n, th);
    if (n == 0) {
	position = get_cursor();

	cursor_row_store = position.row;
	cursor_col_store = position.col;
	cursor_color_store = cursor_color;
	cursor_style_store = cursor_style;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_rcp(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("ansi_rcp", n, th);
    if (n == 0) {
	ESCMOVE(cursor_row_store, cursor_col_store);
	ESCCOLOR(cursor_color_store);
	ESCCOLOR(cursor_style_store);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_ed(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("ansi_ed", n, th);
    if (n == 0) {
	ESCCLS;
	ESCTOP;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_el(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("ansi_el", n, th);
    if (n == 0) {
	ESCCLSL1;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_ansi_cuu(int arglist, int rest, int th)
{
    int n, ind, arg1, m;

    n = length(arglist);
    ind = makeind("ansi_cuu", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	m = get_int(arg1);
	while (m > 0) {
	    ESCMVU;
	    m--;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_cud(int arglist, int rest, int th)
{
    int n, ind, arg1, m;

    n = length(arglist);
    ind = makeind("ansi_cud", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	m = get_int(arg1);
	while (m > 0) {
	    ESCMVD;
	    m--;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_cuf(int arglist, int rest, int th)
{
    int n, ind, arg1, m;

    n = length(arglist);
    ind = makeind("ansi_cuf", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	m = get_int(arg1);
	while (m > 0) {
	    ESCMVR;
	    m--;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_cub(int arglist, int rest, int th)
{
    int n, ind, arg1, m;

    n = length(arglist);
    ind = makeind("ansi_cub", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (negativep(arg1))
	    exception(LESS_THAN_ZERO, ind, arg1, th);
	m = get_int(arg1);
	while (m > 0) {
	    ESCMVL;
	    m--;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ansi_sgr(int arglist, int rest, int th)
{
    int n, ind, arg1, m, ls, i, elt;

    n = length(arglist);
    ind = makeind("ansi_sgr", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	// integer or list of integers
	ls = listp(arg1) ? arg1 : listcons(arg1, NIL);
	for (i = ls; !nullp(i); i = cdr(i)) {
	    if (!listp(i))
		exception(NOT_LIST, ind, arg1, th);
	    elt = deref(car(i), th);
	    if (wide_variable_p(elt))
		exception(INSTANTIATION_ERR, ind, arg1, th);
	    if (!integerp(elt))
		exception(NOT_INT, ind, elt, th);
	    if (negativep(elt))
		exception(LESS_THAN_ZERO, ind, elt, th);
	    if (get_int(elt) > 47)
		exception(RESOURCE_ERR, ind, makestr("over 47"), th);
	}
	for (i = ls; !nullp(i); i = cdr(i)) {
	    m = get_int(deref(car(i), th));
	    ESCCOLOR(m);
	    if (m < 10)
		cursor_style = m;
	    else
		cursor_color = m;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_date(int arglist, int rest, int th)
{
    int n, ind, arg1, res;
    struct tm *jst;
    time_t t;

    n = length(arglist);
    ind = makeind("data", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!wide_variable_p(arg1))
	    exception(NOT_VAR, ind, arg1, th);

	t = time(NULL);
	jst = localtime(&t);
	res =
	    list4(makepred("date"), makeint(jst->tm_year + 1900),
		  makeint(jst->tm_mon + 1), makeint(jst->tm_mday));
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_date_day(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, y, m, d, w;

    n = length(arglist);
    ind = makeind("date_day", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!(structurep(arg1) && length(arg1) == 4))
	    exception(NOT_COMPOUND, ind, arg1, th);
	if (!wide_variable_p(arg2) && !integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);

	y = get_int(cadr(arg1));
	m = get_int(caddr(arg1));
	d = get_int(cadddr(arg1));
	if (m < 3) {
	    y--;
	    m += 12;
	}
	w = (y + y / 4 - y / 100 + y / 400 + (13 * m + 8) / 5 + d) % 7;
	if (unify(arg2, makeint(w), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_time(int arglist, int rest, int th)
{
    int n, ind, arg1, res;
    struct tm *jst;
    time_t t;

    n = length(arglist);
    ind = makeind("time", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	t = time(NULL);
	jst = localtime(&t);
	res =
	    list4(makepred("time"), makeint(jst->tm_hour),
		  makeint(jst->tm_min), makeint(jst->tm_sec));
	if (unify(arg1, res, th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_errcode(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("errcode", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (unify(arg1, makeint(error_code), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


//-----------record and hash-----------------------------
/*
<record>
key name. set record area top address of list.
list [term1,term2,...]
Refnum is address of each term.

<hash table>
atom of hashtable name. set arity area hash_pt.
record_hash_table [HASHTBSIZE][ID]
ID=1... (ID starts from 1)
record_hash_table
 0,  1,  2,
[pt0,pt1,pt2,....]
 |    |
 |    |- list of hash==1
 |- list of hash==0

*/

int b_recordh(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, data, record_id, index;

    n = length(arglist);
    ind = makeind("recordh", n, th);
    if (n == 3) {
	arg1 = car(arglist);	//table_name
	arg2 = cadr(arglist);	//sort_key
	arg3 = caddr(arglist);	//term instance address
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);


	arg3 = deref(arg3, th);
	if (!integerp(arg3))
	    exception(NOT_INT, ind, arg3, th);

	if (GET_ARITY(arg1) == NIL) {
	    if (record_pt >= RECORDMAX)
		exception(RESOURCE_ERR, ind, makestr("recordmax"), th);
	    SET_ARITY(arg1, record_pt);
	    record_pt++;
	}
	record_id = GET_ARITY(arg1) - 1;	//id starts from 1
	index = hash(GET_NAME(arg2));
	data = cons(arg2, arg3);
	add_hash_table(data, record_id, index);
	checkgbc();
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_retrieveh(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, save1, record_id, index, lis, term;

    n = length(arglist);
    ind = makeind("retrieveh", n, th);
    if (n == 3) {
	arg1 = car(arglist);	//table name
	arg2 = cadr(arglist);	//sort key
	arg3 = caddr(arglist);	//term instance address
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);


	save1 = sp[th];
	record_id = GET_ARITY(arg1) - 1;	//id starts from 1
	if (record_id < 0) {
	    exception(NOT_RECORD, ind, arg1, th);
	    return (0);
	}
	index = hash(GET_NAME(arg2));
	lis = record_hash_table[index][record_id];
	while (lis != NIL) {
	    term = car(lis);
	    if (car(term) != arg2)
		goto skip;

	    if (unify(arg3, cdr(term), th) == YES
		&& prove_all(rest, sp[th], th) == YES)
		return (YES);

	    unbind(save1, th);
	  skip:
	    lis = cdr(lis);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/* is addr a cell of record chain? (address from user) */
static int valid_ref(int addr)
{
    return (addr > 0 && addr < HEAPSIZE && heap[addr].tag == STRUCT);
}

int b_instance(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2;

    n = length(arglist);
    ind = makeind("instance", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!valid_ref(get_int(arg1)))
	    exception(NOT_RECORD, ind, arg1, th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);

	if (unify(arg2, car(get_int(arg1)), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_recordz(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, temp, chain, next;

    n = length(arglist);
    ind = makeind("recordz", n, th);
    if (n == 3) {
	arg1 = car(arglist);	//key
	arg2 = cadr(arglist);	//term
	arg3 = caddr(arglist);	//ref 

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (builtinp(arg1))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg3))
	    exception(NOT_VAR, ind, arg3, th);

	arg1 = makeatom(GET_NAME(arg1), SIMP);
	temp = GET_RECORD(arg1);
	arg2 = copy_heap(arg2);	//copy arg2 to heap area
	if (temp == NIL) {
	    SET_RECORD(arg1, bcons(arg2, NIL));
	    if (!memq(arg1, key_list))
		key_list = cons(arg1, key_list);
	} else {
	    while (cdr(temp) != NIL) {
		temp = cdr(temp);
	    }
	    next = bcons(arg2, NIL);
	    SET_CDR(temp, next);
	    SET_AUX(next, temp);	// bidirectional data
	}
	checkgbc();
	if (temp == NIL)
	    chain = GET_RECORD(arg1);
	else
	    chain = cdr(temp);


	if (unify(arg3, makeint(chain), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_record_after(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, chain, chain1;

    n = length(arglist);
    ind = makeind("record_after", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!valid_ref(get_int(arg1)))
	    exception(NOT_RECORD, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg3))
	    exception(NOT_VAR, ind, arg3, th);

	chain = get_int(arg1);
	if (car(chain) == NIL)
	    return (NO);

	arg2 = copy_heap(arg2);
	chain1 = bcons(arg2, cdr(chain));
	SET_CDR(chain, chain1);	// make bidirectional list
	SET_AUX(chain1, chain);	// 

	if (unify(arg3, makeint(chain1), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_recorda(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, chain;

    n = length(arglist);
    ind = makeind("recorda", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (builtinp(arg1))
	    exception(BUILTIN_EXIST, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg3))
	    exception(NOT_VAR, ind, arg3, th);

	arg1 = makeatom(GET_NAME(arg1), SIMP);
	chain = GET_RECORD(arg1);
	arg2 = copy_heap(arg2);	//copy arg1 to heap area
	if (chain == NIL) {
	    if (!memq(arg1, key_list))
		key_list = cons(arg1, key_list);
	}

	SET_RECORD(arg1, bcons(arg2, chain));
	checkgbc();
	if (unify(arg3, makeint(GET_RECORD(arg1)), th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);

    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_recorded(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, chain, save1, save2;

    n = length(arglist);
    ind = makeind("recorded", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);

	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	arg1 = makeatom(GET_NAME(arg1), SIMP);
	chain = GET_RECORD(arg1);
	save1 = wp[th];
	save2 = sp[th];
	while (!nullp(chain)) {
	    if (unify(arg2, car(chain), th) == YES
		&& unify(arg3, makeint(chain), th) == YES) {
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
	    }
	    chain = cdr(chain);
	    wp[th] = save1;
	    unbind(save2, th);
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_nref(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, chain;

    n = length(arglist);
    ind = makeind("nref", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!valid_ref(get_int(arg1)))
	    exception(NOT_RECORD, ind, arg1, th);
	if (!wide_variable_p(arg1) && !integerp(arg1))
	    exception(NOT_INT, ind, arg2, th);

	chain = cdr(get_int(arg1));
	if (chain == NIL)
	    return (NO);
	if (unify(arg2, makeint(chain), th) == YES) {
	    if (prove_all(rest, sp[th], th) == YES)
		return (YES);
	    else
		return (NO);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_pref(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, chain;

    n = length(arglist);
    ind = makeind("pref", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!valid_ref(get_int(arg1)))
	    exception(NOT_RECORD, ind, arg1, th);
	if (!wide_variable_p(arg1) && !integerp(arg1))
	    exception(NOT_INT, ind, arg2, th);

	chain = GET_AUX(get_int(arg1));
	if (chain == NIL)
	    return (NO);
	if (unify(arg2, makeint(chain), th) == YES) {
	    if (prove_all(rest, sp[th], th) == YES)
		return (YES);
	    else
		return (NO);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_nth_ref(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, chain, i;

    n = length(arglist);
    ind = makeind("nth_ref", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!integerp(arg2))
	    exception(NOT_INT, ind, arg2, th);
	if (!wide_variable_p(arg3))
	    exception(NOT_VAR, ind, arg3, th);

	arg1 = makeatom(GET_NAME(arg1), SIMP);
	chain = GET_RECORD(arg1);
	i = get_int(arg2);
	if (chain == NIL)
	    return (NO);

	while (!nullp(chain)) {
	    if (i == 1)
		goto find;
	    chain = cdr(chain);
	    i--;
	}
	return (NO);

      find:
	if (unify(arg3, makeint(chain), th) == YES)
	    return (prove(NIL, sp[th], rest, th));
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_replace(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, chain;

    n = length(arglist);
    ind = makeind("replace", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!valid_ref(get_int(arg1)))
	    exception(NOT_RECORD, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);

	chain = get_int(arg1);
	arg2 = copy_heap(arg2);
	SET_CAR(chain, arg2);
	if (prove(NIL, sp[th], rest, th) == YES)
	    return (YES);
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


/* remove the cell of record from the chain of its key */
static int unlink_record(int addr)
{
    int list, key, chain, prev;

    for (list = key_list; !nullp(list); list = cdr(list)) {
	key = car(list);
	prev = NIL;
	for (chain = GET_RECORD(key); !nullp(chain); chain = cdr(chain)) {
	    if (chain == addr) {
		if (prev == NIL)
		    SET_RECORD(key, cdr(chain));
		else
		    SET_CDR(prev, cdr(chain));
		if (cdr(chain) != NIL)
		    SET_AUX(cdr(chain), prev);
		return (YES);
	    }
	    prev = chain;
	}
    }
    return (NO);
}

int b_erase(int arglist, int rest, int th)
{
    int n, ind, arg1, addr;

    n = length(arglist);
    ind = makeind("erase", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	arg1 = deref(arg1, th);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	if (!valid_ref(get_int(arg1)))
	    exception(NOT_RECORD, ind, arg1, th);

	addr = get_int(arg1);
	unlink_record(addr);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_eraseall(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("eraseall", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	arg1 = deref(arg1, th);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);

	arg1 = makeatom(GET_NAME(arg1), SIMP);
	SET_RECORD(arg1, NIL);
	if (prove_all(rest, sp[th], th) == YES)
	    return (YES);
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}



int b_removeh(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, arg3, save1, record_id, index, lis, prev, term;

    n = length(arglist);
    ind = makeind("removeh", n, th);
    if (n == 3) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	arg3 = caddr(arglist);
	if (wide_variable_p(arg1))
	    exception(INSTANTIATION_ERR, ind, arg1, th);
	if (!wide_variable_p(arg1) && !atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (wide_variable_p(arg2))
	    exception(INSTANTIATION_ERR, ind, arg2, th);
	if (!wide_variable_p(arg2) && !atomp(arg2))
	    exception(NOT_ATOM, ind, arg2, th);


	save1 = sp[th];
	record_id = GET_ARITY(arg1) - 1;	//id starts from 1
	if (record_id < 0) {
	    exception(NOT_RECORD, ind, arg1, th);
	    return (0);
	}
	index = hash(GET_NAME(arg2));
	lis = record_hash_table[index][record_id];
	prev = NIL;
	while (lis != NIL) {
	    term = car(lis);
	    if (car(term) != arg2)
		goto skip;

	    if (unify(arg3, cdr(term), th) == YES) {
		if (prev != NIL)
		    SET_CDR(prev, cdr(lis));	// delete unified term
		else
		    record_hash_table[index][record_id] = cdr(lis);
		// if term is first one of list, set hashtable cdr of lis
		if (prove_all(rest, sp[th], th) == YES)
		    return (YES);
		unbind(save1, th);
		lis = cdr(lis);	// prev is not changed
		continue;
	    }
	    unbind(save1, th);
	  skip:
	    prev = lis;
	    lis = cdr(lis);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_removeallh(int arglist, int rest, int th)
{
    int n, ind, arg1, record_id, i;

    n = length(arglist);
    ind = makeind("removeallh", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!atomp(arg1) || wide_variable_p(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	record_id = GET_ARITY(arg1) - 1;
	if (record_id < 0)	//no table
	    return (prove_all(rest, sp[th], th));
	for (i = 0; i < HASHTBSIZE; i++)
	    record_hash_table[i][record_id] = NIL;
	//as a result, removed term will be retrieve by GC
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_ref(int arglist, int rest, int th)
{
    int n, ind, arg1, list, key, num, chain;

    n = length(arglist);
    ind = makeind("ref", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);

	num = get_int(arg1);
	list = key_list;
	while (!nullp(list)) {
	    key = car(list);
	    list = cdr(list);
	    chain = GET_RECORD(key);
	    while (!nullp(chain)) {
		if (num == chain)
		    goto find;
		chain = cdr(chain);
	    }
	}
	return (NO);		//not find

      find:
	if (prove_all(rest, sp[th], th) == YES) {
	    return (YES);
	} else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_key(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, save1, save2, list, key, chain, arity,
	keyarity;

    n = length(arglist);
    ind = makeind("key", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	list = reverse(key_list);
	save1 = wp[th];
	save2 = sp[th];
	while (!nullp(list)) {
	    key = car(list);
	    list = cdr(list);
	    chain = GET_RECORD(key);
	    if (chain != NIL) {

		if (structurep(car(chain)))
		    arity = length(car(chain)) - 1;
		else
		    arity = 0;

		keyarity = list3(SLASH, key, makeint(arity));
		if (unify(arg1, keyarity, th) == YES) {
		    if (prove(NIL, sp[th], rest, th) == YES)
			return (YES);
		}
		wp[th] = save1;
		unbind(save2, th);
	    }
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    } else if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	if (!wide_variable_p(arg2))
	    exception(NOT_VAR, ind, arg2, th);

	save1 = wp[th];
	save2 = sp[th];
	arg1 = makeatom(GET_NAME(arg1), SIMP);
	chain = GET_RECORD(arg1);
	if (unify(arg2, makeint(chain), th) == YES) {
	    if (prove(NIL, sp[th], rest, th) == YES)
		return (YES);
	}
	wp[th] = save1;
	unbind(save2, th);
	return (NO);
    }

    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}
