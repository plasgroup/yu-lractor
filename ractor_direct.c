#include "ruby/ruby.h"
#include "ruby/thread.h"
#include "ruby/ractor.h"
#include "ruby/thread_native.h"
#include "vm_core.h"
#include "eval_intern.h"
#include "vm_sync.h"
#include "ractor_core.h"
#include "internal/complex.h"
#include "internal/error.h"
#include "internal/gc.h"
#include "internal/hash.h"
#include "internal/rational.h"
#include "internal/struct.h"
#include "internal/thread.h"
#include "variable.h"
#include "transient_heap.h"
#include "internal/gc.h"
#include "ruby/ruby.h"
#include "ruby/ractor.h"
#include "vm_core.h"
#include "id_table.h"
#include "vm_debug.h"
#include "yjit.h"
#include "rjit.h"
#include "iseq.h"

#include "inject.h"
#ifdef LRACTOR_ENABLE
#include "ractor_direct.h"
VALUE rb_cRactor_Direct;
VALUE rb_cLRactor;

// static VALUE
// rb_ractor_direct_stop_all_spin(VALUE self)
// {

// }

bool 
is_Ractor_Direct(VALUE val)
{
    return rb_obj_class(val) == rb_cRactor_Direct;
}



void
rb_lractor_check_job_waitting(VALUE lractor)
{
    rb_lractor_t* ptr;
    TypedData_Get_Struct(lractor, rb_lractor_t, &lractor_data_type, ptr);
    rb_ractor_t** lractors_ptr = ptr->lractors_ptr;
    int th_num = ptr->thread_num;
    int cnt = 0;
    while (true)
    {
        for (int i = 0; i < th_num; ++i)
        {
            rb_ractor_t *r = lractors_ptr[i];
            // if (r->direct_ractor_utility.waitting_job)
            // {
            //     cnt++;
            // }
            if (r->direct_ractor_utility.lractor_status == lractor_reseved)
            {
                cnt = 0;
                break;
            }
            if (r->direct_ractor_utility.lractor_status != lractor_running )
            {
                cnt++;
            }
        }
        if (cnt == th_num) {
             for (int i = 0; i < th_num; ++i)
            {
                rb_ractor_t *r = lractors_ptr[i];
                r->direct_ractor_utility.lractor_status = lractor_waitting_job;
            }
            break;
        }
        else
            cnt = 0;
    }
}

void 
rb_lractor_check_job_finish(VALUE lractor)
{   
    rb_lractor_t* ptr;
    TypedData_Get_Struct(lractor, rb_lractor_t, &lractor_data_type, ptr);
    rb_ractor_t** lractors_ptr = ptr->lractors_ptr;
    int th_num = ptr->thread_num;

    //printf("main wait from cpp\n");
    inject_lractor_wait_for_finish_c(0);
    //printf("waked_up from cpp\n");
    while (true)
    {
        if (inject_lractors_get_finished_job_counter_c() == th_num)
        {
            break;
        }
    }
    for (int i = 0; i < th_num; ++i)
    {
        //printf("for loop %d\n", i);
        rb_ractor_t *r = lractors_ptr[i];
        if (r->direct_ractor_utility.lractor_status == lractor_has_exception)
        {
            //printf("for loop except%d\n", i);
            set_lractor_stop_all(true);
            //rb_gc_enable();
            rb_lractor_check_job_waitting(lractor);
            //printf("for loop try raise%d\n", i);
            rb_gc_enable();
            rb_raise(rb_eRuntimeError,"lractor exception");
        }       
    }
    for (int i = 0; i < th_num; ++i)
    {
        rb_ractor_t *r = lractors_ptr[i];
        r->direct_ractor_utility.lractor_status = lractor_waitting_job;
    }
    //printf("main waked\n");
    // while (true)
    // {
    //      //printf("while loop %d\n", th_num);
    //     for (int i = 0; i < th_num; ++i)
    //     {
    //         //printf("for loop %d\n", i);
    //         rb_ractor_t *r = lractors_ptr[i];
    //         if (r->direct_ractor_utility.lractor_status != lractor_running)
    //         {
    //             if (r->direct_ractor_utility.lractor_status == lractor_has_exception)
    //             {
    //                 //printf("for loop except%d\n", i);
    //                 set_lractor_stop_all(true);
    //                 //rb_gc_enable();
    //                 rb_lractor_check_job_waitting(lractor);
    //                 //printf("for loop try raise%d\n", i);
    //                 rb_raise(rb_eRuntimeError,"lractor exception");
    //             }
    //             else if (r->direct_ractor_utility.lractor_status == lractor_job_finished)
    //             {
    //                 //printf("for loop fin%d\n", i);
    //                 cnt++;
    //             }               
    //         }
    //     }
    //     //printf("cnt: %d\n", cnt);
    //     if (cnt == th_num) {
    //          for (int i = 0; i < th_num; ++i)
    //         {
    //             rb_ractor_t *r = lractors_ptr[i];
    //             r->direct_ractor_utility.lractor_status = lractor_waitting_job;
    //         }
    //         break;
    //     }
    //     else
    //         cnt = 0;
    // }
}

