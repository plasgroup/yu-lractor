#include <cstring>
#include <algorithm>
#include <iostream>
#include <string>
#include <ranges>
#include <map>
#include <tuple>
#include <algorithm>
#include <vector>
#include <array>
#include <unordered_map>
#include <format>
#include <charconv>
#include <string_view>
#include <cstring>
#include <thread>
#include <mutex>
#include <atomic>
#include <initializer_list>
#include <utility>
#include <chrono>
#include <random>
#include "inject_inside.h"
#include <chrono>
#include <print>
#include <shared_mutex>
#include <queue>
#include <condition_variable>
#include <barrier>
/// auto gen for original_insn_labels
//const std::string original_insn_names []
//constexpr int i*n*s*n_len
//const int original_insn_len []



using namespace std::literals;

#ifdef LRACTOR_ENABLE

using hrc_t = std::chrono::time_point<std::chrono::high_resolution_clock>;

struct hrc_timer{
    hrc_t begin;
    hrc_t end;
};


std::vector<hrc_timer> hrc_holder;
std::queue<size_t> inject_hrc_reuse_pool;
std::mutex hrc_mtx;
extern "C" size_t 
inject_global_new_hrc_timer()
{
    std::lock_guard lock(hrc_mtx);
    auto pos = hrc_holder.size();
    if (!inject_hrc_reuse_pool.empty())
    {
        pos = inject_hrc_reuse_pool.front();
        inject_hrc_reuse_pool.pop();
        return pos;
    } else
    {
        hrc_holder.emplace_back(hrc_timer{});
        return pos;
    }
}

extern "C" void 
inject_global_remove_hrc_timer(size_t pos)
{
    std::lock_guard lock(hrc_mtx);
    hrc_holder[pos] = {};
    inject_hrc_reuse_pool.push(pos);
}

extern "C" void 
inject_global_hrc_timer_begin(size_t pos)
{
    hrc_holder[pos].begin = std::chrono::high_resolution_clock::now();
}

extern "C" uint64_t 
inject_global_hrc_timer_now()
{
    auto now = std::chrono::high_resolution_clock::now();
    return std::chrono::time_point_cast<std::chrono::nanoseconds>(now)
            .time_since_epoch()
            .count();
}


extern "C" void 
inject_global_hrc_timer_end(size_t pos)
{
    hrc_holder[pos].end = std::chrono::high_resolution_clock::now();
}

extern "C" uint64_t 
inject_global_hrc_timer_result(size_t pos)
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(hrc_holder[pos].end - hrc_holder[pos].begin).count();
}

std::atomic_uint64_t global_sync_timer = 0;

extern "C" void 
global_sync_timer_add(uint64_t time)
{
    global_sync_timer.fetch_add(time, std::memory_order_relaxed);
}

extern "C" uint64_t
get_global_sync_timer()
{
    return global_sync_timer.load();
}

struct thread_id_timer
{
    std::vector<hrc_timer> timers;
    std::thread::id id;
    size_t rid;
    thread_id_timer(auto id): id(id){};
    thread_id_timer(){id = std::this_thread::get_id();}
};

struct thread_timer_record
{
    hrc_timer timer;
    struct timer_cache_t
    {
        size_t begin;
        size_t end;
    }tc;
    std::thread::id id;
    size_t count;
    thread_timer_record(auto id): id(id){};
    thread_timer_record(){id = std::this_thread::get_id();}
    thread_timer_record(auto id, auto timer): id(id), timer(timer)
    {
        init_cache();
    }
    thread_timer_record(auto id, auto timer,auto count): id(id), timer(timer), count(count)
    {
        init_cache();
    }
    void init_cache()
    {
        tc.begin = std::chrono::time_point_cast<std::chrono::nanoseconds>(timer.begin).time_since_epoch().count();
        tc.end = std::chrono::time_point_cast<std::chrono::nanoseconds>(timer.end).time_since_epoch().count();
    }
};

std::vector<thread_timer_record> thread_timer_records;

std::unordered_map<size_t, thread_id_timer> thread_id_timer_map;
std::unordered_map<size_t, size_t> thread_id_count_map;

std::shared_mutex thread_timer_mtx;

std::unordered_map<size_t, thread_id_timer> thread_rid_timer_map;

extern "C" void
thread_timer_begin()
{
    auto time_stmp = std::chrono::high_resolution_clock::now();
    auto id = std::this_thread::get_id();
    std::hash<std::thread::id> hasher;
    size_t id_hash = hasher(id);
    {
        if (!thread_id_timer_map.contains(id_hash))
        {
            std::lock_guard lock(thread_timer_mtx);
            if (!thread_id_timer_map.contains(id_hash))
            {   
                thread_id_timer_map.insert({id_hash, thread_id_timer(id)});
            }
        }
    }
   {    std::shared_lock lock(thread_timer_mtx);
        auto& now_timer = thread_id_timer_map[id_hash];
        now_timer.timers.emplace_back(hrc_timer{});
        now_timer.timers.back().begin = time_stmp;
   }
}

