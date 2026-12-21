---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DifferenceArray.hpp
    title: "\u3044\u3082\u3059\u6CD5\uFF081 \u6B21\u5143\u30FB2 \u6B21\u5143\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/PrefixSum.hpp
    title: "\u7D2F\u7A4D\u548C\uFF081 \u6B21\u5143\u30FB2 \u6B21\u5143\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/daily_prefix_and_imos.cpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n#line 2 \"daily/data-structure/DifferenceArray.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/DifferenceArray.hpp.html\n\
    #include <cstddef>\n#line 6 \"daily/data-structure/DifferenceArray.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass DifferenceArray {\n    std::vector<T>\
    \ diff_;\n\npublic:\n    explicit DifferenceArray(std::size_t n) : diff_(n, T{})\
    \ {}\n    std::size_t size() const noexcept { return diff_.size(); }\n\n    void\
    \ add(std::size_t l, std::size_t r, const T& value) {\n        if (l > r || r\
    \ > size()) throw std::out_of_range(\"DifferenceArray range\");\n        if (l\
    \ == r) return;\n        diff_[l] += value;\n        if (r < size()) diff_[r]\
    \ -= value;\n    }\n\n    std::vector<T> materialize() const {\n        auto result\
    \ = diff_;\n        for (std::size_t i = 1; i < size(); ++i) result[i] += result[i\
    \ - 1];\n        return result;\n    }\n};\n\ntemplate<class T>\nclass DifferenceArray2D\
    \ {\n    std::size_t w_;\n    std::vector<std::vector<T>> diff_;\n\npublic:\n\
    \    DifferenceArray2D(std::size_t h, std::size_t w) : w_(w), diff_(h) {\n   \
    \     for (auto& row : diff_) row.resize(w_, T{});\n    }\n\n    std::size_t height()\
    \ const noexcept { return diff_.size(); }\n    std::size_t width() const noexcept\
    \ { return w_; }\n\n    void add(std::size_t y0, std::size_t x0, std::size_t y1,\
    \ std::size_t x1, const T& value) {\n        if (y0 > y1 || x0 > x1 || y1 > height()\
    \ || x1 > width())\n            throw std::out_of_range(\"DifferenceArray2D rectangle\"\
    );\n        if (y0 == y1 || x0 == x1) return;\n        diff_[y0][x0] += value;\n\
    \        if (x1 < width()) diff_[y0][x1] -= value;\n        if (y1 < height())\
    \ {\n            diff_[y1][x0] -= value;\n            if (x1 < width()) diff_[y1][x1]\
    \ += value;\n        }\n    }\n\n    std::vector<std::vector<T>> materialize()\
    \ const {\n        auto result = diff_;\n        for (std::size_t y = 0; y < height();\
    \ ++y)\n            for (std::size_t x = 1; x < width(); ++x) result[y][x] +=\
    \ result[y][x - 1];\n        for (std::size_t y = 1; y < height(); ++y)\n    \
    \        for (std::size_t x = 0; x < width(); ++x) result[y][x] += result[y -\
    \ 1][x];\n        return result;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/PrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PrefixSum.hpp.html\n\
    #line 7 \"daily/data-structure/PrefixSum.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nclass PrefixSum {\n    std::vector<T> prefix_{T{}};\n\npublic:\n    template<class\
    \ U>\n    explicit PrefixSum(const std::vector<U>& a) {\n        if (a.size()\
    \ >= prefix_.max_size()) throw std::length_error(\"PrefixSum too large\");\n \
    \       prefix_.reserve(a.size() + 1);\n        for (const auto& x : a) {\n  \
    \          T next = prefix_.back();\n            next += T(x);\n            prefix_.push_back(next);\n\
    \        }\n    }\n\n    std::size_t size() const noexcept { return prefix_.size()\
    \ - 1; }\n    T prefix_sum(std::size_t r) const { return prefix_.at(r); }\n\n\
    \    T sum(std::size_t l, std::size_t r) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"PrefixSum range\");\n        T result = prefix_[r];\n\
    \        result -= prefix_[l];\n        return result;\n    }\n};\n\ntemplate<class\
    \ T>\nclass PrefixSum2D {\n    std::size_t h_ = 0, w_ = 0;\n    std::vector<T>\
    \ prefix_;\n\n    T at(std::size_t y, std::size_t x) const { return prefix_[y\
    \ * (w_ + 1) + x]; }\n\npublic:\n    template<class U>\n    explicit PrefixSum2D(const\
    \ std::vector<std::vector<U>>& a)\n        : h_(a.size()), w_(a.empty() ? 0 :\
    \ a.front().size()) {\n        for (const auto& row : a)\n            if (row.size()\
    \ != w_) throw std::invalid_argument(\"PrefixSum2D ragged matrix\");\n       \
    \ const auto lim = std::numeric_limits<std::size_t>::max();\n        if (h_ ==\
    \ lim || w_ == lim || h_ + 1 > lim / (w_ + 1))\n            throw std::length_error(\"\
    PrefixSum2D too large\");\n        prefix_.assign((h_ + 1) * (w_ + 1), T{});\n\
    \        for (std::size_t y = 0; y < h_; ++y) {\n            T row{};\n      \
    \      for (std::size_t x = 0; x < w_; ++x) {\n                row += T(a[y][x]);\n\
    \                T value = at(y, x + 1);\n                value += row;\n    \
    \            prefix_[(y + 1) * (w_ + 1) + x + 1] = value;\n            }\n   \
    \     }\n    }\n\n    std::size_t height() const noexcept { return h_; }\n   \
    \ std::size_t width() const noexcept { return w_; }\n\n    T prefix_sum(std::size_t\
    \ y, std::size_t x) const {\n        if (y > h_ || x > w_) throw std::out_of_range(\"\
    PrefixSum2D prefix\");\n        return at(y, x);\n    }\n\n    T sum(std::size_t\
    \ y0, std::size_t x0, std::size_t y1, std::size_t x1) const {\n        if (y0\
    \ > y1 || x0 > x1 || y1 > h_ || x1 > w_)\n            throw std::out_of_range(\"\
    PrefixSum2D rectangle\");\n        if (y0 == y1 || x0 == x1) return T{};\n   \
    \     T right = at(y1, x1);\n        right -= at(y0, x1);\n        T left = at(y1,\
    \ x0);\n        left -= at(y0, x0);\n        right -= left;\n        return right;\n\
    \    }\n};\n\ntemplate<class T> PrefixSum(const std::vector<T>&) -> PrefixSum<T>;\n\
    template<class T> PrefixSum2D(const std::vector<std::vector<T>>&) -> PrefixSum2D<T>;\n\
    \n} // namespace eez::daily\n#line 11 \"tests/daily_prefix_and_imos.cpp\"\n\n\
    using namespace eez::daily;\nusing ll = long long;\n\ntemplate<class Exception,\
    \ class F>\nvoid rejects(F f) {\n    try { f(); }\n    catch (const Exception&)\
    \ { return; }\n    assert(false);\n}\n\nstruct Mod {\n    int x = 0;\n    explicit\
    \ Mod(int y = 0) : x((y % 13 + 13) % 13) {}\n    Mod& operator+=(Mod b) { x =\
    \ (x + b.x) % 13; return *this; }\n    Mod& operator-=(Mod b) { x = (x + 13 -\
    \ b.x) % 13; return *this; }\n};\n\nint main() {\n    std::mt19937 gen(771293);\n\
    \    PrefixSum<ll> wide(std::vector<int>{std::numeric_limits<int>::max(), 5});\n\
    \    assert(wide.sum(0, 2) == ll(std::numeric_limits<int>::max()) + 5);\n    rejects<std::out_of_range>([&]\
    \ { wide.sum(2, 1); });\n    rejects<std::out_of_range>([&] { wide.prefix_sum(3);\
    \ });\n    rejects<std::out_of_range>([] { DifferenceArray<int>(3).add(3, 4, 1);\
    \ });\n    rejects<std::out_of_range>([] { DifferenceArray2D<int>(3, 4).add(0,\
    \ 2, 3, 1, 1); });\n    rejects<std::out_of_range>([] { PrefixSum2D(std::vector<std::vector<int>>(2,\
    \ std::vector<int>(3))).sum(0, 0, 2, 4); });\n    rejects<std::invalid_argument>([]\
    \ { PrefixSum2D(std::vector<std::vector<int>>{{1}, {}}); });\n    assert(PrefixSum2D(std::vector<std::vector<int>>{{1,\
    \ 2, 3}, {4, 5, 6}}).sum(0, 1, 2, 3) == 16);\n\n    DifferenceArray2D<Mod> mod(2,\
    \ 2);\n    mod.add(0, 0, 2, 2, Mod(-2));\n    mod.add(0, 1, 2, 2, Mod(4));\n \
    \   assert(PrefixSum2D(mod.materialize()).sum(0, 0, 2, 2).x == 0);\n    auto bounds\
    \ = [&](int n) {\n        auto a = gen() % (n + 1), b = gen() % (n + 1);\n   \
    \     if (a > b) std::swap(a, b);\n        return std::pair{a, b};\n    };\n \
    \   for (int n = 0; n <= 35; ++n) {\n        DifferenceArray<ll> updates(n);\n\
    \        std::vector<ll> direct(n);\n        for (int k = 0; k < 200; ++k) {\n\
    \            auto [l, r] = bounds(n);\n            ll delta = int(gen() % 2001)\
    \ - 1000;\n            updates.add(l, r, delta);\n            for (auto i = l;\
    \ i < r; ++i) direct[i] += delta;\n            assert(updates.materialize() ==\
    \ direct);\n            PrefixSum p(direct);\n            assert(p.prefix_sum(r)\
    \ == std::accumulate(direct.begin(), direct.begin() + r, 0LL));\n            assert(p.sum(l,\
    \ r) == std::accumulate(direct.begin() + l, direct.begin() + r, 0LL));\n     \
    \   }\n    }\n\n    for (int h = 0; h <= 11; ++h) for (int w = 0; w <= 12; ++w)\
    \ {\n        DifferenceArray2D<ll> updates(h, w);\n        assert(updates.height()\
    \ == unsigned(h) && updates.width() == unsigned(w));\n        std::vector direct(h,\
    \ std::vector<ll>(w));\n        for (int t = 0; t < 120; ++t) {\n            auto\
    \ [y0, y1] = bounds(h);\n            auto [x0, x1] = bounds(w);\n            ll\
    \ delta = int(gen() % 2001) - 1000;\n            updates.add(y0, x0, y1, x1, delta);\n\
    \            for (auto i = y0; i < y1; ++i)\n                for (auto j = x0;\
    \ j < x1; ++j) direct[i][j] += delta;\n            assert(updates.materialize()\
    \ == direct);\n            PrefixSum2D p(direct);\n            assert(p.height()\
    \ == unsigned(h) && p.width() == unsigned(h ? w : 0));\n            auto oracle\
    \ = [&](unsigned a, unsigned b, unsigned c, unsigned d) {\n                ll\
    \ sum = 0;\n                for (auto i = a; i < c; ++i) for (auto j = b; j <\
    \ d; ++j) sum += direct[i][j];\n                return sum;\n            };\n\
    \            for (int k = 0; k < 12; ++k) {\n                auto [a, c] = bounds(h);\n\
    \                auto [b, d] = bounds(h ? w : 0);\n                assert(p.sum(a,\
    \ b, c, d) == oracle(a, b, c, d));\n                assert(p.prefix_sum(c, d)\
    \ == oracle(0, 0, c, d));\n            }\n        }\n    }\n}\n"
  code: "#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    #include \"../daily/data-structure/DifferenceArray.hpp\"\n#include \"../daily/data-structure/PrefixSum.hpp\"\
    \n\nusing namespace eez::daily;\nusing ll = long long;\n\ntemplate<class Exception,\
    \ class F>\nvoid rejects(F f) {\n    try { f(); }\n    catch (const Exception&)\
    \ { return; }\n    assert(false);\n}\n\nstruct Mod {\n    int x = 0;\n    explicit\
    \ Mod(int y = 0) : x((y % 13 + 13) % 13) {}\n    Mod& operator+=(Mod b) { x =\
    \ (x + b.x) % 13; return *this; }\n    Mod& operator-=(Mod b) { x = (x + 13 -\
    \ b.x) % 13; return *this; }\n};\n\nint main() {\n    std::mt19937 gen(771293);\n\
    \    PrefixSum<ll> wide(std::vector<int>{std::numeric_limits<int>::max(), 5});\n\
    \    assert(wide.sum(0, 2) == ll(std::numeric_limits<int>::max()) + 5);\n    rejects<std::out_of_range>([&]\
    \ { wide.sum(2, 1); });\n    rejects<std::out_of_range>([&] { wide.prefix_sum(3);\
    \ });\n    rejects<std::out_of_range>([] { DifferenceArray<int>(3).add(3, 4, 1);\
    \ });\n    rejects<std::out_of_range>([] { DifferenceArray2D<int>(3, 4).add(0,\
    \ 2, 3, 1, 1); });\n    rejects<std::out_of_range>([] { PrefixSum2D(std::vector<std::vector<int>>(2,\
    \ std::vector<int>(3))).sum(0, 0, 2, 4); });\n    rejects<std::invalid_argument>([]\
    \ { PrefixSum2D(std::vector<std::vector<int>>{{1}, {}}); });\n    assert(PrefixSum2D(std::vector<std::vector<int>>{{1,\
    \ 2, 3}, {4, 5, 6}}).sum(0, 1, 2, 3) == 16);\n\n    DifferenceArray2D<Mod> mod(2,\
    \ 2);\n    mod.add(0, 0, 2, 2, Mod(-2));\n    mod.add(0, 1, 2, 2, Mod(4));\n \
    \   assert(PrefixSum2D(mod.materialize()).sum(0, 0, 2, 2).x == 0);\n    auto bounds\
    \ = [&](int n) {\n        auto a = gen() % (n + 1), b = gen() % (n + 1);\n   \
    \     if (a > b) std::swap(a, b);\n        return std::pair{a, b};\n    };\n \
    \   for (int n = 0; n <= 35; ++n) {\n        DifferenceArray<ll> updates(n);\n\
    \        std::vector<ll> direct(n);\n        for (int k = 0; k < 200; ++k) {\n\
    \            auto [l, r] = bounds(n);\n            ll delta = int(gen() % 2001)\
    \ - 1000;\n            updates.add(l, r, delta);\n            for (auto i = l;\
    \ i < r; ++i) direct[i] += delta;\n            assert(updates.materialize() ==\
    \ direct);\n            PrefixSum p(direct);\n            assert(p.prefix_sum(r)\
    \ == std::accumulate(direct.begin(), direct.begin() + r, 0LL));\n            assert(p.sum(l,\
    \ r) == std::accumulate(direct.begin() + l, direct.begin() + r, 0LL));\n     \
    \   }\n    }\n\n    for (int h = 0; h <= 11; ++h) for (int w = 0; w <= 12; ++w)\
    \ {\n        DifferenceArray2D<ll> updates(h, w);\n        assert(updates.height()\
    \ == unsigned(h) && updates.width() == unsigned(w));\n        std::vector direct(h,\
    \ std::vector<ll>(w));\n        for (int t = 0; t < 120; ++t) {\n            auto\
    \ [y0, y1] = bounds(h);\n            auto [x0, x1] = bounds(w);\n            ll\
    \ delta = int(gen() % 2001) - 1000;\n            updates.add(y0, x0, y1, x1, delta);\n\
    \            for (auto i = y0; i < y1; ++i)\n                for (auto j = x0;\
    \ j < x1; ++j) direct[i][j] += delta;\n            assert(updates.materialize()\
    \ == direct);\n            PrefixSum2D p(direct);\n            assert(p.height()\
    \ == unsigned(h) && p.width() == unsigned(h ? w : 0));\n            auto oracle\
    \ = [&](unsigned a, unsigned b, unsigned c, unsigned d) {\n                ll\
    \ sum = 0;\n                for (auto i = a; i < c; ++i) for (auto j = b; j <\
    \ d; ++j) sum += direct[i][j];\n                return sum;\n            };\n\
    \            for (int k = 0; k < 12; ++k) {\n                auto [a, c] = bounds(h);\n\
    \                auto [b, d] = bounds(h ? w : 0);\n                assert(p.sum(a,\
    \ b, c, d) == oracle(a, b, c, d));\n                assert(p.prefix_sum(c, d)\
    \ == oracle(0, 0, c, d));\n            }\n        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/DifferenceArray.hpp
  - daily/data-structure/PrefixSum.hpp
  isVerificationFile: false
  path: tests/daily_prefix_and_imos.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_prefix_and_imos.cpp
layout: document
redirect_from:
- /library/tests/daily_prefix_and_imos.cpp
- /library/tests/daily_prefix_and_imos.cpp.html
title: tests/daily_prefix_and_imos.cpp
---