VALUE lractor_dummy_init_block = Qnil;



volatile bool lractor_stop_all = false;

bool 
lractor_stop_all_p()
{
    return lractor_stop_all;
}

void 
set_lractor_stop_all(bool s)
{
    lractor_stop_all = s;
}

void 
rb_lractor_gc_mark(void *ptr)
{
    rb_lractor_t* lractor_ptr = ptr;
    //rb_gc_mark(lractor_ptr->lractors); 
    rb_gc_mark(lractor_ptr->proc); 
    rb_gc_mark(lractor_ptr->self); 
    rb_gc_mark(lractor_ptr->shared_objs); 
    rb_gc_mark(lractor_ptr->last_result); 
    rb_gc_mark(lractor_ptr->output_array); 
    rb_gc_mark(lractor_ptr->output_range_hint_ary); 
}

VALUE
rb_lractor_new_threads(int th_num_raw)
{
    rb_gc_disable();
    if (lractor_dummy_init_block == Qnil)
    {
        lractor_dummy_init_block = iseqw_s_compile_direct(rb_usascii_str_new_cstr(""));
        rb_gc_register_address(&lractor_dummy_init_block);
    }
    if (inject_get_managed_lractors_num_c() < th_num_raw)
    {
        while (inject_get_managed_lractors_num_c() < th_num_raw)
        {
            //printf("inject_get_managed_lractors_num_c %d\n", inject_get_managed_lractors_num_c());
            VALUE rv = ractor_create_from_iseq_proc(GET_VM()->ractor.main_thread->ec, lractor_dummy_init_block);
            rb_ractor_t *r = RACTOR_PTR_PUB(rv);
            r->direct_ractor_utility.lractor_id = inject_get_managed_lractors_num_c();
            r->lractor_exec_info.lractor_id = r->direct_ractor_utility.lractor_id;
            inject_lractor_add_ractor_c(rv);
        }
    }
    rb_gc_enable();
    return Qnil;
}



VALUE 
rb_lractor_new(VALUE self)
{
    rb_lractor_t* ptr;
    VALUE ret = TypedData_Make_Struct(rb_cLRactor, rb_lractor_t, &lractor_data_type, ptr);
    ptr->lractors = inject_get_lractor_raw_ptr_c();
    ptr->lractors_ptr = (rb_ractor_t**)inject_convert_lractor_val2ptr_c();
    ptr->self = ret;
    ptr->thread_num = 0;
    ptr->last_result = Qnil;
    ptr->last_result_flat = Qnil;
    ptr->reserved_array_len = 512;
    ptr->output_array = Qnil;
    ptr->output_range_hint_ary = Qnil;
    return ret;
}


VALUE 
rb_lractor_worker_th(VALUE self, VALUE th_num)
{
    rb_lractor_new_threads(FIX2INT(th_num));
    rb_lractor_t* ptr;
    //VALUE ret = TypedData_Make_Struct(rb_cLRactor, rb_lractor_t, &lractor_data_type, ptr);
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    ptr->thread_num = FIX2INT(th_num);
    ptr->lractors_ptr = (rb_ractor_t**)inject_convert_lractor_val2ptr_c();
    return self;//rb_lractor_new_threads(FIX2INT(th_num));
}