extern "C" void
thread_timer_end()
{
    auto time_stmp = std::chrono::high_resolution_clock::now();
    auto id = std::this_thread::get_id();
    std::hash<std::thread::id> hasher;
    size_t id_hash = hasher(id);
    {
        std::shared_lock lock(thread_timer_mtx);
        auto& now_timer = thread_id_timer_map[id_hash];
        now_timer.timers.back().end = time_stmp;
    }
}


extern "C" void
thread_timer_begin_rid(size_t rid)
{
    auto time_stmp = std::chrono::high_resolution_clock::now();
    auto id = std::this_thread::get_id();
    std::hash<std::thread::id> hasher;
    size_t id_hash = hasher(id);
    {
        if (!thread_rid_timer_map.contains(rid))
        {
            std::lock_guard lock(thread_timer_mtx);
            if (!thread_rid_timer_map.contains(rid))
            {   
                thread_rid_timer_map.insert({rid, thread_id_timer(id)});
            }
        }
    }
    {
        std::shared_lock lock(thread_timer_mtx);
        auto& now_timer = thread_rid_timer_map[rid];
        now_timer.timers.emplace_back(hrc_timer{});
        now_timer.timers.back().begin = time_stmp;
    }
}

extern "C" void
thread_timer_end_rid(size_t rid)
{
    auto time_stmp = std::chrono::high_resolution_clock::now();
    // auto id = std::this_thread::get_id();
    // std::hash<std::thread::id> hasher;
    // size_t id_hash = hasher(id);
    {
        std::shared_lock lock(thread_timer_mtx);
        auto& now_timer = thread_rid_timer_map[rid];
        now_timer.timers.back().end = time_stmp;
    }
}


extern "C" void
thread_timer_rid_clear()
{   
    {
        std::lock_guard lock(thread_timer_mtx);
        for (auto&& [rid, timers]:thread_rid_timer_map)
        {
            timers.timers.clear();
        }
     }
}


void convert_thread_timer_2_vector()
{
    thread_timer_records.clear();
    size_t local_count = 0;
    for (auto&& timers:thread_id_timer_map | std::views::values)
    {
        ++local_count;
        for (auto&& r:timers.timers)
        {
            thread_timer_records.emplace_back(thread_timer_record(timers.id, r, local_count));
        }
    }
}

void convert_thread_timer_2_vector_rid()
{
     thread_timer_records.clear();
    size_t local_count = 0;
    for (auto&& [rid, timers]:thread_rid_timer_map)
    {
        //++local_count;
        for (auto&& r:timers.timers)
        {
            thread_timer_records.emplace_back(thread_timer_record(timers.id, r, rid));
        }
    }
}


void sort_thread_timer_record_by_begin()
{
    std::ranges::sort(thread_timer_records,[](auto &&a, auto &&b){return a.tc.begin < b.tc.begin;});
}

std::string genreate_thread_timer_report_string()
{
    std::stringstream ss;
   // ss << "reporting\n";
    for (auto&& record:thread_timer_records)
    {
        ss << std::format("{} {} {} ", record.tc.begin, record.tc.end, record.count) << record.id << "\n";
    }
    return ss.str();
}

extern "C" VALUE
get_thread_timer_report_by_begin(VALUE self)
{
    convert_thread_timer_2_vector();
    sort_thread_timer_record_by_begin();
    auto ret_str = genreate_thread_timer_report_string();
    return rb_usascii_str_new_cstr(ret_str.c_str());
}

extern "C" VALUE
get_thread_timer_report_by_begin_rid(VALUE self)
{
    convert_thread_timer_2_vector_rid();
    sort_thread_timer_record_by_begin();
    auto ret_str = genreate_thread_timer_report_string();
    return rb_usascii_str_new_cstr(ret_str.c_str());
}

struct barrier_phase_time_t{
    std::array<uint64_t, 4> record;
};

std::vector<barrier_phase_time_t> barrier_phase_recoder;

extern "C" void 
inject_barrier_phase_record_new()
{
    barrier_phase_recoder.emplace_back(barrier_phase_time_t{});
} 

extern "C" void 
inject_barrier_phase_record(int phase){
    auto current = std::chrono::high_resolution_clock::now();
    barrier_phase_recoder.back().record[phase] = std::chrono::duration_cast<std::chrono::nanoseconds>(current.time_since_epoch()).count();
} 

