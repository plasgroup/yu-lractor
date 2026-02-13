#ifndef INJECT_CPP_H
#define INJECT_CPP_H


#ifndef DISABLE_LRACTOR
    #define LRACTOR_COMPILE
#endif

#ifdef LRACTOR_COMPILE

#define LRACTOR_ENABLE
#define LRACTOR_STATISC
#define INJECT_TIMER_ENABLE
#endif

#include <stdint.h>
#include "ruby.h"

#define LRACTOR_ARRAY_AUTO_EXPAND

#define LRACTOR_FINISHED 2
#define LRACTOR_EXCEPTION 1


#define INJECT_SATITISC_NONE 0
#define INJECT_SATITISC_MAIN 1
#define INJECT_SATITISC_CALC 2
#define INJECT_SATITISC_CALC_FLAG_CLEAR 3
#define INJECT_SATITISC_LRACTOR_SYNC 4
#define INJECT_SATITISC_JOB 5
#define INJECT_SATITISC_SYNC 6
#define INJECT_SATITISC_LRACTOR_TIME 7
#define INJECT_STATISC_LRACTOR_RESULT 8
#define INJECT_STATISC_LRACTOR_RUN_DURATION 9
#define INJECT_STATISC_LRACTOR_ARRAY_EXPAND 10
#define INJECT_STATISC_LRACTOR_ARRAY_HINT_COPY 11
#define INJECT_SATITISC_FLAG_CLEAR 12
#define INJECT_SATITISC_UNSAFE_FROZEN_CHECK 13
#define INJECT_SATITISC_UNSAFE_METHOD_CHECK 14
#define INJECT_SATITISC_UNSAFE 15
#define INJECT_SATITISC_BARRIER_EXP 16

#ifdef LRACTOR_STATISC
#include "inject_lractor_statisc.h"
#else
#define INJECT_CURRENT_SATITISC INJECT_SATITISC_NONE
#endif

#define INJECT_NOTIFIED 1
#define INJECT_NOT_NOTIFIED 0
//#define USING_OBJECT_64_FLAG 1
#define ATT

#ifdef ATT

#define ATT_RACTOR_STATISTICS 0
#define USE_DIRECT_EXP 1
#define ATT_FLAG (1)

//#define ATT_INSN_DEBUG

#ifdef ATT_INSN_DEBUG

#define ATT_INSN_DEBUG_FLAG (1)

#else

#define ATT_INSN_DEBUG_FLAG (0)

#endif // ATT_INSN_DEBUG


#else

#define ATT_FLAG (0)

#endif // ATT

#define SPRINT_ADDR_ARG(addr) ((size_t)addr>>32),((size_t)addr&0xFFFFFFFF)


#define ATT_TRACE_GETLOCAL (1)
#define ATT_TRACE_SENDLOCAL (2)
#define ATT_TRACE_SEND_BEFORE (3)
#define ATT_TRACE_SEND_AFTER (4)
#define ATT_TRACE_SETLOCAL_AFTER (5)
#define ATT_TRACE_ASET_AFTER (5)


#define ATT_DIRECT_RUN (255)
#define ATT_DIRECT_RUN_EXIT (256)

#define ATT_RACTOR_DIRECT (257)

#define ATT_ANALYSIS_ONLY_MAP (1)
#define ATT_ANALYSIS_NO_SIDE_EFFECT (2)
#define ATT_ANALYSIS_ALLOW_HIDDEN (3)



RUBY_EXTERN bool att_call_p;
RUBY_EXTERN  struct att_options att_opts;


#ifndef rb_iseq_t
typedef struct rb_iseq_struct rb_iseq_t;
#define rb_iseq_t rb_iseq_t
#endif

#ifdef LRACTOR_ENABLE


void enable_builtin_method_defined_flag();
void disable_builtin_method_defined_flag();
bool _builtin_method_defined_flag();

bool rb_inject_get_is_ractor_direct();

int rb_inject_get_lractor_id();

void inject_lractor_add_ractor_c(VALUE r);
int inject_get_managed_lractors_num_c();
VALUE* inject_get_lractor_raw_ptr_c();


