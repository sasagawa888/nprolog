/* N-Prolog
written by kenichi sasagawa 2016/8~
*/

#include <string.h>
#include <ctype.h>
#include <math.h>
#include <signal.h>
#ifndef __APPLE__
#include <stdio_ext.h>
#endif
#include <stdlib.h>
#include <getopt.h>
#include <float.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/resource.h>
#include "npl.h"

static int complex_body_p(int x);
static int convert_cut(int x, int id, int top, int th);
static int new_cut_id(int th);

//global vers
int proof[THREADSIZE];
__thread int nest = 0;
__thread char *stack_limit = NULL;	// limit of C stack
__thread char *stack_limit_save = NULL;
__thread int wp_margin = WPMARGIN;	// margin of working area for error
__thread int stack_th = 0;	// thread number for stack_over
int cell_hash_table[HASHTBSIZE];
int variant[VARIANTSIZE][THREADSIZE];
int bigcell[BIGSIZE];
int stack[STACKSIZE][THREADSIZE];
int record_hash_table[HASHTBSIZE][RECORDMAX];	// for hash record database 
int record_pt = 1;		// current index of record database
int counter[31];		// counter str_set,str_dec ... 
int catch_data[CTRLSTK][4][THREADSIZE];	//catch tag,sp,wp,ac
char transfer[BUFSIZE];		// buffer for dp_transfer
token stok = { GO, OTHER };

jmp_buf catch_buf[CTRLSTK][THREADSIZE];	// catch jump buffer
jmp_buf buf;			// for REPL halt and error handling.
jmp_buf buf1;			// for n_error/2 error check.
jmp_buf buf2;			// for break/0 end_of_file/0 exit break
__thread jmp_buf buf3;		// for multi-threaded error handling.
int variables[THREADSIZE];
int variables_save[THREADSIZE];
int end_of_file_answer = NIL;
int end_of_file_rest = NIL;
int predicates = NIL;
int builtins = NIL;
int spy_list = NIL;
int reconsult_list = NIL;
int execute_list = NIL;
int dynamic_list = NIL;
int op_list = NIL;
int op_list_init = NIL;	// initial op_list for reset_op/0
int key_list = NIL;
int error_code = 0;
int eval_context;
int bag_list;
int nonfree_list;
int cut_id[THREADSIZE];		//number of clause which has cut in disjunction
int cut_pending[THREADSIZE];	//0= normal, N= back to the clause of number N
int reading_flag = 0;		//1 = REPL is reading query
int left_margin = 4;		//for read_line 
int break_nest = 0;		//for debugger b command
int leap_point = NIL;		//for debugger l command
int port;			//for debugger
int line;			//for error, display line of error point
int column;			//for error, display column of error point
int cursor_color;		//for ansi_sgr
int cursor_style;		//for ansi_sgr
int cursor_row_store = -1;	//for ansi_sgr -1=undefined,0~=defined
int cursor_col_store = -1;	//for ansi_sgr
int cursor_color_store = -1;	//for ansi_sgr
int cursor_style_store = -1;	//for ansi_sgr
double timer;			// for timer_microseconds/1

//error_handler
int instantiation_tag;
int uninstantiation_tag;
int type_tag;
int domain_tag;
int exsistence_tag;
int permisson_tag;
int context_tag;
int syntax_tag;
int evaluation_tag;
int representation_tag;
int consistency_tag;
int resource_tag;
int system_tag;


//------pointer----
int hp;				//heap pointer
int sp[THREADSIZE];		//stack pointer
int fc;				//free counter
int ac[THREADSIZE];		//alpha conversion variable count
int wp[THREADSIZE];		//working pointer
int gc;				//invoked GC count
int wp_min[THREADSIZE];		// start wp point in each thread
int wp_max[THREADSIZE];		// end wp point in each thread
int cp[THREADSIZE];		// catch pointer

// bignum pointer
int big_pt0 = 0;		// pointer of temporaly bignum
int big_pt1 = BIGNUM_PARMA;	// pointer of parmanent bignum

//flag
int repl_flag = 1;		//for editable REPL read_line 1=on, 0=off
int trace_flag = FULL;		//for debugger
int open_flag = 0;		//for error 0=not int reading file, 1=in reading file 
int gbc_flag = 0;		// 0=not display massage 1=display message
int simp_flag = 1;		//for bignum 1=if bignum become more simple, simplify, 0=not
int assert_flag = 0;		// 0=asserta, 1=assertz
int debug_flag = OFF;		// 0=normal mode, 1=debug mode
int fskip_flag = OFF;		// for debugger f command
int qskip_flag = OFF;		// for debugger q command
int sskip_flag = OFF;		// for debugger s command 
int xskip_flag = OFF;		// for debugger x command
int semiskip_flag = OFF;	//for debugger ; command
int sexp_flag = 0;		// for debug 0=normal, 1=print data as S expression like LISP
int quoted_flag = 1;		// 0=not print ' 1=print '
int ignore_flag = 0;		// 0=infix notation 2+2 1=prefix notation +(2,2)
int link_flag = 0;		// 0=not-link, 1=linked
int listing_flag = 0;		//for print clause, 0=normal, 1=format print
int colon_sets_calling_context_flag = 1;	//1=true, 0=false
int virtical_flag = 0;		//for parser 0='|' is only virtical, 1='|' is defined as user operator
int syntax_flag = YES;		//syntaxerrors/2 YES=normal. NO=ignore syntax-errors
int fileerr_flag = YES;		//fileerrors/2 YES=normal. NO=ignore file-errors
int exist_flag = YES;		//existerrors/2 YES=normal, NO=ignore existance_errors
int dialog_flag = 0;		//for string_term/2 0=normal, 1=readparse from input output buffer
int ctrl_c_flag = 0;		//for ctrl_c  to stop prove
int init_flag = 1;		//for halt
int script_flag = 0;		// script mode, 0=not scriplt-mode, 1=script-mode.
int check_flag = 0;		// for n_error/2 error check
int break_flag = 0;		// for break/0 0=normal,1=break.
int parallel_exit_flag = 0;	/* To exit parallel threads */
int process_flag = 0;		/* when invoke as child process, flag is 1 */
int thread_flag = 0;		/* when invoke as multi thread, flag is 1 */
int child_flag = 0;		/* when invoke as network child, flag is 1 */
int connect_flag = 0;		/* when child listen, connect_flag is 1 */
int receiver_exit_flag = 0;	/* TO exit child TCP/IP receiver */
int parent_flag = 0;		/* while comunicating child, parent_flag = 1 */
int shutdown_flag = 0;		/* when receive dp_close, shutdown_flag = 1 */
int active_thread = 0;		/* for mt_and/1 mt_or/1 */
int dynamic_flag = 0;		/* for dynamic predicate. while assertz dynamic flag = 1 */
int string_flag = 0;		/* ARITY/PROLOG mode 0, ISO mode 1 */
int compiled_flag = 0;		/* while execute compiled code flag = 1, else 0 */
int compiler_flag = 0;		/* while reconult to compile flag = 1 */

//stream
int standard_input;
int standard_output;
int standard_error;
int input_stream;
int output_stream;
int error_stream;

/* -----distributed parallel & TCPIP------*/
pthread_mutex_t mutex2;
pthread_cond_t md_cond;
int child_buffer_ready;
int child_busy;		// child has a goal from parent
int child_stop;		// parent sent stop signal for the goal
int parent_sockfd[2];
int child_sockfd[PARASIZE];
socklen_t parent_len;
struct sockaddr_in parent_addr, child_addr[PARASIZE];
int child_num;
int child_id;
pthread_t preceiver_thread[PARASIZE];
pthread_t creceiver_thread;
char input_buffer[BUFSIZE];
char output_buffer[BUFSIZE];
char parent_buffer[PARASIZE][BUFSIZE];
char child_buffer[BUFSIZE];
int child_buffer_pos;
int child_buffer_end;
int dp_trace = 0;