std::string genreate_barrier_phase_report_report_string(int64_t ignore, int64_t div)
{
    std::stringstream ss;
    std::vector<int64_t> barrier_phase_time(3);

    for (auto&& r:barrier_phase_recoder|std::views::drop(ignore))
    {
          for (auto i:std::views::iota(0,3))
          {
            barrier_phase_time[i] += r.record[i + 1] - r.record[i];
          }
    //    ss << std::format("{} {} {} {}\n", r.record[0], r.record[1], r.record[2], r.record[3]);
    }
    auto barier_time =  barrier_phase_time | std::views::transform([&](auto x){return ((double)x)/1000.0/1000.0/div;})
                            | std::ranges::to<std::vector<double>>();
    ss << std::format("doall: {} ms\nflag_clear: {} ms\nreduction: {} ms\n",
                          barier_time[0], barier_time[1], barier_time[2]);
    return ss.str();
}

extern "C" VALUE
get_barrier_phase_record(VALUE self, VALUE ignore, VALUE div)
{
    int64_t ignore_time = FIX2LONG(ignore);
    auto ret_str = genreate_barrier_phase_report_report_string(ignore_time, FIX2LONG(div));
    return rb_usascii_str_new_cstr(ret_str.c_str());
}

struct string_hash {
  using hash_type = std::hash<std::string_view>;
  using is_transparent = void;

  std::size_t operator()(std::string_view str) const {
    return hash_type{}(str);
  }
};

using thread_hash =  std::hash<std::thread::id>;

template<typename T> 
using thread_map_t = std::unordered_map<std::thread::id, T, thread_hash, std::ranges::equal_to>;

template<typename T>
using string_map_t = std::unordered_map<std::string, T, string_hash, std::ranges::equal_to>; 

using string_u64_map = string_map_t<size_t>;
using string_timer_map = string_map_t<thread_id_timer>;

using string_timer_record_map = string_map_t<std::vector<thread_timer_record>>;

string_timer_record_map thread_timer_records_name;

// std::unordered_map<std::string,
//                    std::unordered_map<size_t, thread_id_timer>,
//                    string_hash, std::ranges::equal_to> thread_id_timer_map_name;

thread_map_t<string_u64_map> thread_id_time_stamp_map_name;

thread_map_t<string_u64_map> thread_id_inc_name;
thread_map_t<string_u64_map> thread_id_inc_time_name;                    

thread_map_t<string_timer_map> thread_id_timer_name;

std::unordered_map<std::string,
                   std::unordered_map<size_t, size_t>
                   ,string_hash, std::ranges::equal_to> thread_id_count_map_name;
std::unordered_map<std::string,
                   std::unique_ptr<std::mutex>
                   ,string_hash, std::ranges::equal_to> thread_id_timer_mtx;
std::mutex thread_stamp_mtx;
std::mutex thread_inc_mtx;
std::mutex thread_timer_mtx_name;
std::mutex thread_timer_mtx_name_thread_id;
std::mutex thread_timer_record_mtx;
std::atomic<int64_t> xxx(0);

template <typename T> 
T&
get_thread_map(thread_map_t<T>& thread_map, std::mutex& mtx)
{
    auto thread_id = std::this_thread::get_id();
    if (!thread_map.contains(thread_id))
    {
        std::lock_guard lock(mtx);
        if (!thread_map.contains(thread_id))
        {
            thread_map.insert({thread_id, T{}});
        }
    }
    return thread_map[thread_id];
}

extern "C" void
thread_time_stamp_record_point(const char* name)
{
    auto time_stamp = std::chrono::high_resolution_clock::now();
    auto& name_map = get_thread_map(thread_id_time_stamp_map_name, thread_stamp_mtx);
    auto time = name_map[name] = std::chrono::duration_cast<std::chrono::nanoseconds>(time_stamp.time_since_epoch()).count();
}

extern "C" void 
thread_inc_name_point(const char* from, const char* to, const char* name)
{
    auto& stamp_name_map = get_thread_map(thread_id_time_stamp_map_name, thread_stamp_mtx);
    auto& inc_name_map = get_thread_map(thread_id_inc_name, thread_inc_mtx);
    auto& inc_name_time_map = get_thread_map(thread_id_inc_time_name, thread_inc_mtx);
    if (stamp_name_map[from] != 0)
    {
        inc_name_map[name] += stamp_name_map[to] - stamp_name_map[from];
        inc_name_time_map[name] += 1;
    }
}


