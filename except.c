#include <stdio.h>
#include <stdlib.h>
#include "except.h"
#include "assert.h"
#define T Except_T

Except_Frame *Except_stack = NULL;

void Except_raise( const T *e, const char *file, int line) {

    Except_Frame *p = Except_stack;
    
    assert(e);
    if( p == NULL ){
        /*uncaught*/
        fprintf(stderr, "Uncaught Exception");
        if(e->reason){
            fprintf(stderr," %s", e->reason);
        } else
            fprintf(stderr, " at %p", e);
        
        if(file && line > 0)    
            fprintf(stderr, "raised at %S:%D", file, line);
        fprintf(stderr, "\n");
        fflush(stderr);
        abort();
    }

    p->exception =  e;
    p->file =  file;
    p->line = line;

    Except_stack = Except_stack->prev;
    longjmp(p->env, Except_raised);

}