void 
rb_lractor_hint_range_ary_verify(VALUE hint_ary)
{
    VM_ASSERT(RB_TYPE_P(hint_ary, T_ARRAY));
    long len = RARRAY_LEN(hint_ary);
    if (len == 0)
    {
        rb_raise(rb_eRuntimeError,"lractor range hint array length is 0");
    }
    for (long idx = 0; idx < len; ++idx)
    {
        VALUE range = RARRAY_AREF(hint_ary, idx);
        if (!rb_is_range_for_lractor(range)) {
            rb_raise(rb_eRuntimeError,"lractor range hint ary's elements should be a range object");
        }
        if (!rb_range_exclude_end_for_lractor_p(range))
        {
            rb_raise(rb_eRuntimeError,"lractor range hint should have excluded end");
        }
        if (idx > 0) {
            VALUE last_range = RARRAY_AREF(hint_ary, idx - 1);
            long last_end = rb_range_end_for_lractor(last_range);
            long current_beg = rb_range_begin_for_lractor(range);
            //printf("range:%ld %ld\n", last_end, current_beg);
            if (last_end != current_beg) {
                rb_raise(rb_eRuntimeError,"lractor range hints should be consecutive");
            }
        }
    } 
}

VALUE 
rb_lractor_new_with_range_hint(VALUE self, VALUE hint_ary)
{
    rb_lractor_hint_range_ary_verify(hint_ary);
    rb_lractor_t* ptr;
    VALUE ret = TypedData_Make_Struct(rb_cLRactor, rb_lractor_t, &lractor_data_type, ptr);
    ptr->lractors = inject_get_lractor_raw_ptr_c();
    ptr->lractors_ptr = (rb_ractor_t**)inject_convert_lractor_val2ptr_c();
    ptr->self = ret;
    ptr->thread_num = 0;
    ptr->last_result = Qnil;
    ptr->last_result_flat = Qnil;
    ptr->reserved_array_len = 512;
    ptr->output_array = Qnil;
    ptr->output_range_hint_ary = hint_ary;
    return rb_lractor_worker_th(ret, INT2FIX(RARRAY_LEN(hint_ary)));
}

VALUE 
rb_lractor_set_share_objs(int argc, VALUE *objs, VALUE self)
{
    //printf("rb_lractor_set_share_objs\n");
    rb_lractor_t* ptr;
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    //TO-DO assert argc > 1
    VALUE obj_ary = rb_ary_new_capa(argc + 1);
    rb_ary_resize(obj_ary, argc + 1);
    for (int i = 1; i < argc + 1; ++i)
    {
        RARRAY_ASET(obj_ary, i, objs[i - 1]);
    }
     RARRAY_ASET(obj_ary, 0, INT2FIX(-1));
     ptr->shared_objs = obj_ary;
     return self;
}

