---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedProcessQueries.hpp
    title: "\u9806\u5217\u306E\u64CD\u4F5C\u9006\u50CF\u6570\u30FB\u533A\u9593\u4E26\
      \u3079\u66FF\u3048\u30FB\u6BD4\u8F03\u4EA4\u63DB\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationWeightedCounting.hpp
    title: "\u90E8\u5206\u7F6E\u63DB\u306E\u88DC\u5B8C\u30FB\u5B89\u5B9A\u30BD\u30FC\
      \u30C8\u64CD\u4F5C\u5217\u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_06.cpp
    title: tests/sequence_perm2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_06_samples.cpp
    title: tests/sequence_perm2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdversarialPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdversarialPaths.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationAdversarialPaths.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdversarialPaths.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdversarialPaths.hpp\n\
    #pragma once\n#include \"PermutationAdvancedProcessQueries.hpp\"\n#include <queue>\n\
    \nnamespace eez::daily::arrangement {\nstruct TimedPermutationRewardResult {std::uint64_t\
    \ reward;std::vector<int> event_indices;};\n// Start at identity, at most one\
    \ adjacent swap per time. A reward is gained\n// when the specified permutation\
    \ of that time is visited.\ninline TimedPermutationRewardResult maximum_timed_permutation_rewards(\n\
    \        const std::vector<std::vector<int>>& targets,const std::vector<std::uint32_t>&\
    \ rewards,int length){\n    using U=std::uint64_t;\n    int n=detail::size(targets.size());if(int(rewards.size())!=n||length<0||length>30)throw\
    \ std::invalid_argument(\"timed permutation dimensions\");\n    std::vector<std::vector<int>>\
    \ inverse(n);\n    for(int i=0;i<n;++i){if(int(targets[i].size())!=length)throw\
    \ std::invalid_argument(\"timed target length\");detail::permutation(targets[i]);inverse[i]=move_detail::inverse(targets[i]);}\n\
    \    int diameter=length*(length-1)/2;std::vector<int> identity(length);std::iota(identity.begin(),identity.end(),0);\n\
    \    auto distance=[&](int i,int j){\n        int d=0;const auto& a=i<0?identity:targets[i];const\
    \ auto& b=inverse[j];\n        for(int l=0;l<length;++l)for(int r=l+1;r<length;++r)d+=b[a[l]]>b[a[r]];\n\
    \        return d;\n    };\n    std::vector<U> dp(n);std::vector<int> parent(n,-2);int\
    \ old=-1,best=-1;\n    auto maximize=[&](int& i,int j){if(j>=0&&parent[j]!=-2&&(i<0||dp[j]>dp[i]))i=j;};\n\
    \    int horizon=std::max(1,diameter);\n    for(int i=0;i<n;++i){\n        maximize(old,i-horizon);int\
    \ p=old;\n        for(int j=std::max(0,i-horizon+1);j<i;++j)if(parent[j]!=-2&&distance(j,i)<=i-j)maximize(p,j);\n\
    \        if(p>=0){dp[i]=dp[p]+rewards[i];parent[i]=p;}\n        else if(distance(-1,i)<=i+1){dp[i]=rewards[i];parent[i]=-1;}\n\
    \        maximize(best,i);\n    }\n    TimedPermutationRewardResult out{best<0?U(0):dp[best],{}};\n\
    \    for(int i=best;i>=0;i=parent[i])out.event_indices.push_back(i);\n    std::reverse(out.event_indices.begin(),out.event_indices.end());return\
    \ out;\n}\n\n// First player chooses any arrangement, second swaps coprime adjacent\
    \ items\n// freely to lexicographically maximize. Return the minimax final order.\n\
    inline std::vector<int> minimax_coprime_neighbor_swap_order(std::vector<int> a,int\
    \ limit=2000){\n    int n=detail::size(a.size());if(n>limit)throw std::length_error(\"\
    coprime minimax quadratic limit\");\n    for(int x:a)if(x<=0)throw std::invalid_argument(\"\
    positive coprime labels\");\n    std::sort(a.begin(),a.end());std::vector<std::vector<int>>\
    \ graph(n);\n    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(std::gcd(a[i],a[j])!=1){graph[i].push_back(j);graph[j].push_back(i);}\n\
    \    std::vector<int> rank(n,-1);int time=0;std::vector<Swap> stack;\n    for(int\
    \ i=0;i<n;++i)if(rank[i]<0){rank[i]=time++;stack.emplace_back(i,0);\n        while(!stack.empty()){auto&\
    \ [u,next]=stack.back();if(next==int(graph[u].size())){stack.pop_back();continue;}\n\
    \            int v=graph[u][next++];if(rank[v]<0){rank[v]=time++;stack.emplace_back(v,0);}}\n\
    \    }\n    std::vector<int> indeg(n);for(int u=0;u<n;++u)for(int v:graph[u])indeg[u]+=rank[v]<rank[u];\n\
    \    std::priority_queue<int> ready;for(int i=0;i<n;++i)if(!indeg[i])ready.push(i);\n\
    \    std::vector<int> out;while(!ready.empty()){int u=ready.top();ready.pop();out.push_back(a[u]);for(int\
    \ v:graph[u])if(rank[u]<rank[v]&&!--indeg[v])ready.push(v);}\n    return out;\n\
    }\n\n// Pop either end of A and insert at either end of B. Maximize the length\
    \ of a\n// strictly increasing B starting empty; A may contain repeat values.\n\
    inline int max_increasing_two_deque_transfers(const std::vector<int>& a){\n  \
    \  int n=detail::size(a.size());if(!n)return 0;\n    std::vector<int> y(a.rbegin(),a.rend()),ymin{y[0]},ymax{y[0]};\n\
    \    int p=1;for(;p<n;++p){if(y[p]>=ymin.back()&&y[p]<=ymax.back())break;ymin.push_back(std::min(ymin.back(),y[p]));ymax.push_back(std::max(ymax.back(),y[p]));}\n\
    \    // y[0..p) can be emitted on its own. Each later term is a new min or max.\n\
    \    std::vector<int> nextlo(p+1,p),nexthi(p+1,p);\n    for(int i=p-1;i>=1;--i){nextlo[i]=y[i]<y[0]?i:nextlo[i+1];nexthi[i]=y[i]>y[0]?i:nexthi[i+1];}\n\
    \    auto count_smaller=[&](int x){return int(std::lower_bound(ymax.begin(),ymax.end(),x)-ymax.begin());};\n\
    \    auto count_greater=[&](int x){return int(std::lower_bound(ymin.begin(),ymin.end(),x,std::greater<int>())-ymin.begin());};\n\
    \    int b=p,best=b,lo=0,hi=0;\n    for(int i=0;i<n;++i){\n        int x=a[i],s=0,target=std::min(b,n-i-1);\n\
    \        if(!i){s=std::min(target,std::max(count_smaller(x),count_greater(x)));lo=hi=x;}\n\
    \        else if(x<lo){s=std::min(target,count_greater(x));lo=x;}\n        else\
    \ if(x>hi){s=std::min(target,count_smaller(x));hi=x;}\n        else break;\n \
    \       b=s;\n        if(!b&&target&&(y[0]<lo||y[0]>hi))b=1;\n        if(b){\n\
    \            int minv=std::min(lo,ymin[b-1]),maxv=std::max(hi,ymax[b-1]);\n  \
    \          int r=target,l=nextlo[b],h=nexthi[b];\n            if(l<p&&y[l]>=minv)r=std::min(r,l);\n\
    \            if(h<p&&y[h]<=maxv)r=std::min(r,h);\n            b=r;\n        }\n\
    \        best=std::max(best,i+1+b);\n    }\n    return best;\n}\n\n// For k=1..N\
    \ minimize the count of violated conditions:\n// # prior values larger than P[i]\
    \ >= threshold[i], with LIS(P)>=k.\ninline std::vector<int> minimum_lis_cost_with_inversion_thresholds(std::vector<int>\
    \ threshold){\n    int n=detail::size(threshold.size());int cost=0;\n    for(int\
    \ i=0;i<n;++i){if(threshold[i]<0||threshold[i]>i)throw std::invalid_argument(\"\
    inversion threshold bound\");cost+=threshold[i]>0;}\n    std::vector<int> ans(n+1,n);std::set<int>\
    \ remaining;for(int i=1;i<=n;++i)remaining.insert(i);\n    ans[n]=cost;std::sort(threshold.begin(),threshold.end());\n\
    \    for(int a:threshold)if(a>0){--cost;auto it=remaining.upper_bound(a);if(it!=remaining.begin())remaining.erase(std::prev(it));ans[remaining.size()]=std::min(ans[remaining.size()],cost);}\n\
    \    for(int i=n-1;i>=1;--i)ans[i]=std::min(ans[i],ans[i+1]);\n    return {ans.begin()+1,ans.end()};\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationAdversarialPaths.hpp
  requiredBy:
  - tests/sequence_perm2_06.cpp
  - tests/sequence_perm2_06_samples.cpp
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationAdversarialPaths.hpp
layout: document
title: "\u6642\u7CFB\u5217\u7F6E\u63DB\u306E\u5831\u916C\u6700\u5927\u5316\u30FBGCD\u5236\
  \u7D04\u4ED8\u304D\u4EA4\u63DB\u30FBLIS\u6700\u9069\u5316"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdversarialPaths.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    std::vector<std::vector<int>> targets={ {1,0},{0,1} };
    assert(maximum_timed_permutation_rewards(targets,{4,5},2).reward==9);
    assert(minimax_coprime_neighbor_swap_order({2,3})==std::vector<int>({3,2}));
    assert(max_increasing_two_deque_transfers({2,1,3})==3);
}
~~~

<a id="maximize-timed-adjacent-swap-target-rewards"></a>

## 各時刻で隣接交換高々1回の目標置換一致報酬最大化

初期置換は昇順。各時刻 i で高々1隣接交換をした後、指定目標 P[i] と一致すれば報酬 C[i] を得られる。全時刻を処理して得られる最大報酬を求める。

`maximum_timed_permutation_rewards(targets,rewards,length)`：最大報酬（64ビット）と訪問目標の時刻列。0≤置換長L≤30。

訪問目標 i,j の間に許される交換数は時刻差。相対置換の転倒数以下の交換ではそこに到達できないため、転倒数≤時刻差を条件に報酬DPを行える。置換距離は最大 $D=L(L-1)/2$ なので、D以上離れた過去は接頭辞最大値でまとめ、最近のD件だけ距離を直接計算する。時間 $O(NL^4)$、空間 $O(NL)$。公式制約はL≤9で、復元は選んだ訪問時刻まで。[ARC213 A](https://atcoder.jp/contests/arc213/tasks/arc213_a)。

<a id="minimax-coprime-adjacent-swap-arrangement"></a>

## 添字の重ならない隣接対の交換で得られる辞書順最大列の最小化

正整数列 A が与えられる。先手は自由に並べ替え、後手はGCDが1の隣接2項を何度でも交換して辞書順最大化する。その最悪結果を辞書順最小にする値列を求める。

`minimax_coprime_neighbor_swap_order(a,limit=2000)`：最適双方プレイでの最終列。既定 N≤2000。

非互いに素な値のペアは相対順が不変なので無向制約グラフを作る。先手の選択はその辺の非巡回な向き付け、後手の最適解は最大値優先トポロジカル順序。各連結成分の最小頂点から値の昇順にDFSすれば、各削除後の成分で許される根を最小にする向き付けが得られる。DFS順で辺を向け、最大値優先でトポロジカルソートする。最大ラベルの絶対値Vとして時間 $O(N^2\log V+N\log N)$、空間 $O(N^2)$。[AGC010 E](https://atcoder.jp/contests/agc010/tasks/agc010_e)。

<a id="max-two-deque-end-transfers-to-increasing-order"></a>

## 両端から両端へ移す狭義増加列の最大長

整数列 A と空列 B がある。A の先頭または末尾を1項取り出し、B の先頭または末尾へ挿入できる。B を最終的に狭義増加に保てる最大操作数を求める。

`max_increasing_two_deque_transfers(a)`：最大移動数。操作列の復元は行わない。

取り出した元列左端 $l$ 個・右端 $r$ 個が可行なら、これより小さい $(l',r')$ も可行。左取得数を増やしながら、右取得数の最大境界を維持する。新しい左端値は挿入済み集合の最小未満・最大超過でなければならず、右取得列の接頭辞極値を二分探索して直前に移動可能な最大境界を求める。その後、右だけの列で次に現れる記録最小・最大は単調なので、次の各記録値を比較するだけで右へどこまで再拡張できるか決まる。時間 $O(N\log N)$、空間 $O(N)$。[ARC221 C](https://atcoder.jp/contests/arc221/tasks/arc221_c)。

<a id="min-cost-lis-under-local-inversion-thresholds"></a>

## 先行する大きい値の個数の下限制約違反と LIS 長の最適化

各位置 i の閾値 A[i]（0≤A[i]≤i）が与えられる。置換 P で、iより前のP[i]より大きい項数がA[i]未満ならその位置の費用を1とする。各目標LIS長 k=1,…,N 以上を実現する最小総費用を求める。

`minimum_lis_cost_with_inversion_thresholds(threshold)`：全LIS長についての最小違反位置数。

置換の接頭辞ごとの相対順位を用いるDPを、LIS末尾順位の変化点集合へ変換すると、違反を許さない各制約は集合から閾値以下の最大の値を除く操作になる。初期集合は $1,\ldots,N$、残る要素数が達成可能最大LIS長。各削除操作の順番は入れ替えても結果を変えず、費用を払って制約を無視するなら閾値の大きい順に無視するのが最適。従って小さい閾値から制約を追加し、費用ごとの最大LISを更新する。時間 $O(N\log N)$、空間 $O(N)$。[ARC180 E](https://atcoder.jp/contests/arc180/tasks/arc180_e)。