extern "C" void
thread_timer_begin_name(const char *name)
{
    auto time_stmp = std::chrono::high_resolution_clock::now();
    auto& name_map = get_thread_map(thread_id_timer_name, thread_timer_record_mtx);
    name_map[name].timers.emplace_back(hrc_timer{});
    name_map[name].timers.back().begin = time_stmp;

    // //std::atomic_thread_fence(std::memory_order_release);
    // auto id = std::this_thread::get_id();
    // std::hash<std::thread::id> hasher;
    // size_t id_hash = hasher(id);
    //auto 
    // std::atomic_thread_fence(std::memory_order_seq_cst);
    // if (!thread_id_timer_map_name.contains(name))
    // {
    //     std::lock_guard lock(thread_timer_mtx_name);
    //     if (!thread_id_timer_map_name.contains(name))
    //     {   
    //         thread_id_timer_map_name.insert({name, {}});
    //     }
    // }
    // //std::cout << "thread_id_timer_map_name locked" << std::endl;
    // //auto& thread_id_timer_map_local = thread_id_timer_map_name[name];
    // //std::atomic_thread_fence(std::memory_order_release);
    // if (auto has_id = thread_id_timer_map_name[name].contains(id_hash); !has_id)
    // {
    //     //std::cout << std::format("outer:{} {} {}\n", id_hash, 
    //                              //thread_id_timer_map_name[name].contains(id_hash),
    //                              //has_id); 
    //     std::lock_guard lock(thread_timer_mtx_name);
    //     //std::cout << std::format("lock_guard:{}\n", id_hash); 
    //     auto& thread_id_timer_map_local = thread_id_timer_map_name[name];
    //     if (!thread_id_timer_map_local.contains(id_hash))
    //     {   
    //        // std::cout << "thread_id_timer_map_local before " << &thread_id_timer_map_local << "\n";
    //         std::cout << std::format("{}\n", id_hash);  
    //         thread_id_timer_map_local.insert({id_hash, thread_id_timer(id)});
    //         //xxx++;
    //         //std::cout << "thread_id_timer_map_local after\n";  
    //     }
    //     //std::cout << std::format("exit:{}\n", id_hash); 
    // }
    //std::atomic_thread_fence(std::memory_order_acquire);
    //std::cout << "thread_id_timer_map_local locked" << std::endl;
    //auto& now_timer = thread_id_timer_map_local[id_hash];
    //now_timer.timers.emplace_back(hrc_timer{});
    //now_timer.timers.back().begin = time_stmp;
    
}

extern "C" void
thread_timer_end_name(const char* name)
{
    auto time_stmp = std::chrono::high_resolution_clock::now();
    auto& name_map = get_thread_map(thread_id_timer_name, thread_timer_record_mtx);
    name_map[name].timers.back().end = time_stmp;
    //auto& now_timer = thread_id_timer_map_name[name][id_hash];
    //now_timer.timers.back().end = time_stmp;
}

extern "C" VALUE
thread_time_stamp_clear(VALUE self)
{
    thread_id_time_stamp_map_name.clear();
    thread_id_inc_name.clear();
    thread_id_inc_time_name.clear();
    thread_rid_timer_map.clear();
    return Qnil;
}


void convert_thread_timer_2_vector_name(const char* name)
{
    thread_timer_records_name[name].clear();
    for (auto&& [thread_id, name_map]:thread_id_timer_name)
    {
        
    }
    // size_t local_count = 0;
    // for (auto&& timers:thread_id_timer_map_name[name] | std::views::values)
    // {
    //     ++local_count;
    //     for (auto&& r:timers.timers)
    //     {
    //         thread_timer_records_name[name].emplace_back(thread_timer_record(timers.id, r, local_count));
    //     }
    // }
}

string_timer_record_map convert_thread_timer_2_vector_map()
{
    //thread_timer_records_name[name].clear();
    string_timer_record_map ret;
    for (auto&& [cnt, thread_id, name_map]:thread_id_timer_name 
                                           | std::views::enumerate
                                           | std::views::transform([](auto &&tup){auto&& [cnt, map] = tup; return std::tuple{cnt, std::ref(std::get<0>(map)), std::ref(std::get<1>(map))};}) )
    {
        for (auto &&[name, timer]: name_map.get())
        {
            for (auto &&r:timer.timers)
            {
                ret[name].emplace_back(thread_timer_record{thread_id.get(), r, cnt});
            }
        }
    }
    // size_t local_count = 0;
    // for (auto&& timers:thread_id_timer_map_name[name] | std::views::values)
    // {
    //     ++local_count;
    //     for (auto&& r:timers.timers)
    //     {
    //         thread_timer_records_name[name].emplace_back(thread_timer_record(timers.id, r, local_count));
    //     }
    // }
    return ret;
}


void sort_thread_timer_record_by_begin_name(const char* name)
{
    std::ranges::sort(thread_timer_records_name[name],[](auto &&a, auto &&b){return a.tc.begin < b.tc.begin;});
}

std::string genreate_thread_timer_report_string_name(const char* name, auto&& map)
{
    std::stringstream ss;
    ss << name << "\n";
    for (auto&& record:map[name])
    {
        ss << std::format("{} {} ", record.tc.begin, record.tc.end) << record.id << "\n";
    }
    return ss.str();
}

extern "C" VALUE
get_thread_timer_report_by_begin_name_all(VALUE self)
{
    std::string ret_str = "";
    //std::string ret_str = std::format("{}\n",xxx.load());
    auto timer_record = convert_thread_timer_2_vector_map();
    for (auto&& [name, records]:timer_record)
    {
        //  convert_thread_timer_2_vector_name(name.c_str());
        //  sort_thread_timer_record_by_begin_name(name.c_str());
        //ret_str += genreate_thread_timer_report_string_name(name.c_str(), );
        ret_str += name + "\n";
        for (auto& r:records)
        {
            ret_str += std::format("{} {} {} {}\n", r.tc.begin, r.tc.end, r.count, r.id);
        }
    }
    return rb_usascii_str_new_cstr(ret_str.c_str());
}


