---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/balanced_bracket_range_index.cpp
    title: benchmarks/balanced_bracket_range_index.cpp
  - icon: ':warning:'
    path: benchmarks/rectangle_top_k_index.cpp
    title: benchmarks/rectangle_top_k_index.cpp
  - icon: ':warning:'
    path: daily/algorithm/TopKSubarraySums.hpp
    title: "\u548C\u304C\u5927\u304D\u3044\u9806\u306B K \u500B\u306E\u90E8\u5206\u914D\
      \u5217\u3068\u7AEF\u70B9"
  - icon: ':warning:'
    path: daily/string/DecimalDigitEdits.hpp
    title: "\u5341\u9032\u306E\u6841\u3092\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u7C21\
      \u7D04\u3059\u308B\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/string/DecimalWordAssembly.hpp
    title: "\u5341\u9032\u8868\u8A18\u306E\u5206\u5272\u30FB\u4F75\u5408\u30FB\u96A3\
      \u63A5\u548C"
  - icon: ':warning:'
    path: daily/string/LZFactorization.hpp
    title: "\u6700\u9577\u306E\u65E2\u51FA\u56E0\u5B50\u3068 LZ77 \u5206\u89E3"
  - icon: ':warning:'
    path: daily/string/LexicographicSubsequence.hpp
    title: "\u9577\u3055\u6307\u5B9A\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\
      \u5927\u90E8\u5206\u5217"
  - icon: ':warning:'
    path: daily/string/PalindromeRangeIndex.hpp
    title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u6700\u9577\u56DE\u6587"
  - icon: ':warning:'
    path: daily/string/StringSetLCP.hpp
    title: "\u6587\u5B57\u5217\u96C6\u5408\u306E\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u3068\u63A5\u982D\u8F9E\u30B0\u30EB\u30FC\u30D7"
  - icon: ':warning:'
    path: daily/string/UniqueSubstringIndex.hpp
    title: "\u533A\u9593\u3092\u8986\u3046\u6700\u77ED\u306E\u4E00\u610F\u90E8\u5206\
      \u6587\u5B57\u5217"
  - icon: ':warning:'
    path: fast/data-structure/RectangleTopKIndex.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u4E0A\u4F4D K \u70B9\u3092\u91CD\u307F\u9806\
      \u306B\u5217\u6319"
  - icon: ':warning:'
    path: fast/string/BalancedBracketRangeIndex.hpp
    title: "\u533A\u9593\u5185\u306E\u6B63\u3057\u3044\u62EC\u5F27\u90E8\u5206\u6587\
      \u5B57\u5217\u306E\u500B\u6570\u3068\u6700\u9577\u533A\u9593"
  - icon: ':warning:'
    path: tests/daily_string_matching.cpp
    title: tests/daily_string_matching.cpp
  - icon: ':warning:'
    path: tests/daily_substring_queries.cpp
    title: tests/daily_substring_queries.cpp
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  - icon: ':warning:'
    path: tests/fast_balanced_bracket_range_index.cpp
    title: tests/fast_balanced_bracket_range_index.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_07.cpp
    title: tests/fixed_string_operations_07.cpp
  - icon: ':warning:'
    path: tests/range_extremum_index.cpp
    title: tests/range_extremum_index.cpp
  - icon: ':warning:'
    path: tests/rectangle_top_k_index.cpp
    title: tests/rectangle_top_k_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/static_rmq.test.cpp
    title: verify/verify-yosupo-ds/static_rmq.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeExtremumIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ExtremumTie { earliest, latest };\n\ntemplate<class T, class Compare = std::less<T>,\
    \ ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex {\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use a byte type instead of vector<bool>\");\n    static constexpr int\
    \ block = 64;\n    std::vector<T> values_;\n    [[no_unique_address]] Compare\
    \ compare_;\n    std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>>\
    \ top_;\n\n    // If equivalent, wins from the first/second range give the requested\
    \ stable tie,\n    // even when two sparse intervals overlap: the common part\
    \ selects identically.\n    int pick(int a, int b) const {\n        if constexpr\
    \ (Tie == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeExtremumIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ExtremumTie { earliest, latest };\n\ntemplate<class T, class Compare = std::less<T>,\
    \ ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex {\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use a byte type instead of vector<bool>\");\n    static constexpr int\
    \ block = 64;\n    std::vector<T> values_;\n    [[no_unique_address]] Compare\
    \ compare_;\n    std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>>\
    \ top_;\n\n    // If equivalent, wins from the first/second range give the requested\
    \ stable tie,\n    // even when two sparse intervals overlap: the common part\
    \ selects identically.\n    int pick(int a, int b) const {\n        if constexpr\
    \ (Tie == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeExtremumIndex.hpp
  requiredBy:
  - fast/data-structure/RectangleTopKIndex.hpp
  - fast/string/BalancedBracketRangeIndex.hpp
  - benchmarks/balanced_bracket_range_index.cpp
  - benchmarks/rectangle_top_k_index.cpp
  - daily/algorithm/TopKSubarraySums.hpp
  - daily/string/PalindromeRangeIndex.hpp
  - daily/string/LexicographicSubsequence.hpp
  - daily/string/DecimalDigitEdits.hpp
  - daily/string/UniqueSubstringIndex.hpp
  - daily/string/LZFactorization.hpp
  - daily/string/StringSetLCP.hpp
  - daily/string/DecimalWordAssembly.hpp
  - tests/daily_substring_queries.cpp
  - tests/daily_string_matching.cpp
  - tests/range_extremum_index.cpp
  - tests/fixed_string_operations_07.cpp
  - tests/daily_temporal_and_subarray_order.cpp
  - tests/rectangle_top_k_index.cpp
  - tests/fast_balanced_bracket_range_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/static_rmq.test.cpp
documentation_of: daily/data-structure/RangeExtremumIndex.hpp
layout: document
title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\u7F6E"
---

固定配列と半開区間に対し、比較順で最初の値を取る要素の位置を求める。
同値なら最左または最右の位置を選べる。構築後の値の変更には対応しない。

## API

- `RangeExtremumIndex<T, Compare = std::less<T>, Tie = ExtremumTie::earliest>(values, compare)`：
  `std::vector<T>` を受け取ります。`std::move` なら配列を複製しません。
  `Compare` は厳密弱順序を表し、const 呼び出しできる必要があります。
  最右は `ExtremumTie::latest`。同値とは比較で両方向に先行しない値。添字は `int`、要素数が `INT_MAX` を超えると `std::length_error`。`vector<bool>` は非対応。
- `arg_extremum(l,r)`：半開区間 `[l,r)` の最適位置。
  空区間は `nullopt`、範囲外や逆転区間は `std::out_of_range`。空配列に対しても `[0,0)` は有効。
- `extremum(l,r)`：位置照会と同じ要素への読み取り専用ポインタ。空区間は `nullptr`。
  ポインタと `values()` のビューは、所有配列を破棄・置換した後に使わない。
- `values()`：所有配列の読み取り専用ビュー。`size()`：配列長。

各64要素ブロックの単調スタックをビット列で表し、
ブロックをまたぐ照会は中間のブロックの疎テーブルと組み合わせる。比較を定数時間とすると照会は $O(1)$。$B=\lceil N/64\rceil$ として前処理・領域は $O(N+B\log B)$（$B\le1$ なら疎テーブルの構築は定数）。32ビット添字の範囲では疎テーブルの高さが固定なので $O(N)$。空列の構築は定数時間。

```cpp
#include <cassert>
#include <functional>
#include <vector>
#include "daily/data-structure/RangeExtremumIndex.hpp"

int main() {
    using namespace eez::daily;
    const RangeExtremumIndex<int,std::greater<int>,ExtremumTie::latest>
        maximum(std::vector<int>{5,2,5,1});
    assert(maximum.arg_extremum(0,4) == 2);
    assert(!maximum.arg_extremum(2,2));
}
```
