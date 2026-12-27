#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <setjmp.h>
#include "npl.h"
extern int bag_stack;


//---------garbage collection-----------
void gbc(void)
{
    int addr;

    if (gbc_flag) {
	printf("enter GBC free=%d\n", fc);
	fflush(stdout);
    }
    gc++;

    gbcmark();
    gbcsweep();
    fc = 0;
    for (addr = 0; addr < HEAPSIZE; addr++)
	if (IS_EMPTY(addr))
	    fc++;
    if (gbc_flag) {
	printf("exit  GBC free=%d\n", fc);
	fflush(stdout);
    }
}


void markcell(int addr)
{
  loop:
    if (IS_ALPHA(addr)) {
	return;
    }
    if (IS_OUTCELL(addr))
	return;

    if (USED_CELL(addr))
	return;

    if (addr == 0)
	return;			//NIL

    MARK_CELL(addr);
    switch (GET_TAG(addr)) {
    case EMP:
    case INTN:
    case FLTN:
    case LONGN:
	return;
    case STREAM:
	addr = cdr(addr);
	goto loop;
    case SINGLE:
	markcell(car(addr));
	markcell(cdr(addr));
	markcell(GET_ARITY(addr));
	markcell(GET_VAR(addr));
	markcell(GET_RECORD(addr));
	return;
    case BIGX:
	return;

    case STRUCT:
	markcell(car(addr));
	markcell(GET_VAR(addr));
	markcell(GET_RECORD(addr));
	addr = cdr(addr);	// long list does not use C stack
	goto loop;

    }
}

void gbcmark(void)
{
    int i, j;

    //mark nil and basic symbol
    MARK_CELL(NIL);
    MARK_CELL(YES);
    MARK_CELL(NO);
    MARK_CELL(FEND);
    MARK_CELL(UNDEF);

    //mark variable-list
    for (i = 0; i < THREADSIZE; i++) {
	markcell(variables[i]);
	markcell(variables_save[i]);
    }

    //mark listing-list
    markcell(predicates);

    //mark builtin-list for system/1, and leap point of debugger
    markcell(builtins);
    markcell(leap_point);

    //mark cells chained by symbol hash table
    for (i = 0; i < HASHTBSIZE; i++)
	markcell(cell_hash_table[i]);

    //mark key-list for key/1
    markcell(key_list);

    //mark constraints of CLPFD
    markcell(fd_sets);
    markcell(fd_doms);
    markcell(fd_vars);

    //mark hash table of recordh term
    for (i = 0; i < HASHTBSIZE; i++) {
	for (j = 0; j < record_pt; j++) {
	    markcell(record_hash_table[i][j]);
	}
    }
    //mark global lists and templates of error term
    markcell(bag_list);
    markcell(bag_stack);
    markcell(nonfree_list);
    markcell(spy_list);
    markcell(reconsult_list);
    markcell(execute_list);
    markcell(dynamic_list);
    markcell(op_list);
    markcell(op_list_init);
    markcell(instantiation_tag);
    markcell(uninstantiation_tag);
    markcell(type_tag);
    markcell(domain_tag);
    markcell(exsistence_tag);
    markcell(permisson_tag);
    markcell(context_tag);
    markcell(syntax_tag);
    markcell(evaluation_tag);
    markcell(representation_tag);
    markcell(consistency_tag);
    markcell(resource_tag);
    markcell(system_tag);

    //mark stream
    markcell(standard_input);
    markcell(standard_output);
    markcell(standard_error);
    markcell(input_stream);
    markcell(output_stream);
    markcell(error_stream);

    //mark stack, binding of variant and working area
    for (i = 0; i <= thread_num && i < THREADSIZE; i++) {
	for (j = 0; j < sp[i]; j++) {
	    if (alpha_variable_p(stack[j][i]))
		markcell(variant[stack[j][i] - cell_size][i]);
	    else
		markcell(stack[j][i]);
	}
	for (j = wp_min[i]; j < wp[i]; j++) {
	    markcell(car(j));
	    markcell(cdr(j));
	}
    }
}

void gbcsweep(void)
{
    int addr, i;

    addr = 0;
    while (addr < HEAPSIZE) {
	if (USED_CELL(addr))
	    NOMARK_CELL(addr);
	else {
	    clrcell(addr);
	    SET_CDR(addr, hp);
	    hp = addr;
	}
	addr++;
    }
    //clear mark of working area
    for (i = 0; i <= thread_num && i < THREADSIZE; i++)
	for (addr = wp_min[i]; addr < wp[i]; addr++)
	    NOMARK_CELL(addr);
}

void clrcell(int addr)
{
    SET_TAG(addr, EMP);
    free(heap[addr].name);
    heap[addr].name = NULL;
    SET_CAR(addr, 0);
    SET_CDR(addr, 0);
    SET_AUX(addr, 0);
    SET_OPT(addr, 0);
    SET_RECORD(addr, 0);
}

//when fc is less FREESIZE invoke gbc()
void checkgbc(void)
{
    if (fc < FREESIZE) {
	gbc();
    }
}