extern "C" VALUE
get_thread_inc_name_point_report(VALUE self)
{
    auto convert2string = [](auto &v){"[" + std::ranges::fold_left
        (
            v|std::views::drop(1)|std::views::transform([](auto x){return std::to_string(x);}),
            std::to_string(v[0]),[](std::string s, auto x) { return s + ',' + x; }
        ) + "]";};
    std::string ret_str = "";
    for (auto &&[th, str_map]:thread_id_inc_name)
    {
        ret_str += std::format("thread: {}\n", thread_hash{}(th));
        for (auto &&[key, val]:str_map)
        {
            auto time = thread_id_inc_time_name[th][key];
            auto used_avg = static_cast<double>(val) / static_cast<double>(time) /1000.0 / 1000.0;
            ret_str += std::format("{} record: {}\n", key, time);
            ret_str += std::format("total in {}: {} ms\n", key, val / 1000.0 / 1000.0);
            ret_str += std::format("average in {}: {} ms\n", key, used_avg);
        }
    }
    return rb_usascii_str_new_cstr(ret_str.c_str());
}


extern "C" VALUE
get_thread_inc_name_point_report_map_array(VALUE self)
{
    auto convert2string = [](auto &v){"[" + std::ranges::fold_left
        (
            v|std::views::drop(1)|std::views::transform([](auto x){return std::to_string(x);}),
            std::to_string(v[0]),[](std::string s, auto x) { return s + ',' + x; }
        ) + "]";};
    std::string ret_str;
    std::unordered_map<std::string, std::vector<double>> result_print_map;
    for (auto &&[th, str_map]:thread_id_inc_name)
    {
        // ret_str += std::format("thread: {}\n", thread_hash{}(th));
        for (auto &&[key, val]:str_map)
        {
            auto time = thread_id_inc_time_name[th][key];
            auto used_avg = static_cast<double>(val) / static_cast<double>(time) /1000.0 / 1000.0;
            if (!result_print_map.contains(key))
            {
                result_print_map.insert({ key, std::vector<double>{} });
            }
            result_print_map[key].push_back(val / 1000.0 / 1000.0);
            // ret_str += std::format("{} record: {}\n", key, time);
            // ret_str += std::format("total in {}: {} ms\n", key, val / 1000.0 / 1000.0);
            // ret_str += std::format("average in {}: {} ms\n", key, used_avg);
        }
    }
    ret_str = std::format("{}\n", result_print_map);
    return rb_usascii_str_new_cstr(ret_str.c_str());
}

//uint64_t get_ractor_uint();





std::mutex lractor_wake_up_mtx;
std::condition_variable lractor_weak_up_cv;
bool lractor_data_ready = false;
bool lractor_clean_up = false;
bool lractor_bad_result = false;

extern "C" bool
inject_lractor_lractor_bad_result()
{
    return lractor_bad_result;
}

extern "C" void
inject_set_lractorlractor_bad_result(bool f)
{
    lractor_bad_result = f;
}


std::atomic_int64_t lractors_finished_job_counter;
std::atomic_int64_t lractor_ready_to_sync_result_counter;

extern "C"
void inject_lractors_finished_job_counter_reset()
{
    lractors_finished_job_counter.store(0);
}

extern "C"
void inject_lractors_finished_job_counter_inc()
{
    lractors_finished_job_counter++;
}

extern "C"
int64_t inject_lractors_get_ready_to_sync_result_counter()
{
return lractor_ready_to_sync_result_counter.load();
}

extern "C"
void inject_lractors_ready_to_sync_result_counter_reset()
{
    lractor_ready_to_sync_result_counter.store(0);
}

extern "C"
void inject_lractors_ready_to_sync_result_counter_inc()
{
    lractor_ready_to_sync_result_counter++;
}

extern "C"
int64_t inject_lractors_get_finished_job_counter()
{
    return lractors_finished_job_counter.load();
}


extern "C" bool
inject_lractor_clean_up()
{
    return lractor_clean_up;
}

extern "C" void
inject_set_lractor_clean_up(bool f)
{
    lractor_clean_up = f;
}


extern "C" bool
inject_lractor_data_ready()
{
    return lractor_data_ready;
}

extern "C" void
inject_lractor_data_ready_set(bool f)
{
    lractor_data_ready = f;
}

extern "C" void 
inject_wake_up_all_lractor_for_work(void (*func)())
{
    {
        std::lock_guard lk(lractor_wake_up_mtx);
        if (func != nullptr)
            func();
        lractor_data_ready = true;
    }
    lractor_weak_up_cv.notify_all();
    //std::println("notified all lractor for work");
}