/* multi thread */
pthread_mutex_t mutex;
pthread_mutex_t mutex1;
int mt_queue[PARASIZE];
int mt_queue_pt;
int mt_queue_num;
volatile int mt_stop[THREADSIZE];	// 1 = other goal decided the result
int thread_num = 0;
int para_input[PARASIZE];
int para_output[PARASIZE];
pthread_t mt_para_thread[PARASIZE];
pthread_cond_t mt_cond_para[PARASIZE];
pthread_cond_t mt_cond_main;
pthread_cond_t mt_cond_queue;
pthread_attr_t mt_para_attr[PARASIZE];
size_t mt_para_size[PARASIZE];

/* module */
int module_name;		// module name
int export_data[256][2];	// export name,arity
int module_flag;		// inner module 1, else 0
int export_pt;			// export data pointer

/* -----TCPIP for server----------------*/
socklen_t server_len;
struct sockaddr_in server_addr, client_addr;

/* -----CLPFD-------------------------- */
int fd_sets = NIL;
int fd_doms = NIL;
int fd_domain[256];
int fd_var_max;
int fd_var_idx;
int fd_min[256];
int fd_max[256];
int fd_len[256];
int fd_unique[256];
int fd_analyze_sw;
int fd_selected[256];
int fd_sel_idx;
int fd_var_free;
int fd_vars = NIL;
int fd_removed[256][256];
int fd_rem_idx[256];
int fd_rem_sw;
int fd_queue[2048];
int fd_deque_idx;
int fd_enque_idx;
int fd_trace;

//-----editor-----
char buffer[BUFSIZE][10];
int ed_tab = 4;
int ed_indent = 0;
int ed_lparen_row;
int ed_lparen_col;
int ed_rparen_row;
int ed_rparen_col;
int ed_lbracket_row;
int ed_lbracket_col;
int ed_rbracket_row;
int ed_rbracket_col;
char ed_candidate[60][30];
int ed_candidate_pt;
int ed_operator_color = 5;	//default magenta
int ed_builtin_color = 6;	//default cyan
int ed_extended_color = 1;	//default red
int ed_quote_color = 3;		//default yellow
int ed_comment_color = 4;	//default blue
int ed_function_color = 2;	//default green
int ed_incomment = -1;		/*... */
int ed_hight;
int ed_width;
result rtok;			// token type and length for editable REPL

/* Dynamic cell */
cell *cell_area;
cell *heap;
int cell_size;
int variant_max;
#define DEFAULT_CELL_SIZE 30000000

int IS_INCELL(int addr)
{
    if (addr >= 0 && addr < cell_size)
	return (1);
    else
	return (0);
}

int IS_OUTCELL(int addr)
{
    if (addr < 0 || addr >= cell_size)
	return (1);
    else
	return (0);
}

int IS_ALPHA(int addr)
{
    if (addr < variant_max && addr > cell_size)
	return (1);
    else
	return (0);
}

void alloc_cell(int requested_size)
{
    if (requested_size <= 0)
	requested_size = DEFAULT_CELL_SIZE;

    cell_area = calloc(requested_size, sizeof(cell));	// gbc frees name
    if (!cell_area) {
	fprintf(stderr, "Cannot allocate cell_area\n");
	exit(1);
    }

    heap = cell_area;
    cell_size = requested_size;
    variant_max = cell_size + VARIANTSIZE;

}


void usage()
{
    printf("List of options:\n");
    printf("-c filename -- NPL starts after reading the file.\n");
    printf("-d          -- string is double quote.\n");
    printf("-f          -- NPL treats undefined errors as fail.\n");
    printf("-h          -- display help.\n");
    printf("-l          -- display Lisp like S.\n");
    printf("-m N        -- NPL runs with N(30>=N>=10) mega cells.\n");
    printf("-n          -- NPL runs with network mode.\n");
    printf("-r          -- NPL does not use editable REPL.\n");
    printf("-s filename -- NPL runs file with script mode.\n");
    printf("-v          -- dislplay version number.\n");
}

/*
 C stack is used by recursion of prove, unify, copy and so on.
 Extend it to MAINSTACK if possible, and keep the limit for CHECK_STACK.
*/
#define MAINSTACK (100L * 1024 * 1024)
#define STACKMARGIN (512L * 1024)

void init_stack_limit(int th)
{
    struct rlimit r;
    long size;

    size = PARASTACK;
    if (th == 0) {
	size = 8L * 1024 * 1024;
	if (getrlimit(RLIMIT_STACK, &r) == 0) {
	    if (r.rlim_cur != RLIM_INFINITY && r.rlim_cur < MAINSTACK
		&& (r.rlim_max == RLIM_INFINITY
		    || r.rlim_max >= MAINSTACK)) {
		r.rlim_cur = MAINSTACK;
		setrlimit(RLIMIT_STACK, &r);
		getrlimit(RLIMIT_STACK, &r);
	    }
	    if (r.rlim_cur == RLIM_INFINITY || r.rlim_cur > MAINSTACK)
		size = MAINSTACK;
	    else
		size = r.rlim_cur;
	}
    }
    stack_th = th;
    stack_limit = NULL;
    if (size > 2 * STACKMARGIN)
	stack_limit =
	    (char *) __builtin_frame_address(0) - size + STACKMARGIN;
    stack_limit_save = stack_limit;
}

// stack_limit is restored when error was caught (catch/3 or top level)
void stack_over(void)
{
    stack_limit = NULL;		// use margin to make error term
    exception(RESOURCE_ERR, NIL, makestr("C stack"), stack_th);
    stack_limit = stack_limit_save;
}

