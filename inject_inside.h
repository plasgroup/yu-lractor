#ifndef INJECT_INSIDE_CPP_H
#define INJECT_INSIDE_CPP_H

#include "ruby.h"
//#define STD_DEBUG_MESSAGE

#ifdef STD_DEBUG_MESSAGE
#define DEBUG_MESSAGE(expr) do{\
                            if (inject_debug_message_is_on()) {\
                            {expr;}\
                            }}\
                            while(0)
#else
#define DEBUG_MESSAGE(expr) do\
                            {}\
                            while(0)
#endif // STD_DEBUG_MESSAGE

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus



#include "inject_cheat.h"

#include "inject.h"

typedef struct rb_iseq_param_keyword rb_seq_param_keyword_struct;


#ifdef INJECT_TIMER_ENABLE
size_t  inject_global_new_hrc_timer();
void inject_global_remove_hrc_timer(size_t pos);
void inject_global_hrc_timer_begin(size_t pos);
void  inject_global_hrc_timer_end(size_t pos);
uint64_t  inject_global_hrc_timer_result(size_t pos);
void global_sync_timer_add(uint64_t time);
uint64_t get_global_sync_timer();

void thread_timer_begin();
void thread_timer_end();
VALUE get_thread_timer_report_by_begin(VALUE);

VALUE get_thread_timer_report_by_begin_rid(VALUE self);

void thread_timer_begin_rid(size_t rid);
void thread_timer_end_rid(size_t rid);
void thread_timer_rid_clear();

void thread_timer_begin_name(const char*);
void thread_timer_end_name(const char*);
VALUE get_thread_timer_report_by_begin_name_all(VALUE);

uint64_t inject_global_hrc_timer_now();
void thread_time_stamp_record_point(const char* name);
void thread_inc_name_point(const char* from, const char* to, const char* name);
VALUE get_thread_inc_name_point_report(VALUE);
#endif //INJECT_TIMER_ENABLE

rb_ractor_t* INJRCT_RACTOR_PTR(VALUE self);

bool is_Ractor_Direct(VALUE val); // ractor_direct.c
/* ractor_direct.c */


void inject_lractor_add_ractor(VALUE r);
int inject_get_managed_lractors_num();
VALUE* inject_get_lractor_raw_ptr();

void inject_lractor_init_managed();

void inject_wake_up_main(void (*func)());
void inject_lractor_wait_for_finish(void (*func)());
void inject_lractor_status_notified_set(bool f);

VALUE inject_lractor_flat_result_parallel(VALUE);

void* inject_pub_ractor_c(VALUE);
void** inject_convert_lractor_val2ptr();
void** inject_get_lractors_raw_ptr();

void inject_lractor_data_ready_set(bool f);
void inject_wake_up_all_lractor_for_work(void (*func)());
void inject_lractor_wait_for_work(void (*func)(), bool* data_not_received);

void* inject_get_lractor_cv_mtx_i(size_t i);
void* inject_get_lractor_cv_i(size_t i);
void inject_lractor_wait_sync_result(size_t rid, int64_t* next_begin_ptr);
void inject_weak_up_lractor_sync_result(size_t rid, int64_t *next_begin_ptr, int64_t next_begin);


void inject_lractor_wait_sync_result_polling(size_t rid, int64_t* next_begin_ptr);
void inject_weak_up_lractor_sync_result_polling(size_t rid, int64_t *next_begin_ptr, int64_t next_begin);

void inject_wake_up_all_lractor_for_work_chain(size_t rid, void (*func)());
void inject_wake_up_all_lractor_for_cleanup_chian(void (*func)());
void inject_lractor_wait_for_work_chain(size_t rid, void (*func)(), bool* data_not_received);


bool inject_lractor_data_ready();

void inject_wake_up_all_lractor_for_cleanup(void (*func)());
bool inject_lractor_clean_up();
void inject_set_lractor_clean_up(bool f);

void inject_lractor_wait_for_work_polling(void (*func)(), bool* data_not_received);

void inject_lractors_finished_job_counter_reset();
void inject_lractors_finished_job_counter_inc();
int64_t inject_lractors_get_finished_job_counter();


int64_t inject_lractors_get_ready_to_sync_result_counter();
void inject_lractors_ready_to_sync_result_counter_reset();
void inject_lractors_ready_to_sync_result_counter_inc();

bool inject_lractor_lractor_bad_result();
void inject_set_lractorlractor_bad_result(bool f);

VALUE thread_time_stamp_clear(VALUE);
VALUE get_thread_inc_name_point_report_map_array(VALUE self);


void inject_init_barrier_holder(int64_t worker_num);
void inject_init_barrier_arrive();

void inject_barrier_arrive_doall();

void inject_barrier_arrive_reduction();


void inject_barrier_phase_record_new();

void inject_barrier_phase_record(int phase);

VALUE get_barrier_phase_record(VALUE self, VALUE ignore, VALUE div);


#ifdef __cplusplus
}
#endif // __cplusplus


#endif  /* INJECT_CPP_H */
