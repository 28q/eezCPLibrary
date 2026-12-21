---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/subset_convolution.hpp
    title: "\u90E8\u5206\u96C6\u5408\u7573\u307F\u8FBC\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/subset_convolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// h[S] = sum_{T subset S} f[T] *\
    \ g[S ^ T], in that multiplication order.\n// Tables index subsets by bitmask.\
    \ Equal empty tables return an empty table.\n// F is a ring (zero F(0), +=, -=,\
    \ *) and need not have commutative multiplication.\ntemplate<class F>\nstd::vector<F>\
    \ subset_convolution(const std::vector<F>& f, const std::vector<F>& g) {\n   \
    \ using Size = std::size_t;\n    const Size m = f.size();\n    if (m != g.size()\
    \ || (m && !std::has_single_bit(m)))\n        throw std::invalid_argument(\"expected\
    \ equal power-of-two table sizes\");\n    if (!m) return {};\n    const int n\
    \ = std::bit_width(m) - 1, stride = n + 1;\n    std::vector<F> a, b;\n    if (m\
    \ > a.max_size() / stride) throw std::length_error(\"subset table too large\"\
    );\n    a.assign(m * stride, F(0));\n    b.assign(m * stride, F(0));\n    std::vector<unsigned\
    \ char> rank(m);\n    for (Size s = 0; s < m; ++s) {\n        rank[s] = std::popcount(s);\n\
    \        a[s * stride + rank[s]] = f[s];\n        b[s * stride + rank[s]] = g[s];\n\
    \    }\n\n    auto blocks = [&](auto op) {\n        for (Size h = 1; h < m; h\
    \ *= 2)\n            for (Size base = 0; base < m; base += 2 * h)\n          \
    \      for (Size s = base; s < base + h; ++s) op(s, s + h);\n    };\n    blocks([&](Size\
    \ s, Size t) {\n        const Size i = s * stride, j = t * stride;\n        for\
    \ (int r = 0; r <= rank[s]; ++r) {\n            a[j + r] += a[i + r];\n      \
    \      b[j + r] += b[i + r];\n        }\n    });\n\n    // High-to-low ranks let\
    \ products overwrite a. Ranks below |s| will not\n    // contribute to any final\
    \ answer at a superset of s.\n    for (Size s = 0; s < m; ++s) {\n        const\
    \ Size i = s * stride;\n        const int p = rank[s];\n        for (int r = std::min(n,\
    \ 2 * p); r >= p; --r) {\n            F sum(0);\n            for (int j = r -\
    \ p; j <= p; ++j) sum += a[i + j] * b[i + r - j];\n            a[i + r] = sum;\n\
    \        }\n    }\n    blocks([&](Size s, Size t) {\n        const Size i = s\
    \ * stride, j = t * stride;\n        for (int r = rank[t]; r <= std::min(n, 2\
    \ * int(rank[s])); ++r)\n            a[j + r] -= a[i + r];\n    });\n\n    std::vector<F>\
    \ result(m, F(0));\n    for (Size s = 0; s < m; ++s) result[s] = a[s * stride\
    \ + rank[s]];\n    return result;\n}\n} // namespace eez::daily\n#line 2 \"tests/subset_convolution.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <random>\n\nusing eez::daily::subset_convolution;\n\
    \ntemplate<class F>\nstd::vector<F> naive(const std::vector<F>& a, const std::vector<F>&\
    \ b) {\n    std::vector<F> expected(a.size(), F(0));\n    for (std::size_t s =\
    \ 0; s < a.size(); ++s) {\n        std::size_t t = s;\n        while (true) {\n\
    \            expected[s] += a[t] * b[s ^ t];\n            if (!t) break;\n   \
    \         t = (t - 1) & s;\n        }\n    }\n    return expected;\n}\n\nstruct\
    \ Mat {\n    std::array<int, 4> a;\n    Mat(int x) : a{x, 0, 0, x} {}\n    Mat(std::array<int,\
    \ 4> q) : a(q) {}\n    Mat& operator+=(const Mat& b) {\n        for (int i = 0;\
    \ i < 4; ++i) a[i] = (a[i] + b.a[i]) % 5;\n        return *this;\n    }\n    Mat&\
    \ operator-=(const Mat& b) {\n        for (int i = 0; i < 4; ++i) a[i] = (a[i]\
    \ - b.a[i] + 5) % 5;\n        return *this;\n    }\n    friend Mat operator*(const\
    \ Mat& a, const Mat& b) {\n        Mat c(0);\n        for (int i = 0; i < 2; ++i)\
    \ for (int j = 0; j < 2; ++j)\n            for (int k = 0; k < 2; ++k)\n     \
    \           c.a[2*i+j] = (c.a[2*i+j] + a.a[2*i+k] * b.a[2*k+j]) % 5;\n       \
    \ return c;\n    }\n    friend bool operator==(const Mat&, const Mat&) = default;\n\
    };\n\nint main() {\n    assert(subset_convolution<int>({}, {}).empty());\n   \
    \ assert(subset_convolution<long long>({-7}, {3}) == std::vector<long long>{-21});\n\
    \    auto rejects = [](auto f) {\n        try { f(); } catch (const std::invalid_argument&)\
    \ { return; }\n        assert(false);\n    };\n    rejects([] { subset_convolution<int>({0,\
    \ 0}, {0}); });\n    rejects([] { subset_convolution<int>({}, {0}); });\n    rejects([]\
    \ { subset_convolution<int>({0, 0, 0}, {0, 0, 0}); });\n\n    // This directly\
    \ detects multiplication order reversal.\n    Mat x(std::array<int, 4>{0, 1, 0,\
    \ 0}), y(std::array<int, 4>{0, 0, 1, 0});\n    assert(x*y != y*x);\n    assert(subset_convolution<Mat>({x},\
    \ {y}) == std::vector<Mat>{x*y});\n\n    std::mt19937 rng(297);\n    for (int\
    \ t = 0; t < 1600; ++t) {\n        const int m = 1 << (rng() % 9);\n        std::vector<long\
    \ long> a(m), b(m);\n        for (auto& v : a) v = int(rng() % 31) - 15;\n   \
    \     for (auto& v : b) v = int(rng() % 31) - 15;\n        assert(subset_convolution(a,\
    \ b) == naive(a, b));\n        if (t % 10 == 0) assert(subset_convolution(a, a)\
    \ == naive(a, a));\n    }\n    for (int t = 0; t < 700; ++t) {\n        const\
    \ int m = 1 << (rng() % 7);\n        std::vector<Mat> a(m, 0), b(m, 0);\n    \
    \    for (auto& v : a) for (auto& z : v.a) z = rng() % 5;\n        for (auto&\
    \ v : b) for (auto& z : v.a) z = rng() % 5;\n        assert(subset_convolution(a,\
    \ b) == naive(a, b));\n    }\n}\n"
  code: "#include \"../daily/convolution/subset_convolution.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing eez::daily::subset_convolution;\n\
    \ntemplate<class F>\nstd::vector<F> naive(const std::vector<F>& a, const std::vector<F>&\
    \ b) {\n    std::vector<F> expected(a.size(), F(0));\n    for (std::size_t s =\
    \ 0; s < a.size(); ++s) {\n        std::size_t t = s;\n        while (true) {\n\
    \            expected[s] += a[t] * b[s ^ t];\n            if (!t) break;\n   \
    \         t = (t - 1) & s;\n        }\n    }\n    return expected;\n}\n\nstruct\
    \ Mat {\n    std::array<int, 4> a;\n    Mat(int x) : a{x, 0, 0, x} {}\n    Mat(std::array<int,\
    \ 4> q) : a(q) {}\n    Mat& operator+=(const Mat& b) {\n        for (int i = 0;\
    \ i < 4; ++i) a[i] = (a[i] + b.a[i]) % 5;\n        return *this;\n    }\n    Mat&\
    \ operator-=(const Mat& b) {\n        for (int i = 0; i < 4; ++i) a[i] = (a[i]\
    \ - b.a[i] + 5) % 5;\n        return *this;\n    }\n    friend Mat operator*(const\
    \ Mat& a, const Mat& b) {\n        Mat c(0);\n        for (int i = 0; i < 2; ++i)\
    \ for (int j = 0; j < 2; ++j)\n            for (int k = 0; k < 2; ++k)\n     \
    \           c.a[2*i+j] = (c.a[2*i+j] + a.a[2*i+k] * b.a[2*k+j]) % 5;\n       \
    \ return c;\n    }\n    friend bool operator==(const Mat&, const Mat&) = default;\n\
    };\n\nint main() {\n    assert(subset_convolution<int>({}, {}).empty());\n   \
    \ assert(subset_convolution<long long>({-7}, {3}) == std::vector<long long>{-21});\n\
    \    auto rejects = [](auto f) {\n        try { f(); } catch (const std::invalid_argument&)\
    \ { return; }\n        assert(false);\n    };\n    rejects([] { subset_convolution<int>({0,\
    \ 0}, {0}); });\n    rejects([] { subset_convolution<int>({}, {0}); });\n    rejects([]\
    \ { subset_convolution<int>({0, 0, 0}, {0, 0, 0}); });\n\n    // This directly\
    \ detects multiplication order reversal.\n    Mat x(std::array<int, 4>{0, 1, 0,\
    \ 0}), y(std::array<int, 4>{0, 0, 1, 0});\n    assert(x*y != y*x);\n    assert(subset_convolution<Mat>({x},\
    \ {y}) == std::vector<Mat>{x*y});\n\n    std::mt19937 rng(297);\n    for (int\
    \ t = 0; t < 1600; ++t) {\n        const int m = 1 << (rng() % 9);\n        std::vector<long\
    \ long> a(m), b(m);\n        for (auto& v : a) v = int(rng() % 31) - 15;\n   \
    \     for (auto& v : b) v = int(rng() % 31) - 15;\n        assert(subset_convolution(a,\
    \ b) == naive(a, b));\n        if (t % 10 == 0) assert(subset_convolution(a, a)\
    \ == naive(a, a));\n    }\n    for (int t = 0; t < 700; ++t) {\n        const\
    \ int m = 1 << (rng() % 7);\n        std::vector<Mat> a(m, 0), b(m, 0);\n    \
    \    for (auto& v : a) for (auto& z : v.a) z = rng() % 5;\n        for (auto&\
    \ v : b) for (auto& z : v.a) z = rng() % 5;\n        assert(subset_convolution(a,\
    \ b) == naive(a, b));\n    }\n}\n"
  dependsOn:
  - daily/convolution/subset_convolution.hpp
  isVerificationFile: false
  path: tests/subset_convolution.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/subset_convolution.cpp
layout: document
redirect_from:
- /library/tests/subset_convolution.cpp
- /library/tests/subset_convolution.cpp.html
title: tests/subset_convolution.cpp
---