int main(int argc, char *argv[])
{
    int ch, input;
    struct winsize w;

    init_stack_limit(0);
    signal(SIGINT, reset);
    // -m N must be known before allocation
    while ((ch = getopt(argc, argv, "c:s:m:rhdvnlf")) != -1)
	if (ch == 'm') {
	    long n = strtol(optarg, NULL, 10);
	    if (n >= 10 && n <= 30)
		cell_size = n * 1000000;
	}
    optind = 1;
    alloc_cell(cell_size);
    init_cell();
    init_builtin();
    init_operator();
    save_operator();
    init_stream();
    init_handler();
    ioctl(0, TIOCGWINSZ, &w);
    ed_hight = w.ws_row;
    ed_width = w.ws_col;
    input_stream = standard_input;
    output_stream = standard_output;
    error_stream = standard_error;
    wp[0] = HEAPSIZE + 1;
    wp_min[0] = HEAPSIZE + 1;
    wp_max[0] = cell_size;
    init_repl();
    int ret = setjmp(buf);
    stack_limit = stack_limit_save;
    wp_margin = WPMARGIN;
    if (!init_flag) {
	goto repl;
    }

    while ((ch = getopt(argc, argv, "c:s:m:rhdvnlf")) != -1) {
	switch (ch) {
	case 'c':
	    b_consult(list1(makeconst(optarg)), NIL, 0);
	    break;
	case 's':
	    b_consult(list1(makeconst(optarg)), NIL, 0);
	    exit(EXIT_SUCCESS);
	    break;
	case 'r':
	    repl_flag = 0;
	    break;
	case 'v':
	    printf("N-Prolog Ver %1.2f\n", VERSION);
	    exit(EXIT_SUCCESS);
	case 'h':
	    usage();
	    exit(EXIT_SUCCESS);
	case 'm':
	    // already done
	    break;
	case 'n':
	    printf("N-Prolog runs with network mode.\n");
	    child_flag = 1;
	    init_parent();
	    init_creceiver();
	    break;
	case 'd':
	    string_flag = 1;
	    break;
	case 'l':
	    sexp_flag = 1;
	    break;
	case 'f':
	    exist_flag = NO;	// undefined predicate is fail
	    break;
	default:
	    usage();
	    exit(EXIT_FAILURE);
	}
    }

    if (init_flag) {
	printf("N-Prolog Ver %1.2f [%dM cells]\n", VERSION,
	       cell_size / 1000000);
	init_flag = 0;
    }

  repl:
    if (ret == 0)
	while (1) {
	    if (!child_flag) {
		input_stream = standard_input;
		output_stream = standard_output;
		error_stream = standard_error;
		init_repl();
		printf("?- ");
		fflush(stdout);
		reading_flag = 1;
		input = variable_to_call(readparse(0));
		reading_flag = 0;
		if (!repl_flag)
		    clear_input_buffer();
		query(input, 0);
		//sexp_flag = 1;print(input);
		//printf("proof = %d\n", proof);
		fflush(stdout);
	    } else if (child_flag) {
		input_stream = standard_input;
		output_stream = standard_output;
		error_stream = standard_error;
		init_repl();
		pthread_mutex_lock(&mutex2);
		if (!child_buffer_ready) {
		    child_busy = 0;
		    child_stop = 0;
		    ctrl_c_flag = 0;
		}
		while (!child_buffer_ready) {
		    pthread_cond_wait(&md_cond, &mutex2);
		}
		child_buffer_ready = 0;
		if (child_stop)
		    ctrl_c_flag = 1;
		pthread_mutex_unlock(&mutex2);
		input =
		    variable_to_call(convert_to_variable
				     (str_to_pred(receive_from_parent()),
				      0));
		printf("Receive from parent ");
		sprint(input);
		printf("\n");
		fflush(stdout);
		query(input, 0);
		printf("Send to parent %s\n", output_buffer);
		fflush(stdout);
		memset(output_buffer, 0, sizeof(output_buffer));
	    }
    } else if (ret == 1) {
	ret = 0;
	// stream and flags which may be left by error
	if (stream_nest > 0) {
	    stream_nest = 1;
	    pop_stream();
	}
	dialog_flag = 0;
	quoted_flag = 1;
	ignore_flag = 0;
	listing_flag = 0;
	simp_flag = 1;
	module_flag = 0;
	compiler_flag = 0;
	// syntax error. discard rest of line
	if (reading_flag && !repl_flag && !isatty(0) && column != 0)
	    clear_input_buffer();
	reading_flag = 0;
	goto repl;
    } else {
	if (shutdown_flag) {
	    printf("Shutting down the system...\n");
	    int ret = system("sudo shutdown now");
	    if (ret == -1)
		exception(SYSTEM_ERR, makestr("dp_halt shatdown"), NIL, 0);
	}
	return 0;
    }
}

void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void reset(int i)
{
    ctrl_c_flag = 1;
}

void init_repl(void)
{
    int i, j;

    stok.flag = GO;
    stok.ch = NUL;
    stok.ahead = NUL;
    nest = 0;
    for (i = 0; i < THREADSIZE; i++) {
	sp[i] = 0;
	proof[i] = 0;
	ac[i] = cell_size + 1;
	cp[i] = 0;
	cut_id[i] = 0;
	cut_pending[i] = 0;
    }
    for (i = 0; i <= thread_num; i++) {
	wp[i] = wp_min[i];
    }
    open_flag = 0;
    ctrl_c_flag = 0;
    compiled_flag = 0;
    fskip_flag = OFF;
    sskip_flag = OFF;
    xskip_flag = OFF;
    semiskip_flag = OFF;
    leap_point = NIL;
    left_margin = 4;
    big_pt0 = 0;
    //initialize variant variable
    for (i = 0; i < VARIANTSIZE; i++) {
	for (j = 0; j < THREADSIZE; j++) {
	    variant[i][j] = UNBIND;
	}
    }
    for (j = 0; j < THREADSIZE; j++) {
	i = variables[j];
	while (!nullp(i)) {
	    if (!IS_ALPHA(car(i))) {	// v_1 is not in heap
		SET_CAR(car(i), UNBIND);
		SET_CDR(car(i), UNBIND);
	    }
	    i = cdr(i);
	}
    }
    //initialize spy-point trace-level
    i = spy_list;
    while (!nullp(i)) {
	SET_TR(cadar(i), 0);
	i = cdr(i);
    }
    // CLPFD
    fd_sets = NIL;
    fd_doms = NIL;
    fd_var_max = 0;
    fd_var_idx = 0;
    fd_sel_idx = 0;
    fd_var_free = 0;
    fd_deque_idx = 0;
    fd_enque_idx = 0;
    for (i = 0; i < 256; i++) {
	fd_domain[i] = -1;
	fd_unique[i] = 0;
	fd_rem_idx[i] = 0;
    }
    while (!nullp(fd_vars)) {
	SET_ARITY(car(fd_vars), 0);
	SET_VAR(car(fd_vars), 0);
	fd_vars = cdr(fd_vars);
    }
}

void query(int x, int th)
{
    int res;

    // DCG syntax e.g. a-->b.
    if (dcgp(x)) {
	operate(x, th);
	return;
    }
    //[file1,file2] -> consult(file1),consult(file2).
    if (listp(x))
	x = list_to_ope(x, th);

    if (atomp(x) && !builtinp(x) && !compiledp(x))
	x = makepred(GET_NAME(x));

    if (wide_variable_p(x))
	exception(INSTANTIATION_ERR, makestr("?-"), x, th);

    if (!callablep(x))
	exception(NOT_CALLABLE, makestr("?-"), x, th);

    variables[th] = listreverse(unique(varslist(x)));
    res = prove_goal(addask(x, th), th);
    if (!child_flag) {
	ESCRST;
	print(res);
	printf("\n");
    } else {
	dialog_flag = 1;
	if (res == YES) {
	    printstr("dp_countup(");
	    printint(proof[th]);
	    printstr("),");
	    printstr("true.\n");
	} else {
	    printstr("dp_countup(");
	    printint(proof[th]);
	    printstr("),");
	    printstr("fail.\n");
	}
	dialog_flag = 0;
	send_to_parent_buffer();
    }
    return;
}

void query_break(int x, int th)
{
    int res;

    // DCG syntax e.g. a-->b.
    if (dcgp(x)) {
	operate(x, th);
	return;
    }
    //[file1,file2] -> consult(file1),consult(file2).
    if (listp(x))
	x = list_to_ope(x, th);

    if (atomp(x) && !builtinp(x) && !compiledp(x))
	x = makepred(GET_NAME(x));

    if (wide_variable_p(x))
	exception(INSTANTIATION_ERR, makestr("?="), x, th);

    if (!callablep(x)) {
	exception(NOT_CALLABLE, makestr("?="), x, th);
    }

    variables_save[th] = variables[th];
    variables[th] = listreverse(unique(varslist(x)));
    res = prove_goal(addask(x, th), th);
    variables[th] = variables_save[th];
    ESCRST;
    print(res);
    printf("\n");
    return;
}


