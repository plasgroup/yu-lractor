
#include "eval_intern.h"
#include "id_table.h"
#include "internal.h"
#include "internal/bits.h"
#include "internal/class.h"
#include "internal/compile.h"
#include "internal/error.h"
#include "internal/file.h"
#include "internal/gc.h"
#include "internal/hash.h"
#include "internal/parse.h"
#include "internal/range.h"
#include "internal/sanitizers.h"
#include "internal/string.h"
#include "internal/symbol.h"
#include "internal/thread.h"
#include "internal/variable.h"
#include "internal/vm.h"
#include "internal/proc.h"
//#include "mjit.h"
#include "ruby/util.h"
#include "vm_core.h"
#include "ractor_core.h"
#include "vm_callinfo.h"
#include "vm_insnhelper.h"
#include "vm_sync.h"
#include "yjit.h"
#include "ruby/ractor.h"
#include "builtin.h"
#include "insns.inc"
#include "insns_info.inc"
#include "internal/cmdlineopt.h"
#include "ruby_atomic.h"
#include "iseq.h"

#ifdef LRACTOR_ENABLE

#include "inject.h"

#include "inject_inside.h"
// #include "inject_ractor_statistic.h"

#include "ractor_direct.h"




size_t  inject_global_new_hrc_timer_c()
{
    return inject_global_new_hrc_timer();
}

void inject_global_remove_hrc_timer_c(size_t pos)
{
    inject_global_remove_hrc_timer(pos);
}
void inject_global_hrc_timer_begin_c(size_t pos)
{
    inject_global_hrc_timer_begin(pos);
}
void  inject_global_hrc_timer_end_c(size_t pos)
{
    inject_global_hrc_timer_end(pos);
}
uint64_t  inject_global_hrc_timer_result_c(size_t pos)
{
    return inject_global_hrc_timer_result(pos);
}
void global_sync_timer_add_c(uint64_t time)
{
    global_sync_timer_add(time);
}

uint64_t get_global_sync_timer_c()
{
    return get_global_sync_timer();
}

void thread_timer_begin_c()
{
    thread_timer_begin();
}
void thread_timer_end_c()
{
    thread_timer_end();
}

void thread_timer_begin_rid_c(size_t rid)
{
    thread_timer_begin_rid(rid);
}
void thread_timer_end_rid_c(size_t rid)
{
    thread_timer_end_rid(rid);
}

VALUE 
thread_timer_rid_clear_c(VALUE self)
{
    thread_timer_rid_clear();
    return Qnil;
}

void thread_timer_begin_name_c(const char* name)
{
    thread_timer_begin_name(name);
}
void thread_timer_end_name_c(const char* name)
{
    thread_timer_end_name(name);
}


// static VALUE 
// rb_injected_investigate_size_pools_allocatable_pages(VALUE self, VALUE idx)
// { 
//     GET_VM()->objspace->size_pools;
//     //return INT2FIX(GET_VM()->objspace->size_pools[FIX2INT(idx)]->allocatable_pages);
// }

uint64_t inject_global_hrc_timer_now_c()
{
    return inject_global_hrc_timer_now();
}

void 
thread_time_stamp_record_point_c(const char* name)
{
    thread_time_stamp_record_point(name);
}

void 
thread_inc_name_point_c(const char* from, const char* to, const char* name)
{
    thread_inc_name_point(from, to, name);
}


rb_ractor_t*
INJRCT_RACTOR_PTR(VALUE self)
{
    return RACTOR_PTR_PUB(self);
}

bool 
inject_check_direct_ractor_exception_p(rb_ractor_t* r)
{
    return r->direct_ractor_utility.has_exception;
}

bool 
inject_check_direct_ractor_end_p(rb_ractor_t* r)
{
    return r->direct_ractor_utility.is_end;
}

void inject_gc_register_address(VALUE *addr)
{
    rb_gc_register_address(addr);
}

void inject_gc_unregister_address(VALUE *addr)
{
    rb_gc_unregister_address(addr);
}




bool rb_inject_get_is_ractor_direct()
{
    return GET_RACTOR()->direct_ractor_utility.is_ractor_direct;
}


int rb_inject_get_lractor_id()
{
    return  GET_RACTOR()->direct_ractor_utility.lractor_id;
}

void 
inject_lractor_add_ractor_c(VALUE r)
{
    inject_lractor_add_ractor(r);
}

int 
inject_get_managed_lractors_num_c()
{
    return inject_get_managed_lractors_num();
}

VALUE* 
inject_get_lractor_raw_ptr_c()
{
    return inject_get_lractor_raw_ptr();
}

void** inject_get_lractors_raw_ptr_c()
{
    return inject_get_lractors_raw_ptr();
}
void
inject_lractor_init_managed_c()
{
    inject_lractor_init_managed();
}

void
inject_wake_up_main_c(void (*func)())
{
    inject_wake_up_main(func);
}

void
inject_lractor_wait_for_finish_c(void (*func)())
{
    inject_lractor_wait_for_finish(func);
}

void inject_lractor_status_notified_set_c(bool f)
{
    inject_lractor_status_notified_set(f);
}

VALUE
inject_lractor_flat_result_parallel_c(VALUE lractor_result)
{
    return inject_lractor_flat_result_parallel(lractor_result);
}

void* inject_pub_ractor_c(VALUE r)
{
    return (void*)RACTOR_PTR_PUB(r);
}

void** inject_convert_lractor_val2ptr_c()
{
    return inject_convert_lractor_val2ptr();
}

