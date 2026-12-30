---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_07.cpp
    title: tests/sequence_perm2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_07_samples.cpp
    title: tests/sequence_perm2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationEndpointObjectives.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationEndpointObjectives.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationEndpointObjectives.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationEndpointObjectives.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationEndpointObjectives.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n\nnamespace eez::daily::arrangement {\nstruct NegatingSwapMaxSumResult {std::int64_t\
    \ sum;std::vector<std::int64_t> values;};\n// Adjacent x,y -> -y,-x. Reachable\
    \ arrangement maximizing sum.\ninline NegatingSwapMaxSumResult maximum_sum_negating_neighbor_swaps(const\
    \ std::vector<int>& a){\n    using I=std::int64_t;int n=detail::size(a.size());std::vector<I>\
    \ b(n);for(int i=0;i<n;++i)b[i]=(i&1)?-I(a[i]):I(a[i]);\n    std::sort(b.begin(),b.end());NegatingSwapMaxSumResult\
    \ out{0,std::vector<I>(n)};int low=0,high=n-1;\n    for(int i=0;i<n;++i){out.values[i]=(i&1)?-b[low++]:b[high--];out.sum+=out.values[i];}\n\
    \    return out;\n}\n\n// Remove arbitrary two distinct labels, move smaller to\
    \ front and larger to\n// back. Return minimum number of moves and the label pairs.\n\
    inline std::vector<Swap> minimum_pair_to_ends_sort_plan(const std::vector<int>&\
    \ p){\n    detail::permutation(p);int n=int(p.size());if(n<2)return {};\n    auto\
    \ pos=move_detail::inverse(p);int k=n/2;\n    int l=(n-1)/2,r=n/2;\n    if(pos[l]<pos[r]||l==r){k=l;while(l>0&&pos[l-1]<pos[l]&&pos[r]<pos[r+1]){--l;++r;--k;}}\n\
    \    std::vector<Swap> out;for(int i=k-1;i>=0;--i)out.emplace_back(i,n-1-i);return\
    \ out;\n}\n\nstruct PairSwapL1Result{std::uint64_t cost;std::optional<Swap> exchange;};\n\
    // One optional arbitrary swap in b, minimize sum_i |a[i]-b[i]|.\ninline PairSwapL1Result\
    \ minimum_l1_after_one_b_swap(const std::vector<int>& a,const std::vector<int>&\
    \ b){\n    using U=std::uint64_t;using I=std::int64_t;int n=detail::size(a.size());if(int(b.size())!=n)throw\
    \ std::invalid_argument(\"one B swap length\");\n    struct IntervalRecord{int\
    \ l,r,index,sign;};std::vector<IntervalRecord> intervals;\n    U base=0;for(int\
    \ i=0;i<n;++i){base+=U(std::abs(I(a[i])-b[i]));if(a[i]!=b[i])intervals.push_back({std::min(a[i],b[i]),std::max(a[i],b[i]),i,a[i]<b[i]});}\n\
    \    std::sort(intervals.begin(),intervals.end(),[](auto x,auto y){return x.l<y.l;});\n\
    \    std::array<int,2> highest{},index{-1,-1};I best=0;std::optional<Swap> chosen;\n\
    \    for(auto x:intervals){\n        int opposite=x.sign^1;\n        if(index[opposite]>=0){I\
    \ gain=I(std::min(x.r,highest[opposite]))-x.l;if(gain>best){best=gain;chosen=std::minmax(x.index,index[opposite]);}}\n\
    \        if(index[x.sign]<0||x.r>highest[x.sign]){highest[x.sign]=x.r;index[x.sign]=x.index;}\n\
    \    }\n    return {base-2*U(best),chosen};\n}\n\nstruct MaximumPartitionMaximaResult{std::uint64_t\
    \ sum;std::uint32_t count;std::vector<int> cuts;};\n// Split a permutation into\
    \ exactly K nonempty consecutive blocks. Maximize\n// sum of block maxima, count\
    \ optimal partitions and return one cut sequence.\ninline MaximumPartitionMaximaResult\
    \ maximize_partition_maxima(const std::vector<int>& p,int k,std::uint32_t mod=998244353){\n\
    \    using namespace counting_detail;require_mod(mod);detail::permutation(p);int\
    \ n=int(p.size());\n    if(k<=0||k>n)throw std::invalid_argument(\"partition count\"\
    );\n    std::vector<int> pos;for(int i=0;i<n;++i)if(p[i]>=n-k)pos.push_back(i);\n\
    \    U sum=U(k)*(U(2)*n-k-1)/2;M count=1%mod;std::vector<int> cuts{0};\n    for(int\
    \ i=1;i<k;++i){count=mul(count,pos[i]-pos[i-1],mod);cuts.push_back(pos[i-1]+1);}cuts.push_back(n);\n\
    \    return {sum,count,cuts};\n}\n\n// Start with labels 0..N-1 ordered, move\
    \ exactly label t to the front.\n// For every t, find the total distances along\
    \ consecutive values in 'visit'.\ninline std::vector<std::uint64_t> distance_profile_for_each_move_to_front(int\
    \ n,const std::vector<int>& visit){\n    using U=std::uint64_t;using I=std::int64_t;\n\
    \    if(n<0||n>100000000)throw std::invalid_argument(\"move-to-front labels\"\
    );\n    for(int x:visit)if(x<0||x>=n)throw std::invalid_argument(\"move-to-front\
    \ visit label\");\n    std::vector<I> delta(n+1);I base=0;\n    auto add=[&](int\
    \ l,int r,I d){delta[l]+=d;delta[r]-=d;};\n    for(std::size_t i=1;i<visit.size();++i){int\
    \ x=std::min(visit[i-1],visit[i]),y=std::max(visit[i-1],visit[i]);if(x==y)continue;\n\
    \        base+=y-x;add(x,x+1,x);add(x+1,y,-1);add(y,y+1,2*I(x)+1-y);}\n    std::vector<U>\
    \ out(n);for(int i=0;i<n;++i){base+=delta[i];out[i]=U(base);}return out;\n}\n\
    } // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationEndpointObjectives.hpp
  requiredBy:
  - tests/sequence_perm2_07_samples.cpp
  - tests/sequence_perm2_07.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationEndpointObjectives.hpp
layout: document
title: "\u7B26\u53F7\u53CD\u8EE2\u4EA4\u63DB\u30FB\u4E21\u7AEF\u79FB\u52D5\u30FB\u4E8C\
  \u5217\u5DEE\u30FB\u533A\u9593\u5206\u5272"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationEndpointObjectives.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(maximum_sum_negating_neighbor_swaps({-2,1}).sum==1);
    auto p=minimum_pair_to_ends_sort_plan({2,0,1});
    assert(p.size()==1);
    auto r=minimum_l1_after_one_b_swap({0,5},{5,0});
    assert(r.cost==0);
}
~~~

<a id="max-sum-by-negating-adjacent-swap"></a>

## 隣接交換と両項符号反転で和を最大にする

整数列 A の任意隣接2項 (x,y) を (−y,−x) にできる。この操作で到達する列の総和の最大値を求める。

`maximum_sum_negating_neighbor_swaps(a)`：最大総和と達成列（符号付き64ビット）。

奇数位置の値だけ符号を反転した列に写すと、元の操作は普通の隣接交換になる。従ってその列の値を自由に並べ替えられ、大きい方から正符号位置へ、小さい方から負符号位置へ置けば総和最大。時間 $O(N\log N)$、空間 $O(N)$。[CF2278 E](https://codeforces.com/problemset/problem/2278/E)。

<a id="minimum-pair-to-two-ends-sort-moves"></a>

## 任意2値を小さい方は先頭大きい方は末尾へ移して整列

置換 P の任意の2項を取り出し、小さい方を先頭、大きい方を末尾へ差し戻せる。昇順整列の最小手数を求める。

`minimum_pair_to_ends_sort_plan(p)`：最小手数の値ペア列。位置ではなく移動する値を返す。

k手で最後まで未移動とできる中央の値範囲は $[k,N-k)$ で、その値の元相対順が増加であることが必要。逆にこの中央範囲が増加なら、その外側の対称な最小・最大値ペアを内側から外へ移動すれば整列できる。中心から両側に増加を保つ最大範囲を求める。時間・空間 $O(N)$。[CF1792 C](https://codeforces.com/problemset/problem/1792/C)。

<a id="minimum-l1-with-one-swap-in-second-array"></a>

## Bの任意一交換で2列間の同位置L1を最小化

同長整数列 A,B が与えられる。B の2位置を高々1回交換した後の各位置の絶対差の総和を最小化する。

`minimum_l1_after_one_b_swap(a,b)`：最小費用（64ビット）と交換する位置対、交換不要なら nullopt。

各位置をAとBの値の間の区間とし、A<Bか逆かで向きを分ける。同じ向きの交換で改善はなく、逆向き2区間の交換で重なる長さの2倍だけ総絶対差が減る。区間左端昇順に走査して反対向きの最大右端を保持すれば最大重なりと交換位置を取得できる。時間 $O(N\log N)$、空間 $O(N)$。[CF1513 F](https://codeforces.com/problemset/problem/1513/F)。

<a id="maximize-segment-maxima-partition-with-count"></a>

## 全分割で区間最大値和を最大化し個数を数える

長さ N の置換 P を K 個の非空連続区間に分割する。各区間の最大値の合計を最大化し、その最適分割の個数を数える。

`maximize_partition_maxima(p,k,mod=998244353)`：最大値合計、個数 mod、最適な半開区間境界列。

最適には全区間の最大値が大きいK値ちょうどになる。これらの位置を昇順に $p_1,\ldots,p_K$ とすると、各隣接位置の間に1個ずつ境界を置くことが必要十分。従って最大値和は上位K値の総和、個数は $\prod_i(p_{i+1}-p_i)$。時間・空間 $O(N)$。[CF1326 C](https://codeforces.com/problemset/problem/1326/C)。

<a id="distance-profile-of-moving-each-label-to-front"></a>

## 各ラベルを先頭へ移した順序の移動距離総和

0,…,N−1 の昇順列から値 t だけを先頭へ移す。各 t について、指定の値訪問列 X の連続2項間の位置距離を足した総和を求める。

`distance_profile_for_each_move_to_front(n,visit)`：全tの距離総和（64ビット）。元順序は各候補独立。

元の訪問辺を x<y とすると、t が x,y の厳密な内側なら距離は1減る。t=x のときは y、t=y のときは x+1 になる。他のtは変わらない。この差分を端点の点加算と内部の区間加算で蓄積し、最後に全候補を復元する。時間 $O(N+M)$、空間 $O(N)$（訪問列長M）。[CF1234 E](https://codeforces.com/problemset/problem/1234/E)。