extern "C" void 
inject_wake_up_all_lractor_for_cleanup(void (*func)())
{
    {
        std::lock_guard lk(lractor_wake_up_mtx);
        if (func != nullptr)
            func();
        lractor_clean_up = true;
    }
    lractor_weak_up_cv.notify_all();
    //std::println("notify all lractor cleanup");
}


extern "C" void
inject_lractor_wait_for_work(void (*func)(), bool* data_not_received)
{
    std::unique_lock ulk(lractor_wake_up_mtx);
    lractor_weak_up_cv.wait(ulk, [&]{return ((lractor_data_ready && *data_not_received) 
                                             || lractor_clean_up);});
    if (func != nullptr)
        func();
    //TODO GET RACTOR AND START WORK
}

extern "C" void
inject_lractor_wait_for_work_polling(void (*func)(), bool* data_not_received)
{
    //std::unique_lock ulk(lractor_wake_up_mtx);
    // lractor_weak_up_cv.wait(ulk, [&]{return ((lractor_data_ready && *data_not_received) 
    //                                          || lractor_clean_up);});
    
    
    while (true)
    {   
        for (int i = 0; i < (1 << 1); ++i){

            if (((lractor_data_ready && *data_not_received) 
                                             || lractor_clean_up) )
            {
                goto restart;
            }
        }
        std::this_thread::yield();

    }
    restart:
    if (func != nullptr)
        func();
    return;
    //TODO GET RACTOR AND START WORK
}


struct alignas(64) lractor_sync_t 
{
    //std::atomic_bool finished{false};
    std::atomic_bool restart_copy{false};
    std::atomic_bool start_job{false};
    std::unique_ptr<std::mutex> main_weakup_mtx_uptr;
    std::unique_ptr<std::condition_variable> main_weakup_cv_uptr;
    lractor_sync_t(const lractor_sync_t&) = delete;
    lractor_sync_t& operator=(const lractor_sync_t&) = delete;
    
    lractor_sync_t(lractor_sync_t&& other) noexcept:
        restart_copy(other.restart_copy.load()),
        start_job(other.start_job.load()),
        main_weakup_mtx_uptr(std::move(other.main_weakup_mtx_uptr)),
        main_weakup_cv_uptr(std::move(other.main_weakup_cv_uptr))
        {}
    
    lractor_sync_t& operator=(lractor_sync_t&& other) noexcept{
        restart_copy.store(other.restart_copy.load());
        start_job.store(other.start_job.load());
        main_weakup_mtx_uptr.swap(other.main_weakup_mtx_uptr);
        main_weakup_cv_uptr.swap(other.main_weakup_cv_uptr);
        return *this;
    }
    lractor_sync_t():
        main_weakup_mtx_uptr(new std::mutex()),
        main_weakup_cv_uptr(new std::condition_variable())
    {
        restart_copy.store(false);
        start_job.store(false);
    }
};

std::shared_mutex lractor_cnt_mtx;
std::vector<VALUE> managed_lractors;
std::vector<void*> managed_lractors_raw_ptr;
std::vector<std::unique_ptr<std::mutex>> managed_lractor_cv_mtx;
std::vector<std::unique_ptr<std::condition_variable>> managed_lractor_cv;
std::vector<lractor_sync_t> lractor_sync;


class SimpleBarrier {
    std::atomic<int> count;
    int total_threads;

public:
    SimpleBarrier(int n) : count(n), total_threads(n) {}

    void wait() {
        count.fetch_sub(1);
        if ( count.load(std::memory_order_acquire) == 0) {
            count.store(total_threads, std::memory_order_release);
        } else {
            while (count.load(std::memory_order_acquire) != total_threads){
                
            }
        }
    }
};


std::unique_ptr<SimpleBarrier> barrier_holder_doall;
std::unique_ptr<SimpleBarrier> barrier_holder_reduction;
std::unique_ptr<std::barrier<>> barrier_holder;

extern "C" void
inject_init_barrier_holder(int64_t worker_num)
{
    barrier_holder_doall.reset(new SimpleBarrier(worker_num));
    barrier_holder_reduction.reset(new SimpleBarrier(worker_num));
}

extern "C" void
inject_barrier_arrive_doall()
{
     //barrier_holder->arrive_and_wait();
    barrier_holder_doall->wait();
}

extern "C" void
inject_barrier_arrive_reduction()
{
     //barrier_holder->arrive_and_wait();
    barrier_holder_reduction->wait();
}

extern "C" void
inject_init_barrier_arrive()
{
     barrier_holder->arrive_and_wait();
    //barrier_holder->wait();
}


extern "C" void 
inject_wake_up_all_lractor_for_work_chain(size_t rid, void (*func)())
{
    //std::println("try notify rid:{}", rid);
    auto& sync = lractor_sync[rid];
    auto& mtx = *(sync.main_weakup_mtx_uptr);
    auto& cv = *(sync.main_weakup_cv_uptr);
    // auto& mtx = *managed_lractor_cv_mtx[rid];
    // auto& cv = *managed_lractor_cv[rid];
    {
        std::lock_guard lk(mtx);
        if (func != nullptr)
            func();
        //lractor_data_ready = true;
    }
    cv.notify_one();
    //std::println("notified rid:{}", rid);
    //std::println("notified all lractor for work");
}

