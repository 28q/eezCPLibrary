---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_palindrome_anagram_index.cpp
    title: tests/daily_palindrome_anagram_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PalindromeAnagramIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeAnagramIndex.hpp
  bundledCode: "#line 2 \"daily/string/PalindromeAnagramIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PalindromeAnagramIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <ranges>\n#include\
    \ <stdexcept>\n#include <unordered_map>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PalindromeAnagramIndex {\npublic:\n    using\
    \ U=std::uint64_t;\n    using Window=std::pair<std::size_t,std::size_t>;\n   \
    \ struct Summary { U count=0; std::optional<Window> longest; };\nprivate:\n  \
    \  std::vector<U> prefix_;\n    unsigned alphabet_=0;\n\n    template<bool OneOdd>\n\
    \    Summary summarize() const {\n        struct Seen { U count; std::size_t first;\
    \ };\n        std::unordered_map<U,Seen> freq;\n        freq.reserve(prefix_.size());\n\
    \        freq.emplace(0,Seen{1,0});\n        Summary out;\n        for (std::size_t\
    \ r=1;r<prefix_.size();++r) {\n            const auto value=prefix_[r];\n    \
    \        auto test=[&](U mask) {\n                const auto it=freq.find(mask);\n\
    \                if (it==freq.end()) return;\n                out.count+=it->second.count;\n\
    \                const auto l=it->second.first;\n                if (!out.longest\
    \ || r-l>out.longest->second-out.longest->first ||\n                    (r-l==out.longest->second-out.longest->first\
    \ && l<out.longest->first))\n                    out.longest=Window{l,r};\n  \
    \          };\n            test(value);\n            if constexpr (OneOdd)\n \
    \               for (unsigned i=0;i<alphabet_;++i) test(value^(U{1}<<i));\n  \
    \          ++freq.try_emplace(value,Seen{0,r}).first->second.count;\n        }\n\
    \        return out;\n    }\npublic:\n    template<class Seq,class Less=std::less<>>\n\
    \    explicit PalindromeAnagramIndex(const Seq& s,Less less={}) {\n        static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \        using T=std::ranges::range_value_t<const Seq>;\n        const U n=s.size();\n\
    \        if (n==std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    palindrome anagram text too large\");\n        if (n) {\n            const U a=n%2?n:n/2,b=n%2?n/2+1:n+1;\n\
    \            if (a>std::numeric_limits<U>::max()/b)\n                throw std::length_error(\"\
    palindrome anagram interval count exceeds uint64\");\n        }\n        std::map<T,unsigned,Less>\
    \ ids(std::move(less));\n        prefix_.reserve(s.size()+1);\n        prefix_.push_back(0);\n\
    \        for (const auto& x:s) {\n            auto [it,inserted]=ids.try_emplace(x,alphabet_);\n\
    \            if (inserted && ++alphabet_>64)\n                throw std::invalid_argument(\"\
    palindrome anagram alphabet has over 64 classes\");\n            prefix_.push_back(prefix_.back()^(U{1}<<it->second));\n\
    \        }\n    }\n    unsigned odd_count(std::size_t l,std::size_t r) const {\n\
    \        if (l>r || r>=prefix_.size()) throw std::out_of_range(\"palindrome anagram\
    \ interval\");\n        return std::popcount(prefix_[l]^prefix_[r]);\n    }\n\
    \    unsigned minimum_changes(std::size_t l,std::size_t r) const { return odd_count(l,r)/2;\
    \ }\n    Summary all_even() const { return summarize<false>(); }\n    Summary\
    \ rearrangeable() const { return summarize<true>(); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeAnagramIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PalindromeAnagramIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <ranges>\n#include\
    \ <stdexcept>\n#include <unordered_map>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PalindromeAnagramIndex {\npublic:\n    using\
    \ U=std::uint64_t;\n    using Window=std::pair<std::size_t,std::size_t>;\n   \
    \ struct Summary { U count=0; std::optional<Window> longest; };\nprivate:\n  \
    \  std::vector<U> prefix_;\n    unsigned alphabet_=0;\n\n    template<bool OneOdd>\n\
    \    Summary summarize() const {\n        struct Seen { U count; std::size_t first;\
    \ };\n        std::unordered_map<U,Seen> freq;\n        freq.reserve(prefix_.size());\n\
    \        freq.emplace(0,Seen{1,0});\n        Summary out;\n        for (std::size_t\
    \ r=1;r<prefix_.size();++r) {\n            const auto value=prefix_[r];\n    \
    \        auto test=[&](U mask) {\n                const auto it=freq.find(mask);\n\
    \                if (it==freq.end()) return;\n                out.count+=it->second.count;\n\
    \                const auto l=it->second.first;\n                if (!out.longest\
    \ || r-l>out.longest->second-out.longest->first ||\n                    (r-l==out.longest->second-out.longest->first\
    \ && l<out.longest->first))\n                    out.longest=Window{l,r};\n  \
    \          };\n            test(value);\n            if constexpr (OneOdd)\n \
    \               for (unsigned i=0;i<alphabet_;++i) test(value^(U{1}<<i));\n  \
    \          ++freq.try_emplace(value,Seen{0,r}).first->second.count;\n        }\n\
    \        return out;\n    }\npublic:\n    template<class Seq,class Less=std::less<>>\n\
    \    explicit PalindromeAnagramIndex(const Seq& s,Less less={}) {\n        static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \        using T=std::ranges::range_value_t<const Seq>;\n        const U n=s.size();\n\
    \        if (n==std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    palindrome anagram text too large\");\n        if (n) {\n            const U a=n%2?n:n/2,b=n%2?n/2+1:n+1;\n\
    \            if (a>std::numeric_limits<U>::max()/b)\n                throw std::length_error(\"\
    palindrome anagram interval count exceeds uint64\");\n        }\n        std::map<T,unsigned,Less>\
    \ ids(std::move(less));\n        prefix_.reserve(s.size()+1);\n        prefix_.push_back(0);\n\
    \        for (const auto& x:s) {\n            auto [it,inserted]=ids.try_emplace(x,alphabet_);\n\
    \            if (inserted && ++alphabet_>64)\n                throw std::invalid_argument(\"\
    palindrome anagram alphabet has over 64 classes\");\n            prefix_.push_back(prefix_.back()^(U{1}<<it->second));\n\
    \        }\n    }\n    unsigned odd_count(std::size_t l,std::size_t r) const {\n\
    \        if (l>r || r>=prefix_.size()) throw std::out_of_range(\"palindrome anagram\
    \ interval\");\n        return std::popcount(prefix_[l]^prefix_[r]);\n    }\n\
    \    unsigned minimum_changes(std::size_t l,std::size_t r) const { return odd_count(l,r)/2;\
    \ }\n    Summary all_even() const { return summarize<false>(); }\n    Summary\
    \ rearrangeable() const { return summarize<true>(); }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PalindromeAnagramIndex.hpp
  requiredBy:
  - tests/daily_palindrome_anagram_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PalindromeAnagramIndex.hpp
