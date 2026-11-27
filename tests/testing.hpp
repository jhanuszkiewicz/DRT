// Minimalny framework testowy (bez zależności zewnętrznych).
#pragma once
#include <cstdio>
#include <cstdlib>

namespace testing_detail {
inline int& failures() { static int f = 0; return f; }
inline int& checks() { static int c = 0; return c; }
}

#define CHECK(cond)                                                              \
  do {                                                                           \
    ++testing_detail::checks();                                                  \
    if (!(cond)) {                                                               \
      ++testing_detail::failures();                                              \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
    }                                                                            \
  } while (0)

#define CHECK_EQ(a, b)                                                           \
  do {                                                                           \
    ++testing_detail::checks();                                                  \
    auto _va = (a); auto _vb = (b);                                              \
    if (!(_va == _vb)) {                                                         \
      ++testing_detail::failures();                                              \
      std::fprintf(stderr, "FAIL %s:%d: %s == %s  (%lld vs %lld)\n", __FILE__,   \
                   __LINE__, #a, #b, (long long)_va, (long long)_vb);            \
    }                                                                            \
  } while (0)

#define TEST_MAIN_END()                                                          \
  do {                                                                           \
    std::printf("%d checks, %d failures\n", testing_detail::checks(),            \
                testing_detail::failures());                                     \
    return testing_detail::failures() == 0 ? EXIT_SUCCESS : EXIT_FAILURE;        \
  } while (0)