VALUE 
rb_lractor_launch_proc(VALUE self)
{
    rb_gc_disable();
    //printf("rb_lractor_launch_proc\n");
    if (rb_block_given_p())
    {
        #if (INJECT_CURRENT_SATITISC == INJECT_SATITISC_MAIN) || \
            (INJECT_CURRENT_SATITISC == INJECT_SATITISC_UNSAFE_FROZEN_CHECK) || \
            (INJECT_CURRENT_SATITISC == INJECT_SATITISC_UNSAFE_METHOD_CHECK) || \
            (INJECT_CURRENT_SATITISC == INJECT_SATITISC_UNSAFE)
          thread_time_stamp_record_point_c("proc_enter");
        #endif
        VALUE block = rb_block_proc();
        rb_lractor_t* ptr;
        TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
        int th_num = ptr->thread_num;
        ptr->proc = rb_proc_isolate_bang(block);
        rb_ractor_t** lractors_ptr = ptr->lractors_ptr;
        //printf("check waiting th:%d\n", ptr->thread_num);
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("check_waitting_enter");
        #endif
        rb_lractor_check_job_waitting(self);
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("check_waitting");
        thread_inc_name_point_c("check_waitting_enter","check_waitting", "check_job_waitting");
        #endif
        //printf("checked th:%d\n", ptr->thread_num);
        inject_lractor_status_notified_set_c(false);
        set_lractor_stop_all(false);
        #if (INJECT_CURRENT_SATITISC == INJECT_SATITISC_BARRIER_EXP)
            inject_init_barrier_holder_c(th_num);
            inject_barrier_phase_record_new_c();
            inject_barrier_phase_record_c(0);
        #endif
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("try_weakup");
         #endif
        VALUE output_ary;
        #if (INJECT_CURRENT_SATITISC == INJECT_STATISC_LRACTOR_RUN_DURATION)
            thread_timer_begin_rid_c(255);
            thread_timer_end_rid_c(255);
        #endif
        if (ptr->output_range_hint_ary != Qnil)
        {
            VALUE hint_ary = ptr->output_range_hint_ary;
            long len = RARRAY_LEN(hint_ary);
            long total_size = 0;
            for (long idx = 0; idx < len; ++idx) {
                total_size += rb_range_size_for_lractor(RARRAY_AREF(hint_ary, idx)); 
            }
            output_ary = rb_ary_new_capa(total_size);
            //printf("reserved_array_len%ld\n", ptr->reserved_array_len);
            ptr->output_array = output_ary;
            rb_ary_resize(output_ary, total_size);
        }else {
            output_ary = rb_ary_new_capa(ptr->reserved_array_len);
            //printf("reserved_array_len%ld\n", ptr->reserved_array_len);
            ptr->output_array = output_ary;
            rb_ary_resize(output_ary, ptr->reserved_array_len);
        }
        inject_lractors_finished_job_counter_reset_c();
        inject_lractors_ready_to_sync_result_counter_reset_c();
        inject_set_lractorlractor_bad_result_c(false);
        for (int i = 0; i < th_num; ++i)
        {
            rb_ractor_t *r = lractors_ptr[i];
            r->direct_ractor_utility.data_not_received = true;
            r->lractor_exec_info.args = ptr->shared_objs;
            r->lractor_exec_info.proc = ptr->proc;
            r->lractor_exec_info.lractor_id = i;
            //r->lractor_exec_info.self_notified = INJECT_NOT_NOTIFIED;
            r->lractor_exec_info.notify.next_offset_begin = NULL;
            r->lractor_exec_info.notify.offset_begin = -1;
            r->lractor_exec_info.total_lractors = th_num;
            r->lractor_exec_info.output_array = output_ary;
            r->lractor_exec_info.final_len = -1;
            r->lractor_exec_info.range_hint_array = ptr->output_range_hint_ary;
            if (i != 0)
            {
                lractors_ptr[i-1]->lractor_exec_info.notify.next_offset_begin = &(r->lractor_exec_info.notify.offset_begin);
            }
            
            //printf("try to wake up %d\n", i);
            //ractor_weakup_lractor(r);
        }
         //printf("try to wake up all lractor\n");
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("try_weakup");
         #endif
        inject_lractor_data_ready_set_c(true);
        inject_wake_up_all_lractor_for_work_c(0);
        //inject_wake_up_all_lractor_for_work_chain_c(0, 0);
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("weak_up_finish");
        thread_inc_name_point_c("try_weakup","weak_up_finish", "weakup_used");
        #endif
        //printf("check finish\n");
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("wait_worker_enter");
        #endif
        rb_lractor_check_job_finish(self);
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_SYNC
        thread_time_stamp_record_point_c("wait_worker_finish");
        thread_inc_name_point_c("wait_worker_enter","wait_worker_finish", "wait_worker_only");
        #endif
        //rb_lractor_check_job_finish(self);
        // printf("finished\n");
        inject_lractor_data_ready_set_c(false);
        set_lractor_stop_all(true);
        // printf("all stoped\n");
        VALUE ret = rb_ary_new_capa(th_num);
        rb_ary_resize(ret, th_num);
        for (int i = 0; i < th_num; ++i)
        {
            rb_ractor_t *r = lractors_ptr[i];
            RARRAY_ASET(ret, i, r->lractor_exec_info.result);
        }
        if (ptr->output_range_hint_ary == Qnil)
        {
            if (lractors_ptr[th_num-1]->lractor_exec_info.final_len != -1)
            {
                rb_ary_resize(ptr->output_array, lractors_ptr[th_num-1]->lractor_exec_info.final_len);
            }
        }
        //return ret;
        ptr->last_result = ret;
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_MAIN
        thread_time_stamp_record_point_c("proc_finish");
        thread_inc_name_point_c("proc_enter","proc_finish", "proc_used");
        #endif
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_UNSAFE_FROZEN_CHECK
        thread_time_stamp_record_point_c("proc_finish");
        thread_inc_name_point_c("proc_enter","proc_finish", "proc_used_unsafe_frozen");
        #endif
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_UNSAFE_METHOD_CHECK
        thread_time_stamp_record_point_c("proc_finish");
        thread_inc_name_point_c("proc_enter","proc_finish", "proc_used_unsafe_method");
        #endif
        #if INJECT_CURRENT_SATITISC == INJECT_SATITISC_UNSAFE
        thread_time_stamp_record_point_c("proc_finish");
        thread_inc_name_point_c("proc_enter","proc_finish", "proc_used_unsafe");
        #endif
        #if (INJECT_CURRENT_SATITISC == INJECT_SATITISC_BARRIER_EXP)
            inject_barrier_phase_record_c(3);
        #endif
    }
    rb_gc_enable();
    return self;
}


