#pragma once

// 轻量主机测试框架：在没有 PlatformIO 的情况下用 MSVC/g++ 也能跑 Bootstrap 测试。
#include <stdio.h>

#include <exception>
#include <sstream>
#include <string>
#include <vector>

namespace bootstrap_test {

struct TestCase {
    const char* name;
    void (*function)();
};

inline std::vector<TestCase>& Registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline bool Register(const char* name, void (*function)()) {
    Registry().push_back(TestCase{name, function});
    return true;
}

inline void Fail(const std::string& message, int line) {
    std::ostringstream out;
    out << "line " << line << ": " << message;
    throw std::runtime_error(out.str());
}

inline int RunAll() {
    int failures = 0;
    for (const auto& test : Registry()) {
        try {
            test.function();
            printf("[PASS] %s\n", test.name);
        } catch (const std::exception& error) {
            ++failures;
            printf("[FAIL] %s - %s\n", test.name, error.what());
        }
    }
    printf("\n%d tests, %d failures\n",
           static_cast<int>(Registry().size()), failures);
    return failures == 0 ? 0 : 1;
}

}  // namespace bootstrap_test

#define TEST(name)                                                        \
    static void name();                                                   \
    static const bool reg_##name =                                        \
        ::bootstrap_test::Register(#name, &name);                         \
    static void name()

#define EXPECT_TRUE(condition)                                            \
    do {                                                                  \
        if (!(condition)) {                                               \
            ::bootstrap_test::Fail("EXPECT_TRUE(" #condition ")",         \
                                   __LINE__);                             \
        }                                                                 \
    } while (0)

#define EXPECT_FALSE(condition) EXPECT_TRUE(!(condition))

#define EXPECT_EQ(actual, expected)                                       \
    do {                                                                  \
        const auto bootstrap_test_actual = (actual);                      \
        const auto bootstrap_test_expected = (expected);                  \
        if (!(bootstrap_test_actual == bootstrap_test_expected)) {        \
            std::ostringstream out;                                       \
            out << "EXPECT_EQ(" #actual ", " #expected ")";               \
            ::bootstrap_test::Fail(out.str(), __LINE__);                  \
        }                                                                 \
    } while (0)

#define EXPECT_STR_EQ(actual, expected)                                   \
    do {                                                                  \
        const std::string bootstrap_test_actual = (actual);               \
        const std::string bootstrap_test_expected = (expected);           \
        if (bootstrap_test_actual != bootstrap_test_expected) {           \
            std::ostringstream out;                                       \
            out << "EXPECT_STR_EQ(" #actual ", " #expected ")";           \
            ::bootstrap_test::Fail(out.str(), __LINE__);                  \
        }                                                                 \
    } while (0)
