---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_toolkit.cpp
    title: tests/daily_dp_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MeetInMiddleSubsetSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MeetInMiddleSubsetSum.hpp
  bundledCode: "#line 2 \"daily/dp/MeetInMiddleSubsetSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MeetInMiddleSubsetSum.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass MeetInMiddleSubsetSum {\n    struct Entry { long\
    \ long sum; std::uint32_t mask; };\n    std::vector<Entry> left_, right_;\n  \
    \  std::size_t split_;\n\n    static std::vector<Entry> build(const std::vector<long\
    \ long>& a, std::size_t l, std::size_t r) {\n        const auto n = std::uint32_t{1}\
    \ << (r - l);\n        std::vector<Entry> e(n);\n        for (std::uint32_t m\
    \ = 1; m < n; ++m)\n            e[m] = {e[m & (m - 1)].sum + a[l + std::countr_zero(m)],\
    \ m};\n        return e;\n    }\n\n    // Counts via comparisons to (bound - x),\
    \ avoiding overflow on a wide query.\n    auto cut(long long bound, long long\
    \ x, bool inclusive) const {\n        if (x > 0 && bound < std::numeric_limits<long\
    \ long>::min() + x) return right_.begin();\n        if (x < 0 && bound > std::numeric_limits<long\
    \ long>::max() + x) return right_.end();\n        const auto y = bound - x;\n\
    \        if (inclusive)\n            return std::upper_bound(right_.begin(), right_.end(),\
    \ y,\n                                    [](long long t, const Entry& e) { return\
    \ t < e.sum; });\n        return std::lower_bound(right_.begin(), right_.end(),\
    \ y,\n                                [](const Entry& e, long long t) { return\
    \ e.sum < t; });\n    }\n\npublic:\n    explicit MeetInMiddleSubsetSum(const std::vector<long\
    \ long>& a) : split_(a.size() / 2) {\n        if (a.size() > 44) throw std::invalid_argument(\"\
    meet-in-the-middle subset count\");\n        left_ = build(a, 0, split_);\n  \
    \      right_ = build(a, split_, a.size());\n        std::sort(right_.begin(),\
    \ right_.end(), [](auto a, auto b) { return a.sum < b.sum; });\n    }\n\n    //\
    \ Closed interval; counts subsets of indices, including the empty subset.\n  \
    \  std::uint64_t count(long long lo, long long hi) const {\n        if (lo > hi)\
    \ return 0;\n        std::uint64_t answer = 0;\n        for (auto [x, m] : left_)\
    \ answer += cut(hi, x, true) - cut(lo, x, false);\n        return answer;\n  \
    \  }\n    std::uint64_t count(long long target) const { return count(target, target);\
    \ }\n\n    std::optional<std::uint64_t> find(long long target) const {\n     \
    \   for (auto [x, m] : left_) {\n            auto it = cut(target, x, false);\n\
    \            if (it != cut(target, x, true))\n                return std::uint64_t(m)\
    \ | (std::uint64_t(it->mask) << split_);\n        }\n        return std::nullopt;\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MeetInMiddleSubsetSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MeetInMiddleSubsetSum.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass MeetInMiddleSubsetSum {\n    struct Entry { long\
    \ long sum; std::uint32_t mask; };\n    std::vector<Entry> left_, right_;\n  \
    \  std::size_t split_;\n\n    static std::vector<Entry> build(const std::vector<long\
    \ long>& a, std::size_t l, std::size_t r) {\n        const auto n = std::uint32_t{1}\
    \ << (r - l);\n        std::vector<Entry> e(n);\n        for (std::uint32_t m\
    \ = 1; m < n; ++m)\n            e[m] = {e[m & (m - 1)].sum + a[l + std::countr_zero(m)],\
    \ m};\n        return e;\n    }\n\n    // Counts via comparisons to (bound - x),\
    \ avoiding overflow on a wide query.\n    auto cut(long long bound, long long\
    \ x, bool inclusive) const {\n        if (x > 0 && bound < std::numeric_limits<long\
    \ long>::min() + x) return right_.begin();\n        if (x < 0 && bound > std::numeric_limits<long\
    \ long>::max() + x) return right_.end();\n        const auto y = bound - x;\n\
    \        if (inclusive)\n            return std::upper_bound(right_.begin(), right_.end(),\
    \ y,\n                                    [](long long t, const Entry& e) { return\
    \ t < e.sum; });\n        return std::lower_bound(right_.begin(), right_.end(),\
    \ y,\n                                [](const Entry& e, long long t) { return\
    \ e.sum < t; });\n    }\n\npublic:\n    explicit MeetInMiddleSubsetSum(const std::vector<long\
    \ long>& a) : split_(a.size() / 2) {\n        if (a.size() > 44) throw std::invalid_argument(\"\
    meet-in-the-middle subset count\");\n        left_ = build(a, 0, split_);\n  \
    \      right_ = build(a, split_, a.size());\n        std::sort(right_.begin(),\
    \ right_.end(), [](auto a, auto b) { return a.sum < b.sum; });\n    }\n\n    //\
    \ Closed interval; counts subsets of indices, including the empty subset.\n  \
    \  std::uint64_t count(long long lo, long long hi) const {\n        if (lo > hi)\
    \ return 0;\n        std::uint64_t answer = 0;\n        for (auto [x, m] : left_)\
    \ answer += cut(hi, x, true) - cut(lo, x, false);\n        return answer;\n  \
    \  }\n    std::uint64_t count(long long target) const { return count(target, target);\
    \ }\n\n    std::optional<std::uint64_t> find(long long target) const {\n     \
    \   for (auto [x, m] : left_) {\n            auto it = cut(target, x, false);\n\
    \            if (it != cut(target, x, true))\n                return std::uint64_t(m)\
    \ | (std::uint64_t(it->mask) << split_);\n        }\n        return std::nullopt;\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/MeetInMiddleSubsetSum.hpp
  requiredBy:
  - tests/daily_dp_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MeetInMiddleSubsetSum.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u548C\u306E\u500B\u6570\u3068\u5FA9\u5143"
---

整数列と閉区間に対して、要素の和が区間内に入る添字の部分集合の個数を求める。和を指定した場合は、該当する部分集合の一例も求める。

## API

- `eez::daily::MeetInMiddleSubsetSum(a)`：`std::vector<long long>` の整数列 $a$ を前処理。
- `count(lo, hi)`：和が閉区間 $[lo,hi]$ に入る部分集合の個数。空集合を含み、同値要素も添字で区別する。$lo>hi$ なら0。
- `count(target)`：和が `target` に等しい個数。
- `find(target)`：該当する部分集合1つを添字ビットマスクで返す。元の添字 $i$ は第 $i$ ビットに対応する。なければ `std::nullopt`。

## 制約（適用条件）

- $N>44$ なら `invalid_argument`。入力を先頭 $\lfloor N/2\rfloor$ 要素と残りに分けたとき、各半分のすべての部分集合和は `long long` に収まること。左右を合わせた和は、型に収まらなくても区間比較できる。

## 計算量

$N\ge1$ で前処理時間 $O(N2^{\lceil N/2\rceil})$、各照会時間 $O(N2^{\lfloor N/2\rfloor})$、空間 $O(2^{\lceil N/2\rceil})$。
空入力は定数時間・空間。閉区間に0を含む場合に、空集合1つを数える。

## 使用例

~~~cpp
#include "daily/dp/MeetInMiddleSubsetSum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const MeetInMiddleSubsetSum index({2, 2, -1});
    assert(index.count(1) == 2);
    const auto mask = index.find(4);
    assert(mask && *mask == 3);
}
~~~