void inject_wake_up_main_c(void (*func)());
void inject_lractor_wait_for_finish_c(void (*func)());

void inject_lractor_data_ready_set_c(bool f);
void inject_wake_up_all_lractor_for_work_c(void (*func)());
void inject_lractor_wait_for_work_c(void (*func)(), bool* data_not_received);
bool inject_lractor_data_ready_p();

void enable_builtin_method_defined_flag();
void disable_builtin_method_defined_flag();
bool _builtin_method_defined_flag();
void inject_lractor_status_notified_set_c(bool f);

VALUE inject_lractor_flat_result_parallel_c(VALUE lractor_result);
void** inject_convert_lractor_val2ptr_c();
void** inject_get_lractors_raw_ptr_c();
void* inject_get_lractor_cv_mtx_i_c(size_t i);
void* inject_get_lractor_cv_i_c(size_t i);
void inject_lractor_wait_sync_result_c(size_t rid, int64_t* next_begin_ptr);
void inject_weak_up_lractor_sync_result_c(size_t rid, int64_t *next_begin_ptr, int64_t next_begin);


void inject_lractor_wait_sync_result_polling_c(size_t rid, int64_t* next_begin_ptr);
void inject_weak_up_lractor_sync_result_polling_c(size_t rid, int64_t *next_begin_ptr, int64_t next_begin);

void inject_wake_up_all_lractor_for_work_chain_c(size_t rid, void (*func)());
void inject_wake_up_all_lractor_for_cleanup_chian_c(void (*func)());
void inject_lractor_wait_for_work_chain_c(size_t rid, void (*func)(), bool* data_not_received);
void inject_lractor_wait_for_work_polling_c(void (*func)(), bool* data_not_received);

void inject_wake_up_all_lractor_for_cleanup_c(void (*func)());
bool inject_lractor_clean_up_p();
void inject_set_lractor_clean_up_c(bool f);

void inject_lractors_finished_job_counter_reset_c();
void inject_lractors_finished_job_counter_inc_c();
int64_t inject_lractors_get_finished_job_counter_c();

bool inject_lractor_lractor_bad_result_c();
void inject_set_lractorlractor_bad_result_c(bool f);



int64_t inject_lractors_get_ready_to_sync_result_counter_c();
void inject_lractors_ready_to_sync_result_counter_reset_c();
void inject_lractors_ready_to_sync_result_counter_inc_c();



//impl in range.c
//impl in range.c
bool rb_is_range_for_lractor(VALUE range);
long rb_range_begin_for_lractor(VALUE range);
long rb_range_end_for_lractor(VALUE range);
bool rb_range_exclude_end_for_lractor_p(VALUE range);
long rb_range_size_for_lractor(VALUE range);

#ifdef INJECT_TIMER_ENABLE
uint64_t inject_global_hrc_timer_now_c();
void thread_timer_begin_rid_c(size_t rid);
void thread_timer_end_rid_c(size_t rid);
void thread_time_stamp_record_point_c(const char* name);
void thread_inc_name_point_c(const char* from, const char* to, const char* name);

size_t  inject_global_new_hrc_timer_c();
void inject_global_remove_hrc_timer_c(size_t pos);
void inject_global_hrc_timer_begin_c(size_t pos);
void  inject_global_hrc_timer_end_c(size_t pos);
uint64_t  inject_global_hrc_timer_result_c(size_t pos);
void global_sync_timer_add_c(uint64_t time);
uint64_t get_global_sync_timer_c();

void thread_timer_begin_c();
void thread_timer_end_c();

void thread_timer_begin_name_c(const char*);
void thread_timer_end_name_c(const char*);

void inject_init_barrier_holder_c(int64_t worker_num);
void inject_init_barrier_arrive_c();

void inject_barrier_phase_record_new_c();

void inject_barrier_phase_record_c(int phase);

void inject_barrier_arrive_doall_c();

void inject_barrier_arrive_reduction_c();

#endif //INJECT_TIMER_ENABLE

#endif

#endif  /* INJECT_CPP_H */
