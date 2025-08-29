
#ifndef INJECT_DEBUG_HPP
#define INJECT_DEBUG_HPP
#include <source_location>
#include <iostream>
#include <string_view>

void inject_log(const std::string_view message,
         const std::source_location location =
               std::source_location::current());

#endif