extern "C" void 
inject_wake_up_all_lractor_for_cleanup_chian(void (*func)())
{
    lractor_clean_up = true;
    for (auto [idx, sync]:lractor_sync | std::views::enumerate)
    {
        //std::println("notify lractor cleanup");
        auto& mtx = *(sync.main_weakup_mtx_uptr);
        auto& cv = *(sync.main_weakup_cv_uptr);
        // auto& mtx = *managed_lractor_cv_mtx[idx];
        // auto& cv = *managed_lractor_cv[idx];
        {
            std::lock_guard lk(mtx);
            if (func != nullptr)
                func();
        }
        cv.notify_one();
    }
    //std::println("notify all lractor cleanup");
}


extern "C" void
inject_lractor_wait_for_work_chain(size_t rid, void (*func)(), bool* data_not_received)
{
    auto& sync = lractor_sync[rid];
    auto& mtx = *(sync.main_weakup_mtx_uptr);
    auto& cv = *(sync.main_weakup_cv_uptr);
     //std::println("rid:{} sleep {} mtx_addr:{}", rid, *data_not_received, (void*)sync.main_weakup_mtx_uptr.get());   
    // auto& mtx = *managed_lractor_cv_mtx[rid];
    // auto& cv = *managed_lractor_cv[rid];
    std::unique_lock ulk(mtx);
    cv.wait(ulk, [&]{return ((lractor_data_ready && *data_not_received) 
                                             || lractor_clean_up);});
    if (func != nullptr)
        func();
    //TODO GET RACTOR AND START WORK
}


extern "C" void
inject_lractor_init_managed()
{
    std::unique_lock lock(lractor_cnt_mtx);
    managed_lractors.reserve(256);
}

extern "C" void
inject_lractor_add_ractor(VALUE r)
{
    std::unique_lock lock(lractor_cnt_mtx);
    if (managed_lractors.empty())
    {
        managed_lractors.reserve(256);
        lractor_sync.reserve(256);
        managed_lractor_cv_mtx.reserve(256);
        managed_lractor_cv.reserve(256);
    }
    managed_lractors.push_back(r);
    managed_lractor_cv_mtx.emplace_back(std::unique_ptr<std::mutex>(new std::mutex()));
    managed_lractor_cv.emplace_back(std::unique_ptr<std::condition_variable>(new std::condition_variable()));
    lractor_sync.emplace_back(lractor_sync_t{});
}

extern "C" void
inject_set_lractor_restart_copy(int64_t rid, bool f)
{
    lractor_sync[rid].restart_copy.store(f, std::memory_order_release);
}

extern "C" void
inject_lractor_restart_copy(int64_t rid)
{
    lractor_sync[rid].restart_copy.load(std::memory_order_acquire);
}


extern "C"
void inject_lractor_wait_sync_result_polling(size_t rid, int64_t* next_begin_ptr)
{
    auto& sync = lractor_sync[rid];
    while (true)
    {   
       // for (int i = 0; i < (1 << 7); ++i){

            if (((sync.restart_copy.load(std::memory_order_acquire)) && (*next_begin_ptr != -1)) 
                 || lractor_clean_up || lractor_bad_result )
            {
                goto restart;
            }
        //}
        //std::this_thread::yield();

    }
    restart:
    return;
    // auto& mtx = *managed_lractor_cv_mtx[rid];
    // auto& cv = *managed_lractor_cv[rid];
    // //std::println("rid:{} sleep for sync result {}", rid, *next_begin_ptr);
    // std::unique_lock ulk(mtx);
    // cv.wait(ulk, [&]{return (*next_begin_ptr != -1) || lractor_clean_up || lractor_bad_result;});
    // //std::println("rid:{} weak_up for sync result {}", rid, *next_begin_ptr);
}

extern "C"
void inject_weak_up_lractor_sync_result_polling(size_t rid, int64_t *next_begin_ptr, int64_t next_begin)
{
    auto& sync = lractor_sync[rid];
    *next_begin_ptr = next_begin;
    sync.restart_copy.store(true, std::memory_order_release);
    // auto& cv = *managed_lractor_cv[rid];
    // auto& mtx = *managed_lractor_cv_mtx[rid];
    // {
    //   std::lock_guard<std::mutex> lk(mtx);
    //   *next_begin_ptr = next_begin;
    // }
    // cv.notify_one();
    //std::println("notify rid:{} start_at:{}", rid, next_begin);
}


extern "C" int 
inject_get_managed_lractors_num()
{
    std::shared_lock lock(lractor_cnt_mtx);
    return managed_lractors.size();
}

