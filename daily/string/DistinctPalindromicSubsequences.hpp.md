---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_distinct_palindromic_subsequences.cpp
    title: tests/daily_distinct_palindromic_subsequences.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/DistinctPalindromicSubsequences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctPalindromicSubsequences.hpp
  bundledCode: "#line 2 \"daily/string/DistinctPalindromicSubsequences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/DistinctPalindromicSubsequences.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <map>\n#include <ranges>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass DistinctPalindromicSubsequences {\n    using Z=std::size_t;\n\
    \    using U=std::uint64_t;\n    Z n_;\n    U mod_;\n    std::vector<Z> offset_;\n\
    \    std::vector<U> dp_;\n    U get(Z l,Z r) const { return l==r?0:dp_[offset_[l]+r-l-1];\
    \ }\n    U add(U a,U b) const { return a>=mod_-b?a-(mod_-b):a+b; }\n    U sub(U\
    \ a,U b) const { return a>=b?a-b:mod_-(b-a); }\n\npublic:\n    template<class\
    \ Seq,class Less=std::less<>>\n    explicit DistinctPalindromicSubsequences(const\
    \ Seq& s,U mod=1000000007,Less less={})\n        : n_(s.size()),mod_(mod) {\n\
    \        if (!mod_) throw std::invalid_argument(\"zero palindrome count modulus\"\
    );\n        using Token=std::ranges::range_value_t<const Seq>;\n        if (n_==std::numeric_limits<Z>::max())\
    \ throw std::length_error(\"palindrome interval count too large\");\n        offset_.reserve(n_+1);\n\
    \        Z end=0;\n        for (Z i=0;i<n_;++i) {\n            offset_.push_back(end);\n\
    \            if (n_-i>dp_.max_size()-end) throw std::length_error(\"palindrome\
    \ interval count too large\");\n            end+=n_-i;\n        }\n        dp_.resize(end);\n\
    \        std::vector<Z> next(n_,n_),prev(n_,n_);\n        std::map<Token,Z,Less>\
    \ last(less);\n        for (Z j=0;j<n_;++j) {\n            auto [it,inserted]=last.try_emplace(s[j],j);\n\
    \            if (!inserted) {\n                prev[j]=it->second;\n         \
    \       next[it->second]=j;\n                it->second=j;\n            }\n  \
    \      }\n        const U one=1%mod_,two=add(one,one);\n        for (Z i=n_;i--;)\
    \ {\n            dp_[offset_[i]]=one;\n            for (Z j=i+1;j<n_;++j) {\n\
    \                const auto inner=get(i+1,j);\n                U count;\n    \
    \            if (less(s[i],s[j]) || less(s[j],s[i]))\n                    count=sub(add(get(i,j),get(i+1,j+1)),inner);\n\
    \                else {\n                    const auto l=next[i],r=prev[j];\n\
    \                    const auto doubled=add(inner,inner);\n                  \
    \  if (l>r) count=add(doubled,two);\n                    else if (l==r) count=add(doubled,one);\n\
    \                    else count=sub(doubled,get(l+1,r));\n                }\n\
    \                dp_[offset_[i]+j-i]=count;\n            }\n        }\n    }\n\
    \n    std::uint64_t count(Z l,Z r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"\
    invalid distinct palindrome interval\");\n        return get(l,r);\n    }\n  \
    \  std::uint64_t count() const { return get(0,n_); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DistinctPalindromicSubsequences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/DistinctPalindromicSubsequences.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <map>\n#include <ranges>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nclass DistinctPalindromicSubsequences {\n    using Z=std::size_t;\n\
    \    using U=std::uint64_t;\n    Z n_;\n    U mod_;\n    std::vector<Z> offset_;\n\
    \    std::vector<U> dp_;\n    U get(Z l,Z r) const { return l==r?0:dp_[offset_[l]+r-l-1];\
    \ }\n    U add(U a,U b) const { return a>=mod_-b?a-(mod_-b):a+b; }\n    U sub(U\
    \ a,U b) const { return a>=b?a-b:mod_-(b-a); }\n\npublic:\n    template<class\
    \ Seq,class Less=std::less<>>\n    explicit DistinctPalindromicSubsequences(const\
    \ Seq& s,U mod=1000000007,Less less={})\n        : n_(s.size()),mod_(mod) {\n\
    \        if (!mod_) throw std::invalid_argument(\"zero palindrome count modulus\"\
    );\n        using Token=std::ranges::range_value_t<const Seq>;\n        if (n_==std::numeric_limits<Z>::max())\
    \ throw std::length_error(\"palindrome interval count too large\");\n        offset_.reserve(n_+1);\n\
    \        Z end=0;\n        for (Z i=0;i<n_;++i) {\n            offset_.push_back(end);\n\
    \            if (n_-i>dp_.max_size()-end) throw std::length_error(\"palindrome\
    \ interval count too large\");\n            end+=n_-i;\n        }\n        dp_.resize(end);\n\
    \        std::vector<Z> next(n_,n_),prev(n_,n_);\n        std::map<Token,Z,Less>\
    \ last(less);\n        for (Z j=0;j<n_;++j) {\n            auto [it,inserted]=last.try_emplace(s[j],j);\n\
    \            if (!inserted) {\n                prev[j]=it->second;\n         \
    \       next[it->second]=j;\n                it->second=j;\n            }\n  \
    \      }\n        const U one=1%mod_,two=add(one,one);\n        for (Z i=n_;i--;)\
    \ {\n            dp_[offset_[i]]=one;\n            for (Z j=i+1;j<n_;++j) {\n\
    \                const auto inner=get(i+1,j);\n                U count;\n    \
    \            if (less(s[i],s[j]) || less(s[j],s[i]))\n                    count=sub(add(get(i,j),get(i+1,j+1)),inner);\n\
    \                else {\n                    const auto l=next[i],r=prev[j];\n\
    \                    const auto doubled=add(inner,inner);\n                  \
    \  if (l>r) count=add(doubled,two);\n                    else if (l==r) count=add(doubled,one);\n\
    \                    else count=sub(doubled,get(l+1,r));\n                }\n\
    \                dp_[offset_[i]+j-i]=count;\n            }\n        }\n    }\n\
    \n    std::uint64_t count(Z l,Z r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"\
    invalid distinct palindrome interval\");\n        return get(l,r);\n    }\n  \
    \  std::uint64_t count() const { return get(0,n_); }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/DistinctPalindromicSubsequences.hpp
  requiredBy:
  - tests/daily_distinct_palindromic_subsequences.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/DistinctPalindromicSubsequences.hpp