int list_to_ope(int x, int th)
{
    if (nullp(x))
	exception(SYNTAX_ERR, makestr("?-"), x, 0);
    else if (nullp(cdr(x))) {
	if (atomp(car(x)))
	    return (list2(makeatom("consult", SYS), car(x)));
	else if (caar(x) == makeatom("-", OPE))
	    return (list2(makeatom("reconsult", SYS), cadr(car(x))));
    } else {
	if (atomp(car(x)))
	    return (list3(makeatom(",", OPE),
			  list2(makeatom("consult", SYS), car(x)),
			  list_to_ope(cdr(x), th)));
	else if (caar(x) == makeatom("-", OPE))
	    return (list3(makeatom(",", OPE),
			  list2(makeatom("reconsult", SYS), cadr(car(x))),
			  list_to_ope(cdr(x), th)));
    }
    return (NIL);
}

int addask(int x, int th)
{
    return (addtail_body(makeatom("%ask", SYS), x, th));
}


int addtail_body(int x, int y, int th)
{
    CHECK_STACK;
    if (nullp(y))
	return (x);
    else if (!conjunctionp(y))
	return (wlist3(AND, y, x, th));
    else
	return (wlist3
		(car(y), cadr(y), addtail_body(x, caddr(y), th), th));
}


int prove_all(int goals, int bindings, int th)
{
    int res;

    CHECK_STACK;
    if (cut_pending[th] != 0)
	return (NO);
    if (nullp(goals))
	return (YES);
    else if (car(goals) != AND)
	return (prove(goals, bindings, NIL, th));
    else if (conjunctionp(cadr(goals))) {	// ((a,b),c) -> (a,b,c)
	return (prove_all(addtail_body(caddr(goals), cadr(goals), th),
			  bindings, th));
    } else if (!has_cut_p(goals)) {
	return (prove(cadr(goals), bindings, caddr(goals), th));
    } else {
	if (prove_all(before_cut(goals, th), bindings, th) == YES) {
	    res = prove_all(after_cut(goals), sp[th], th);
	    if (res == YES)
		return (YES);
	    else
		return (NFALSE);
	} else
	    return (NO);
    }

    return (NO);
}

int prove(int goal, int bindings, int rest, int th)
{
    int clause, clauses, clause1, body, id, save1, save2, res;


    proof[th]++;
    if (ctrl_c_flag) {
	if (!child_flag) {
	    printf("ctrl+C\n");
	    longjmp(buf, 1);
	} else {
	    send_to_parent(makeconst("ctrl"));
	    printf("ctrl+C\n");
	    fflush(stdout);
	    fflush(stdout);
	    longjmp(buf, 1);
	}
    }


    if (cut_pending[th] != 0)
	return (NO);
    if (th != 0 && mt_stop[th])
	longjmp(buf3, 2);

    CHECK_STACK;
    if (nest > 40000)
	exception(RESOURCE_ERR, NIL, makestr("prove recursion over max"),
		  th);

    goal = deref(goal, th);

    if (nullp(goal)) {
	return (prove_all(rest, bindings, th));
    } else if (builtinp(goal)) {
	if (atomp(goal)) {
	    if ((res = (GET_SUBR(goal)) (NIL, rest, th)) == YES)
		return (YES);

	    return (res);
	} else {
	    if ((res = (GET_SUBR(car(goal))) (cdr(goal), rest, th)) == YES)
		return (YES);

	    return (res);
	}
    } else if (compiledp(goal)) {
	if (atomp(goal)) {
	    if ((GET_SUBR(goal)) (NIL, rest, th) == YES)
		return (YES);

	    return (NO);
	} else {
	    if ((GET_SUBR(car(goal))) (cdr(goal), rest, th) == YES)
		return (YES);

	    return (NO);
	}
    } else if (predicatep(goal) || user_operation_p(goal)) {
	//trace
	if (debug_flag == ON)
	    prove_trace(DBCALL, goal, bindings, rest, th);

	if (atomp(goal)) {
	    clauses = GET_CAR(goal);
	    if (clauses != NIL && !memberp(makeint(0), GET_ARITY(goal)))
		exception(ARITY_ERR, makestr("prove"), goal, th);
	} else {
	    clauses = GET_CAR(car(goal));
	    if (clauses != NIL
		&& !memberp(makeint(length(cdr(goal))),
			    GET_ARITY(car(goal))))
		exception(ARITY_ERR, makestr("prove"), goal, th);
	}

	if (clauses == NIL) {
	    // all clauses have been retracted
	    if (memberp(makeint(atomp(goal) ? 0 : length(cdr(goal))),
			GET_ARITY(atomp(goal) ? goal : car(goal))))
		return (NO);
	    if (exist_flag == YES)
		exception(EXISTENCE_ERR, NIL, goal, th);
	    else if (exist_flag == NO)
		return (NO);

	}
	while (!nullp(clauses)) {
	    save1 = wp[th];
	    save2 = ac[th];
	    clause = car(clauses);
	    clauses = cdr(clauses);
	    clause1 = rename_clause(clause, th);
	    id = 0;

	    // case of predicate
	    if (predicatep(clause1) || user_operation_p(clause1)) {
		if (unify(goal, clause1, th) == YES) {
		    if (prove_all(rest, sp[th], th) == YES) {
			//trace
			if (debug_flag == ON)
			    prove_trace(DBEXIT, goal, bindings, rest, th);

			return (YES);
		    } else {
			//trace
			if (debug_flag == ON)
			    prove_trace(DBFAIL, goal, bindings, rest, th);
		    }
		}
	    }
	    // case of clause
	    else {
		if (unify(goal, (cadr(clause1)), th) == YES) {
		    body = caddr(clause1);
		    if (complex_body_p(body)) {
			id = new_cut_id(th);
			body = convert_cut(body, id, 1, th);
		    }
		    clause1 = addtail_body(rest, body, th);
		    nest++;
		    if ((res = prove_all(clause1, sp[th], th)) == YES) {
			nest--;
			//trace
			if (debug_flag == ON)
			    prove_trace(DBEXIT, goal, bindings, rest, th);

			return (YES);
		    } else {
			nest--;
			if (res == NFALSE || cut_pending[th] != 0) {	// when after cut occurs cut off backtracking and return NO
			    //trace
			    if (debug_flag == ON)
				prove_trace(DBCUTFAIL, goal, bindings,
					    rest, th);
			    if (id != 0 && cut_pending[th] == id)
				cut_pending[th] = 0;
			    wp[th] = save1;
			    ac[th] = save2;
			    unbind(bindings, th);
			    return (NO);
			}
		    }
		}
	    }
	    //trace
	    if (debug_flag == ON && !nullp(clauses))
		prove_trace(DBREDO, goal, bindings, rest, th);

	    wp[th] = save1;
	    ac[th] = save2;
	    unbind(bindings, th);
	}
	//trace
	if (debug_flag == ON)
	    prove_trace(DBFAIL, goal, bindings, rest, th);

    } else if (disjunctionp(goal)) {
	if (ifthenp(cadr(goal))) {
	    goal =
		wcons(IFTHENELSE,
		      wcons(cadr(cadr(goal)),
			    wcons(caddr(cadr(goal)),
				  wcons(caddr(goal), NIL, th), th), th),
		      th);
	    // redefine goal = ifthenelse(if,then,else)
	    return (prove(goal, bindings, rest, th));
	}
	save1 = wp[th];
	save2 = ac[th];
	if (prove_all(addtail_body(rest, cadr(goal), th), bindings, th) ==
	    YES)
	    return (YES);
	wp[th] = save1;
	ac[th] = save2;
	unbind(bindings, th);
	if (cut_pending[th] != 0)
	    return (NO);
	if (prove_all(addtail_body(rest, caddr(goal), th), bindings, th) ==
	    YES)
	    return (YES);
	unbind(bindings, th);
	return (NO);
    }
    return (NO);
}


