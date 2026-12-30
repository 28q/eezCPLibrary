---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/parallel_swap_rounds.cpp
    title: tests/parallel_swap_rounds.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelSwapRounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelSwapRounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelSwapRounds.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelSwapRounds.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n// In a round\
    \ ANY pairs may be swapped, once per position. Pairs may cross.\nstruct ParallelSwapRounds\
    \ {\n    using S=std::size_t;\n    using Round=std::vector<std::pair<S,S>>;\n\
    \    std::vector<Round> rounds; // minimum number of rounds (0, 1 or 2)\n    S\
    \ swap_count() const {\n        S n=0;for(const auto& r:rounds)n+=r.size();return\
    \ n;\n    }\nprivate:\n    static ParallelSwapRounds factor(const std::vector<S>&\
    \ dest) {\n        Round first,second;\n        std::vector<char> seen(dest.size());\n\
    \        std::vector<S> c;\n        for(S i=0;i<dest.size();++i) if(!seen[i])\
    \ {\n            c.clear();\n            for(S j=i;!seen[j];j=dest[j]){seen[j]=true;c.push_back(j);}\n\
    \            const S m=c.size(); if(m<=1)continue;\n            // Cycle coordinates\
    \ t -> t+1 = (t -> 1-t) after (t -> -t).\n            for(S t=0;t<m;++t) {\n \
    \               const S a=t?m-t:0, b=t<=1?1-t:m-(t-1);\n                if(t<a)first.emplace_back(c[t],c[a]);\n\
    \                if(t<b)second.emplace_back(c[t],c[b]);\n            }\n     \
    \   }\n        ParallelSwapRounds out;\n        if(!first.empty())out.rounds.push_back(std::move(first));\n\
    \        if(!second.empty())out.rounds.push_back(std::move(second));\n       \
    \ return out;\n    }\npublic:\n    // q[j] = original ID of token that should\
    \ finish at position j.\n    static std::optional<ParallelSwapRounds> from_permutation(const\
    \ std::vector<S>& q) {\n        const S n=q.size();std::vector<S> dest(n,n);\n\
    \        for(S j=0;j<n;++j) {\n            if(q[j]>=n || dest[q[j]]!=n)return\
    \ std::nullopt;\n            dest[q[j]]=j;\n        }\n        return factor(dest);\n\
    \    }\n    // Equal values are interchangeable. Optimizes rounds, not the number\
    \ of\n    // individual swaps among all possible duplicate-occurrence matchings.\n\
    \    template<class Seq,class Compare=std::less<>>\n    static std::optional<ParallelSwapRounds>\
    \ solve(const Seq& p,const Seq& q,Compare cmp={}) {\n        const S n=p.size();\
    \ if(n!=q.size())return std::nullopt;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        std::vector<S> a,b,need;\n        for(const auto& x:p) {\n\
    \            auto [it,fresh]=id.try_emplace(x,id.size());\n            if(fresh)need.push_back(0);\n\
    \            a.push_back(it->second);++need[it->second];\n        }\n        for(const\
    \ auto& x:q) {\n            auto it=id.find(x);if(it==id.end() || !need[it->second])return\
    \ std::nullopt;\n            b.push_back(it->second);--need[it->second];\n   \
    \     }\n        S wrong=0;\n        std::map<std::pair<S,S>,std::vector<S>> waiting;\n\
    \        std::vector<S> dest(n,n);Round pairs;\n        for(S i=0;i<n;++i) {\n\
    \            if(a[i]==b[i]) {dest[i]=i;continue;}\n            ++wrong;\n    \
    \        auto it=waiting.find({b[i],a[i]});\n            if(it!=waiting.end()\
    \ && !it->second.empty()) {\n                const S j=it->second.back();it->second.pop_back();\n\
    \                dest[i]=j;dest[j]=i;pairs.emplace_back(i,j);\n            } else\
    \ waiting[{a[i],b[i]}].push_back(i);\n        }\n        if(!wrong)return ParallelSwapRounds{};\n\
    \        if(wrong%2==0 && pairs.size()==wrong/2) {\n            ParallelSwapRounds\
    \ out;out.rounds.push_back(std::move(pairs));return out;\n        }\n        //\
    \ Keep direct reciprocal matches; arbitrarily assign the other\n        // occurrences\
    \ to unused target slots that request the same value.\n        std::vector<std::vector<S>>\
    \ want(need.size());\n        for(S i=0;i<n;++i)if(dest[i]==n)want[b[i]].push_back(i);\n\
    \        for(S i=0;i<n;++i)if(dest[i]==n) {\n            auto& v=want[a[i]];dest[i]=v.back();v.pop_back();\n\
    \        }\n        return factor(dest);\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelSwapRounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelSwapRounds.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n// In a round\
    \ ANY pairs may be swapped, once per position. Pairs may cross.\nstruct ParallelSwapRounds\
    \ {\n    using S=std::size_t;\n    using Round=std::vector<std::pair<S,S>>;\n\
    \    std::vector<Round> rounds; // minimum number of rounds (0, 1 or 2)\n    S\
    \ swap_count() const {\n        S n=0;for(const auto& r:rounds)n+=r.size();return\
    \ n;\n    }\nprivate:\n    static ParallelSwapRounds factor(const std::vector<S>&\
    \ dest) {\n        Round first,second;\n        std::vector<char> seen(dest.size());\n\
    \        std::vector<S> c;\n        for(S i=0;i<dest.size();++i) if(!seen[i])\
    \ {\n            c.clear();\n            for(S j=i;!seen[j];j=dest[j]){seen[j]=true;c.push_back(j);}\n\
    \            const S m=c.size(); if(m<=1)continue;\n            // Cycle coordinates\
    \ t -> t+1 = (t -> 1-t) after (t -> -t).\n            for(S t=0;t<m;++t) {\n \
    \               const S a=t?m-t:0, b=t<=1?1-t:m-(t-1);\n                if(t<a)first.emplace_back(c[t],c[a]);\n\
    \                if(t<b)second.emplace_back(c[t],c[b]);\n            }\n     \
    \   }\n        ParallelSwapRounds out;\n        if(!first.empty())out.rounds.push_back(std::move(first));\n\
    \        if(!second.empty())out.rounds.push_back(std::move(second));\n       \
    \ return out;\n    }\npublic:\n    // q[j] = original ID of token that should\
    \ finish at position j.\n    static std::optional<ParallelSwapRounds> from_permutation(const\
    \ std::vector<S>& q) {\n        const S n=q.size();std::vector<S> dest(n,n);\n\
    \        for(S j=0;j<n;++j) {\n            if(q[j]>=n || dest[q[j]]!=n)return\
    \ std::nullopt;\n            dest[q[j]]=j;\n        }\n        return factor(dest);\n\
    \    }\n    // Equal values are interchangeable. Optimizes rounds, not the number\
    \ of\n    // individual swaps among all possible duplicate-occurrence matchings.\n\
    \    template<class Seq,class Compare=std::less<>>\n    static std::optional<ParallelSwapRounds>\
    \ solve(const Seq& p,const Seq& q,Compare cmp={}) {\n        const S n=p.size();\
    \ if(n!=q.size())return std::nullopt;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        std::vector<S> a,b,need;\n        for(const auto& x:p) {\n\
    \            auto [it,fresh]=id.try_emplace(x,id.size());\n            if(fresh)need.push_back(0);\n\
    \            a.push_back(it->second);++need[it->second];\n        }\n        for(const\
    \ auto& x:q) {\n            auto it=id.find(x);if(it==id.end() || !need[it->second])return\
    \ std::nullopt;\n            b.push_back(it->second);--need[it->second];\n   \
    \     }\n        S wrong=0;\n        std::map<std::pair<S,S>,std::vector<S>> waiting;\n\
    \        std::vector<S> dest(n,n);Round pairs;\n        for(S i=0;i<n;++i) {\n\
    \            if(a[i]==b[i]) {dest[i]=i;continue;}\n            ++wrong;\n    \
    \        auto it=waiting.find({b[i],a[i]});\n            if(it!=waiting.end()\
    \ && !it->second.empty()) {\n                const S j=it->second.back();it->second.pop_back();\n\
    \                dest[i]=j;dest[j]=i;pairs.emplace_back(i,j);\n            } else\
    \ waiting[{a[i],b[i]}].push_back(i);\n        }\n        if(!wrong)return ParallelSwapRounds{};\n\
    \        if(wrong%2==0 && pairs.size()==wrong/2) {\n            ParallelSwapRounds\
    \ out;out.rounds.push_back(std::move(pairs));return out;\n        }\n        //\
    \ Keep direct reciprocal matches; arbitrarily assign the other\n        // occurrences\
    \ to unused target slots that request the same value.\n        std::vector<std::vector<S>>\
    \ want(need.size());\n        for(S i=0;i<n;++i)if(dest[i]==n)want[b[i]].push_back(i);\n\
    \        for(S i=0;i<n;++i)if(dest[i]==n) {\n            auto& v=want[a[i]];dest[i]=v.back();v.pop_back();\n\
    \        }\n        return factor(dest);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelSwapRounds.hpp
  requiredBy:
  - tests/parallel_swap_rounds.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelSwapRounds.hpp
layout: document
title: "\u6DFB\u5B57\u306E\u91CD\u306A\u3089\u306A\u3044\u5BFE\u306E\u540C\u6642\u4EA4\
  \u63DB\u306B\u3088\u308B\u5217\u5909\u63DB\u306E\u6700\u5C0F\u56DE\u6570"
---

## 問題

列 $P,Q$ が与えられる。1回の操作で **添字を共有しない位置対** を任意個選び、その要素を同時に交換できる。どの2位置を組にしてもよく、数直線上で対を結んだ線が交差してもよい。$P$ を $Q$ にする最小操作回数と各操作で交換する位置対を求める。以下では各同時操作をラウンドとも呼ぶ。

たとえば $[0,0,1]\to[1,0,0]$ は位置 $0,2$ の 1 交換でよい。同じ値の出現を左から順に対応づけてしまうと、実際には不要な 3-cycle ができる。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelSwapRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using T = eez::daily::ParallelSwapRounds;
    std::vector<int> p{1,2,3,4}, q{2,3,4,1};
    auto w = T::solve(p,q).value();
    assert(w.rounds.size() == 2 && w.swap_count() == 3);
    for (const auto& round : w.rounds) {
        for (auto [i,j] : round) std::swap(p[i], p[j]);
    }
    assert(p == q);
}
~~~

## API・計算量

- `ParallelSwapRounds::from_permutation(q)`：目標位置 $j$ に元の添字 `q[j]` の要素を置く。`q` は $[0,N)$ の順列を表す `vector<size_t>`。不正な順列なら `nullopt`。$O(N)$ 時間。
- `ParallelSwapRounds::solve(p,q[,cmp])`：値に重複を許す。コピー可能な値を厳密弱順序 `cmp` で比較する。長さ・多重集合が一致しなければ `nullopt`。比較を定数時間として $O(N\log N)$ 時間。
- `w.rounds`：実行する順に並んだ 0～2 個のラウンド。各ラウンドは 0 始まりの位置対のリスト。同じラウンドの対は独立なので、順に処理しても同時実行と同じ結果になる。
- `w.swap_count()`：返した手順中の個別交換数。**最小化する対象はラウンド数**。値が相異なる場合は個別交換数も最小だが、重複する一般の場合には後者を保証しない。空間はいずれも $O(N)$。

交換可能な辺や 1 ラウンドの交換回数に別の上限がある場合には使えない。

## 根拠

- 既に一致なら 0 ラウンド。
- 1 ラウンドでは不一致の位置は全てちょうど 1 回交換される。現在値 $x$・目標値 $y$ の位置は、現在値 $y$・目標値 $x$ の位置と組になる必要がある。従って、各型 $x\to y$ と逆型 $y\to x$ の個数が一致することが必要十分。重複もこの段階で正しく扱える。
- 多重集合が一致するなら常に 2 ラウンド以内でよい。元の各出現を同じ値が必要な目標位置に割り当て、置換に分解する。ある長さ $m$ のサイクルで要素 $t$ が $t+1\pmod m$ に移るように座標を取る。第 1 回で $t\mapsto-t$、第 2 回で $t\mapsto1-t$ とすれば、その合成は $t\mapsto t+1$。どちらも自分自身を除く部分は**添字の重ならない swap** の集まりである。異なるサイクルは同時に処理できる。
- 1 ラウンドでは不可能と既に分かっていれば、この 2 ラウンドが最適。相異なる値の場合、長さ $m$ の 2 つの反射に使う個別交換は合計 $m-1$ 回で、サイクル数から得られる通常の swap 回数の下界にも一致する。

## 検証

小さな 3 値列で、各ラウンドの全てのマッチングを列挙する独立 BFS と照合する。各手順で添字が重ならないことと最終列を確認。相異なる場合は、1 回に 1 組だけ交換する別の BFS にも照合し、個別交換数の最適性を検査する。20 万要素についても長い単一サイクル・多数の重複の両方で検証する。