layout: document
title: "\u533A\u9593\u306B\u542B\u307E\u308C\u308B\u7570\u306A\u308B\u56DE\u6587\u90E8\
  \u5206\u5217\u306E\u500B\u6570"
---

## 問題

固定列と区間に対して、その区間から位置を選んで取り出せる、非空の回文の値列の個数を求める。位置の選び方が異なっても、値列が同じなら1通りと数える。

## API

- `DistinctPalindromicSubsequences(s,mod=1000000007,less={})`：入力は `size()` と添字アクセスを持つ範囲で、値型は `std::ranges::range_value_t<const Seq>` から得る。`less` は狭義弱順序とし、両方向とも偽の値は同一視する。構築後に元の列は参照しない。
- `count(l,r)`：半開区間 $[l,r)$ の個数を法 `mod` で返す。`count()`：全体の個数。いずれも戻り値は正規化済みの `std::uint64_t`。
- `mod` は正の符号なし64ビット整数で、素数でなくてもよい。法0は `std::invalid_argument`、法1なら全て0。空区間は0、範囲外や逆順の区間は `std::out_of_range`。

~~~cpp
#include "daily/string/DistinctPalindromicSubsequences.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::DistinctPalindromicSubsequences index(std::string_view("bccb"));
    assert(index.count()==6 && index.count(1,3)==2);
}
~~~

## 計算量

列長 $N$ に対し前処理時間・領域 $O(N^2)$、各照会 $O(1)$。
表は空でない区間だけを持つため、剰余用に $N(N+1)/2$ 個の64ビット要素を確保する。表がベクトルの最大要素数を超える場合は `std::length_error`。両端の値が同じときは、その値で囲んだ結果が内側で既に作られるかどうかを、同じ値の次・前の出現位置から数え分ける。
