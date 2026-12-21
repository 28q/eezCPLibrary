---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_longest_budget_alignment.cpp
    title: tests/daily_longest_budget_alignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/LongestBudgetAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/LongestBudgetAlignment.hpp
  bundledCode: "#line 2 \"daily/string/LongestBudgetAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/LongestBudgetAlignment.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    \nnamespace eez::daily {\n\nstruct LongestBudgetAlignment {\n    std::size_t first=0,second=0,length=0;\n\
    \    std::uint64_t cost=0;\n};\n\n// score(i,j) is a pure integer nonnegative\
    \ comparison cost, without insertions or deletions.\ntemplate<class Score>\nLongestBudgetAlignment\
    \ longest_budget_alignment(\n    std::size_t n,std::size_t m,std::uint64_t budget,Score&&\
    \ score) {\n    using Z=std::size_t;\n    using U=std::uint64_t;\n    using Cost=std::remove_cvref_t<decltype(score(Z{},Z{}))>;\n\
    \    static_assert(std::integral<Cost> && std::numeric_limits<Cost>::digits<=64);\n\
    \    LongestBudgetAlignment best;\n    if (!n || !m) return best;\n    auto cost=[&](Z\
    \ i,Z j) {\n        const Cost w=score(i,j);\n        if constexpr (std::signed_integral<Cost>)\n\
    \            if (w<0) throw std::invalid_argument(\"negative aligned position\
    \ cost\");\n        return U(w);\n    };\n    auto diagonal=[&](Z a,Z b) {\n \
    \       const auto len=std::min(n-a,m-b);\n        U sum=0;\n        for (Z l=0,r=0;r<len;++r)\
    \ {\n            const auto w=cost(a+r,b+r);\n            if (w>budget) {sum=0;l=r+1;continue;}\n\
    \            while (sum>budget-w) {\n                sum-=cost(a+l,b+l);\n   \
    \             ++l;\n            }\n            sum+=w;\n            const auto\
    \ width=r-l+1;\n            if (width>best.length || (width==best.length &&\n\
    \                std::pair{a+l,b+l}<std::pair{best.first,best.second}))\n    \
    \            best={a+l,b+l,width,sum};\n        }\n    };\n    for (Z a=0;a<n;++a)\
    \ diagonal(a,0);\n    for (Z b=1;b<m;++b) diagonal(0,b);\n    return best;\n}\n\
    \ntemplate<class A,class B>\nLongestBudgetAlignment longest_mismatch_alignment(const\
    \ A& a,const B& b,std::uint64_t budget) {\n    return longest_budget_alignment(a.size(),b.size(),budget,[&](std::size_t\
    \ i,std::size_t j) {\n        return !(a[i]==b[j]);\n    });\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LongestBudgetAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/LongestBudgetAlignment.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    \nnamespace eez::daily {\n\nstruct LongestBudgetAlignment {\n    std::size_t first=0,second=0,length=0;\n\
    \    std::uint64_t cost=0;\n};\n\n// score(i,j) is a pure integer nonnegative\
    \ comparison cost, without insertions or deletions.\ntemplate<class Score>\nLongestBudgetAlignment\
    \ longest_budget_alignment(\n    std::size_t n,std::size_t m,std::uint64_t budget,Score&&\
    \ score) {\n    using Z=std::size_t;\n    using U=std::uint64_t;\n    using Cost=std::remove_cvref_t<decltype(score(Z{},Z{}))>;\n\
    \    static_assert(std::integral<Cost> && std::numeric_limits<Cost>::digits<=64);\n\
    \    LongestBudgetAlignment best;\n    if (!n || !m) return best;\n    auto cost=[&](Z\
    \ i,Z j) {\n        const Cost w=score(i,j);\n        if constexpr (std::signed_integral<Cost>)\n\
    \            if (w<0) throw std::invalid_argument(\"negative aligned position\
    \ cost\");\n        return U(w);\n    };\n    auto diagonal=[&](Z a,Z b) {\n \
    \       const auto len=std::min(n-a,m-b);\n        U sum=0;\n        for (Z l=0,r=0;r<len;++r)\
    \ {\n            const auto w=cost(a+r,b+r);\n            if (w>budget) {sum=0;l=r+1;continue;}\n\
    \            while (sum>budget-w) {\n                sum-=cost(a+l,b+l);\n   \
    \             ++l;\n            }\n            sum+=w;\n            const auto\
    \ width=r-l+1;\n            if (width>best.length || (width==best.length &&\n\
    \                std::pair{a+l,b+l}<std::pair{best.first,best.second}))\n    \
    \            best={a+l,b+l,width,sum};\n        }\n    };\n    for (Z a=0;a<n;++a)\
    \ diagonal(a,0);\n    for (Z b=1;b<m;++b) diagonal(0,b);\n    return best;\n}\n\
    \ntemplate<class A,class B>\nLongestBudgetAlignment longest_mismatch_alignment(const\
    \ A& a,const B& b,std::uint64_t budget) {\n    return longest_budget_alignment(a.size(),b.size(),budget,[&](std::size_t\
    \ i,std::size_t j) {\n        return !(a[i]==b[j]);\n    });\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/LongestBudgetAlignment.hpp
  requiredBy:
  - tests/daily_longest_budget_alignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/LongestBudgetAlignment.hpp
layout: document
title: "\u4E0D\u4E00\u81F4\u8CBB\u7528\u304C\u4E0A\u9650\u4EE5\u5185\u306E\u6700\u9577\
  \u5BFE\u5FDC\u533A\u9593"
---

## 問題

2つの列と、各位置の組に対する非負の費用が与えられる。それぞれの列から同じ長さの連続区間を選び、順に対応させた費用の総和が上限以下となる最長の区間対を求める。

## API

- `longest_budget_alignment(n,m,budget,score)`：長さ $N,M$ と上限を渡す。 `score(i,j)` は位置の組の非負の標準整数（64ビットまで）を返す純粋な関数。同じ組を窓の追加・削除で再評価するので、毎回同じ費用が必要。挿入や削除は行わない。
- `longest_mismatch_alignment(a,b,budget)`：一致を費用0、不一致を費用1とする。列は `size()` と添字アクセスを備える。
- `first,second,length,cost` は各区間の開始位置、共通の長さと実際の費用。開始位置は0始まり。同じ長さなら費用では比較せず、開始位置の組の辞書順を使う。非空の候補がなければすべて0。
- 上限と費用は符号なし64ビットに収まること。個別の費用の負値は `std::invalid_argument`。追加前に窓の和を `budget - score` と比較するため、和が型の上限を超える場合も桁あふれさせず処理する。単独の費用が上限を超える位置では窓をリセットする。

~~~cpp
#include "daily/string/LongestBudgetAlignment.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const auto p=eez::daily::longest_mismatch_alignment("xabxy"sv,"qabzyu"sv,1);
    assert(p.first==1 && p.second==1 && p.length==4 && p.cost==1);
}
~~~

## 計算量

長さ $N,M$ とし、費用関数を定数時間とすると、時間 $O(NM)$、追加領域 $O(1)$。各対応位置のコールバック呼び出しは高々2回。空の列があれば呼び出しなしで定数時間。

開始位置の差が同じ対応を一つの対角線として、非負費用の窓を2本の添字で伸縮させる。
