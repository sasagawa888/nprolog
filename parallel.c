#include <string.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>
#include "npl.h"


/* distributed parallel */
int pred_to_str(int x)
{
    int res;

    memset(output_buffer, '\0', sizeof(output_buffer));
    dialog_flag = 1;
    print(x);
    printstr(".\n");
    dialog_flag = 0;
    res = makestr((char *) output_buffer);
    return (res);
}

int str_to_pred(int x)
{
    int res;

    dialog_flag = 1;
    memset(input_buffer, '\0', sizeof(input_buffer));
    strcpy(input_buffer, GET_NAME(x));
    read_string_term(0);
    res = variable_to_call(readparse(0));
    memset(input_buffer, 0, sizeof(input_buffer));
    dialog_flag = 0;
    return (res);
}

// under construction V_1 -> v_1
int convert_to_variant(int x, int th)
{
    char *substr, *var;
    int i, res;

    if (nullp(x))
	return (NIL);
    else if (narrow_variable_p(x)) {
	var = GET_NAME(x);
	if (var[2] == 'a')	// variable of main thread. see convert_to_variable
	    return (atoi(&var[3]));
	substr = &var[2];
	i = atoi(substr);
	i = i + cell_size;
	return (i);
    }
    if (!structurep(x)) {
	return (x);
    }
    res = wcons(convert_to_variant(car(x), th),
		convert_to_variant(cdr(x), th), th);
    SET_AUX(res, GET_AUX(x));
    return (res);
}

// under construction v_1 -> V_1
int convert_to_variable(int x, int th)
{
    char str[256];
    int res;

    if (nullp(x))
	return (NIL);
    else if (IS_ALPHA(x)) {
	if (th == 0)
	    sprintf(str, "V_%d", x - cell_size);
	else			// each worker has its own variable
	    sprintf(str, "V_%d_%d", x - cell_size, th);
	return (makevar(str));
    } else if (th != 0 && variablep(x)) {
	sprintf(str, "V_a%d_%d", x, th);
	return (makevar(str));
    } else if (!structurep(x)) {
	return (x);
    } else {
	res = wcons(convert_to_variable(car(x), th),
		    convert_to_variable(cdr(x), th), th);
	SET_AUX(res, GET_AUX(x));
	return (res);
    }
}

void init_parent(void)
{

    // create socket
    parent_sockfd[0] = socket(AF_INET, SOCK_STREAM, 0);
    if (parent_sockfd[0] < 0) {
	perror("N-Prolog init parent");
	exit(EXIT_FAILURE);
    }
    // restart is possible even if old connection is in TIME_WAIT
    int on = 1;
    setsockopt(parent_sockfd[0], SOL_SOCKET, SO_REUSEADDR, &on,
	       sizeof(on));
    signal(SIGPIPE, SIG_IGN);

    // initialize parent_addr
    memset((char *) &parent_addr, 0, sizeof(parent_addr));
    parent_addr.sin_family = AF_INET;
    parent_addr.sin_addr.s_addr = INADDR_ANY;
    parent_addr.sin_port = htons(PORT);

    // bind socket
    if (bind
	(parent_sockfd[0], (struct sockaddr *) &parent_addr,
	 sizeof(parent_addr)) < 0) {
	perror("N-Prolog init parent");
	exit(EXIT_FAILURE);
    }

}

void init_child(int n, int x)
{

    // create socket
    child_sockfd[n] = socket(AF_INET, SOCK_STREAM, 0);
    if (child_sockfd[n] < 0) {
	exception(SYSTEM_ERR, makestr("dp_create"), makeint(n), 0);
    }
    // initialize child_addr
    memset((char *) &child_addr[n], 0, sizeof(child_addr[n]));
    child_addr[n].sin_family = AF_INET;
    child_addr[n].sin_port = htons(PORT);

    if (inet_pton(AF_INET, GET_NAME(x), &child_addr[n].sin_addr) <= 0) {
	close(child_sockfd[n]);
	exception(SYSTEM_ERR, makestr("dp_create"), x, 0);
    }
    signal(SIGPIPE, SIG_IGN);


    if (connect
	(child_sockfd[n], (struct sockaddr *) &child_addr[n],
	 sizeof(child_addr[n])) < 0) {
	close(child_sockfd[n]);
	exception(SYSTEM_ERR, makestr("dp_create"), makeint(n), 0);
    }

}


int receive_from_parent(void)
{
    return (makestr(child_buffer));
}