int before_cut(int x, int th)
{

    if (x == CUT)
	return (NIL);
    else if (!conjunctionp(x))
	return (x);
    else if (conjunctionp(x) && caddr(x) == CUT)
	return (cadr(x));
    else if (cadr(x) == CUT)
	return (NIL);
    else if (conjunctionp(caddr(x)) && cadr(caddr(x)) == CUT)
	return (cadr(x));
    else
	return (wlist3(AND, cadr(x), before_cut(caddr(x), th), th));

}


int after_cut(int x)
{

    if (x == CUT)
	return (NIL);
    else if (!conjunctionp(x))
	return (x);
    else if (cadr(x) == CUT)
	return (caddr(x));
    else
	return (after_cut(caddr(x)));

}

void prove_trace(int port, int goal, int bindings, int rest, int th)
{
    int spy, leap;

    if (port == DBCALL) {
	if (trace_flag != OFF) {
	    spy = spypointp(goal);
	    leap = leappointp(goal);
	    if (spy && !leap && xskip_flag == OFF)
		printf("** ");
	    else if (spy && !leap && xskip_flag == ON)
		printf("*> ");
	    else if (!spy && xskip_flag == OFF)
		return;
	    else if (fskip_flag == ON)
		return;
	    else if (qskip_flag == ON)
		return;
	    else if (sskip_flag == ON)
		return;
	    else if (xskip_flag == ON) {
		if (!spy)
		    printf(">  ");
		sskip_flag = OFF;
	    } else if (semiskip_flag == ON)
		return;

	    if (leap)
		return;
	    else
		leap_point = NIL;

	    inctrace(goal);
	    printf("(%d) CALL: ", gettrace(goal));
	    print(goal);
	    port = DBCALL;
	    debugger(goal, bindings, rest);
	}
    } else if (port == DBREDO) {
	if (trace_flag == FULL || trace_flag == TIGHT
	    || trace_flag == HALF) {
	    spy = spypointp(goal);
	    leap = leappointp(goal);

	    if (spy && !leap && semiskip_flag == OFF)
		printf("** ");
	    else if (spy && !leap && semiskip_flag == ON)
		printf("*> ");
	    else if (!spy && semiskip_flag == OFF)
		return;
	    else if (fskip_flag == ON)
		return;
	    else if (qskip_flag == ON)
		return;
	    else if (sskip_flag == ON)
		return;
	    else if (xskip_flag == ON)
		return;
	    else if (semiskip_flag == ON) {
		if (spy) {
		    printf(">  ");
		    semiskip_flag = OFF;
		}
	    }

	    if (leap)
		return;
	    else
		leap_point = NIL;

	    printf("(%d) REDO: ", gettrace(goal));
	    print(goal);
	    port = DBREDO;
	    debugger(goal, bindings, rest);
	}
    } else if (port == DBFAIL) {
	if (trace_flag == FULL || trace_flag == TIGHT) {
	    spy = spypointp(goal);
	    leap = leappointp(goal);
	    if (spy && !leap && fskip_flag == OFF && qskip_flag == OFF
		&& sskip_flag == OFF)
		printf("** ");
	    else if (spy && !leap
		     && (fskip_flag == ON || qskip_flag == ON
			 || qskip_flag == ON))
		printf("*> ");
	    else if (!spy && fskip_flag == OFF && qskip_flag == OFF
		     && sskip_flag == OFF)
		return;
	    else if (fskip_flag == ON) {
		printf(">  ");
		fskip_flag = OFF;
	    } else if (qskip_flag == ON) {
		printf(">  ");
		qskip_flag = OFF;
	    } else if (sskip_flag == ON) {
		printf(">  ");
		sskip_flag = OFF;
	    } else if (xskip_flag == ON)
		return;
	    else if (semiskip_flag == ON)
		return;

	    if (leap)
		return;
	    else
		leap_point = NIL;

	    printf("(%d) FAIL: ", gettrace(goal));
	    print(goal);
	    dectrace(goal);
	    port = DBFAIL;
	    debugger(goal, bindings, rest);
	}
    } else if (port == DBCUTFAIL) {
	if (trace_flag == FULL || trace_flag == TIGHT) {
	    spy = spypointp(goal);
	    leap = leappointp(goal);
	    if (spy && !leap && fskip_flag == OFF && qskip_flag == OFF
		&& sskip_flag == OFF)
		printf("** ");
	    else if (spy && !leap
		     && (fskip_flag == ON || qskip_flag == ON
			 || qskip_flag == ON))
		printf("*> ");
	    else if (!spy && fskip_flag == OFF && qskip_flag == OFF
		     && sskip_flag == OFF)
		return;
	    else if (fskip_flag == ON) {
		printf(">  ");
		fskip_flag = OFF;
	    } else if (qskip_flag == ON) {
		printf(">  ");
		qskip_flag = OFF;
	    } else if (sskip_flag == ON) {
		printf(">  ");
		sskip_flag = OFF;
	    } else if (xskip_flag == ON)
		return;
	    else if (semiskip_flag == ON)
		return;

	    if (leap)
		return;
	    else
		leap_point = NIL;

	    printf("(%d) CUTFAIL: ", gettrace(goal));
	    print(goal);
	    clrtrace(goal);
	    port = DBFAIL;
	    debugger(goal, bindings, rest);
	}
    } else if (port == DBEXIT) {
	if (trace_flag == FULL) {
	    spy = spypointp(goal);
	    leap = leappointp(goal);

	    if (spy && !leap && qskip_flag == OFF && sskip_flag == OFF
		&& xskip_flag == OFF)
		printf("** ");
	    else if (spy && !leap
		     && (qskip_flag == ON || sskip_flag == ON
			 || xskip_flag == ON))
		printf("*> ");
	    else if (!spy && qskip_flag == OFF && sskip_flag == OFF
		     && xskip_flag == OFF)
		return;
	    else if (fskip_flag == ON)
		return;
	    else if (qskip_flag == ON) {
		printf(">  ");
		qskip_flag = OFF;
	    } else if (sskip_flag == ON) {
		printf(">  ");
		sskip_flag = OFF;
	    } else if (xskip_flag == ON) {
		printf("-> ");
		qskip_flag = OFF;
	    } else if (semiskip_flag == ON)
		return;

	    if (leap)
		return;
	    else
		leap_point = NIL;


	    printf("(%d) EXIT: ", gettrace(goal));
	    print(goal);
	    dectrace(goal);
	    port = DBEXIT;
	    debugger(goal, bindings, rest);
	}
    }
}

void inctrace(int goal)
{
    if (atomp(goal))
	SET_TR(goal, GET_TR(goal) + 1);
    else
	SET_TR(car(goal), GET_TR(car(goal)) + 1);
}

void dectrace(int goal)
{
    if (atomp(goal))
	SET_TR(goal, GET_TR(goal) - 1);
    else
	SET_TR(car(goal), GET_TR(car(goal)) - 1);
}

void clrtrace(int goal)
{
    if (atomp(goal))
	SET_TR(goal, 0);
    else
	SET_TR(car(goal), 0);
}

int gettrace(int goal)
{
    if (atomp(goal))
	return (GET_TR(goal));
    else
	return (GET_TR(car(goal)));
}

