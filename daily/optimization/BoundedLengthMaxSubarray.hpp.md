---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_signed_sequence_dp.cpp
    title: tests/daily_signed_sequence_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/BoundedLengthMaxSubarray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BoundedLengthMaxSubarray.hpp
  bundledCode: "#line 2 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/BoundedLengthMaxSubarray.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 4 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#line 7 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\
    \n#include <deque>\n#include <optional>\n#line 11 \"daily/optimization/BoundedLengthMaxSubarray.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\n\nstruct BoundedLengthSubarray {\n\
    \    std::int64_t sum;\n    std::size_t left, right;\n};\ninline std::optional<BoundedLengthSubarray>\
    \ bounded_length_max_subarray(\n    std::span<const std::int64_t> a, std::size_t\
    \ min_length, std::size_t max_length) {\n    if (!min_length || max_length < min_length)\n\
    \        throw std::invalid_argument(\"subarray length\");\n    if (a.size() <\
    \ min_length) return std::nullopt;\n    const auto prefix = signed_prefix_detail::prefix(a);\n\
    \    std::deque<std::size_t> min_queue;\n    std::optional<BoundedLengthSubarray>\
    \ ans;\n    for (std::size_t r = min_length; r <= a.size(); ++r) {\n        const\
    \ auto l = r - min_length;\n        while (!min_queue.empty() && prefix[min_queue.back()]\
    \ > prefix[l]) min_queue.pop_back();\n        min_queue.push_back(l);\n      \
    \  if (r > max_length)\n            while (min_queue.front() < r - max_length)\
    \ min_queue.pop_front();\n        const auto i = min_queue.front();\n        //\
    \ If the best candidate is below INT64_MIN, all candidates for this r are\n  \
    \      // below it and can be skipped; an overflow above INT64_MAX is already\
    \ optimal.\n        if (signed_prefix_detail::difference_less(prefix[r], prefix[i],\
    \ signed_prefix_detail::lo))\n            continue;\n        const auto x = signed_prefix_detail::checked_difference(prefix[r],\
    \ prefix[i]);\n        if (!ans || x > ans->sum || (x == ans->sum && std::tie(i,r)\
    \ < std::tie(ans->left,ans->right)))\n            ans = BoundedLengthSubarray{x,i,r};\n\
    \    }\n    if (!ans) throw std::overflow_error(\"maximum subarray sum below int64\
    \ minimum\");\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BoundedLengthMaxSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/BoundedLengthMaxSubarray.hpp.html\n\
    #include \"../algorithm/detail/SignedPrefixSum.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n\nnamespace eez::daily {\n\n\
    struct BoundedLengthSubarray {\n    std::int64_t sum;\n    std::size_t left, right;\n\
    };\ninline std::optional<BoundedLengthSubarray> bounded_length_max_subarray(\n\
    \    std::span<const std::int64_t> a, std::size_t min_length, std::size_t max_length)\
    \ {\n    if (!min_length || max_length < min_length)\n        throw std::invalid_argument(\"\
    subarray length\");\n    if (a.size() < min_length) return std::nullopt;\n   \
    \ const auto prefix = signed_prefix_detail::prefix(a);\n    std::deque<std::size_t>\
    \ min_queue;\n    std::optional<BoundedLengthSubarray> ans;\n    for (std::size_t\
    \ r = min_length; r <= a.size(); ++r) {\n        const auto l = r - min_length;\n\
    \        while (!min_queue.empty() && prefix[min_queue.back()] > prefix[l]) min_queue.pop_back();\n\
    \        min_queue.push_back(l);\n        if (r > max_length)\n            while\
    \ (min_queue.front() < r - max_length) min_queue.pop_front();\n        const auto\
    \ i = min_queue.front();\n        // If the best candidate is below INT64_MIN,\
    \ all candidates for this r are\n        // below it and can be skipped; an overflow\
    \ above INT64_MAX is already optimal.\n        if (signed_prefix_detail::difference_less(prefix[r],\
    \ prefix[i], signed_prefix_detail::lo))\n            continue;\n        const\
    \ auto x = signed_prefix_detail::checked_difference(prefix[r], prefix[i]);\n \
    \       if (!ans || x > ans->sum || (x == ans->sum && std::tie(i,r) < std::tie(ans->left,ans->right)))\n\
    \            ans = BoundedLengthSubarray{x,i,r};\n    }\n    if (!ans) throw std::overflow_error(\"\
    maximum subarray sum below int64 minimum\");\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/SignedPrefixSum.hpp
  isVerificationFile: false
  path: daily/optimization/BoundedLengthMaxSubarray.hpp
  requiredBy:
  - tests/daily_signed_sequence_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/BoundedLengthMaxSubarray.hpp
layout: document
title: "\u9577\u3055\u5236\u7D04\u3064\u304D\u6700\u5927\u90E8\u5206\u914D\u5217\u548C"
---

符号付き整数列と長さの上下限に対して、長さが範囲内にある非空部分配列の和の最大値と対応する区間を求める。

## API

- `eez::daily::bounded_length_max_subarray(a,min_length,max_length)`：`int64_t` の列を受け取り、`{sum,left,right}` を返す。添字は0始まり。区間は $[\text{left},\text{right})$。同じ和なら `(left,right)` の辞書順が最小の区間を返す。
- 長さの上下限は両方を含む。最短長が0、または最長長が最短長未満なら `invalid_argument`。最短長が入力長を超える場合は `nullopt`。最長長が入力長より大きくてもよい。

## 制約（適用条件）

- 各接頭辞和と、許された区間の最大和が `int64_t` に収まらなければ `overflow_error`。最大ではない候補の和まで同じ型に収まる必要はない（下方向の範囲外候補は除外する）。全要素が負でも、空区間を代わりに返すことはない。
- $N$ を列長として時間 $O(N)$、領域 $O(N)$。区間の右端を動かし、許される左端の接頭辞最小値を単調キューで管理する。

## 使用例

~~~cpp
#include "daily/optimization/BoundedLengthMaxSubarray.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::int64_t a[]{-4, -1, -2, -1};
    const auto best = bounded_length_max_subarray(a, 2, 3);
    assert(best && best->sum == -3 && best->left == 1 && best->right == 3);
}
~~~
