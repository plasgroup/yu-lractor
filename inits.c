/**********************************************************************

  inits.c -

  $Author$
  created at: Tue Dec 28 16:01:58 JST 1993

  Copyright (C) 1993-2007 Yukihiro Matsumoto

**********************************************************************/

#include "internal/inits.h"
#include "ruby.h"
#include "builtin.h"
#include "inject.h"
static void Init_builtin_prelude(void);
#include "prelude.rbinc"

#define CALL(n) {void Init_##n(void); Init_##n();}

void
rb_call_inits(void)
{
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(default_shapes);
    CALL(Thread_Mutex);
#if USE_TRANSIENT_HEAP
    CALL(TransientHeap);
#endif
    CALL(vm_postponed_job);
#ifdef LRACTOR_ENABLE
    disable_builtin_method_defined_flag();
#endif
    CALL(Method);
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(RandomSeedCore);
    CALL(encodings);
    CALL(sym);
    CALL(var_tables);
    CALL(Object);
    CALL(top_self);
    CALL(Encoding);
    CALL(Comparable);
    CALL(Enumerable);
    CALL(String);
    CALL(Exception);
    CALL(eval);
    CALL(jump);
    CALL(Numeric);
    CALL(Bignum);
    CALL(syserr);
    CALL(Array);
    CALL(Hash);
    CALL(Struct);
    CALL(Regexp);
    CALL(pack);
    CALL(transcode);
    CALL(marshal);
    CALL(Range);
#ifdef LRACTOR_ENABLE
    disable_builtin_method_defined_flag();
#endif
    CALL(IO);
    CALL(IO_Buffer)
    CALL(Dir);
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(Time);
#ifdef LRACTOR_ENABLE
    disable_builtin_method_defined_flag();
#endif
    CALL(Random);
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(signal);
    CALL(load);
#ifdef LRACTOR_ENABLE
    disable_builtin_method_defined_flag();
#endif
    CALL(Proc);
    CALL(Binding);
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(Math);
    CALL(GC);
    CALL(WeakMap);
    CALL(Enumerator);
#ifdef LRACTOR_ENABLE
    disable_builtin_method_defined_flag();
#endif
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(Ractor);
    CALL(VM);
#ifdef LRACTOR_ENABLE
    disable_builtin_method_defined_flag();
#endif
    CALL(ISeq);
    CALL(Thread);
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif
    CALL(Fiber_Scheduler);
    CALL(process);
    CALL(Cont);
    CALL(Rational);
    CALL(Complex);
    CALL(MemoryView);
    CALL(version);
    CALL(vm_trace);
    CALL(vm_stack_canary);
    CALL(ast);
    CALL(gc_stress);
    CALL(shape);

    // enable builtin loading
    CALL(builtin);
#ifdef LRACTOR_ENABLE
    CALL(LRactor);
    disable_builtin_method_defined_flag();
#endif
    // CALL(IO);
    // CALL(IO_Buffer);
    // CALL(Method);
    // CALL(Random);
    // CALL(Dir);
    // CALL(Proc);
    // CALL(Binding);
    // CALL(WeakMap);
    // CALL(Enumerator);
    // CALL(ISeq);
    // CALL(Thread);
}

void
rb_call_builtin_inits(void)
{
#ifdef LRACTOR_ENABLE
    enable_builtin_method_defined_flag();
#endif

#define BUILTIN(n) CALL(builtin_##n)
    BUILTIN(gc);
    BUILTIN(ractor);
    BUILTIN(numeric);
    BUILTIN(io);
    BUILTIN(dir);
    BUILTIN(ast);
    BUILTIN(trace_point);
    BUILTIN(pack);
    BUILTIN(warning);
    BUILTIN(array);
    BUILTIN(kernel);
    BUILTIN(symbol);
    BUILTIN(timev);
    BUILTIN(thread_sync);
    BUILTIN(yjit);
    BUILTIN(nilclass);
    BUILTIN(marshal);
#if USE_RJIT
    BUILTIN(rjit_c);
    BUILTIN(rjit);
#endif
    Init_builtin_prelude();
#ifdef LRACTOR_ENABLE
    BUILTIN(inject_c);
    disable_builtin_method_defined_flag();
#endif
}
#undef CALL