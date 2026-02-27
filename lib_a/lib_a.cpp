#include "lib_a.h"

#include <fmt/core.h>

std::string greet(const std::string &name) {
    return fmt::format("Hello, {}!", name);
}
