#pragma once
#include <cassert>
#include <iostream>

#define ASSERT_TRUE(cond) do { \
    if (!(cond)) { \
        std::cerr << "FAIL: " << #cond << " at " << __FILE__ << ":" << __LINE__ << std::endl; \
        return 1; \
    } \
} while(0)

#define ASSERT_EQ(a, b) do { \
    if ((a) != (b)) { \
        std::cerr << "FAIL: " << #a << " (" << (a) << ") != " << #b << " (" << (b) << ") at " << __FILE__ << ":" << __LINE__ << std::endl; \
        return 1; \
    } \
} while(0)

#define ASSERT_NO_THROW(code) do { \
    try { code; } catch (...) { \
        std::cerr << "FAIL: Expected no throw at " << __FILE__ << ":" << __LINE__ << std::endl; \
        return 1; \
    } \
} while(0)
