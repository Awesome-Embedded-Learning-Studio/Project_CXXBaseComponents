/**
 * @file host_binding_link_probe.cpp
 * @brief References the assertion binding to check platform-supplied linkage.
 */
#include <aex/runtimes/check.hpp>

int main() {
    aex::safety::Check(false, "host binding link probe");
    return 0;
}