void send_to_parent(int x)
{
    int n, i;

    // send message to parent
    memset(output_buffer, 0, sizeof(output_buffer));
    strcpy(output_buffer, GET_NAME(x));
    i = strlen(output_buffer);
    output_buffer[i] = 0x16;
    output_buffer[i + 1] = 0;
    n = write(parent_sockfd[1], output_buffer, i + 1);
    memset(output_buffer, 0, sizeof(output_buffer));
    if (n < 0) {
	exception(SYSTEM_ERR, makestr("send to parent"), x, 0);
    }

}

void send_to_parent_buffer(void)
{
    int n, i;

    i = strlen(output_buffer);
    output_buffer[i] = 0x16;
    output_buffer[i + 1] = 0;
    n = write(parent_sockfd[1], output_buffer, i + 1);
    if (n < 0) {
	exception(SYSTEM_ERR, makestr("send to parent buffer"), NIL, 0);
    }
}

void send_to_parent_control(int code)
{
    int n;

    memset(output_buffer, 0, sizeof(output_buffer));
    output_buffer[0] = code;
    output_buffer[1] = 0x16;
    output_buffer[2] = 0;
    n = write(parent_sockfd[1], output_buffer, 2);
    if (n < 0) {
	exception(SYSTEM_ERR, makestr("send to parent code"), NIL, 0);
    }
}


void send_to_child(int n, int x)
{
    int m, i;

    memset(output_buffer, 0, sizeof(output_buffer));
    strcpy(output_buffer, GET_NAME(x));
    i = strlen(output_buffer);
    output_buffer[i] = 0x16;
    m = write(child_sockfd[n], output_buffer, strlen(output_buffer));
    memset(output_buffer, 0, sizeof(output_buffer));
    if (m < 0) {
	exception(SYSTEM_ERR, makestr("send to child"), NIL, 0);
    }
}


void send_to_child_without_0x16(int n, int x)
{
    int m, i;

    memset(output_buffer, 0, sizeof(output_buffer));
    strcpy(output_buffer, GET_NAME(x));
    i = strlen(output_buffer);
    output_buffer[i] = '\n';
    m = write(child_sockfd[n], output_buffer, strlen(output_buffer));
    memset(output_buffer, 0, sizeof(output_buffer));
    if (m < 0) {
	exception(SYSTEM_ERR, makestr("send to child"), NIL, 0);
    }
}


// send one control code
void send_to_child_control(int n, int code)
{
    int m;

    memset(output_buffer, 0, sizeof(output_buffer));
    output_buffer[0] = code;
    output_buffer[1] = 0x16;
    m = write(child_sockfd[n], output_buffer, 2);
    if (m < 0) {
	exception(SYSTEM_ERR, makestr("send to child buffer"), NIL, 0);
    }
}

void send_to_child_control_without_0x16(int n, int code)
{
    int m;

    memset(output_buffer, 0, sizeof(output_buffer));
    output_buffer[0] = code;
    m = write(child_sockfd[n], output_buffer, 1);
    if (m < 0) {
	exception(SYSTEM_ERR, makestr("send to child buffer"), NIL, 0);
    }
}


int receive_from_child(int n)
{
    return (makestr(parent_buffer[n]));
}


/* wait until parent_buffer[n] has the reply of child n */
static void wait_reply(int n)
{
    while (*(volatile char *) &parent_buffer[n][0] == 0)
	usleep(1000);
}

