---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/SingleElementRelocation.hpp
    title: "1 \u8981\u7D20\u3092\u4EFB\u610F\u306E\u4F4D\u7F6E\u3078\u518D\u633F\u5165\
      \u3059\u308B\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: tests/daily_sequence.cpp
    title: tests/daily_sequence.cpp
  - icon: ':warning:'
    path: tests/daily_sequence_judge_samples.cpp
    title: tests/daily_sequence_judge_samples.cpp
  - icon: ':warning:'
    path: tests/single_element_relocation.cpp
    title: tests/single_element_relocation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestCommonSubsequence.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestCommonSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nnamespace lcs_detail {\nusing Indices\
    \ = std::vector<std::pair<std::size_t,std::size_t>>;\n// Prefix lengths against\
    \ the shorter sequence; backward scans compute suffixes.\ntemplate<class Match>\n\
    std::vector<std::size_t> row(std::size_t l, std::size_t r, std::size_t p, std::size_t\
    \ q,\n                             bool backward, Match& match) {\n    std::vector<std::size_t>\
    \ d(q-p+1);\n    for (std::size_t i=0; i<r-l; ++i) {\n        std::size_t diag=0;\n\
    \        for (std::size_t j=0; j<q-p; ++j) {\n            auto old=d[j+1];\n \
    \           d[j+1] = match(backward?r-1-i:l+i, backward?q-1-j:p+j) ? diag+1 :\
    \ std::max(d[j],old);\n            diag=old;\n        }\n    }\n    return d;\n\
    }\ntemplate<class Match>\nIndices witness(std::size_t n, std::size_t m, Match\
    \ match, bool swap_axes) {\n    Indices out;\n    auto add=[&](auto i, auto j){\
    \ if (swap_axes) out.emplace_back(j,i); else out.emplace_back(i,j); };\n    auto\
    \ rec=[&](auto&& self, std::size_t l, std::size_t r, std::size_t p, std::size_t\
    \ q)->void {\n        if (l==r || p==q) return;\n        if (r-l==1) { for (auto\
    \ j=p;j<q;++j) if (match(l,j)) { add(l,j); break; } return; }\n        if (q-p==1)\
    \ { for (auto i=l;i<r;++i) if (match(i,p)) { add(i,p); break; } return; }\n  \
    \      const auto mid=l+(r-l)/2;\n        std::size_t split=0;\n        {\n  \
    \          auto left=row(l,mid,p,q,false,match), right=row(mid,r,p,q,true,match);\n\
    \            for (std::size_t j=1;j<=q-p;++j)\n                if (left[j]+right[q-p-j]\
    \ > left[split]+right[q-p-split]) split=j;\n        }\n        self(self,l,mid,p,p+split);\
    \ self(self,mid,r,p+split,q);\n    };\n    rec(rec,0,n,0,m);\n    return out;\n\
    }\n} // namespace lcs_detail\n\ntemplate<class A, class B, class Eq=std::equal_to<>>\n\
    std::size_t lcs_length(const A& a, const B& b, Eq eq={}) {\n    const std::size_t\
    \ n=a.size(), m=b.size();\n    if (n==0 || m==0) return 0;\n    bool swap_axes=n<m;\n\
    \    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n\
    \    return lcs_detail::row(0,std::max(n,m),0,std::min(n,m),false,match).back();\n\
    }\ntemplate<class A, class B, class Eq=std::equal_to<>>\nstd::vector<std::pair<std::size_t,std::size_t>>\
    \ lcs_indices(const A& a, const B& b, Eq eq={}) {\n    const std::size_t n=a.size(),\
    \ m=b.size();\n    bool swap_axes=n<m;\n    auto match=[&](auto i,auto j){return\
    \ swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n    return lcs_detail::witness(std::max(n,m),std::min(n,m),match,swap_axes);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestCommonSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nnamespace lcs_detail {\nusing Indices\
    \ = std::vector<std::pair<std::size_t,std::size_t>>;\n// Prefix lengths against\
    \ the shorter sequence; backward scans compute suffixes.\ntemplate<class Match>\n\
    std::vector<std::size_t> row(std::size_t l, std::size_t r, std::size_t p, std::size_t\
    \ q,\n                             bool backward, Match& match) {\n    std::vector<std::size_t>\
    \ d(q-p+1);\n    for (std::size_t i=0; i<r-l; ++i) {\n        std::size_t diag=0;\n\
    \        for (std::size_t j=0; j<q-p; ++j) {\n            auto old=d[j+1];\n \
    \           d[j+1] = match(backward?r-1-i:l+i, backward?q-1-j:p+j) ? diag+1 :\
    \ std::max(d[j],old);\n            diag=old;\n        }\n    }\n    return d;\n\
    }\ntemplate<class Match>\nIndices witness(std::size_t n, std::size_t m, Match\
    \ match, bool swap_axes) {\n    Indices out;\n    auto add=[&](auto i, auto j){\
    \ if (swap_axes) out.emplace_back(j,i); else out.emplace_back(i,j); };\n    auto\
    \ rec=[&](auto&& self, std::size_t l, std::size_t r, std::size_t p, std::size_t\
    \ q)->void {\n        if (l==r || p==q) return;\n        if (r-l==1) { for (auto\
    \ j=p;j<q;++j) if (match(l,j)) { add(l,j); break; } return; }\n        if (q-p==1)\
    \ { for (auto i=l;i<r;++i) if (match(i,p)) { add(i,p); break; } return; }\n  \
    \      const auto mid=l+(r-l)/2;\n        std::size_t split=0;\n        {\n  \
    \          auto left=row(l,mid,p,q,false,match), right=row(mid,r,p,q,true,match);\n\
    \            for (std::size_t j=1;j<=q-p;++j)\n                if (left[j]+right[q-p-j]\
    \ > left[split]+right[q-p-split]) split=j;\n        }\n        self(self,l,mid,p,p+split);\
    \ self(self,mid,r,p+split,q);\n    };\n    rec(rec,0,n,0,m);\n    return out;\n\
    }\n} // namespace lcs_detail\n\ntemplate<class A, class B, class Eq=std::equal_to<>>\n\
    std::size_t lcs_length(const A& a, const B& b, Eq eq={}) {\n    const std::size_t\
    \ n=a.size(), m=b.size();\n    if (n==0 || m==0) return 0;\n    bool swap_axes=n<m;\n\
    \    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n\
    \    return lcs_detail::row(0,std::max(n,m),0,std::min(n,m),false,match).back();\n\
    }\ntemplate<class A, class B, class Eq=std::equal_to<>>\nstd::vector<std::pair<std::size_t,std::size_t>>\
    \ lcs_indices(const A& a, const B& b, Eq eq={}) {\n    const std::size_t n=a.size(),\
    \ m=b.size();\n    bool swap_axes=n<m;\n    auto match=[&](auto i,auto j){return\
    \ swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n    return lcs_detail::witness(std::max(n,m),std::min(n,m),match,swap_axes);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestCommonSubsequence.hpp
  requiredBy:
  - tests/daily_sequence_judge_samples.cpp
  - tests/single_element_relocation.cpp
  - tests/daily_sequence.cpp
  - daily/algorithm/SingleElementRelocation.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestCommonSubsequence.hpp
layout: document
title: "\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\uFF08LCS\uFF09\u306E\u9577\u3055\
  \u3068\u5FA9\u5143"
---

二つの列に対して、両方から順序を保って取り出せる最長の部分列の長さと、その添字の対応を求める。

## API

名前空間は `eez::daily`。

- `lcs_length(a,b,eq={})`：最長共通部分列の長さ。連続部分文字列ではなく、途中を飛ばしてよい。
- `lcs_indices(a,b,eq={})`：対応する $0$ 始まりの添字対 $(i,j)$ の列。両軸で狭義増加し、各対で `eq(a[i],b[j])` が真になる。最適解が複数なら一つ。共通要素がなければ空。
- 列・要素の型は同一でなくてかまいません。`eq` は `eq(a[i],b[j])` の順で呼び、軸を入れ替えても引数の順は変えません。各添字対で合うかどうかを一貫して判定できればよく、対称な等値関数である必要はありません。
  長さの取得、添字アクセス、照合は定数時間とします。

~~~cpp
#include "daily/algorithm/LongestCommonSubsequence.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::string a="AXBC", b="ABC";
    auto pairs=lcs_indices(a,b);
    assert(lcs_length(a,b)==3);
    std::string s;
    for(auto [i,j]:pairs) { assert(a[i]==b[j]); s+=a[i]; }
    assert(s=="ABC");
}
~~~

## 計算量

長さのみは短い列に沿って DP を 1 行ずつ更新する。復元は長い列を二分し、前向きと後ろ向きの DP から短い列の分割点を決める（Hirschberg 法）。前後の行を破棄してから再帰する。

どちらも時間 $O(NM)$（空列は定数時間）。$K=\min(N,M)$、$H=\max(N,M)$ とすると、長さのみの作業領域は $O(K)$。復元は作業領域 $O(K+\log H)$ と、長さ $L$ の出力 $O(L)$（空列の作業領域は定数）。

## 検証

短い 3 値列の全組と乱数列を含む 16,341 組で、長さを独立な二次元 DP と照合し、復元された添字の一致・順序を確認した。異なる型どうしの照合関数も両方向の軸選択で検証した。
