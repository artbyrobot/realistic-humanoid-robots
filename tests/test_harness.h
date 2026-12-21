#ifndef REALISTIC_HUMANOID_ROBOTS_TEST_HARNESS_H
#define REALISTIC_HUMANOID_ROBOTS_TEST_HARNESS_H

#include <iostream>

namespace test {

inline int& failures() {
    static int count = 0;
    return count;
}

inline void expect(bool condition, const char* expression, const char* file, int line) {
    if (!condition) {
        ++failures();
        std::cerr << file << ':' << line << ": check failed: " << expression << '\n';
    }
}

inline int result() {
    if (failures() == 0) {
        std::cout << "All checks passed\n";
        return 0;
    }
    std::cerr << failures() << " check(s) failed\n";
    return 1;
}

} // namespace test

#define CHECK(expression) \
    ::test::expect(static_cast<bool>(expression), #expression, __FILE__, __LINE__)

#endif
