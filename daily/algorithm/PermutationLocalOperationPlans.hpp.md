---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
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
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_03.cpp
    title: tests/sequence_perm2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_03_samples.cpp
    title: tests/sequence_perm2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationLocalOperationPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationLocalOperationPlans.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationLocalOperationPlans.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationLocalOperationPlans.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationLocalOperationPlans.hpp\n\
    #pragma once\n#include \"PermutationRestrictedMovePlans.hpp\"\n#include \"../data-structure/WaveletMatrix.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <vector>\n\n\
    namespace eez::daily::arrangement {\n\n// Every move maps (a[i],a[j]) to (a[j]-1,a[i]+1),\
    \ i<j.\n// nullopt is proved impossible; exceeding witness_limit throws length_error.\n\
    inline std::optional<std::vector<Swap>> error_drift_arbitrary_swap_plan(\n   \
    \     const std::vector<int>& a,const std::vector<int>& b,std::size_t witness_limit=1000000)\
    \ {\n    if(a.size()!=b.size())return std::nullopt;\n    int n=detail::size(a.size());\n\
    \    std::vector<Swap> out;if(a==b)return out;\n    if(n<2)return std::nullopt;\n\
    \    if(n==2){\n        if(std::int64_t(a[1])-1!=b[0]||std::int64_t(a[0])+1!=b[1])return\
    \ std::nullopt;\n        if(!witness_limit)throw std::length_error(\"error swap\
    \ witness budget\");\n        return std::vector<Swap>{Swap{0,1}};\n    }\n  \
    \  if(std::accumulate(a.begin(),a.end(),std::int64_t(0))!=std::accumulate(b.begin(),b.end(),std::int64_t(0)))\n\
    \        return std::nullopt;\n    auto push=[&](int i,int j){if(out.size()>=witness_limit)throw\
    \ std::length_error(\"error swap witness budget\");\n        if(i>j)std::swap(i,j);\n\
    \        out.emplace_back(i,j);};\n    auto transfer=[&](int receiver,int donor)\
    \ {\n        int i=std::min(receiver,donor),k=std::max(receiver,donor),j=i+1;\n\
    \        bool receive_left=receiver<donor;\n        std::optional<Swap> conjugate;\n\
    \        if(k==i+1) {\n            if(k+1<n){conjugate=Swap{k,k+1};j=k;++k;}\n\
    \            else {conjugate=Swap{i-1,i};j=i;--i;}\n        }\n        if(conjugate)push(conjugate->first,conjugate->second);\n\
    \        if(!receive_left)push(i,k);\n        push(i,j);push(j,k);push(i,j);\n\
    \        if(receive_left)push(i,k);\n        if(conjugate)push(conjugate->first,conjugate->second);\n\
    \    };\n    std::vector<std::int64_t> delta(n);std::vector<int> deficit,surplus;\n\
    \    for(int i=0;i<n;++i){delta[i]=std::int64_t(b[i])-a[i];if(delta[i]>0)deficit.push_back(i);if(delta[i]<0)surplus.push_back(i);}\n\
    \    while(!deficit.empty()) {\n        int i=deficit.back(),j=surplus.back();std::int64_t\
    \ m=std::min(delta[i],-delta[j]);\n        if(std::uint64_t(m)>(witness_limit-out.size())/4)throw\
    \ std::length_error(\"error swap witness budget\");\n        for(std::int64_t\
    \ t=0;t<m;++t)transfer(i,j);\n        delta[i]-=m;delta[j]+=m;if(!delta[i])deficit.pop_back();if(!delta[j])surplus.pop_back();\n\
    \    }\n    return out;\n}\n\n// Right cyclic shift of three CONSECUTIVE positions.\
    \ Return legal sorting moves.\ninline std::optional<std::vector<int>> adjacent_triple_right_rotation_sort(\n\
    \        const std::vector<int>& a,std::size_t witness_limit=10000000) {\n   \
    \ int n=detail::size(a.size());std::vector<int> target=a;std::sort(target.begin(),target.end());\n\
    \    if(a==target)return std::vector<int>{};\n    if(n<3)return std::nullopt;\n\
    \    auto dest=move_detail::stable_occurrence_map(a,target);auto p=std::move(*dest);\n\
    \    int parity=0;std::vector<unsigned char> visited(n);\n    for(int i=0;i<n;++i)if(!visited[i]){\n\
    \        int len=0;for(int j=i;!visited[j];j=p[j]){visited[j]=1;++len;}\n    \
    \    parity^=(len-1)&1;\n    }\n    if(parity) {\n        auto pos=move_detail::inverse(p);int\
    \ i=1;\n        for(;i<n;++i)if(target[i]==target[i-1]){std::swap(p[pos[i]],p[pos[i-1]]);break;}\n\
    \        if(i==n)return std::nullopt;\n    }\n    auto pos=move_detail::inverse(p);std::vector<int>\
    \ out;\n    auto rotate=[&](int l){\n        if(out.size()>=witness_limit)throw\
    \ std::length_error(\"triple rotation witness budget\");\n        int x=p[l+2];p[l+2]=p[l+1];p[l+1]=p[l];p[l]=x;\n\
    \        for(int j=l;j<l+3;++j)pos[p[j]]=j;\n        out.push_back(l);\n    };\n\
    \    for(int i=0;i<n-2;++i) {\n        while(pos[i]>=i+2)rotate(pos[i]-2);\n \
    \       if(pos[i]==i+1){rotate(i);rotate(i);}\n    }\n    if(!std::is_sorted(p.begin(),p.end()))throw\
    \ std::logic_error(\"rotation parity failure\");\n    return out;\n}\n\n// Exact\
    \ arbitrary-swap plan for two arrays over at most four distinct labels.\ninline\
    \ std::optional<std::vector<Swap>> four_symbol_minimum_swap_plan(\n        const\
    \ std::vector<int>& a,const std::vector<int>& b) {\n    if(a.size()!=b.size())return\
    \ std::nullopt;\n    int n=detail::size(a.size());\n    auto labels=a;std::sort(labels.begin(),labels.end());labels.erase(std::unique(labels.begin(),labels.end()),labels.end());\n\
    \    if(labels.size()>4)throw std::invalid_argument(\"four-symbol swap requires\
    \ <=4 labels\");\n    int m=int(labels.size());std::array<std::array<std::vector<int>,4>,4>\
    \ edges;\n    std::array<int,4> balance{};\n    for(int i=0;i<n;++i) {\n     \
    \   int x=int(std::lower_bound(labels.begin(),labels.end(),a[i])-labels.begin());\n\
    \        int y=int(std::lower_bound(labels.begin(),labels.end(),b[i])-labels.begin());\n\
    \        if(y>=m||labels[y]!=b[i])return std::nullopt;\n        ++balance[x];--balance[y];if(x!=y)edges[x][y].push_back(i);\n\
    \    }\n    for(int x:balance)if(x)return std::nullopt;\n    std::vector<Swap>\
    \ out;\n    auto take=[&](int x,int y){int i=edges[x][y].back();edges[x][y].pop_back();return\
    \ i;};\n    auto cycle=[&](const std::vector<int>& v){\n        int last=take(v.front(),v[1]);\n\
    \        for(int i=1;i<int(v.size());++i){int at=take(v[i],v[(i+1)%v.size()]);out.emplace_back(last,at);last=at;}\n\
    \    };\n    for(int i=0;i<m;++i)for(int j=i+1;j<m;++j)\n        while(!edges[i][j].empty()&&!edges[j][i].empty())cycle({i,j});\n\
    \    for(int i=0;i<m;++i)for(int j=i+1;j<m;++j)for(int k=i+1;k<m;++k) {\n    \
    \    while(!edges[i][j].empty()&&!edges[j][k].empty()&&!edges[k][i].empty())cycle({i,j,k});\n\
    \        while(!edges[i][k].empty()&&!edges[k][j].empty()&&!edges[j][i].empty())cycle({i,k,j});\n\
    \    }\n    std::vector<int> v(m);std::iota(v.begin(),v.end(),0);\n    if(m==4)do\
    \ {\n        while(!edges[v[0]][v[1]].empty()&&!edges[v[1]][v[2]].empty()&&\n\
    \              !edges[v[2]][v[3]].empty()&&!edges[v[3]][v[0]].empty())cycle(v);\n\
    \    }while(std::next_permutation(v.begin()+1,v.end()));\n    for(auto const&\
    \ row:edges)for(auto const& e:row)if(!e.empty())throw std::logic_error(\"nonempty\
    \ residual\");\n    return out;\n}\n\n// An operation must perform exactly K adjacent\
    \ swaps. We may swap equal values.\ninline std::optional<std::uint64_t> minimum_exact_k_adjacent_swap_packages(\n\
    \        const std::vector<int>& a,const std::vector<int>& b,std::uint64_t k)\
    \ {\n    using U=std::uint64_t;\n    if(!k)throw std::invalid_argument(\"K must\
    \ be positive\");\n    auto alignment=move_detail::stable_occurrence_map(a,b);if(!alignment)return\
    \ std::nullopt;\n    int n=detail::size(a.size());if(a==b)return U(0);if(n<2)return\
    \ std::nullopt;\n    auto const& p=*alignment;FenwickTree<int> bit(n);U d=0;\n\
    \    for(int i=0;i<n;++i){d+=U(i-bit.prefix_sum(p[i]+1));bit.add(p[i],1);}\n \
    \   WaveletMatrix<int> wm(p);std::map<int,int> previous;std::optional<U> odd_extra;\n\
    \    for(int i=0;i<n;++i) {\n        auto [it,fresh]=previous.try_emplace(a[i],i);\n\
    \        if(!fresh){int j=it->second;U extra=1+2*U(wm.count(j+1,i,p[j]+1,p[i]));\n\
    \            if(!odd_extra||extra<*odd_extra)odd_extra=extra;\n            it->second=i;\n\
    \        }\n    }\n    std::optional<U> best;\n    auto consider=[&](U dist){\n\
    \        U packs=dist/k+(dist%k!=0);\n        if((k&1U)==0) {if(dist&1U)return;}\n\
    \        else if((packs^dist)&1U)++packs;\n        if(!best||packs<*best)best=packs;\n\
    \    };\n    consider(d);if(odd_extra)consider(d+*odd_extra);return best;\n}\n\
    \nstruct PrefixErasureSwapPlan {\n    std::vector<int> swaps; // swap adjacent\
    \ positions i,i+1 before erasures\n    std::vector<int> erased_lengths; // remove\
    \ this many equal leading values\n    int count() const{return int(swaps.size()+erased_lengths.size());}\n\
    };\n\n// ARC195 D: minimize swaps plus equal-prefix deletions. A minimum-swap\
    \ optimal\n// schedule can be tiled into disjoint adjacent swaps.\ninline PrefixErasureSwapPlan\
    \ minimum_adjacent_swaps_and_equal_prefix_erasures(const std::vector<int>& a)\
    \ {\n    int n=detail::size(a.size());PrefixErasureSwapPlan out;if(!n)return out;\n\
    \    int inf=n+1;std::vector<std::array<int,2>> dp(n+1,std::array<int,2>{inf,inf}),parent(n+1);\n\
    \    dp[0][0]=0;\n    for(int i=0;i<n;++i)for(int state=0;state<2;++state)if(dp[i][state]<inf)\
    \ {\n        int prev=(i>0)?a[i-1-state]:0;\n        int c=dp[i][state]+(i==0||prev!=a[i]);\n\
    \        if(c<dp[i+1][0]){dp[i+1][0]=c;parent[i+1][0]=state;}\n        if(i+1<n){\n\
    \            c=dp[i][state]+1+(i==0||prev!=a[i+1])+(a[i+1]!=a[i]);\n         \
    \   if(c<dp[i+2][1]){dp[i+2][1]=c;parent[i+2][1]=state;}\n        }\n    }\n \
    \   for(int i=n,t=dp[n][0]<=dp[n][1]?0:1;i>0;) {\n        if(t)out.swaps.push_back(i-2);\n\
    \        int p=parent[i][t];i-=t+1;t=p;\n    }\n    std::reverse(out.swaps.begin(),out.swaps.end());auto\
    \ b=a;\n    for(int i:out.swaps)std::swap(b[i],b[i+1]);\n    for(int i=0,j;i<n;i=j){for(j=i+1;j<n&&b[j]==b[i];++j){}out.erased_lengths.push_back(j-i);}\n\
    \    return out;\n}\n\n// Distance-two exchanges are free; adjacent exchanges\
    \ cost one.\ninline int minimum_paid_adjacent_swaps_with_free_distance_two(const\
    \ std::vector<int>& a,\n        const std::vector<int>& b) {\n    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"size mismatch\");\n    auto pos=move_detail::inverse(b);int\
    \ wrong=0;\n    for(int i=0;i<int(a.size());++i)wrong+=((i^pos[a[i]])&1);\n  \
    \  return wrong/2;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/WaveletMatrix.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationLocalOperationPlans.hpp
  requiredBy:
  - tests/sequence_perm2_03_samples.cpp
  - tests/sequence_perm2_03.cpp
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationLocalOperationPlans.hpp
layout: document
title: "\u5C40\u6240\u4EA4\u63DB\u30FB\u5024\u5909\u5316\u30FB\u63A5\u982D\u8F9E\u6D88\
  \u53BB"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationLocalOperationPlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = adjacent_triple_right_rotation_sort({2,0,1});
    assert(p && !p->empty());
    assert(minimum_exact_k_adjacent_swap_packages({0,1},{1,0},3)==1);
    assert(minimum_adjacent_swaps_and_equal_prefix_erasures({1,1,2,1,2}).count()==3);
}
~~~

<a id="error-drift-arbitrary-swaps"></a>

## 値差1を伴う任意順序付き交換で一致

2整数列 A,B が与えられる。任意 i<j について (A[i],A[j]) を (A[j]−1,A[i]+1) に変える操作だけで一致できるか判定し、可能なら操作例を構成する。

`error_drift_arbitrary_swap_plan(a,b,witness_limit=1000000)`：操作列または証明済み不可の nullopt。既定1000000手の出力予算超過は length_error、最短保証なし。

各操作は総和を保つ。3位置 $i<j<k$ で $T_{ij},T_{jk},T_{ij},T_{ik}$ をこの順に行うと、両端間の単位移送ができる。逆順で逆方向。隣接位置への移送は3番目の位置との交換による共役で作れ、最大6手。従って N≥3 では総和一致が必要十分。N=2 は1つの反転操作と恒等だけ。総不足量 $D=\sum_i\max(B_i-A_i,0)$ なら時間・出力 $O(N+D)$、高々 $6D$ 手。64ビットの中間値で検証できる。[ARC198 C](https://atcoder.jp/contests/arc198/tasks/arc198_c)。

<a id="adjacent-triple-right-rotation-sort"></a>

## 隣接3項の右回転だけで整列

このAPIは [AdjacentTripleRotation.hpp](../../daily/algorithm/AdjacentTripleRotation.hpp.html) の目標列を昇順列に固定した便利版。独立操作としては重複するため、検索一覧は一般版へ統合している。旧API・旧アンカーは互換性のため維持する。

整数列 A が与えられる。連続する3項だけを右へ単位回転できるとき、昇順に整列可能か判定し、操作例を構成する。

`adjacent_triple_right_rotation_sort(a,witness_limit=10000000)`：各回の左端位置、または不可の nullopt。手数上限は既定10000000、超過は length_error。最短保証なし。

連続3回転は偶置換。重複値があればラベルの対応を同値内で交換し偶置換にできる。先頭から一つずつ確定し、目的ラベルを右回転1手で2位置左へ、2手で1位置左へ進める。最後の2項は偶奇条件で必ず整列済み。時間 $O(N\log N+K)$、操作数 $K\le N^2$、補助空間 $O(N)$（操作列を除く）。[CF1374 F](https://codeforces.com/problemset/problem/1374/F)。

<a id="four-symbol-optimal-arbitrary-swaps"></a>

## 4種類の値の列を任意交換で最短変換

たかだか4種類の値でできた2列 A,B が与えられる。任意の2位置交換で一致させる最短手順を求める。

`four_symbol_minimum_swap_plan(a,b)`：最短交換位置対列または多重集合不一致の nullopt。A が5種類以上なら例外。

不一致位置を元の値から目標値への有向辺として集める。長さ $c$ の循環は $c-1$ 交換で直り、最適化は辺を最大数の循環へ分割することと同じ。逆向き辺同士を優先して2循環として使っても最適性を失わない。残りは4頂点以下の一方向グラフで、三角形は高々2種類、2種類なら共通辺1本のみを共有。従って三角形を使えるだけ使えば最大個数となり、残りは全て4循環。時間 $O(N\log N)$、空間 $O(N)$。 [ABC302 G](https://atcoder.jp/contests/abc302/tasks/abc302_g)。

<a id="minimum-exact-k-adjacent-swap-packages"></a>

## 隣接交換を K 回ずつまとめて行う列変換の最小操作回数

2整数列 A,B と正整数 K が与えられる。1手ごとに必ず K 回の隣接交換（等値も可）を行うとき、A を B に一致させる最少手数を求める。

`minimum_exact_k_adjacent_swap_packages(a,b,k)`：最少パッケージ数または nullopt。64ビット K。

同値を安定に対応させたときの転倒数 $D$ が全対応の最少。対応の偶奇を逆にする最少追加転倒数は、元列内で連続する同値出現2個の対応を交換する費用の最小。非安定対応を同値内で逆転解消すると転倒数が単調減少し、最後の交換は安定対応の隣接出現1組なのでこの最小値が下界かつ達成可能。追加費用は2位置の対応値間にある中間位置の個数の2倍+1。各偶奇の最短長以上で同じ偶奇の長さは往復交換で実現できるため、Kの倍数を選ぶ。Wavelet Matrixで追加費用を照会。時間・空間 $O(N\log N)$。[ARC214 E](https://atcoder.jp/contests/arc214/tasks/arc214_e)。

<a id="minimum-adjacent-swaps-and-prefix-erasure"></a>

## 隣接交換と同値接頭辞一括消去の最小手

整数列を隣接交換する操作と、同値だけでできた非空の接頭辞を一括消去する操作で空列にする。合計操作数を最小化する。

`minimum_adjacent_swaps_and_equal_prefix_erasures(a)`：最短手順の交換左端 swaps、続く接頭辞消去長 erased_lengths、合計 count()。

交換をすべて消去前に移せる。交換に使用した辺の連結成分が長さ $C\ge3$ なら、元に戻して増えるrun数は高々 $C$、交換は少なくとも $C-1$ 手。差が最大のときだけ2値の完全交互列になっており、端の隣接交換1回でrunを2減らせる。従って最適な解の中に互いに重ならない交換だけを使う解がある。長さ1の未交換ブロック・長さ2の反転ブロックで敷き詰め、区間の末尾値を状態としたDPで交換数+run数を最小化する。時間・空間 $O(N)$。[ARC195 D](https://atcoder.jp/contests/arc195/tasks/arc195_d)・[構造の証明](https://atcoder.jp/contests/arc195/editorial/12528)。

<a id="minimum-paid-adjacent-swaps-with-free-distance-two"></a>

## 距離2の交換の費用0・隣接交換の費用1での最小変換費用

2置換 A,B が与えられる。距離2の位置交換は無料、隣接位置交換は費用1とするとき、A を B にする最小費用を求める。

`minimum_paid_adjacent_swaps_with_free_distance_two(a,b)`：最少有料交換数。すべての無料交換については手順を出力しない。

無料交換で各添字偶奇の内部は自由に整列できる。偶奇が目標と異なる値は、隣接交換1回につき高々2個直せる。偶数側と奇数側の誤り数は等しい。無料交換でそれらを隣に置いて有料交換し、全値を正しい側へ移してから内部を無料整列すれば下界を達成。時間・空間 $O(N)$。[AGC003 C](https://atcoder.jp/contests/agc003/tasks/agc003_c)。