extern "C"
VALUE* inject_get_lractor_raw_ptr()
{
    std::shared_lock lock(lractor_cnt_mtx);
    return managed_lractors.data();
}

extern "C"
void** inject_convert_lractor_val2ptr()
{
    std::unique_lock lock(lractor_cnt_mtx);
    managed_lractors_raw_ptr.clear();
    for (auto& value:managed_lractors)
    {
        managed_lractors_raw_ptr.push_back(inject_pub_ractor_c(value));
    }
    //managed_lractors_raw_ptr = managed_lractors_raw_ptr | std::views::reverse | std::ranges::to<std::vector<void*>>();
    return managed_lractors_raw_ptr.data();
}

extern "C"
void** inject_get_lractors_raw_ptr()
{
    return managed_lractors_raw_ptr.data();
}


extern "C"
void* inject_get_lractor_cv_mtx_i(size_t i)
{
    std::shared_lock lock(lractor_cnt_mtx);
    return (void*)managed_lractor_cv_mtx[i].get();
}

extern "C"
void* inject_get_lractor_cv_i(size_t i)
{
    std::shared_lock lock(lractor_cnt_mtx);
    return (void*)managed_lractor_cv[i].get();
}

extern "C"
void inject_lractor_wait_sync_result(size_t rid, int64_t* next_begin_ptr)
{
    auto& mtx = *managed_lractor_cv_mtx[rid];
    auto& cv = *managed_lractor_cv[rid];
    //std::println("rid:{} sleep for sync result {}", rid, *next_begin_ptr);
    std::unique_lock ulk(mtx);
    cv.wait(ulk, [&]{return (*next_begin_ptr != -1) || lractor_clean_up || lractor_bad_result;});
    //std::println("rid:{} weak_up for sync result {}", rid, *next_begin_ptr);
}

extern "C"
void inject_weak_up_lractor_sync_result(size_t rid, int64_t *next_begin_ptr, int64_t next_begin)
{
    auto& cv = *managed_lractor_cv[rid];
    auto& mtx = *managed_lractor_cv_mtx[rid];
    {
      std::lock_guard<std::mutex> lk(mtx);
      *next_begin_ptr = next_begin;
    }
    cv.notify_one();
    //std::println("notify rid:{} start_at:{}", rid, next_begin);
}

//extern "C" size_t


std::mutex lractor_wake_up_main_mtx;
std::condition_variable lractor_weak_up_main_cv;
volatile bool lractor_status_notified = false;

extern "C" void 
inject_wake_up_main(void (*func)())
{
    {
        std::lock_guard lk(lractor_wake_up_main_mtx);
        // was plan to prapare data for lractor
        // move to ractor_direct.c
        if (func != nullptr)
            func();
        lractor_status_notified = true;
    }
    lractor_weak_up_main_cv.notify_one();
}


extern "C" void
inject_lractor_wait_for_finish(void (*func)())
{
    if (!lractor_status_notified)
    {
        std::unique_lock ulk(lractor_wake_up_main_mtx);
        lractor_weak_up_main_cv.wait(ulk, [&]{return lractor_status_notified;});
        if (func != nullptr)
            func();
    }
    //TODO GET RACTOR AND START WORK
}

extern "C" void
inject_lractor_status_notified_set(bool f)
{
    lractor_status_notified = f;
}

extern "C" VALUE
inject_lractor_flat_result_parallel(VALUE lractor_result)
{
    int64_t result_len = RARRAY_LEN(lractor_result);
    std::vector<std::tuple<int64_t, VALUE>> lractor_result_holder;
    int64_t total_len = 0;
    VALUE *ptr_to_flat_array_data;

    RARRAY_PTR_USE(lractor_result, ptr,
        for (int i{};i < result_len; ++i)
        {
            lractor_result_holder.emplace_back(std::tuple<int64_t, VALUE>{total_len,ptr[i]});
            total_len += RARRAY_LEN(ptr[i]);
        }
    );

    VALUE flat_result = rb_ary_new_capa(total_len);    
    rb_ary_resize(flat_result, total_len);

    RARRAY_PTR_USE(flat_result, ptr,
        {
            ptr_to_flat_array_data = ptr;
        }
    );
   
    std::vector<std::thread> threads;
    for (auto id:std::views::iota(0, result_len))
    {
        threads.emplace_back(std::thread{
            [&](int64_t tid){
                auto start = std::get<0>(lractor_result_holder[tid]);
                auto ary = std::get<1>(lractor_result_holder[tid]);
                auto ary_len = RARRAY_LEN(ary);
                RARRAY_PTR_USE(ary, ptr,
                    {
                        std::memcpy(ptr_to_flat_array_data + start, ptr, ary_len * sizeof(ptr));
                    }
                );
            }, id
        });
    }
    std::ranges::for_each(threads, [](auto &t){t.join();});
    return flat_result;
}

//bool lractor_data_ready;




#endif
