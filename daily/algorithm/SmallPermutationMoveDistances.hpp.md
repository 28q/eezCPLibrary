---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_03.cpp
    title: tests/sequence_perm2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SmallPermutationMoveDistances.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallPermutationMoveDistances.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SmallPermutationMoveDistances.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallPermutationMoveDistances.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallPermutationMoveDistances.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <optional>\n#include <queue>\n#include <unordered_map>\n\
    #include <vector>\n\nnamespace eez::daily::arrangement {\nnamespace small_move_detail\
    \ {\nusing Code=std::uint64_t;\ninline Code encode(const std::vector<int>& p)\
    \ {\n    detail::permutation(p);int n=int(p.size());\n    if(n>9)throw std::length_error(\"\
    exact small permutation move distance N>9\");\n    Code out=0;for(int i=0;i<n;++i)out|=Code(p[i])<<(4*i);return\
    \ out;\n}\ninline Code exchange(Code x,int i,int j) {\n    Code d=((x>>(4*i))^(x>>(4*j)))&15;\n\
    \    return x^(d<<(4*i))^(d<<(4*j));\n}\nstruct Parent {Code prev;unsigned move;};\n\
    inline std::vector<unsigned> path(Code from,Code to,const std::unordered_map<Code,Parent>&\
    \ parents) {\n    std::vector<unsigned> moves;\n    for(;from!=to;to=parents.at(to).prev)moves.push_back(parents.at(to).move);\n\
    \    std::reverse(moves.begin(),moves.end());return moves;\n}\n} // namespace\
    \ small_move_detail\n\nstruct WeightedBoundarySwapPlan {std::uint64_t cost;std::vector<int>\
    \ swaps;};\n// Adjacent exchange of i,i+1 costs price[i], independent of the current\
    \ labels.\ninline WeightedBoundarySwapPlan weighted_boundary_adjacent_swap_distance(const\
    \ std::vector<int>& a,\n        const std::vector<int>& b,const std::vector<std::uint32_t>&\
    \ price) {\n    using namespace small_move_detail;\n    if(a.size()!=b.size()||price.size()!=(a.empty()?0:a.size()-1))throw\
    \ std::invalid_argument(\"boundary cost shape\");\n    Code s=encode(a),t=encode(b);int\
    \ n=int(a.size());\n    using Pair=std::pair<Code,Code>;std::priority_queue<Pair,std::vector<Pair>,std::greater<Pair>>\
    \ q;\n    std::unordered_map<Code,Code> dist;std::unordered_map<Code,Parent> parent;\n\
    \    q.emplace(0,s);dist[s]=0;\n    while(!q.empty()) {\n        auto [d,x]=q.top();q.pop();if(d!=dist.at(x))continue;if(x==t){auto\
    \ moves=path(s,t,parent);return {d,std::vector<int>(moves.begin(),moves.end())};}\n\
    \        for(int i=0;i<n-1;++i){\n            Code y=exchange(x,i,i+1),nd=d+price[i];auto\
    \ it=dist.find(y);\n            if(it==dist.end()||nd<it->second){dist[y]=nd;parent[y]={x,unsigned(i)};q.emplace(nd,y);}\n\
    \        }\n    }\n    throw std::logic_error(\"adjacent exchanges are connected\"\
    );\n}\n\n// Each round swaps any nonempty set of vertex-disjoint ADJACENT pairs.\n\
    inline std::vector<std::vector<int>> minimum_parallel_adjacent_swap_rounds(const\
    \ std::vector<int>& a,\n        const std::vector<int>& b) {\n    using namespace\
    \ small_move_detail;\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    parallel round shape\");\n    Code s=encode(a),t=encode(b);int n=int(a.size());\n\
    \    if(s==t)return {};\n    std::vector<unsigned> matchings;\n    for(unsigned\
    \ m=1;m<(1U<<(n-1));++m)if(!(m&(m<<1)))matchings.push_back(m);\n    std::unordered_map<Code,Parent>\
    \ parent;std::vector<Code> q{s};parent[s]={s,0};\n    for(std::size_t h=0;h<q.size();++h)\
    \ {\n        Code x=q[h];if(x==t)break;\n        for(unsigned m:matchings){Code\
    \ y=x;for(int i=0;i<n-1;++i)if(m&(1U<<i))y=exchange(y,i,i+1);\n            if(parent.try_emplace(y,Parent{x,m}).second)q.push_back(y);\n\
    \        }\n    }\n    auto masks=path(s,t,parent);std::vector<std::vector<int>>\
    \ ans;\n    for(unsigned m:masks){std::vector<int> round;for(int i=0;i<n-1;++i)if(m&(1U<<i))round.push_back(i);ans.push_back(std::move(round));}\n\
    \    return ans;\n}\n\n// Each reversal must have exactly K consecutive positions.\
    \ Return shortest plan,\n// or nullopt when the fixed operation cannot reach the\
    \ target.\ninline std::optional<std::vector<int>> minimum_fixed_width_reversals(const\
    \ std::vector<int>& a,\n        const std::vector<int>& b,int k) {\n    using\
    \ namespace small_move_detail;\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    fixed reversal shape\");\n    Code s=encode(a),t=encode(b);int n=int(a.size());\n\
    \    if(k<1||k>n)throw std::invalid_argument(\"fixed reversal width\");\n    if(s==t)return\
    \ std::vector<int>{};\n    std::unordered_map<Code,Parent> parent;std::vector<Code>\
    \ q{s};parent[s]={s,0};\n    for(std::size_t h=0;h<q.size();++h) {\n        Code\
    \ x=q[h];if(x==t){auto moves=path(s,t,parent);return std::vector<int>(moves.begin(),moves.end());}\n\
    \        for(int l=0;l+k<=n;++l){Code y=x;for(int i=0;i<k/2;++i)y=exchange(y,l+i,l+k-1-i);\n\
    \            if(parent.try_emplace(y,Parent{x,unsigned(l)}).second)q.push_back(y);\n\
    \        }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/SmallPermutationMoveDistances.hpp
  requiredBy:
  - tests/sequence_perm2_03.cpp
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SmallPermutationMoveDistances.hpp
layout: document
title: "\u5C0F\u898F\u6A21\u9806\u5217\u306E\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\
  \u533A\u9593\u53CD\u8EE2\u306E\u6700\u77ED\u624B\u9806"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/SmallPermutationMoveDistances.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = weighted_boundary_adjacent_swap_distance({1,0,2},{0,1,2},{7,1});
    assert(p.cost==7);
    assert(minimum_parallel_adjacent_swap_rounds({1,0,3,2},{0,1,2,3}).size()==1);
    assert(minimum_fixed_width_reversals({2,1,0},{0,1,2},3)->size()==1);
}
~~~

<a id="weighted-boundary-adjacent-swap-distance"></a>

## 添字境界ごとの費用付き最小隣接交換費用

2小置換 A,B と各隣接境界の非負費用が与えられる。境界 i の隣接交換のたびに費用 price[i] を払うとき、A から B への最小費用を求める。

`weighted_boundary_adjacent_swap_distance(a,b,price)`：最小64ビット cost と隣接交換左端列 swaps。N≤9。料金は32ビット非負。

各置換を4ビットずつのラベル列で符号化する。隣接2位置交換を価格付きの専用辺とし、Dijkstra法で最小費用を確定する。ゼロ費用も可。時間 $O(N!\,N\log(N!))$、空間 $O(N!\,N)$（優先キューを含む最悪上界）。小さい N 専用で、大きい一般例に対し多項式時間を約束しない。

<a id="minimum-path-parallel-swap-rounds"></a>

## 添字の重ならない隣接対の同時交換による小規模置換変換の最小回数

長さ N≤9 の2置換 A,B に対し、1回の操作で位置を共有しない複数の隣接対を同時に交換できる。A を B にする最小操作回数と手順を求める。

`minimum_parallel_adjacent_swap_rounds(a,b)`：各ラウンドの隣接交換左端集合列。N≤9。

各ラウンドの合法な辺集合は隣接ビットが同時に立たないビットマスクで表せる。全合法集合による交換後の置換を1手の遷移とするBFSで最短ラウンドを確定し、親のマスクを逆に辿る。任意位置の同時交換ではなく、隣接のみ。合法集合数 $F$ に対し時間 $O(N!FN)$、空間 $O(N!+F)$。小さい N の厳密解専用。

<a id="minimum-fixed-width-reversal-schedule"></a>

## 固定長区間の反転だけで置換を一致させる最小回数

2小置換 A,B と固定長 K が与えられる。毎回ちょうど K 項の連続区間を反転する操作に限り、A を B に一致させる最短手順を求める。

`minimum_fixed_width_reversals(a,b,k)`：反転区間左端列、または到達不能の nullopt。1≤K≤N≤9。

固定長の区間を一つだけ反転する遷移を列挙してBFSを行う。他の長さの反転は使用しない。到達時は親から最短手順を復元し、全到達置換を調べても目標がなければ不可。時間 $O(N!(N-K+1)K)$、空間 $O(N!)$。小さい N の厳密解専用。
