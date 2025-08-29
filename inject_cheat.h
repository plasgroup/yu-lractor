#ifndef INJECT_CHEAT_H
#define INJECT_CHEAT_H

#define inject_setjmp(env) RUBY_SETJMP(env)
#define inject_longjmp(env,val) RUBY_LONGJMP((env),(val))

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

//RUBY_EXTERN VALUE rb_cRubyVM;
//extern VALUE rb_cObject;
struct rb_ractor_struct; /* in vm_core.h */
struct rb_iseq_struct;   /* in vm_core.h */
struct rb_iseq_constant_body; /* in vm_core.h */
struct iseq_catch_table; /* in vm_core.h */
struct iseq_catch_table_entry;  /* in vm_core.h */
struct rb_call_data; /* in vm_callinfo*/
struct rb_callinfo; /* in vm_callinfo*/
struct rb_callinfo_kwarg;
struct rb_callinfo_cheat {
    VALUE flags;
    const struct rb_callinfo_kwarg *kwarg;
    VALUE mid;
    VALUE flag;
    VALUE argc;
};


struct rb_callinfo_kwarg_cheat {
    int keyword_len;
    VALUE keywords[];
};

struct st_table; /* st.h */

#ifndef rb_iseq_t
typedef struct rb_iseq_struct rb_iseq_t;
#define rb_iseq_t rb_iseq_t
#endif

struct rb_execution_context_struct; /* in vm_core.h */

#ifndef rb_execution_context_t
typedef struct rb_execution_context_struct rb_execution_context_t;
#define rb_execution_context_t rb_execution_context_t
#endif

#ifndef rb_ractor_t
typedef struct rb_ractor_struct rb_ractor_t;
#define rb_ractor_t rb_ractor_t
#endif

struct iseq_array{
    const rb_iseq_t *iseq;
    rb_execution_context_t *ec;
};

#define INT2FIX_CHEAT(i) (const VALUE)(const SIGNED_VALUE)(const long)((((const unsigned long)i) << 1) + RUBY_FIXNUM_FLAG)


enum rb_catch_type_cheat {
    CATCH_TYPE_RESCUE_CHEAT = INT2FIX_CHEAT(1),
    CATCH_TYPE_ENSURE_CHEAT = INT2FIX_CHEAT(2),
    CATCH_TYPE_RETRY_CHEAT  = INT2FIX_CHEAT(3),
    CATCH_TYPE_BREAK_CHEAT  = INT2FIX_CHEAT(4),
    CATCH_TYPE_REDO_CHEAT   = INT2FIX_CHEAT(5),
    CATCH_TYPE_NEXT_CHEAT   = INT2FIX_CHEAT(6)
};

struct iseq_catch_table_entry_cheat {
    enum rb_catch_type_cheat type;
    rb_iseq_t *iseq;

    unsigned int start;
    unsigned int end;
    unsigned int cont;
    unsigned int sp;
};


#ifdef __cplusplus
}
#endif // __cplusplus


#endif  /* INJECT_CHEAT_H */