layout: document
title: "\u4E26\u3079\u66FF\u3048\u3066\u56DE\u6587\u306B\u306A\u308B\u533A\u9593\u306E\
  \u500B\u6570\u3068\u6700\u9577\u533A\u9593"
---

## 問題

固定列に対して、並べ替えると回文になる非空の連続部分列を数え、最長のものを求める。また、指定区間を並べ替え可能な回文の多重集合にするための最小置換数を求める。

## API

- `PalindromeAnagramIndex(s,less={})`：列を渡す。`less` は狭義弱順序。比較の両方向が偽なら同値。クラスが65種類以上ある入力は `std::invalid_argument`。
- `odd_count(l,r)`：$[l,r)$ 内で奇数回出現する値の種類数。`minimum_changes(l,r)`：文字を1個ずつ別の値に置き換えてから並べ替えると回文になる最小置換数。$$\lfloor\texttt{odd\_count}(l,r)/2\rfloor$$ を返す。両照会とも空区間の結果は $0$、不正範囲は `std::out_of_range`。
- `rearrangeable()`：回文に並べ替えられる全非空区間の `count,longest`。`all_even()`：すべての値の出現回数が偶数の区間に限った結果。同値の内容でも位置が違えば別に数える。
- `longest` は半開区間。同じ長さなら左端が最小。候補がなければ `nullopt`。区間数の上界 $N(N+1)/2$ が符号なし64ビットに収まらない入力は `std::length_error`。

~~~cpp
#include "daily/string/PalindromeAnagramIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::PalindromeAnagramIndex index(std::string_view("aba"));
    assert(index.rearrangeable().count==4 && index.all_even().count==0);
    assert(index.minimum_changes(0,2)==1);
}
~~~

## 計算量

列長 $N$、種類数 $\sigma$ として、構築は $\sigma\ge2$ で $O(N\log\sigma)$、1種類なら $O(N)$。領域は $O(N)$、区間照会は $O(1)$。
全区間の集計はハッシュ表を使い、平均で `all_even` が $O(N)$、`rearrangeable` が $O(N\sigma)$、追加領域 $O(N)$。空列なら定数時間・領域。

奇数回出現する値をビット集合で表す。接頭辞のビット集合が一致するか、1ビットだけ違うと、区間を回文に並べ替えられる。