void* inject_get_lractor_cv_mtx_i_c(size_t i)
{
    return inject_get_lractor_cv_mtx_i(i);
}
void* inject_get_lractor_cv_i_c(size_t i)
{
    return inject_get_lractor_cv_i(i);
}
void inject_lractor_wait_sync_result_c(size_t rid, int64_t* next_begin_ptr)
{
    inject_lractor_wait_sync_result(rid, next_begin_ptr);
}
void inject_weak_up_lractor_sync_result_c(size_t rid, int64_t *next_begin_ptr, int64_t next_begin)
{
    inject_weak_up_lractor_sync_result(rid, next_begin_ptr, next_begin);
}


void inject_lractor_wait_sync_result_polling_c(size_t rid, int64_t* next_begin_ptr)
{
    inject_lractor_wait_sync_result_polling(rid, next_begin_ptr);
}
void inject_weak_up_lractor_sync_result_polling_c(size_t rid, int64_t *next_begin_ptr, int64_t next_begin)
{
    inject_weak_up_lractor_sync_result_polling(rid, next_begin_ptr, next_begin);
}


void inject_wake_up_all_lractor_for_work_chain_c(size_t rid, void (*func)())
{
    inject_wake_up_all_lractor_for_work_chain(rid, func);
}
void inject_wake_up_all_lractor_for_cleanup_chian_c(void (*func)())
{
    inject_wake_up_all_lractor_for_cleanup_chian(func);
}
void inject_lractor_wait_for_work_chain_c(size_t rid, void (*func)(), bool* data_not_received)
{
    inject_lractor_wait_for_work_chain(rid, func, data_not_received);
}


void inject_lractor_data_ready_set_c(bool f)
{
    inject_lractor_data_ready_set(f);
}

void inject_wake_up_all_lractor_for_work_c(void (*func)())
{
    inject_wake_up_all_lractor_for_work(func);
}

void inject_lractor_wait_for_work_c(void (*func)(), bool* data_not_received)
{
    inject_lractor_wait_for_work(func, data_not_received);
}

bool inject_lractor_data_ready_p()
{
    return inject_lractor_data_ready();
}

void inject_lractor_wait_for_work_polling_c(void (*func)(), bool* data_not_received)
{
    inject_lractor_wait_for_work_polling(func, data_not_received);
}

void inject_wake_up_all_lractor_for_cleanup_c(void (*func)())
{
    inject_wake_up_all_lractor_for_cleanup(func);
}
bool inject_lractor_clean_up_p()
{
    return inject_lractor_clean_up();
}
void inject_set_lractor_clean_up_c(bool f)
{
    inject_set_lractor_clean_up(f);
}

void inject_lractors_finished_job_counter_reset_c()
{
    inject_lractors_finished_job_counter_reset();
}
void inject_lractors_finished_job_counter_inc_c()
{
    inject_lractors_finished_job_counter_inc();
}
int64_t inject_lractors_get_finished_job_counter_c()
{
    return inject_lractors_get_finished_job_counter();
}

bool inject_lractor_lractor_bad_result_c()
{
    return inject_lractor_lractor_bad_result();
}
void inject_set_lractorlractor_bad_result_c(bool f)
{
    inject_set_lractorlractor_bad_result(f);
}

int64_t inject_lractors_get_ready_to_sync_result_counter_c()
{
    return inject_lractors_get_ready_to_sync_result_counter();
}
void inject_lractors_ready_to_sync_result_counter_reset_c()
{
    inject_lractors_ready_to_sync_result_counter_reset();
}
void inject_lractors_ready_to_sync_result_counter_inc_c()
{
    inject_lractors_ready_to_sync_result_counter_inc();
}

bool builtin_method_defined_flag = false;

void 
enable_builtin_method_defined_flag()
{
    builtin_method_defined_flag = true;
}

void 
disable_builtin_method_defined_flag()
{
    builtin_method_defined_flag = false;
}

bool _builtin_method_defined_flag()
{
    return builtin_method_defined_flag;
}

void inject_init_barrier_holder_c(int64_t worker_num)
{
     inject_init_barrier_holder(worker_num);
}
void inject_init_barrier_arrive_c()
{
    inject_init_barrier_arrive();
}


void inject_barrier_phase_record_new_c()
{
    inject_barrier_phase_record_new();
}

void inject_barrier_phase_record_c(int phase)
{
    inject_barrier_phase_record(phase);
}

void inject_barrier_arrive_doall_c()
{
    inject_barrier_arrive_doall();
}

void inject_barrier_arrive_reduction_c()
{
    inject_barrier_arrive_reduction();
}

VALUE rb_cInject;

void
Init_builtin_inject_c(void)
{
    rb_cInject = rb_define_class_under(rb_cRubyVM, "Inject", rb_cObject);
    //rb_cInject = rb_define_class("Inject",rb_cObject);
    
    rb_define_singleton_method(rb_cInject, "thread_timer_report_by_begin", get_thread_timer_report_by_begin, 0);
    rb_define_singleton_method(rb_cInject, "thread_timer_report_by_begin_rid", get_thread_timer_report_by_begin_rid, 0);
    rb_define_singleton_method(rb_cInject, "thread_timer_report_by_begin_all", get_thread_timer_report_by_begin_name_all, 0);
    rb_define_singleton_method(rb_cInject, "thread_inc_name_point_report", get_thread_inc_name_point_report, 0);
    rb_define_singleton_method(rb_cInject, "thread_inc_name_point_report_map_array", get_thread_inc_name_point_report_map_array, 0);
    rb_define_singleton_method(rb_cInject, "thread_time_stamp_clear", thread_time_stamp_clear, 0);
    rb_define_singleton_method(rb_cInject, "thread_timer_rid_clear", thread_timer_rid_clear_c, 0);
    rb_define_singleton_method(rb_cInject, "get_barrier_phase_record", get_barrier_phase_record, 2);
    //#if ATT_RACTOR_STATISTICS
    
    
    inject_lractor_init_managed_c();
    //#endif
}

#endif