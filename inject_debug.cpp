#include "inject_debug.hpp"

void inject_log(const std::string_view message,
         const std::source_location location =
               std::source_location::current())
{
    std::clog << "file: "
              << location.file_name() << "("
              << location.line() << ":"
              << location.column() << ") "
              << location.function_name() << ": "
              << message << '\n';
}