void debugger(int goal, int bindings, int rest)
{
    int c, save, i, read;

  loop:
    printf("?> ");
    fflush(stdout);
    c = getchar();
    FLUSH switch (c) {
    case 'a':
	FLUSH longjmp(buf, 1);
    case 'b':
	break_nest++;
	left_margin++;
      break_loop:
	for (i = 0; i <= break_nest; i++)
	    printf("?");

	printf("- ");
	fflush(stdout);
	read = variable_to_call(readparse(0));
	if (read == FEND)
	    goto break_exit;
	query(read, 0);
	fflush(stdout);
	goto break_loop;
      break_exit:
	break_nest--;
	left_margin--;
	break;
    case EOL:
    case 'c':
	trace_flag = FULL;
	FLUSH break;
    case 'd':
	save = ignore_flag;
	ignore_flag = 1;
	print(goal);
	printf("\n");
	ignore_flag = save;
	goto loop;
    case 'e':
	longjmp(buf, 2);
    case 'f':
	fskip_flag = ON;
	break;
    case '?':
    case 'h':
	printf("return key: creep\n");
	printf("escape key: sskip\n");
	printf("a: abort to REPL\n");
	printf("b: break to REPL\n");
	printf("c: creep\n");
	printf("d: display goal\n");
	printf("e: end of intepreter\n");
	printf("f: skip to next FAIL port\n");
	printf("?: help\n");
	printf("h: help\n");
	printf("n: notrace\n");
	printf("q: skip to next EXIT or FAIL port\n");
	printf
	    ("s: skip to next EXIT or FAIL port (only in CALL or REDO port\n");
	printf
	    ("x: skip to next CALL or EXIT port (only in FAIL or REDO port\n");
	printf("w: write goal\n");
	printf("@: invoke REPL once\n");
	printf(";: skip to next REDO port (only in EXIT port)\n");
	goto loop;
    case 'l':
	leap_point = list3(SLASH, car(goal), makeint(length(goal) - 1));
	break;
    case 'n':
	debug_flag = OFF;
	break;
    case 'q':
	qskip_flag = ON;
	break;
    case ESC:			//escape
    case 's':
	if (port != DBCALL && port != DBREDO)
	    goto loop;
	sskip_flag = ON;
	break;
    case 'w':
	save = ignore_flag;
	ignore_flag = 0;
	print(goal);
	printf("\n");
	ignore_flag = save;
	goto loop;
    case 'x':
	if (port != DBFAIL && port != DBREDO)
	    goto loop;
	xskip_flag = ON;
	break;
    case '@':
	printf("?- ");
	fflush(stdout);
	read = variable_to_call(readparse(0));
	query(read, 0);
	fflush(stdout);
	break;
    case ';':
	if (port != DBEXIT)
	    goto loop;
	semiskip_flag = ON;
	break;
    }
}


int varslist(int addr)
{

    CHECK_STACK;
    if (nullp(addr))
	return (NIL);
    else if (variablep(addr))
	return (cons(addr, NIL));
    else if (!structurep(addr))
	return (NIL);
    else if (variablep(car(addr)))
	return (cons(car(addr), varslist(cdr(addr))));
    else if (structurep(addr) && car(addr) == AND)
	return (append(varslist(cadr(addr)), varslist(caddr(addr))));
    else if (structurep(addr) && car(addr) == OR)
	return (append(varslist(cadr(addr)), varslist(caddr(addr))));
    else if (!structurep(car(addr)))
	return (varslist(cdr(addr)));
    else
	return (append(varslist(car(addr)), varslist(cdr(addr))));
}

int valslist(int x)
{
    if (nullp(x))
	return (NIL);
    else
	return (cons(cons(car(x), deref1(car(x), 0)), valslist(cdr(x))));
}

int operate(int x, int th)
{
    int operator, operand1, operand2;

    operator = car(x);
    operand1 = cadr(x);
    operand2 = caddr(x);
    return ((GET_SUBR(operator)) (operand1, operand2, th));
}

int walpha_conversion(int x, int th)
{
    int temp, rest;

    CHECK_STACK;
    if (nullp(x))
	return (NIL);
    else if (alpha_variable_p(x))
	return (x);
    else if (anonymousp(x))
	return (makevariant(th));
    else if (variablep(x))
	return (GET_CDR(x));
    else if (!structurep(x))
	return (x);

    // list, operation, predicate, builtin ...
    temp = walpha_conversion(car(x), th);
    rest = walpha_conversion(cdr(x), th);
    temp = wcons(temp, rest, th);
    SET_AUX(temp, GET_AUX(x));
    return (temp);
}

// copy clause with new variables
int rename_clause(int clause, int th)
{
    int varlis, res;

    varlis = GET_VAR(clause);
    pthread_mutex_lock(&mutex1);
    assign_variant(varlis, th);
    res = walpha_conversion(clause, th);
    release_variant(varlis);
    pthread_mutex_unlock(&mutex1);
    return (res);
}

/*
cut in disjunction or if-then-else. e.g. foo(X) :- bar(X), (X > 1, ! ; fail).
such cut is changed to %cut(N). N is number of the clause which was called.
If goals after %cut(N) fail, cut_pending is set to N and every goal fails
until control returns to the clause of number N.
*/
static int nested_cut_p(int x)
{
    CHECK_STACK;
    while (structurep(x) && !nullp(x) && !listp(x)) {
	if (car(x) == AND || car(x) == OR) {
	    if (nested_cut_p(cadr(x)))
		return (1);
	    x = caddr(x);
	} else if (car(x) == IFTHEN)
	    x = caddr(x);	// cut in condition is local
	else
	    return (0);
    }
    return (x == CUT);
}

// 1= body has cut in disjunction or nested conjunction ((a,b),c)
static int complex_body_p(int x)
{
    while (conjunctionp(x)) {
	if (conjunctionp(cadr(x)))
	    return (1);
	if (cadr(x) != CUT && nested_cut_p(cadr(x)))
	    return (1);
	x = caddr(x);
    }
    return (x != CUT && nested_cut_p(x));
}

// top 1= cut of clause body is not changed
static int convert_cut(int x, int id, int top, int th)
{
    int res, x1, x2;

    CHECK_STACK;
    if (x == CUT)
	return (top ? x : wlist2(makesys("%cut"), makeint(id), th));
    else if (nullp(x) || !structurep(x) || listp(x))
	return (x);
    else if (car(x) == AND) {
	x1 = convert_cut(cadr(x), id, top, th);
	x2 = convert_cut(caddr(x), id, top, th);
	return (addtail_body(x2, x1, th));
    } else if (car(x) == OR) {
	x1 = convert_cut(cadr(x), id, 0, th);
	x2 = convert_cut(caddr(x), id, 0, th);
    } else if (car(x) == IFTHEN) {
	x1 = cadr(x);
	x2 = convert_cut(caddr(x), id, 0, th);
    } else
	return (x);
    res = wlist3(car(x), x1, x2, th);
    SET_AUX(res, GET_AUX(x));
    return (res);
}

static int new_cut_id(int th)
{
    cut_id[th]++;
    if (cut_id[th] >= SMALL_INT_MAX)
	cut_id[th] = 1;
    return (cut_id[th]);
}

// prove goal of not, once, findall ... cut in goal is local to goal
int prove_goal(int goal, int th)
{
    int id, res, save;

    id = 0;
    save = sp[th];
    goal = deref(goal, th);
    if (nested_cut_p(goal) || conjunctionp(goal)) {
	id = new_cut_id(th);
	goal = convert_cut(goal, id, 0, th);
    }
    res = prove_all(goal, sp[th], th);
    if (id != 0 && cut_pending[th] == id)
	cut_pending[th] = 0;
    if (res == YES)
	return (YES);
    unbind(save, th);		// failed goal does not leave binding
    return (NO);
}

// prove goal of call and continue to rest
int prove_call(int goal, int rest, int th)
{
    int id, res;

    id = 0;
    if (nested_cut_p(goal)) {
	id = new_cut_id(th);
	goal = convert_cut(goal, id, 0, th);
    }
    res = prove_all(addtail_body(rest, goal, th), sp[th], th);
    if (id != 0 && cut_pending[th] == id)
	cut_pending[th] = 0;
    return (res);
}

