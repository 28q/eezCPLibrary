---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_13.cpp
    title: tests/sequence_perm2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_13_samples.cpp
    title: tests/sequence_perm2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRoundAndWeightedTransforms.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationRoundAndWeightedTransforms.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRoundAndWeightedTransforms.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRoundAndWeightedTransforms.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\nnamespace\
    \ eez::daily::arrangement {\nstruct AdjacentRoundVariationPlan {std::int64_t cost{};std::vector<Swap>\
    \ swaps;};\ninline AdjacentRoundVariationPlan minimize_variation_one_adjacent_round(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());if(!n)return {};\n\
    \    constexpr std::int64_t inf=std::numeric_limits<std::int64_t>::max()/2;\n\
    \    auto dist=[](int x,int y){return std::llabs(std::int64_t(x)-y);};\n    std::vector<std::array<std::int64_t,2>>\
    \ dp(n+1,{inf,inf});std::vector<std::array<int,2>> prv(n+1,{-1,-1});\n    dp[0][0]=0;\n\
    \    for(int i=0;i<n;++i)for(int s=0;s<2;++s){\n        if(dp[i][s]==inf)continue;\n\
    \        for(int t=0;t<2;++t){int e=i+t+1;if(e>n)continue;\n            auto v=dp[i][s]+(i?dist(a[i-s-1],a[i+t]):0)+(t?dist(a[i],a[i+1]):0);\n\
    \            if(v<dp[e][t]){dp[e][t]=v;prv[e][t]=s;}\n        }\n    }\n    int\
    \ s=dp[n][1]<dp[n][0];AdjacentRoundVariationPlan r{dp[n][s],{}};\n    for(int\
    \ i=n;i>0;){if(s)r.swaps.emplace_back(i-2,i-1);int prev=prv[i][s];i-=s+1;s=prev;}\n\
    \    std::reverse(r.swaps.begin(),r.swaps.end());return r;\n}\ninline bool permutation_can_generate_by_bilateral_neighbor_copy(const\
    \ std::vector<int>& p,const std::vector<int>& a) {\n    detail::permutation(p);int\
    \ n=detail::size(p.size());if(a.size()!=p.size())return false;\n    std::vector<int>\
    \ pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;\n    int last=-1,value=-1;for(int x:a){if(x<0||x>=n)return\
    \ false;if(x==value)continue;if(pos[x]<=last)return false;last=pos[x];value=x;}return\
    \ true;\n}\nstruct MaximalSortWindowCompletion {Interval window;std::vector<int>\
    \ permutation;};\ninline MaximalSortWindowCompletion maximize_sort_window_by_completion(std::vector<int>\
    \ p) {\n    int n=detail::size(p.size());std::vector<unsigned char> used(n);std::vector<int>\
    \ missing,slots,fixed;\n    for(int i=0;i<n;++i){int x=p[i];if(x==-1)slots.push_back(i);\n\
    \        else{if(x<0||x>=n||used[x])throw std::invalid_argument(\"invalid partial\
    \ permutation\");used[x]=1;}}\n    for(int x=0;x<n;++x)if(!used[x])missing.push_back(x);\n\
    \    for(int i=0;i<int(slots.size());++i){p[slots[i]]=missing[i];if(slots[i]==missing[i])fixed.push_back(slots[i]);}\n\
    \    if(fixed.size()>=2){int v=p[fixed[0]];for(int j=1;j<int(fixed.size());++j)p[fixed[j-1]]=p[fixed[j]];p[fixed.back()]=v;}\n\
    \    else if(fixed.size()==1&&slots.size()>1){int j=slots[0]==fixed[0]?slots[1]:slots[0];std::swap(p[j],p[fixed[0]]);}\n\
    \    int l=0,r=n;while(l<n&&p[l]==l)++l;while(r>l&&p[r-1]==r-1)--r;\n    return\
    \ {{l,r},std::move(p)};\n}\nstruct DescendingStalinPreparation {std::vector<int>\
    \ deleted;int first_retained=-1;};\ninline DescendingStalinPreparation minimum_deletion_before_descending_stalin(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());if(!n)return {};\n\
    \    auto all=a;std::sort(all.begin(),all.end());all.erase(std::unique(all.begin(),all.end()),all.end());\n\
    \    eez::daily::FenwickTree<int> f(all.size());int best=n,first=0;\n    for(int\
    \ i=n-1;i>=0;--i){int x=int(std::lower_bound(all.begin(),all.end(),a[i])-all.begin());\n\
    \        int cost=i+f.sum(x+1,all.size());if(cost<=best){best=cost;first=i;}f.add(x,1);}\n\
    \    DescendingStalinPreparation r;r.first_retained=first;for(int i=0;i<n;++i)if(i<first||a[i]>a[first])r.deleted.push_back(i);return\
    \ r;\n}\ninline std::optional<int> queue_front_reinsert_sort_rounds(const std::vector<int>&\
    \ a) {\n    if(a.empty())return 0;\n    auto it=std::min_element(a.begin(),a.end());\n\
    \    if(!std::is_sorted(it,a.end()))return std::nullopt;\n    return int(it-a.begin());\n\
    }\nstruct CoupledInversionOrderPlan {std::uint64_t inversions{};std::vector<int>\
    \ source_order;};\ninline CoupledInversionOrderPlan minimize_total_inversions_of_two_permutations(const\
    \ std::vector<int>& a,const std::vector<int>& b) {\n    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"size mismatch\");\n    int n=detail::size(a.size());CoupledInversionOrderPlan\
    \ r;r.source_order.resize(n);\n    for(int i=0;i<n;++i)r.source_order[a[i]]=i;\n\
    \    eez::daily::FenwickTree<int> f(n);int j=0;for(int i:r.source_order){r.inversions+=std::uint64_t(j-f.prefix_sum(b[i]+1));f.add(b[i],1);++j;}return\
    \ r;\n}\ninline std::vector<std::vector<int>> batched_sorted_move_to_end_plan(const\
    \ std::vector<int>& p,int k) {\n    detail::permutation(p);int n=detail::size(p.size());if(k<=0||k>n)throw\
    \ std::invalid_argument(\"invalid batch width\");\n    int t=0;for(int x:p)if(x==t)++t;\n\
    \    int rounds=(n-t+k-1)/k;std::vector<std::vector<int>> r;if(!rounds)return\
    \ r;\n    if(std::int64_t(rounds)*k<=n){\n        for(int l=n-rounds*k;l<n;l+=k){std::vector<int>\
    \ block(k);std::iota(block.begin(),block.end(),l);r.push_back(std::move(block));}\n\
    \    }else{\n        int rem=n-(rounds-1)*k;std::vector<int> first;for(int x=0;x<rem;++x)first.push_back(x);\n\
    \        for(int x=n-(k-rem);x<n;++x)first.push_back(x);\n        r.push_back(std::move(first));\n\
    \        for(int l=rem;l<n;l+=k){std::vector<int> block(k);std::iota(block.begin(),block.end(),l);r.push_back(std::move(block));}\n\
    \    }return r;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
  requiredBy:
  - tests/sequence_perm2_13.cpp
  - tests/sequence_perm2_13_samples.cpp
  timestamp: '2026-12-28 18:10:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
layout: document
title: "\u540C\u6642\u96A3\u63A5\u4EA4\u63DB\u30FB\u96A3\u63A5\u30B3\u30D4\u30FC\u30FB\
  \u91CD\u307F\u4ED8\u304D\u6574\u5217"
---

名前空間 `eez::daily::arrangement`。添字・通常の置換は $0$ 始まり。算術述語 API では明記された値開始番号に従う。区間は半開区間。操作規則を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRoundAndWeightedTransforms.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimize_variation_one_adjacent_round({1,4,2}).cost==3);
    assert(permutation_can_generate_by_bilateral_neighbor_copy({0,1,2},{0,1,1}));
    assert(queue_front_reinsert_sort_rounds({3,1,2})==1);
}
~~~

<a id="minimum-variation-under-one-adjacent-swap-round"></a>

## 一斉隣接交換1回後の隣接絶対差和最小

整数列Aの隣接要素を、添字が重複しないように何組か選び一斉に交換する。操作後の隣接絶対差和を最小化する。

`minimize_variation_one_adjacent_round(a)`：最小値 `cost` と交換対列 `swaps`。

各要素は単独または隣接対のタイルを形成する。接頭部の最後のタイル幅を1または2として区間DPすると、次タイルとの境界および内部の差を一意に加えられる。直前状態で交換列を復元する。時間・空間 $O(N)$。 [CF 2303 C](https://codeforces.com/problemset/problem/2303/C)。

<a id="permutation-target-reachable-by-bilateral-neighbor-copy"></a>

## 隣接要素の相互コピーだけで順列から目標整数列への到達判定

置換Pと同長の整数列Aが与えられる。隣接する2要素のどちらかを他方へ上書きする操作を繰り返し、PをAにできるか判定する。

`permutation_can_generate_by_bilateral_neighbor_copy(p,a)`：可否。目標値は $0,\ldots,N-1$。重複可。

初期値は全て相異なるため、各値は常に一つの連続runに現れ、runの相対順は保たれる。消滅した値は復活しない。逆に不要runを隣へコピーして消し、残った隣接run境界を動かせば長さを任意の正の組へ調整できる。よって目標runラベルを縮約したものがPの部分列であることが必要十分。時間・空間 $O(N)$。 [CF 2197 B](https://codeforces.com/problemset/problem/2197/B)。

<a id="maximize-sort-window-length-by-partial-permutation-completion"></a>

## 一部分未知の置換を補い最短整列区間長を最大化

一部の位置が未知の置換Pを補完する。補完後、連続区間一つを昇順にソートするだけで全体を昇順化できる最短区間の長さを最大にする補完を求める。

`maximize_sort_window_by_completion(p)`：最適補完と最短整列区間 `window`。未知値は−1、既知値は重複不可。

非固定点すべてを含む最小連続区間が必要最短幅。未指定位置が2個以上なら任意に未使用値を割り当て、固定された箇所が複数ならその値を巡回交換、1個だけなら他の未指定位置と交換すれば全未指定位置を非固定にできる。1個だけの未指定は強制。時間・空間 $O(N)$。 [CF 2144 B](https://codeforces.com/problemset/problem/2144/B)。

<a id="minimum-deletion-before-descending-stalin-interval-sort"></a>

## 部分区間Stalinソートで降順化する事前最少削除

整数列から最少個の要素を先に削除する。以降は任意区間を左から見て、直前の残存値より小さい値を削除するStalinソートを反復し、全体を非増加列にしたい。

`minimum_deletion_before_descending_stalin(a)`：事前に削除する元添字列と最初の残存位置。空列可。

先頭はStalin操作で消せず、全体最大値も消せない。従って事前削除後の先頭が全体最大であることが必要。十分性は全体に1回適用すると先頭と同値の要素しか残らないことから従う。先頭候補iごとの費用はi＋右側の $A_j>A_i$ の個数。座標圧縮とFenwick木で右から判定。時間 $O(N\log N)$、空間 $O(N)$。 [CF 2027 B](https://codeforces.com/problemset/problem/2027/B)。

<a id="minimum-total-inversions-by-coupled-position-reordering"></a>

## 2置換の同時位置並べ替えで転倒数総和最小

2置換A,Bに対し、両列の同じ位置対を同時に任意回交換できる。2列の転倒数の和を最小にする共通位置順を求める。

`minimize_total_inversions_of_two_permutations(a,b)`：最小値 `inversions` と元位置の読む順 `source_order`。

任意の要素対についてA,Bの大小が逆なら必ず片側で1転倒、同方向なら両方で0転倒を達成可能。Aだけを昇順にする共通順序で全対の下界が同時に達成される。Bの転倒数はFenwick木で数える。時間 $O(N\log N)$、空間 $O(N)$。 [CF 1918 B](https://codeforces.com/problemset/problem/1918/B)。

<a id="queue-front-reinsert-by-backward-comparisons-sort"></a>

## 先頭要素を末尾に移して逆向き隣接交換する整列回数

整数列の先頭を末尾へ移し、その要素が直前の値以下である限り左へ隣接交換する操作を反復する。全体が非減少となるまでの最少回数を求める。

`queue_front_reinsert_sort_rounds(a)`：最少回数または nullopt（到達不能）。

最初の全体最小値の位置iに注目。前の要素は真に大きいため移送後にこの最小値を追い越せず、元の後続列の相対順も変わらない。i回で先頭に最小値が来ると操作は無変化。元の最小値以降の列が非減少なら、移送要素は整列済み部分へ挿入されi回で達成。そうでなければ不能。時間 $O(N)$、追加空間 $O(1)$。 [CF 1899 E](https://codeforces.com/problemset/problem/1899/E)。

<a id="minimum-batched-sorted-subsequence-move-to-end"></a>

## 固定K要素を抜き昇順末尾追加する最少整列回数

置換の任意のK個を抜き取り、そのK個を昇順にして列末尾へ追加する。恒等置換になるまでの最少操作列を求める。

`batched_sorted_move_to_end_plan(p,k)`：各操作で抜く値の昇順列。値は0始まり。出力配列数が最少手数。

操作されない要素は先頭に残り、元置換で1,…,tの順が保たれる最大tを越せないので下界は $\lceil(N-t)/K\rceil$。扱える個数がN以下なら残存接頭部より後ろの連続値をK個ずつ昇順に移送。Nを越す場合は最初の移送で低い余り集合に後で再移送する最大値側から補助値を加え、その後はK個ずつ。総出力長は高々2N。時間・空間 $O(N)$。 [CF 1768 B](https://codeforces.com/problemset/problem/1768/B)。
