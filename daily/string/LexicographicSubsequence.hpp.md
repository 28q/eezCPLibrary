---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/string/DecimalDigitEdits.hpp
    title: "\u5341\u9032\u306E\u6841\u3092\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u7C21\
      \u7D04\u3059\u308B\u64CD\u4F5C"
  - icon: ':warning:'
    path: daily/string/DecimalWordAssembly.hpp
    title: "\u5341\u9032\u8868\u8A18\u306E\u5206\u5272\u30FB\u4F75\u5408\u30FB\u96A3\
      \u63A5\u548C"
  - icon: ':warning:'
    path: tests/daily_string_matching.cpp
    title: tests/daily_string_matching.cpp
  - icon: ':warning:'
    path: tests/fixed_string_operations_07.cpp
    title: tests/fixed_string_operations_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicSubsequence.hpp
  bundledCode: "#line 2 \"daily/string/LexicographicSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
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
    \    }\n};\n} // namespace eez::daily\n#line 4 \"daily/string/LexicographicSubsequence.hpp\"\
    \n#include <cstddef>\n#line 9 \"daily/string/LexicographicSubsequence.hpp\"\n\n\
    namespace eez::daily {\n\ntemplate<class Seq, class Less = std::less<>>\nstd::optional<std::vector<std::size_t>>\
    \ lexicographic_subsequence_indices(\n    const Seq& s, std::size_t k, Less less\
    \ = {}) {\n    const std::size_t n = s.size();\n    if (k > n) return std::nullopt;\n\
    \    std::vector<std::size_t> chosen;\n    chosen.reserve(k);\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        while (!chosen.empty() && k - chosen.size() <\
    \ n - i && less(s[i], s[chosen.back()]))\n            chosen.pop_back();\n   \
    \     if (chosen.size() < k) chosen.push_back(i);\n    }\n    return chosen;\n\
    }\n\ntemplate<class T, class Less = std::less<T>>\nclass LexicographicSubsequenceIndex\
    \ {\n    RangeExtremumIndex<T, Less> extrema_;\n\npublic:\n    explicit LexicographicSubsequenceIndex(std::vector<T>\
    \ s, Less less = {})\n        : extrema_(std::move(s), std::move(less)) {}\n\n\
    \    int size() const { return extrema_.size(); }\n\n    std::optional<std::vector<int>>\
    \ choose(int l, int r, int k) const {\n        if (l < 0 || l > r || r > size()\
    \ || k < 0 || k > r - l) return std::nullopt;\n        std::vector<int> out;\n\
    \        out.reserve(k);\n        for (; k > 0; --k) {\n            const int\
    \ pos = *extrema_.arg_extremum(l, r - k + 1);\n            out.push_back(pos);\n\
    \            l = pos + 1;\n        }\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LexicographicSubsequence.hpp.html\n\
    #include \"../data-structure/RangeExtremumIndex.hpp\"\n#include <cstddef>\n#include\
    \ <functional>\n#include <optional>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ntemplate<class Seq, class Less = std::less<>>\nstd::optional<std::vector<std::size_t>>\
    \ lexicographic_subsequence_indices(\n    const Seq& s, std::size_t k, Less less\
    \ = {}) {\n    const std::size_t n = s.size();\n    if (k > n) return std::nullopt;\n\
    \    std::vector<std::size_t> chosen;\n    chosen.reserve(k);\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        while (!chosen.empty() && k - chosen.size() <\
    \ n - i && less(s[i], s[chosen.back()]))\n            chosen.pop_back();\n   \
    \     if (chosen.size() < k) chosen.push_back(i);\n    }\n    return chosen;\n\
    }\n\ntemplate<class T, class Less = std::less<T>>\nclass LexicographicSubsequenceIndex\
    \ {\n    RangeExtremumIndex<T, Less> extrema_;\n\npublic:\n    explicit LexicographicSubsequenceIndex(std::vector<T>\
    \ s, Less less = {})\n        : extrema_(std::move(s), std::move(less)) {}\n\n\
    \    int size() const { return extrema_.size(); }\n\n    std::optional<std::vector<int>>\
    \ choose(int l, int r, int k) const {\n        if (l < 0 || l > r || r > size()\
    \ || k < 0 || k > r - l) return std::nullopt;\n        std::vector<int> out;\n\
    \        out.reserve(k);\n        for (; k > 0; --k) {\n            const int\
    \ pos = *extrema_.arg_extremum(l, r - k + 1);\n            out.push_back(pos);\n\
    \            l = pos + 1;\n        }\n        return out;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: daily/string/LexicographicSubsequence.hpp
  requiredBy:
  - tests/daily_string_matching.cpp
  - tests/fixed_string_operations_07.cpp
  - daily/string/DecimalWordAssembly.hpp
  - daily/string/DecimalDigitEdits.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LexicographicSubsequence.hpp
layout: document
title: "\u9577\u3055\u6307\u5B9A\u306E\u8F9E\u66F8\u9806\u6700\u5C0F\u30FB\u6700\u5927\
  \u90E8\u5206\u5217"
---

## 問題

大小比較できる列に対して、要素の順番を保ってちょうど $k$ 個を選ぶ。
得られる部分列が辞書順で最小になる位置列を求める。
値列が等しいときは位置列が辞書順で最小のものを選ぶ。

## API

名前空間は `eez::daily`。

- `lexicographic_subsequence_indices(s,k,less={})`：列全体から最適な位置を `std::optional<std::vector<std::size_t>>` で返す。
- `LexicographicSubsequenceIndex(s,less={})` の `choose(l,r,k)`：前処理した固定列の $[l,r)$ から選び、元の列での位置を `std::optional<std::vector<int>>` で返す。多数の区間に対して使える。
- `std::greater<>{}` を渡すと辞書順最大を選ぶ。`less` は狭義弱順序、位置は 0 始まり。個数不足や無効な区間は `std::nullopt`。$k=0$ は、区間が正しい場合に限り長さ0の位置列。

~~~cpp
#include "daily/string/LexicographicSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<int> s{3, 1, 2, 1, 4};
    assert((lexicographic_subsequence_indices(s, 2) == std::vector<std::size_t>{1, 3}));
    const LexicographicSubsequenceIndex index(s);
    assert((index.choose(2, 5, 2) == std::vector<int>{3, 4}));
}
~~~

## 計算量

- 単発：単調スタックで時間 $O(N)$、出力を含む空間 $O(k)$。
- 区間索引：区間最小を前処理し、構築時間・領域 $O(N+(N/64)\log(N/64+1))$、1 回の選択に $O(k)$。その件数が $0$ の場合は定数時間。