// for compiled code. return NFALSE when cut in disjunction was executed
int exec_body(int body, int rest, int th)
{
    int id, res;

    id = 0;
    if (complex_body_p(body)) {
	id = new_cut_id(th);
	body = convert_cut(body, id, 1, th);
    }
    res = prove_all(addtail_body(rest, body, th), sp[th], th);
    if (res == YES)
	return (YES);
    if (cut_pending[th] != 0) {
	if (cut_pending[th] == id)
	    cut_pending[th] = 0;
	return (NFALSE);
    }
    return (res);
}

int b_cut_to(int arglist, int rest, int th)
{
    if (prove_all(rest, sp[th], th) == YES)
	return (YES);
    if (cut_pending[th] == 0)
	cut_pending[th] = GET_INT(car(arglist));
    return (NO);
}

//-----print------------------
//output to standard output
void sprint(int addr)
{
    int save;

    save = output_stream;
    output_stream = standard_output;
    print(addr);
    output_stream = save;
}

//for answer unified variable
void printanswer(int addr)
{
    if (infix_operator_p(addr) || eqlp(addr, DOTOBJ)) {
	printc('(');
	print(addr);
	printc(')');
    } else
	print_term(addr, 999);
}

// all output of term is printed by printstr or printc
void printstr(char *s)
{
    int len;

    if (!dialog_flag)
	fputs(s, GET_PORT(output_stream));
    else {
	len = strlen(output_buffer);
	// 2 is for 0x16 and NUL. see send_to_parent
	if (len + strlen(s) + 2 > sizeof(output_buffer)) {
	    dialog_flag = 0;
	    exception(RESOURCE_ERR, makestr("output_buffer"), NIL, 0);
	}
	strcpy(output_buffer + len, s);
    }
}

void printc(char c)
{
    char str[2];

    if (!dialog_flag)
	fputc((unsigned char) c, GET_PORT(output_stream));
    else {
	str[0] = c;
	str[1] = NUL;
	printstr(str);
    }
}

void printint(int n)
{
    char str[32];

    sprintf(str, "%d", n);
    printstr(str);
}

void printlong(int addr)
{
    char str[32];

    sprintf(str, "%lld", GET_LONG(addr));
    printstr(str);
}

// float is printed with period, because 1e+10 can not be read again
static void float_to_text(double x, char *str)
{
    int i;

    if (isnan(x) || isinf(x)) {
	sprintf(str, "%f", x);
	return;
    }
    sprintf(str, "%.15g", x);
    for (i = 0; str[i] != NUL; i++) {
	if (str[i] == '.')
	    return;
	if (str[i] == 'e') {	// 1e+20 -> 1.0e+20
	    memmove(str + i + 2, str + i, strlen(str + i) + 1);
	    str[i] = '.';
	    str[i + 1] = '0';
	    return;
	}
    }
    strcat(str, ".0");
}

static void printfloat(double x)
{
    char str[400];

    float_to_text(x, str);
    printstr(str);
}

// size of str must be STRSIZE
void number_to_text(int x, char *str)
{
    int len, y, n;

    if (integerp(x))
	sprintf(str, "%d", GET_INT(x));
    else if (longnump(x))
	sprintf(str, "%lld", GET_LONG(x));
    else if (floatp(x))
	float_to_text(GET_FLT(x), str);
    else {			//bignum
	y = get_pointer(x);	//get MSB
	len = get_length(x);
	if (len * 9 + 2 > STRSIZE)
	    exception(RESOURCE_ERR, makestr("strsize"), NIL, 0);
	n = sprintf(str, "%s%d", get_sign(x) == -1 ? "-" : "", bigcell[y]);
	while (--len > 0)
	    n = n + sprintf(str + n, "%09d", bigcell[--y]);
    }
}

static int prefix_termp(int addr)
{
    return (structurep(addr) && !listp(addr) && length(addr) == 2
	    && car(addr) != DOTOBJ && prefix_weight(car(addr)) > 0);
}

static int infix_termp(int addr)
{
    return (structurep(addr) && !listp(addr) && length(addr) == 3
	    && singlep(car(addr))
	    && (GET_OPT(car(addr)) & (XFX | XFY | YFX))
	    && infix_weight(car(addr)) > 0);
}

static int postfix_termp(int addr)
{
    return (structurep(addr) && !listp(addr) && length(addr) == 2
	    && singlep(car(addr)) && (GET_OPT(car(addr)) & (XF | YF))
	    && infix_weight(car(addr)) > 0);
}

static int term_weight(int addr)
{
    if (prefix_termp(addr))
	return (prefix_weight(car(addr)));
    else if (infix_termp(addr) || postfix_termp(addr))
	return (infix_weight(car(addr)));
    else
	return (0);
}

// first character which is printed by print_term(addr,max)
static int first_char(int addr, int max)
{
    if (IS_ALPHA(addr))
	return ('v');
    else if (nullp(addr) || listp(addr))
	return ('[');
    else if (longnump(addr))
	return (GET_LONG(addr) < 0 ? '-' : '0');
    else if (bignump(addr))
	return (get_sign(addr) == -1 ? '-' : '0');
    else if (integerp(addr))
	return (GET_INT(addr) < 0 ? '-' : '0');
    else if (floatp(addr))
	return (signbit(GET_FLT(addr)) ? '-' : '0');
    else if (stringp(addr))
	return ('$');
    else if (singlep(addr)) {
	if (infix_operator_p(addr))
	    return ('(');
	if (quoted_flag && atom_quote_p(addr))
	    return ('\'');
	return (GET_CHAR(addr));
    } else if (!structurep(addr))
	return ('<');
    else if (term_weight(addr) > max)
	return ('(');
    else if (infix_termp(addr) || postfix_termp(addr))
	return (first_char(cadr(addr),
			   (GET_OPT(car(addr)) & (YFX | YF)) ?
			   infix_weight(car(addr)) :
			   infix_weight(car(addr)) - 1));
    else if (singlep(car(addr))) {
	if (quoted_flag && atom_quote_p(car(addr)))
	    return ('\'');
	return (GET_CHAR(car(addr)));
    }
    return ('#');
}

// operand of operator. operator as an atom needs ( )
static void print_operand(int addr, int max)
{
    if (infix_operator_p(addr)) {
	printc('(');
	print(addr);
	printc(')');
    } else
	print_term(addr, max);
}

static void print_functor(int addr)
{
    // '.' ',' ';' |
    if (addr == DOTOBJ || addr == AND || (ignore_flag && addr == OR)
	|| (singlep(addr) && strcmp(GET_NAME(addr), "|") == 0)) {
	printc('\'');
	print_not_quoted(addr);
	printc('\'');
    } else
	print(addr);
}

void print(int addr)
{
    if (listing_flag && clausep(addr))
	printclause(addr);
    else
	print_term(addr, 1200);
}