int b_dp_create(int arglist, int rest, int th)
{
    int n, ind, arg1, i, pred;

    n = length(arglist);
    ind = makeind("dp_create", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (!listp(arg1))
	    exception(NOT_LIST, ind, arg1, th);
	if (length(arg1) > PARASIZE)
	    exception(RESOURCE_ERR, ind, arg1, th);

	parent_flag = 1;
	child_num = 0;
	while (!nullp(arg1)) {
	    if (!atomp(car(arg1)))
		exception(NOT_ATOM, ind, arg1, th);

	    init_child(child_num, car(arg1));
	    arg1 = cdr(arg1);
	    child_num++;
	}
	init_preceiver(child_num);

	for (i = 0; i < child_num; i++) {
	    pred = list2(makeatom("dp_setid", SYS), makeint(i));
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	    send_to_child(i, pred_to_str(pred));
	}
	// wait replies of dp_setid. if not, next dp_prove takes them.
	for (i = 0; i < child_num; i++)
	    wait_reply(i);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dp_setid(int arglist, int rest, int th)
{
    int n, arg1, ind;

    n = length(arglist);
    ind = makeind("dp_setid", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	child_id = GET_INT(arg1);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dp_senderr(int arglist, int rest, int th)
{
    int n, arg1, ind;

    n = length(arglist);
    ind = makeind("dp_senderr", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	printf("occured an error in child %d\n", GET_INT(arg1));
	fflush(stdout);
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


// close all distributed child 
int b_dp_close(int arglist, int rest, int th)
{
    int n, ind, i, exp;

    n = length(arglist);
    ind = makeind("dp_close", n, th);
    if (n == 0) {

	if (parent_flag) {
	    exp = makeatom("dp_close", SYS);
	    for (i = 0; i < child_num; i++) {
		send_to_child(i, pred_to_str(exp));
	    }
	}



	if (child_flag) {
	    printf("N-Prolog exit network mode.\n");
	    longjmp(buf, 2);
	}

	// receivers end when children close the connections
	if (parent_flag)
	    for (i = 0; i < child_num; i++)
		pthread_join(preceiver_thread[i], NULL);
	child_num = 0;
	parent_flag = 0;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, 0);
    return (NO);

}

// close all distributed child and shutdown 
int b_dp_halt(int arglist, int rest, int th)
{
    int n, ind, i, exp;

    n = length(arglist);
    ind = makeind("dp_halt", n, th);
    if (n == 0) {

	if (parent_flag) {
	    exp = makeatom("dp_halt", SYS);
	    for (i = 0; i < child_num; i++) {
		send_to_child(i, pred_to_str(exp));
	    }
	}


	if (child_flag) {
	    printf("N-Prolog exit network mode.\n");
	    receiver_exit_flag = 1;
	    shutdown_flag = 1;
	    longjmp(buf, 2);
	}

	child_num = 0;
	parent_flag = 0;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, 0);
    return (NO);

}



int b_dp_prove(int arglist, int rest, int th)
{
    int n, ind, arg1, arg2, res, i;

    n = length(arglist);
    ind = makeind("dp_prove", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	arg2 = cadr(arglist);
	if (GET_INT(arg1) >= child_num || GET_INT(arg1) < 0)
	    exception(RESOURCE_ERR, ind, arg1, th);
	if (!callablep(arg2))
	    exception(NOT_CALLABLE, ind, arg2, th);

	i = GET_INT(arg1);
	memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	send_to_child(GET_INT(arg1), pred_to_str(arg2));
	while (parent_buffer[i][0] == 0) {
	    usleep(1000);
	    if (ctrl_c_flag == 1) {
		send_to_child_control(GET_INT(arg1), 0x11);
		wait_reply(i);
		printf("ctrl+C\n");
		longjmp(buf, 1);
	    }
	}
	res = convert_to_variant(str_to_pred(receive_from_child(i)), th);

	if (prove_all(res, sp[th], th) == YES)
	    return (prove_all(rest, sp[th], th));
	else
	    return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int all_received(int *result, int size)
{
    for (int i = 0; i < size; i++) {
	if (result[i] == 0)
	    return 0;
    }
    return 1;
}

// parent Prolog
int b_dp_transfer(int arglist, int rest, int th)
{
    int n, ind, arg1, i, m, result[PARASIZE];
    FILE *file;

    n = length(arglist);
    ind = makeind("dp_transfer", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);

	file = fopen(GET_NAME(arg1), "r");
	if (!file) {
	    exception(CANT_OPEN, ind, arg1, th);
	}

	for (i = 0; i < child_num; i++) {
	    result[i] = 0;
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	}

	for (i = 0; i < child_num; i++) {
	    send_to_child_control_without_0x16(i, 0x15);
	    send_to_child_without_0x16(i, arg1);

	    int bytes_read;
	    while ((bytes_read =
		    fread(transfer, sizeof(char), sizeof(transfer),
			  file)) > 0) {
		m = write(child_sockfd[i], transfer, bytes_read);
		if (m < 0) {
		    exception(SYSTEM_ERR, makestr("dp_transfer"), NIL, th);
		}
	    }
	    send_to_child_control(i, 0x16);
	    fseek(file, 0, SEEK_SET);
	}
	fclose(file);
	while (!all_received(result, child_num)) {
	    for (i = 0; i < child_num; i++) {
		if (parent_buffer[i][0] != 0 && result[i] == 0) {
		    result[i] = 1;
		}
	    }
	    usleep(1000);
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dp_consult(int arglist, int rest, int th)
{
    int n, ind, arg1, pred1, pred2, i, result[PARASIZE];

    n = length(arglist);
    ind = makeind("dp_consult", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);

	pred1 = list2(makeatom("consult", SYS), arg1);
	prove_all(pred1, sp[th], th);
	for (i = 0; i < child_num; i++) {
	    result[i] = 0;
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	}
	if (parent_flag) {
	    pred2 = list2(makeatom("dp_consult", SYS), arg1);
	    for (i = 0; i < child_num; i++) {
		send_to_child(i, pred_to_str(pred2));
	    }
	    while (!all_received(result, child_num)) {
		for (i = 0; i < child_num; i++) {
		    if (parent_buffer[i][0] != 0 && result[i] == 0) {
			result[i] = 1;
		    }
		}
		usleep(1000);
	    }
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_dp_reconsult(int arglist, int rest, int th)
{
    int n, ind, arg1, pred1, pred2, i, result[PARASIZE];

    n = length(arglist);
    ind = makeind("dp_reconsult", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);

	pred1 = list2(makeatom("reconsult", SYS), arg1);
	prove_all(pred1, sp[th], th);
	for (i = 0; i < child_num; i++) {
	    result[i] = 0;
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	}
	if (parent_flag) {
	    pred2 = list2(makeatom("dp_reconsult", SYS), arg1);
	    for (i = 0; i < child_num; i++) {
		send_to_child(i, pred_to_str(pred2));
	    }
	    while (!all_received(result, child_num)) {
		for (i = 0; i < child_num; i++) {
		    if (parent_buffer[i][0] != 0 && result[i] == 0) {
			result[i] = 1;
		    }
		}
		usleep(1000);
	    }
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_dp_compile(int arglist, int rest, int th)
{
    int n, ind, arg1, pred1, pred2, i, result[PARASIZE];

    n = length(arglist);
    ind = makeind("dp_compile", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	if (!atomp(arg1))
	    exception(NOT_ATOM, ind, arg1, th);
	arg1 = makeatom(prolog_file_name(GET_NAME(arg1)), SIMP);

	pred1 = list2(makeatom("compile_file", PRED), arg1);
	prove_all(pred1, sp[th], th);
	for (i = 0; i < child_num; i++) {
	    result[i] = 0;
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	}
	if (parent_flag) {
	    pred2 =
		list3(AND,
		      list2(makeatom("use_module", SYS),
			    makeconst("compiler")),
		      list2(makeatom("compile_file", PRED), arg1));
	    for (i = 0; i < child_num; i++) {
		send_to_child(i, pred_to_str(pred2));
	    }
	    while (!all_received(result, child_num)) {
		for (i = 0; i < child_num; i++) {
		    if (parent_buffer[i][0] != 0 && result[i] == 0) {
			result[i] = 1;
		    }
		}
		usleep(1000);
	    }
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_dp_and(int arglist, int rest, int th)
{
    int n, ind, arg1, m, i, j, pred, res, result[PARASIZE];

    n = length(arglist);
    ind = makeind("dp_and", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	m = length(arg1);
	if (m > child_num)
	    exception(RESOURCE_ERR, ind, makestr("child_num"), th);

	for (i = 0; i < m; i++) {
	    result[i] = 0;
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	}

	i = 0;
	while (!nullp(arg1)) {
	    pred = deref(car(arg1), th);
	    send_to_child(i, pred_to_str(pred));
	    arg1 = cdr(arg1);
	    i++;
	}


	while (!all_received(result, m)) {
	    if (ctrl_c_flag == 1) {
		for (i = 0; i < m; i++) {
		    if (result[i] == 0)
			send_to_child_control(i, 0x11);
		}
		for (i = 0; i < m; i++)
		    wait_reply(i);
		printf("ctrl+C\n");
		ctrl_c_flag = 0;
		longjmp(buf, 1);
	    }
	    for (i = 0; i < m; i++) {
		if (parent_buffer[i][0] != 0 && result[i] == 0) {
		    result[i] = 1;
		    res =
			convert_to_variant(str_to_pred
					   (receive_from_child(i)), th);
		    if (prove_all(res, sp[th], th) == NO) {
			for (j = 0; j < m; j++) {
			    if (result[j] == 0) {
				send_to_child_control(j, 0x11);	// stop signal
			    }
			}
			while (!all_received(result, m)) {
			    for (i = 0; i < m; i++) {
				if (parent_buffer[i][0] != 0
				    && result[i] == 0) {
				    result[i] = 1;
				}
			    }
			    usleep(1000);
			}
			return (NO);
		    }
		}
	    }
	    usleep(1000);
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dp_or(int arglist, int rest, int th)
{
    int n, ind, arg1, m, i, j, pred, res, result[PARASIZE];

    n = length(arglist);
    ind = makeind("dp_or", n, th);
    if (n == 1) {
	arg1 = car(arglist);
	m = length(arg1);
	if (m > child_num)
	    exception(RESOURCE_ERR, ind, makestr("child_num"), th);

	for (i = 0; i < m; i++) {
	    result[i] = 0;
	    memset(parent_buffer[i], 0, sizeof(parent_buffer[i]));
	}

	i = 0;
	while (!nullp(arg1)) {
	    pred = deref(car(arg1), th);
	    send_to_child(i, pred_to_str(pred));
	    arg1 = cdr(arg1);
	    i++;
	}


	while (!all_received(result, m)) {
	    if (ctrl_c_flag == 1) {
		for (i = 0; i < m; i++) {
		    if (result[i] == 0)
			send_to_child_control(i, 0x11);
		}
		for (i = 0; i < m; i++)
		    wait_reply(i);
		printf("ctrl+C\n");
		ctrl_c_flag = 0;
		longjmp(buf, 1);
	    }
	    for (i = 0; i < m; i++) {
		if (parent_buffer[i][0] != 0 && result[i] == 0) {
		    result[i] = 1;
		    res =
			convert_to_variant(str_to_pred
					   (receive_from_child(i)), th);
		    if (prove_all(res, sp[th], th) == YES) {
			for (j = 0; j < m; j++) {
			    if (result[j] == 0) {
				send_to_child_control(j, 0x11);	// stop signal
			    }
			}
			while (!all_received(result, m)) {
			    for (i = 0; i < m; i++) {
				if (parent_buffer[i][0] != 0
				    && result[i] == 0) {
				    result[i] = 1;
				}
			    }
			    usleep(1000);
			}
			return (prove_all(rest, sp[th], th));
		    }
		}
	    }
	    usleep(1000);
	}
	return (NO);
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dp_countup(int arglist, int rest, int th)
{
    int n, ind, arg1;

    n = length(arglist);
    ind = makeind("dp_countup", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	proof[th] = proof[th] + GET_INT(arg1);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_dp_trace(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("dp_trace", n, th);
    if (n == 0) {

	dp_trace = 1;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_dp_notrace(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("dp_notrace", n, th);
    if (n == 0) {

	dp_trace = 0;
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


// multi thread parallel functions 
static int mt_id[THREADSIZE];	// worker number 
static int mt_request[THREADSIZE];	// 1 = goal is waiting in para_input
static int mt_worker[THREADSIZE];	// worker number of n-th goal

int eval_para(int arg)
{
    int num, i;

    pthread_mutex_lock(&mutex);
    while (mt_queue_pt == 0)
	pthread_cond_wait(&mt_cond_queue, &mutex);
    num = mt_queue[0];
    mt_queue_pt--;
    for (i = 0; i < mt_queue_pt; i++) {
	mt_queue[i] = mt_queue[i + 1];
    }
    pthread_mutex_unlock(&mutex);

    arg = copy_work(convert_to_variable(arg, num), num);

    pthread_mutex_lock(&mutex);
    para_input[num] = arg;
    para_output[num] = NIL;
    mt_stop[num] = 0;
    mt_request[num] = 1;
    active_thread++;
    pthread_cond_signal(&mt_cond_para[num]);
    pthread_mutex_unlock(&mutex);

    return (num);
}

int query_thread(int x, int th)
{
    variables[th] = listreverse(unique(varslist(x)));
    return (prove_all(addask(x, th), sp[th], th));
}

void *parallel(void *arg)
{
    int num = *(int *) arg;

    init_stack_limit(num);
    while (1) {
	pthread_mutex_lock(&mutex);
	while (!mt_request[num] && !parallel_exit_flag)
	    pthread_cond_wait(&mt_cond_para[num], &mutex);
	if (!mt_request[num]) {
	    pthread_mutex_unlock(&mutex);
	    break;
	}
	mt_request[num] = 0;
	pthread_mutex_unlock(&mutex);

	int res;
	int ret = setjmp(buf3);
	stack_limit = stack_limit_save;
	wp_margin = WPMARGIN;
	if (ret == 0) {
	    nest = 0;
	    cp[num] = 0;
	    res = query_thread(para_input[num], num);
	    if (res != YES)
		res = NO;
	} else if (ret == 1)
	    res = -1;		// error
	else
	    res = NO;		// stopped by mt_stop

	pthread_mutex_lock(&mutex);
	para_output[num] = res;
	mt_queue[mt_queue_pt] = num;
	mt_queue_pt++;
	active_thread--;
	pthread_cond_signal(&mt_cond_queue);
	pthread_cond_signal(&mt_cond_main);
	pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

void init_para(void)
{
    int i;

    // mt_queue[1,2,3,4,...] worker thread number 
    // mt_para_thread[1] has worker-number 1
    // mt_para_thread[2] has worker-number 2 ... 
    //
    parallel_exit_flag = 0;
    active_thread = 0;
    for (i = 0; i < mt_queue_num; i++) {
	mt_queue[i] = i + 1;
	mt_id[i] = i + 1;
	mt_request[i + 1] = 0;
    }
    mt_queue_pt = mt_queue_num;

    for (i = 0; i < mt_queue_num; i++) {
	pthread_attr_init(&mt_para_attr[i + 1]);
	pthread_attr_setstacksize(&mt_para_attr[i + 1], PARASTACK);
	if (pthread_create
	    (&mt_para_thread[i + 1], &mt_para_attr[i + 1], parallel,
	     &mt_id[i]) != 0) {
	    perror("N-Prolog pthread_create");
	    exit(EXIT_FAILURE);
	}
	pthread_attr_destroy(&mt_para_attr[i + 1]);
    }
}


void exit_para(void)
{
    int i;

    pthread_mutex_lock(&mutex);
    parallel_exit_flag = 1;
    for (i = 1; i <= mt_queue_num; i++)
	pthread_cond_signal(&mt_cond_para[i]);
    pthread_mutex_unlock(&mutex);
    for (i = 1; i <= mt_queue_num; i++)
	pthread_join(mt_para_thread[i], NULL);
}


int b_mt_create(int arglist, int rest, int th)
{
    int n, ind, arg1, i, m;

    n = length(arglist);
    ind = makeind("mt_create", n, th);
    if (n == 1) {
	arg1 = car(arglist);

	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	// thread 0 is main, so that the number of workers is THREADSIZE-1
	if (GET_INT(arg1) < 1 || GET_INT(arg1) >= THREADSIZE)
	    exception(RESOURCE_ERR, ind, makestr("thread_size"), th);

	if (thread_flag)
	    return (prove_all(rest, sp[th], th));

	mt_queue_num = GET_INT(arg1);
	thread_num = mt_queue_num;
	thread_flag = 1;
	m = thread_num + 1;
	for (i = 0; i < m; i++) {
	    wp_min[i] = HEAPSIZE + 1 + (cell_size - HEAPSIZE) / m * i;
	    wp_max[i] = wp_min[i] + (cell_size - HEAPSIZE) / m;
	    if (i > 0)
		wp[i] = wp_min[i];
	}
	init_para();
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_mt_close(int arglist, int rest, int th)
{
    int n, ind;
    n = length(arglist);
    ind = makeind("mt_close", n, th);
    if (n == 0) {

	if (thread_flag) {
	    exit_para();
	    thread_flag = 0;
	    mt_queue_num = 0;
	    thread_num = 0;
	    wp_max[0] = cell_size;
	}
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

/* bring the bindings of worker num to main thread */
static int mt_unify(int num)
{
    int vars, var, val, lst;

    lst = NIL;
    for (vars = variables[num]; !nullp(vars); vars = cdr(vars)) {
	var = car(vars);
	val = deref(var, num);
	if (variablep(var) && val != var)
	    lst =
		wcons(wcons(convert_to_variant(var, 0),
			    convert_to_variant(copy_work(val, 0), 0), 0),
		      lst, 0);
    }
    unbind(0, num);
    for (; !nullp(lst); lst = cdr(lst))
	if (unify(car(car(lst)), cdr(car(lst)), 0) != YES)
	    return (NO);
    return (YES);
}

/* prove goals in parallel. 
 * return NO if one of the results is NO (and_flag == 1),
 * return YES if one of the results is YES (and_flag == 0).
 */
static int mt_prove_goals(int goals, int and_flag, int ind, int th)
{
    int i, j, m, num, decided, error, res, save;

    if ((!nullp(goals) && !listp(goals)) || length(goals) < 0)
	exception(NOT_LIST, ind, goals, th);
    save = sp[th];
    if (th != 0) {		// nested call in worker is sequential
	for (; !nullp(goals); goals = cdr(goals)) {
	    res = prove_all(car(goals), sp[th], th);
	    if (and_flag && res != YES) {
		unbind(save, th);
		return (NO);
	    } else if (!and_flag && res == YES)
		return (YES);
	}
	return (and_flag ? YES : NO);
    }
    m = length(goals);
    if (m > mt_queue_num)
	exception(RESOURCE_ERR, ind, makestr("mt_queue_num"), th);

    for (i = 0; i < m; i++) {
	mt_worker[i] = eval_para(car(goals));
	goals = cdr(goals);
    }

    // receive result from each thread
    pthread_mutex_lock(&mutex);
    while (active_thread > 0) {
	pthread_cond_wait(&mt_cond_main, &mutex);
	decided = 0;
	for (i = 0; i < m; i++)
	    if (para_output[mt_worker[i]] == (and_flag ? NO : YES)
		|| para_output[mt_worker[i]] == -1)
		decided = 1;
	if (decided)
	    for (i = 0; i < m; i++)
		if (para_output[mt_worker[i]] == NIL)
		    mt_stop[mt_worker[i]] = 1;
    }
    pthread_mutex_unlock(&mutex);

    res = (and_flag ? YES : NO);
    error = 0;
    for (i = 0; i < m; i++) {
	num = mt_worker[i];
	proof[0] += proof[num];
	proof[num] = 0;
	j = para_output[num];
	if (j == -1)
	    error = 1;
	if (and_flag && j != YES)
	    res = NO;
	if (j == YES && (and_flag ? res == YES : res == NO))
	    res = mt_unify(num);
	else
	    unbind(0, num);
	ac[num] = cell_size + 1;
	wp[num] = wp_min[num];
    }
    if (error && (and_flag || res == NO))
	longjmp(buf, 1);
    if (res == NO)
	unbind(save, 0);
    return (res);
}

int b_mt_and(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("mt_and", n, th);
    if (n == 1) {
	if (mt_prove_goals(car(arglist), 1, ind, th) == NO)
	    return (NO);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

int b_mt_or(int arglist, int rest, int th)
{
    int n, ind;

    n = length(arglist);
    ind = makeind("mt_or", n, th);
    if (n == 1) {
	if (mt_prove_goals(car(arglist), 0, ind, th) == NO)
	    return (NO);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}


int b_mt_prove(int arglist, int rest, int th)
{
    int n, ind, arg1, i;

    n = length(arglist);
    ind = makeind("mt_prove", n, th);
    if (n == 2) {
	arg1 = car(arglist);
	if (!integerp(arg1))
	    exception(NOT_INT, ind, arg1, th);
	i = GET_INT(arg1);
	if (i < 1 || i > mt_queue_num)
	    exception(RESOURCE_ERR, ind, arg1, th);

	// rotate the queue so that worker i is used
	pthread_mutex_lock(&mutex);
	while (mt_queue[0] != i) {
	    int j, top = mt_queue[0];
	    for (j = 0; j < mt_queue_pt - 1; j++)
		mt_queue[j] = mt_queue[j + 1];
	    mt_queue[mt_queue_pt - 1] = top;
	}
	pthread_mutex_unlock(&mutex);
	if (mt_prove_goals(wlistcons(cadr(arglist), NIL, th), 1, ind, th)
	    == NO)
	    return (NO);
	return (prove_all(rest, sp[th], th));
    }
    exception(ARITY_ERR, ind, arglist, th);
    return (NO);
}

void print_ascii(char *str)
{
    int i;
    for (i = 0; i < strlen(str); i++) {
	printf("0x%02X ", (unsigned char) str[i]);
    }
    printf("\n");
}


/* TCP/IP is a byte stream. one read may have a part of message or some
 * messages. dp_read_message returns one message which ended with 0x16.
 */
typedef struct {
    char buf[4096];
    int pos;
    int len;
} dp_stream;

static char *dp_read_message(int fd, dp_stream * st)
{
    size_t size = BUFSIZE, len = 0;
    char *msg = malloc(size), *temp;
    char c;

    while (msg != NULL) {
	if (st->pos >= st->len) {
	    do {
		st->len = read(fd, st->buf, sizeof(st->buf));
	    } while (st->len < 0 && errno == EINTR);
	    st->pos = 0;
	    if (st->len <= 0)
		break;		// closed
	}
	c = st->buf[st->pos++];
	if (c == 0x16) {
	    if (len == 0)
		continue;
	    msg[len] = 0;
	    return (msg);
	}
	msg[len++] = c;
	if (len >= size) {
	    size *= 2;
	    temp = realloc(msg, size);
	    if (temp == NULL)
		break;
	    msg = temp;
	}
    }
    free(msg);
    return (NULL);
}

// Thread for parent receiver
void *preceiver(void *arg)
{
    int n;
    char *msg, end[64];
    dp_stream *st = calloc(1, sizeof(dp_stream));

    n = *(int *) arg;
    free(arg);

    while (st != NULL && (msg = dp_read_message(child_sockfd[n], st)) != NULL) {
	if (strlen(msg) >= BUFSIZE)
	    strcpy(msg, "fail.\n");
	if (dp_trace) {
	    printf("From child %d: %s", n, msg);
	    fflush(stdout);
	}
	// main thread is waiting for the first character
	strcpy(parent_buffer[n] + 1, msg + 1);
	__sync_synchronize();
	parent_buffer[n][0] = msg[0];
	free(msg);
    }

    // connection is closed. main thread must not wait for ever
    close(child_sockfd[n]);
    if (parent_buffer[n][0] == 0) {
	sprintf(end, "dp_senderr(%d).\n", n);
	strcpy(parent_buffer[n] + 1, end + 1);
	__sync_synchronize();
	parent_buffer[n][0] = end[0];
    }
    free(st);
    return (NULL);
}

/* save file sent by dp_transfer. msg is 0x15 filename \n data */
static int dp_save_file(char *msg)
{
    char *data;
    FILE *file;

    data = strchr(msg, '\n');
    if (data == NULL)
	return (0);
    *data = 0;
    data++;
    file = fopen(msg + 1, "w");
    if (!file) {
	printf("dp_transfer can't open %s\n", msg + 1);
	fflush(stdout);
	return (0);
    }
    fwrite(data, sizeof(char), strlen(data), file);
    fclose(file);
    printf("dp_transfer\n");
    fflush(stdout);
    return (1);
}

// Thread for child receiver
void *creceiver(void *arg)
{
    char *msg;
    dp_stream *st = calloc(1, sizeof(dp_stream));

    if (!connect_flag) {
	//wait conneting
	listen(parent_sockfd[0], 5);
	parent_len = sizeof(parent_addr);
	connect_flag = 1;

	// connection from parent
	parent_sockfd[1] =
	    accept(parent_sockfd[0], (struct sockaddr *) &parent_addr,
		   &parent_len);
	if (parent_sockfd[1] < 0) {
	    perror("N-Prolog accept");
	    exit(EXIT_FAILURE);
	}
    }

    while (st != NULL && (msg = dp_read_message(parent_sockfd[1], st)) != NULL) {
	if (msg[0] == 0x11) {	// stop the current goal
	    pthread_mutex_lock(&mutex2);
	    if (child_busy) {
		child_stop = 1;
		ctrl_c_flag = 1;
	    }
	    pthread_mutex_unlock(&mutex2);
	    free(msg);
	    continue;
	}
	if (msg[0] == 0x15)	// dp_transfer
	    strcpy(msg, dp_save_file(msg) ? "true.\n" : "fail.\n");
	else if (strlen(msg) >= BUFSIZE)
	    strcpy(msg, "fail.\n");

	pthread_mutex_lock(&mutex2);
	while (child_buffer_ready) {
	    pthread_mutex_unlock(&mutex2);
	    usleep(1000);
	    pthread_mutex_lock(&mutex2);
	}
	strcpy(child_buffer, msg);
	child_buffer_ready = 1;
	child_busy = 1;
	child_stop = 0;
	pthread_cond_signal(&md_cond);
	pthread_mutex_unlock(&mutex2);
	free(msg);
    }
    free(st);
    return (NULL);
}


void init_preceiver(int n)
{
    int i;
    // create parent receiver thread 
    for (i = 0; i < n; i++) {
	int *arg = malloc(sizeof(int));
	*arg = i;
	pthread_create(&preceiver_thread[i], NULL, preceiver, arg);
    }

}

void init_creceiver(void)
{
    // create child receiver thread 
    pthread_create(&creceiver_thread, NULL, creceiver, NULL);

}
