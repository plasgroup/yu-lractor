#ifndef RACTOR_DIRECT_H
#define RACTOR_DIRECT_H


#include "vm_core.h"
//typedef struct rb_ractor_direct_struct rb_ractor_direct_t;

#ifndef rb_ractor_direct_t
typedef struct rb_ractor_direct_struct rb_ractor_direct_t;
#define rb_ractor_direct_t rb_ractor_direct_t
#endif


#ifndef rb_lractor_t
typedef struct rb_lractor_struct rb_lractor_t;
#define rb_lractor_t rb_lractor_t
#endif

struct rb_ractor_direct_struct {
   VALUE self;
   VALUE rb_value;
   VALUE copyed;
   void* lock;
};

void rb_lractor_gc_mark(void *ptr);

static const rb_data_type_t ractor_direct_data_type = {
    "rb_ractor_direct",
    {rb_lractor_gc_mark, 0, 0, 0},
    0, 0, RUBY_TYPED_FREE_IMMEDIATELY
};

VALUE rb_ractor_direct_new(VALUE obj);
VALUE rb_ractor_direct_exp_get_dup_obj();
VALUE rb_ractor_direct_exp_get_wrapper();


struct rb_lractor_struct {
   VALUE self;
   VALUE proc;
   VALUE shared_objs;
   VALUE* lractors;
   rb_ractor_t** lractors_ptr;
   VALUE last_result;
   VALUE last_result_flat;
   void* lock;
   int thread_num;
   int64_t reserved_array_len;
   VALUE output_array;
   VALUE output_range_hint_ary;
};


static const rb_data_type_t lractor_data_type = {
    "rb_lractor",
    {rb_lractor_gc_mark, 0, 0, 0},
    0, 0, RUBY_TYPED_FREE_IMMEDIATELY
};


bool lractor_stop_all_p();

void set_lractor_stop_all(bool s);

#endif  //RACTOR_DIRECT_H