/*
print term. if priority of term is greater than max, print with ( ).
so printed term can be read again as same term.
*/
void print_term(int addr, int max)
{
    char str[STRSIZE];
    int op, opt, w, c, leftmax, rightmax;

    CHECK_STACK;
    if (IS_ALPHA(addr)) {
	sprintf(str, "v_%d", addr - cell_size);
	printstr(str);
	return;
    }
    switch (GET_TAG(addr)) {
    case INTN:
	printint(GET_INT(addr));
	break;
    case FLTN:
	printfloat(GET_FLT(addr));
	break;
    case LONGN:
	printlong(addr);
	break;
    case BIGX:
	print_bigx(addr);
	break;
    case SINGLE:
	if (addr == NIL)
	    printstr("[]");
	else if (variablep(addr))
	    printstr(GET_NAME(addr));
	else if (quoted_flag && atom_quote_p(addr))
	    print_quoted(addr);
	else
	    print_not_quoted(addr);
	break;
    case STRUCT:
	if (sexp_flag) {
	    printc('(');
	    printsexp(addr);
	    break;
	}
	if (listp(addr)) {
	    if (!ignore_flag) {
		printc('[');
		printlist(addr);
	    } else
		printlist_canonical(addr);
	    break;
	}
	op = car(addr);
	if (eqlp(op, NCURL) && length(addr) == 2) {
	    printc('{');
	    if (!nullp(cadr(addr)))
		print_term(cadr(addr), 1200);
	    printc('}');
	    break;
	}
	if (!ignore_flag && term_weight(addr) > 0) {
	    w = term_weight(addr);
	    opt = GET_OPT(op);
	    if (w > max)
		printc('(');
	    if (prefix_termp(addr)) {
		rightmax = (opt & FY) ? w : w - 1;
		print_not_quoted(op);
		// -(1) is not -1, - (a,b) is not -(a,b)
		c = first_char(cadr(addr), rightmax);
		if (alphabeticalp(op) || op == NECK || isatomch(c)
		    || c == '(')
		    printc(' ');
		if ((op == makeope("-") || op == makeope("+"))
		    && numberp(cadr(addr)) && c != '-') {
		    printc('(');
		    print(cadr(addr));
		    printc(')');
		} else
		    print_operand(cadr(addr), rightmax);
	    } else {
		leftmax = (opt & (YFX | YF)) ? w : w - 1;
		rightmax = (opt & XFY) ? w : w - 1;
		print_operand(cadr(addr), leftmax);
		if (alphabeticalp(op))
		    printc(' ');
		print_not_quoted(op);
		if (infix_termp(addr)) {
		    if (alphabeticalp(op)
			|| ((op != AND && op != OR)
			    && isatomch(first_char(caddr(addr), rightmax))))
			printc(' ');
		    print_operand(caddr(addr), rightmax);
		}
	    }
	    if (w > max)
		printc(')');
	    break;
	}
	if (operationp(addr) || predicatep(addr) || user_operation_p(addr)
	    || builtinp(addr) || compiledp(addr) || functionp(addr)
	    || singlep(op)) {
	    print_functor(op);
	    if (!nullp(cdr(addr))) {
		printc('(');
		printtuple(cdr(addr));
	    }
	} else {
	    printstr("#[");
	    printlist(addr);
	}
	break;
    case STREAM:
	if (addr == standard_input) {
	    printstr("<stdin>");
	} else if (addr == standard_output) {
	    printstr("<stdout>");
	} else if (addr == standard_error) {
	    printstr("<stderr>");
	} else {
	    sprintf(str, "<stream%d>", addr);
	    printstr(str);
	}
	break;
    case SOCKET:
	sprintf(str, "<socket%d>", addr);
	printstr(str);
	break;
    case STR:
	if (quoted_flag) {
	    // string which includes $ is printed with "
	    c = (string_flag || strchr(GET_NAME(addr), '$') != NULL) ?
		'"' : '$';
	    printc(c);
	    printstr(GET_NAME(addr));
	    printc(c);
	} else
	    print_not_quoted(addr);
	break;
    default:
	printstr("<undef>");
	break;
    }
}

// escape sequence in name is printed as it is. e.g. 'a\nb' 'a\x3042\'
void print_quoted(int addr)
{
    char *str;
    int i;

    str = GET_NAME(addr);
    printc('\'');
    for (i = 0; str[i] != NUL; i++) {
	if (str[i] == '\\') {
	    printc('\\');
	    if (str[i + 1] == NUL)
		printc('\\');
	    else
		printc(str[++i]);
	} else if (str[i] == '\'') {
	    printc('\'');
	    printc('\'');
	} else
	    printc(str[i]);
    }
    printc('\'');
}

// escape sequence in name is printed as real character
void print_not_quoted(int addr)
{
    char *str, buf[16], *e;
    int i, c;
    long code;

    str = GET_NAME(addr);
    for (i = 0; str[i] != NUL; i++) {
	if (str[i] != '\\') {
	    printc(str[i]);
	    continue;
	}
	c = str[++i];
	if (c == 'n')
	    printc(EOL);
	else if (c == 't')
	    printc(TAB);
	else if (c == 'f')
	    printc(FF);
	else if (c == 'r')
	    printc(CR);
	else if (c == 'v')
	    printc(VT);
	else if (c == 'a')
	    printc(BEL);
	else if (c == 'b')
	    printc(BS);
	else if (c == '\\' || c == '\'' || c == '"' || c == '`')
	    printc(c);
	else if (c == 'x' && isxdigit((unsigned char) str[i + 1])) {
	    code = strtol(str + i + 1, &e, 16);
	    if (*e == '\\' && code > 0 && code < 0x110000) {	// e.g. "\x3042\"
		memset(buf, NUL, sizeof(buf));
		ucs4_to_utf8((int) code, buf);
		printstr(buf);
		i = e - str;
	    } else
		printstr("\\x");
	} else {		// e.g. operator /\ or \+
	    printc('\\');
	    if (c == NUL)
		return;
	    printc(c);
	}
    }
}

void printsexp(int addr)
{
    if (nullp(addr)) {
	printc(')');
    } else if ((!(structurep(cdr(addr)))) && (!(nullp(cdr(addr))))) {
	print(car(addr));
	printstr(" . ");
	print(cdr(addr));
	printc(')');
    } else {
	print(car(addr));
	if (!nullp(cdr(addr))) {
	    printc(' ');
	}
	printsexp(cdr(addr));
    }
}

// one argument of predicate or one element of list
static void print_argument(int addr)
{
    if (addr == AND)
	printstr("','");
    else if (addr == DOTOBJ)
	printstr("'.'");
    else if (addr != NIL && singlep(addr)
	     && strcmp(GET_NAME(addr), "|") == 0)
	printstr("'|'");
    else
	print_term(addr, 999);
}

// print elements and ']'. '[' is already printed.
void printlist(int addr)
{
    while (!nullp(addr)) {
	print_argument(car(addr));
	addr = cdr(addr);
	if (nullp(addr))
	    break;
	if (!structurep(addr) || (!listp(addr))) {
	    printc('|');
	    print_argument(addr);
	    break;
	}
	printc(',');
    }
    printc(']');
}

void printlist_canonical(int addr)
{
    int n;

    n = 0;
    while (listp(addr) && !nullp(addr)) {
	printstr("'.'(");
	print_argument(car(addr));
	printc(',');
	addr = cdr(addr);
	n++;
    }
    print_argument(addr);
    while (n > 0) {
	printc(')');
	n--;
    }
}

// print arguments and ')'. '(' is already printed.
void printtuple(int addr)
{
    while (!nullp(addr)) {
	print_argument(car(addr));
	if (!nullp(cdr(addr)))
	    printc(',');
	addr = cdr(addr);
    }
    printc(')');
}

// for listing
void printclause(int addr)
{
    if (length(addr) == 2) {	// e.g. :- foo(x).
	printstr("(:- ");
	print_term(cadr(addr), 1199);
	printc(')');
    } else {			// e.g. foo(x) :- boo(x).
	print_term(cadr(addr), 1199);
	printstr(" :-\n    ");
	printbody(caddr(addr));
    }
}

void printbody(int addr)
{
    while (operationp(addr) && car(addr) == AND) {
	print_term(cadr(addr), 999);
	printstr(",\n    ");
	addr = caddr(addr);
    }
    print_term(addr, 999);
}


int laststr(char buf[])
{
    int i;

    i = 0;
    while (buf[i] != NUL)
	i++;
    return (i - 1);
}
