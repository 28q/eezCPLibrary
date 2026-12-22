---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_matching.cpp
    title: tests/daily_string_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/StringSetLCP.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/StringSetLCP.hpp
  bundledCode: "#line 2 \"daily/string/StringSetLCP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StringSetLCP.hpp.html\n\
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
    \    }\n};\n} // namespace eez::daily\n#line 5 \"daily/string/StringSetLCP.hpp\"\
    \n#include <cstddef>\n#line 8 \"daily/string/StringSetLCP.hpp\"\n#include <numeric>\n\
    #line 12 \"daily/string/StringSetLCP.hpp\"\n\nnamespace eez::daily {\n\n// LCP\
    \ between words in an immutable indexed collection (not suffixes of one word).\n\
    class StringSetLCP {\n    std::vector<int> order_, rank_;\n    std::vector<std::size_t>\
    \ lengths_;\n    RangeExtremumIndex<std::size_t> adjacent_;\n\n    void check(int\
    \ id) const {\n        if (id < 0 || id >= size()) throw std::out_of_range(\"\
    word ID\");\n    }\n\npublic:\n    template<class Words, class Less = std::less<>>\n\
    \    explicit StringSetLCP(const Words& words, Less less = {}) {\n        if (words.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    too many words\");\n        const int n = static_cast<int>(words.size());\n  \
    \      order_.resize(n);\n        rank_.resize(n);\n        lengths_.resize(n);\n\
    \        std::iota(order_.begin(), order_.end(), 0);\n        auto prefix = [&](int\
    \ a, int b) {\n            const auto& s = words[a];\n            const auto&\
    \ t = words[b];\n            const std::size_t sn = s.size(), tn = t.size();\n\
    \            std::size_t k = 0;\n            while (k < sn && k < tn && !less(s[k],\
    \ t[k]) && !less(t[k], s[k])) ++k;\n            return k;\n        };\n      \
    \  for (int i = 0; i < n; ++i) lengths_[i] = words[i].size();\n        std::sort(order_.begin(),\
    \ order_.end(), [&](int a, int b) {\n            const auto k = prefix(a, b);\n\
    \            if (k == lengths_[a] && k == lengths_[b]) return a < b;\n       \
    \     if (k == lengths_[a] || k == lengths_[b]) return k == lengths_[a];\n   \
    \         return less(words[a][k], words[b][k]);\n        });\n        std::vector<std::size_t>\
    \ near;\n        for (int r = 0; r < n; ++r) {\n            const int id = order_[r];\n\
    \            rank_[id] = r;\n            if (r) near.push_back(prefix(order_[r\
    \ - 1], id));\n        }\n        adjacent_ = RangeExtremumIndex<std::size_t>(std::move(near));\n\
    \    }\n\n    int size() const { return static_cast<int>(order_.size()); }\n \
    \   const std::vector<int>& order() const { return order_; }\n    int rank(int\
    \ id) const { check(id); return rank_[id]; }\n    std::size_t lcp(int a, int b)\
    \ const {\n        check(a);\n        check(b);\n        if (a == b) return lengths_[a];\n\
    \        const int x = rank_[a], y = rank_[b];\n        return *adjacent_.extremum(std::min(x,\
    \ y), std::max(x, y));\n    }\n\n    std::pair<int, int> prefix_rank_range(int\
    \ id, std::size_t length) const {\n        const int r = rank(id);\n        if\
    \ (length > lengths_[id]) throw std::out_of_range(\"prefix length\");\n      \
    \  if (!length) return {0, size()};\n        int lo = 0, hi = r;\n        while\
    \ (lo < hi) {\n            const int mid = lo + (hi - lo) / 2;\n            if\
    \ (lcp(id, order_[mid]) >= length) hi = mid;\n            else lo = mid + 1;\n\
    \        }\n        const int left = lo;\n        lo = r;\n        hi = size()\
    \ - 1;\n        while (lo < hi) {\n            const int mid = lo + (hi - lo)\
    \ / 2 + 1;\n            if (lcp(id, order_[mid]) >= length) lo = mid;\n      \
    \      else hi = mid - 1;\n        }\n        return {left, lo + 1};\n    }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StringSetLCP.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/StringSetLCP.hpp.html\n#include\
    \ \"../data-structure/RangeExtremumIndex.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <functional>\n#include <limits>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// LCP between words in an immutable indexed collection (not suffixes of one\
    \ word).\nclass StringSetLCP {\n    std::vector<int> order_, rank_;\n    std::vector<std::size_t>\
    \ lengths_;\n    RangeExtremumIndex<std::size_t> adjacent_;\n\n    void check(int\
    \ id) const {\n        if (id < 0 || id >= size()) throw std::out_of_range(\"\
    word ID\");\n    }\n\npublic:\n    template<class Words, class Less = std::less<>>\n\
    \    explicit StringSetLCP(const Words& words, Less less = {}) {\n        if (words.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    too many words\");\n        const int n = static_cast<int>(words.size());\n  \
    \      order_.resize(n);\n        rank_.resize(n);\n        lengths_.resize(n);\n\
    \        std::iota(order_.begin(), order_.end(), 0);\n        auto prefix = [&](int\
    \ a, int b) {\n            const auto& s = words[a];\n            const auto&\
    \ t = words[b];\n            const std::size_t sn = s.size(), tn = t.size();\n\
    \            std::size_t k = 0;\n            while (k < sn && k < tn && !less(s[k],\
    \ t[k]) && !less(t[k], s[k])) ++k;\n            return k;\n        };\n      \
    \  for (int i = 0; i < n; ++i) lengths_[i] = words[i].size();\n        std::sort(order_.begin(),\
    \ order_.end(), [&](int a, int b) {\n            const auto k = prefix(a, b);\n\
    \            if (k == lengths_[a] && k == lengths_[b]) return a < b;\n       \
    \     if (k == lengths_[a] || k == lengths_[b]) return k == lengths_[a];\n   \
    \         return less(words[a][k], words[b][k]);\n        });\n        std::vector<std::size_t>\
    \ near;\n        for (int r = 0; r < n; ++r) {\n            const int id = order_[r];\n\
    \            rank_[id] = r;\n            if (r) near.push_back(prefix(order_[r\
    \ - 1], id));\n        }\n        adjacent_ = RangeExtremumIndex<std::size_t>(std::move(near));\n\
    \    }\n\n    int size() const { return static_cast<int>(order_.size()); }\n \
    \   const std::vector<int>& order() const { return order_; }\n    int rank(int\
    \ id) const { check(id); return rank_[id]; }\n    std::size_t lcp(int a, int b)\
    \ const {\n        check(a);\n        check(b);\n        if (a == b) return lengths_[a];\n\
    \        const int x = rank_[a], y = rank_[b];\n        return *adjacent_.extremum(std::min(x,\
    \ y), std::max(x, y));\n    }\n\n    std::pair<int, int> prefix_rank_range(int\
    \ id, std::size_t length) const {\n        const int r = rank(id);\n        if\
    \ (length > lengths_[id]) throw std::out_of_range(\"prefix length\");\n      \
    \  if (!length) return {0, size()};\n        int lo = 0, hi = r;\n        while\
    \ (lo < hi) {\n            const int mid = lo + (hi - lo) / 2;\n            if\
    \ (lcp(id, order_[mid]) >= length) hi = mid;\n            else lo = mid + 1;\n\
    \        }\n        const int left = lo;\n        lo = r;\n        hi = size()\
    \ - 1;\n        while (lo < hi) {\n            const int mid = lo + (hi - lo)\
    \ / 2 + 1;\n            if (lcp(id, order_[mid]) >= length) lo = mid;\n      \
    \      else hi = mid - 1;\n        }\n        return {left, lo + 1};\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: daily/string/StringSetLCP.hpp
  requiredBy:
  - tests/daily_string_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/StringSetLCP.hpp
layout: document
title: "\u6587\u5B57\u5217\u96C6\u5408\u306E\u6700\u9577\u5171\u901A\u63A5\u982D\u8F9E\
  \u3068\u63A5\u982D\u8F9E\u30B0\u30EB\u30FC\u30D7"
---

## 問題

列の集合 $S_0,\ldots,S_{N-1}$ に対して、指定した 2 列の最長共通接頭辞の長さを求める。
また、指定列の先頭 $k$ 要素と同じ接頭辞をもつ列を辞書順でまとめて取得する。

## API

名前空間は `eez::daily`。

- `StringSetLCP(words, less={})`：列を辞書順に並べて前処理する。元の列を保持しない。空列・重複可。比較器 `less` の両方向が偽の値を同じ記号として扱う。
  `less` は厳密弱順序、入力の列数が `INT_MAX` を超えると `std::length_error`。
- `size()`：列数。`order()`：辞書順に並べた0始まりの入力ID列への参照。等しい列は元の ID 順。
- `rank(id)`：ID の辞書順順位。`lcp(a,b)`：2 つの ID の最長共通接頭辞長。
- `prefix_rank_range(id,k)`：指定の接頭辞を共有する全 ID が `order()` に占める半開区間。$0\le k\le |S_{id}|$。$k=0$ なら辞書順の全範囲 $[0,N)$。
  IDや指定した接頭辞長が範囲外なら `std::out_of_range`。

~~~cpp
#include "daily/string/StringSetLCP.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    using namespace std::literals;
    const eez::daily::StringSetLCP index(std::vector{"abca"sv, "x"sv, "ab"sv});
    assert(index.lcp(0, 2) == 2);
    const auto [l, r] = index.prefix_rank_range(0, 2);
    assert(r - l == 2 && index.order()[l] == 2);
}
~~~

## 計算量

列数を $N$、最大長を $L$ とする。
構築は最悪 $O(N(L+1)\log N)$。比較で長い共通接頭辞を繰り返し読むことがある。
領域は $O(N+(N/64)\log(N/64+1))$。
構築後は順位・LCP が $O(1)$、接頭辞区間が $N\ge2$ で $O(\log N)$（$N\le1$ または空の接頭辞は定数時間）。
