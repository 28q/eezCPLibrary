---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':heavy_check_mark:'
    path: daily/string/Manacher.hpp
    title: "\u5404\u4E2D\u5FC3\u306E\u6700\u9577\u56DE\u6587\uFF08Manacher\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_substring_queries.cpp
    title: tests/daily_substring_queries.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRangeIndex.hpp
  bundledCode: "#line 2 \"daily/string/PalindromeRangeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeIndex.hpp.html\n\
    #line 2 \"daily/string/Manacher.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/Manacher.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass Manacher {\n    std::vector<std::size_t>\
    \ odd_, even_;\n\n    template<bool Odd, class Seq>\n    static std::vector<std::size_t>\
    \ radii(const Seq& s) {\n        const std::size_t n = s.size();\n        std::vector<std::size_t>\
    \ d(n);\n        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {\n       \
    \     // [l,r) is the previously reached rightmost palindrome.\n            auto\
    \ k = i < r ? std::min(r - i, d[l + (r - 1 - i) + !Odd]) : std::size_t{Odd};\n\
    \            while (k < i + Odd && k < n - i && s[i - k - !Odd] == s[i + k]) ++k;\n\
    \            d[i] = k;\n            if (i + k > r) {\n                l = i -\
    \ (k - Odd);\n                r = i + k;\n            }\n        }\n        return\
    \ d;\n    }\n\npublic:\n    template<class Seq>\n    explicit Manacher(const Seq&\
    \ s) : odd_(radii<true>(s)), even_(radii<false>(s)) {}\n\n    const std::vector<std::size_t>&\
    \ odd() const { return odd_; }\n    const std::vector<std::size_t>& even() const\
    \ { return even_; }\n\n    bool is_palindrome(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= odd_.size());\n        const auto len = r -\
    \ l, m = l + len / 2;\n        return !len || (len % 2 ? odd_[m] > len / 2 : even_[m]\
    \ >= len / 2);\n    }\n\n    std::pair<std::size_t, std::size_t> longest() const\
    \ {\n        std::size_t l = 0, r = 0;\n        for (std::size_t i = 0; i < odd_.size();\
    \ ++i) {\n            if (odd_[i] + (odd_[i] - 1) > r - l) {\n               \
    \ l = i - (odd_[i] - 1);\n                r = i + odd_[i];\n            }\n  \
    \          if (even_[i] + even_[i] > r - l) {\n                l = i - even_[i];\n\
    \                r = i + even_[i];\n            }\n        }\n        return {l,\
    \ r};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#line 6 \"daily/data-structure/RangeExtremumIndex.hpp\"\
    \n#include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #line 16 \"daily/data-structure/RangeExtremumIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class ExtremumTie { earliest, latest };\n\ntemplate<class T, class\
    \ Compare = std::less<T>, ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex\
    \ {\n    static_assert(!std::is_same_v<T, bool>, \"use a byte type instead of\
    \ vector<bool>\");\n    static constexpr int block = 64;\n    std::vector<T> values_;\n\
    \    [[no_unique_address]] Compare compare_;\n    std::vector<std::uint64_t> masks_;\n\
    \    std::vector<std::vector<int>> top_;\n\n    // If equivalent, wins from the\
    \ first/second range give the requested stable tie,\n    // even when two sparse\
    \ intervals overlap: the common part selects identically.\n    int pick(int a,\
    \ int b) const {\n        if constexpr (Tie == ExtremumTie::earliest)\n      \
    \      return compare_(values_[b],values_[a]) ? b : a;\n        else\n       \
    \     return compare_(values_[a],values_[b]) ? a : b;\n    }\n    int partial(int\
    \ l, int r) const {\n        const auto mask = masks_[r] & (~std::uint64_t(0)\
    \ << (l % block));\n        return r-r%block+std::countr_zero(mask);\n    }\n\n\
    public:\n    explicit RangeExtremumIndex(std::vector<T> values = {}, Compare compare\
    \ = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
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
    \    }\n};\n} // namespace eez::daily\n#line 11 \"daily/string/PalindromeRangeIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PalindromeRangeIndex {\n    using Max = RangeExtremumIndex<int,\
    \ std::greater<int>>;\n    Max odd_, even_;\n\n    static std::pair<int, int>\
    \ best(const Max& radius, int l, int r, bool odd) {\n        const int length\
    \ = r - l;\n        int lo = 0, hi = length / 2 + (odd && length % 2);\n     \
    \   while (lo < hi) {\n            const int k = lo + (hi - lo) / 2 + 1;\n   \
    \         const int a = l + k - odd, b = (r - k) + 1;\n            if (*radius.extremum(a,\
    \ b) >= k) lo = k;\n            else hi = k - 1;\n        }\n        const int\
    \ k = lo;\n        if (!k) return {l, l};\n        lo = l + k - odd;\n       \
    \ hi = r - k;\n        const int first = lo;\n        while (lo < hi) {\n    \
    \        const int mid = lo + (hi - lo) / 2;\n            if (*radius.extremum(first,\
    \ mid + 1) >= k) hi = mid;\n            else lo = mid + 1;\n        }\n      \
    \  return {lo - k + odd, lo + k};\n    }\n\n    void check(int l, int r) const\
    \ {\n        if (l < 0 || l > r || r > size()) throw std::out_of_range(\"palindrome\
    \ range\");\n    }\n\npublic:\n    template<class Seq>\n    explicit PalindromeRangeIndex(const\
    \ Seq& s) {\n        if (std::size_t(s.size()) > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"palindrome index too large\");\n      \
    \  const Manacher m(s);\n        odd_ = Max(std::vector<int>(m.odd().begin(),\
    \ m.odd().end()));\n        even_ = Max(std::vector<int>(m.even().begin(), m.even().end()));\n\
    \    }\n\n    int size() const { return odd_.size(); }\n    std::pair<int, int>\
    \ longest_odd(int l, int r) const { check(l, r); return best(odd_, l, r, true);\
    \ }\n    std::pair<int, int> longest_even(int l, int r) const { check(l, r); return\
    \ best(even_, l, r, false); }\n    std::pair<int, int> longest(int l, int r) const\
    \ {\n        const auto a = longest_odd(l, r), b = longest_even(l, r);\n     \
    \   return a.second - a.first >= b.second - b.first ? a : b;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRangeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PalindromeRangeIndex.hpp.html\n\
    #include \"Manacher.hpp\"\n#include \"../data-structure/RangeExtremumIndex.hpp\"\
    \n#include <cstddef>\n#include <functional>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PalindromeRangeIndex\
    \ {\n    using Max = RangeExtremumIndex<int, std::greater<int>>;\n    Max odd_,\
    \ even_;\n\n    static std::pair<int, int> best(const Max& radius, int l, int\
    \ r, bool odd) {\n        const int length = r - l;\n        int lo = 0, hi =\
    \ length / 2 + (odd && length % 2);\n        while (lo < hi) {\n            const\
    \ int k = lo + (hi - lo) / 2 + 1;\n            const int a = l + k - odd, b =\
    \ (r - k) + 1;\n            if (*radius.extremum(a, b) >= k) lo = k;\n       \
    \     else hi = k - 1;\n        }\n        const int k = lo;\n        if (!k)\
    \ return {l, l};\n        lo = l + k - odd;\n        hi = r - k;\n        const\
    \ int first = lo;\n        while (lo < hi) {\n            const int mid = lo +\
    \ (hi - lo) / 2;\n            if (*radius.extremum(first, mid + 1) >= k) hi =\
    \ mid;\n            else lo = mid + 1;\n        }\n        return {lo - k + odd,\
    \ lo + k};\n    }\n\n    void check(int l, int r) const {\n        if (l < 0 ||\
    \ l > r || r > size()) throw std::out_of_range(\"palindrome range\");\n    }\n\
    \npublic:\n    template<class Seq>\n    explicit PalindromeRangeIndex(const Seq&\
    \ s) {\n        if (std::size_t(s.size()) > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"palindrome index too large\");\n      \
    \  const Manacher m(s);\n        odd_ = Max(std::vector<int>(m.odd().begin(),\
    \ m.odd().end()));\n        even_ = Max(std::vector<int>(m.even().begin(), m.even().end()));\n\
    \    }\n\n    int size() const { return odd_.size(); }\n    std::pair<int, int>\
    \ longest_odd(int l, int r) const { check(l, r); return best(odd_, l, r, true);\
    \ }\n    std::pair<int, int> longest_even(int l, int r) const { check(l, r); return\
    \ best(even_, l, r, false); }\n    std::pair<int, int> longest(int l, int r) const\
    \ {\n        const auto a = longest_odd(l, r), b = longest_even(l, r);\n     \
    \   return a.second - a.first >= b.second - b.first ? a : b;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/string/Manacher.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: daily/string/PalindromeRangeIndex.hpp
  requiredBy:
  - tests/daily_substring_queries.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PalindromeRangeIndex.hpp
layout: document
title: "\u6307\u5B9A\u533A\u9593\u5185\u306E\u6700\u9577\u56DE\u6587"
---

## 問題

固定列 $S$ と区間 $[l,r)$ が与えられる。
その区間からはみ出さない最長の回文区間を求める。長さが同じ場合は、開始位置が最小のものを選ぶ。

## API

名前空間は `eez::daily`。

- `PalindromeRangeIndex(s)`：固定列の各回文半径を前処理する。`size()` は `int` 型の列長を返す。構築後に元の列は参照しない。`size()` と添字アクセスを備え、要素は `==` で比較する。
- `longest(l,r)`：最長回文の0始まり半開区間を `std::pair<int,int>` で返す。`longest_odd(l,r)` / `longest_even(l,r)`：長さの偶奇を指定する。
- 空区間、または指定した偶奇の非空回文がなければ `{l,l}`。引数は符号付き `int`、$$0\le l\le r\le \lvert S\rvert$$ が必要で、違反は `std::out_of_range`。列長が `INT_MAX` を超えると `std::length_error`。

~~~cpp
#include "daily/string/PalindromeRangeIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const eez::daily::PalindromeRangeIndex index("abacdcx"sv);
    assert((index.longest(0, 7) == std::pair{0, 3}));
    assert((index.longest(1, 7) == std::pair{3, 6}));
}
~~~

## 計算量

Manacher の半径と区間最大値を前処理する。
構築時間・領域は $O(N+(N/64)\log(N/64+1))$、長さ $L=r-l\ge2$ の問い合わせは $O(\log L)$、$L\le1$ は定数時間。半径の実現可能性と、条件を満たす最初の中心をそれぞれ二分探索する。