VALUE
rb_lractor_get_workers_result(VALUE self)
{
    rb_lractor_t* ptr;
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    return ptr->last_result;
}

bool 
rb_lractor_check_flatable_ary_p(VALUE ary)
{
    if (!RB_TYPE_P(ary, T_ARRAY))
    {
        return false;
    }
    int64_t len = RARRAY_LEN(ary);
    RARRAY_PTR_USE(ary, ptr,
        {
            for (int64_t i = 0; i < len; ++i)
            {
                if (!RB_TYPE_P(ptr[i], T_ARRAY))
                {
                    return false;
                }
            }
        }
    );
    return true;
}

VALUE 
lractor_get_workers_last_result_flat(VALUE self)
{
    rb_lractor_t* ptr;
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    VALUE last_result = ptr->last_result;
    if (last_result != Qnil)
    {
        if (last_result != Qnil)
        {
            //thread_time_stamp_record_point_c("flat_enter");
            if (rb_lractor_check_flatable_ary_p(last_result))
            {
                ptr->last_result_flat = inject_lractor_flat_result_parallel_c(last_result);
            }
            //thread_time_stamp_record_point_c("flat_finish");
            //thread_inc_name_point_c("flat_enter","flat_finish", "flat_use");
        }
        return ptr->last_result_flat;
    }
    return Qnil;
}

VALUE
lractor_output_array(VALUE self)
{
    rb_lractor_t* ptr;
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    return ptr->output_array;
}

void
rb_lractor_schduler_new_task(VALUE block, VALUE args, VALUE th_num)
{
    // to-do
}





VALUE 
rb_lractor_local_flag_clear(VALUE v)
{
    return rb_lractor_flag_clear(v);
}

VALUE
rb_lractor_reserve_output_array_len(VALUE self, VALUE len)
{
    rb_lractor_t* ptr;
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    if (FIX2LONG(len) > ptr->reserved_array_len)
        ptr->reserved_array_len = FIX2LONG(len);
    return self;
}

VALUE
rb_lractor_output_range_hint(VALUE self, VALUE ary)
{
    rb_lractor_t* ptr;
    TypedData_Get_Struct(self, rb_lractor_t, &lractor_data_type, ptr);
    rb_lractor_hint_range_ary_verify(ary);
    ptr->output_range_hint_ary = ary;
    return self;
}

void Init_LRactor(void)
{
    rb_cLRactor = rb_define_class("LRactor", rb_cObject);
    rb_undef_alloc_func(rb_cLRactor);
    rb_define_singleton_method(rb_cLRactor, "new", rb_lractor_new, 0);
    rb_define_method(rb_cLRactor, "worker", rb_lractor_worker_th, 1);
    rb_define_method(rb_cLRactor, "new_workers_by_range_hint", rb_lractor_new_with_range_hint, 1);
    rb_define_method(rb_cLRactor, "share", rb_lractor_set_share_objs, -1);
    rb_define_method(rb_cLRactor, "launch", rb_lractor_launch_proc, 0);
    rb_define_method(rb_cLRactor, "get_result_array", rb_lractor_get_workers_result, 0);
    rb_define_method(rb_cLRactor, "get_flat_result_array",lractor_get_workers_last_result_flat, 0);
    rb_define_method(rb_cLRactor, "output_len_reserve_hint",rb_lractor_reserve_output_array_len, 1);
    rb_define_method(rb_cLRactor, "output_array",lractor_output_array, 0);
}   
#endif