---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_10.cpp
    title: tests/sequence_perm2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10_samples.cpp
    title: tests/sequence_perm2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRankPlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRankPlacement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationRankPlacement.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRankPlacement.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRankPlacement.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"../graph/EulerTrailCover.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\nnamespace eez::daily::arrangement {\nstruct ForcedForwardSwapMatchPlan\
    \ {int matches{};std::vector<int> partner;};\n// Each i=0..N-2 must swap with\
    \ j>i; maximize matches with target.\ninline ForcedForwardSwapMatchPlan maximize_forced_forward_swap_matches(const\
    \ std::vector<int>& a,const std::vector<int>& b){\n    int n=detail::size(a.size());if(b.size()!=a.size())throw\
    \ std::invalid_argument(\"match array size\");\n    if(n<=1)return {n&&!a.empty()&&a[0]==b[0]?1:0,{}};\n\
    \    std::vector<int> values=a;values.insert(values.end(),b.begin(),b.end());std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \    auto idx=[&](int x){return int(std::lower_bound(values.begin(),values.end(),x)-values.begin());};\n\
    \    std::vector<std::pair<int,int>> edges;edges.reserve(n);for(int i=0;i<n;++i)edges.emplace_back(idx(b[i]),idx(a[i]));\n\
    \    auto trails=eez::daily::minimum_euler_trail_cover(int(values.size()),edges,eez::daily::EulerGraph::directed);\n\
    \    std::vector<int> order;order.reserve(n);for(auto& t:trails)for(auto id:t.edges)order.push_back(int(id));\n\
    \    if(int(order.size())!=n)throw std::logic_error(\"Euler trail cover size\"\
    );\n    std::vector<int> desired(n),cur(n),pos(n);int matches=0;\n    for(int\
    \ i=0;i<n;++i){int u=order[i],v=order[(i+1)%n];desired[v]=u;matches+=a[u]==b[v];}\n\
    \    std::iota(cur.begin(),cur.end(),0);std::iota(pos.begin(),pos.end(),0);\n\
    \    ForcedForwardSwapMatchPlan out;out.matches=matches;\n    for(int i=0;i+1<n;++i){int\
    \ j=pos[desired[i]];if(j<=i)throw std::logic_error(\"forward swap cycle invariant\"\
    );\n        out.partner.push_back(j);std::swap(cur[i],cur[j]);pos[cur[i]]=i;pos[cur[j]]=j;\n\
    \    }\n    return out;\n}\n// Each (a,b,d) means rank[a]-rank[b]=d. Return all\
    \ feasible rank bitmasks.\ninline std::optional<std::vector<unsigned>> possible_ranks_from_differences(int\
    \ n,const std::vector<std::array<int,3>>& constraints){\n    if(n<0||n>18)throw\
    \ std::invalid_argument(\"rank placement subset limit\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n    for(auto [a,b,d]:constraints){\n        if(a<0||a>=n||b<0||b>=n||d<=-n||d>=n)return\
    \ std::nullopt;\n        adj[a].emplace_back(b,-d);adj[b].emplace_back(a,d);\n\
    \    }\n    std::vector<int> offset(n),group(n,-1);std::vector<std::vector<int>>\
    \ comp;std::vector<std::vector<unsigned>> placements;\n    for(int root=0;root<n;++root)if(group[root]<0){\n\
    \        int id=int(comp.size());std::vector<int> q{root};group[root]=id;\n  \
    \      for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto[v,d]:adj[u]){\n\
    \            if(group[v]>=0){if(offset[v]!=offset[u]+d)return std::nullopt;}\n\
    \            else{offset[v]=offset[u]+d;group[v]=id;q.push_back(v);}\n       \
    \ }}\n        int mn=offset[root],mx=mn;for(int v:q){mn=std::min(mn,offset[v]);mx=std::max(mx,offset[v]);}\n\
    \        if(mx-mn>=n)return std::nullopt;\n        unsigned base=0;for(int v:q){offset[v]-=mn;unsigned\
    \ bit=1U<<offset[v];if(base&bit)return std::nullopt;base|=bit;}\n        std::vector<unsigned>\
    \ opts;for(int s=0;s+(mx-mn)<n;++s)opts.push_back(base<<s);\n        comp.push_back(std::move(q));placements.push_back(std::move(opts));\n\
    \    }\n    int c=int(comp.size());unsigned full=(1U<<n)-1,S=full+1;\n    std::vector<std::vector<char>>\
    \ pre(c+1,std::vector<char>(S)),suf=pre;pre[0][0]=suf[c][0]=1;\n    for(int i=0;i<c;++i)for(unsigned\
    \ mask=0;mask<S;++mask)if(pre[i][mask])for(unsigned p:placements[i])if(!(mask&p))pre[i+1][mask|p]=1;\n\
    \    if(!pre[c][full])return std::nullopt;\n    for(int i=c-1;i>=0;--i)for(unsigned\
    \ mask=0;mask<S;++mask)if(suf[i+1][mask])for(unsigned p:placements[i])if(!(mask&p))suf[i][mask|p]=1;\n\
    \    std::vector<unsigned> res(n);\n    for(int i=0;i<c;++i)for(int s=0;s<int(placements[i].size());++s){unsigned\
    \ p=placements[i][s];bool good=false;\n        for(unsigned mask=0;mask<S;++mask)if(pre[i][mask]&&!(mask&p)&&suf[i+1][full^(mask|p)]){good=true;break;}\n\
    \        if(good)for(int v:comp[i])res[v]|=1U<<(offset[v]+s);\n    }\n    return\
    \ res;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationRankPlacement.hpp
  requiredBy:
  - tests/sequence_perm2_10.cpp
  - tests/sequence_perm2_10_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationRankPlacement.hpp
layout: document
title: "\u5358\u4E00\u30B5\u30A4\u30AF\u30EB\u5272\u5F53\u30FB\u5C0F\u898F\u6A21\u9806\
  \u4F4D\u5DEE\u5206\u914D\u7F6E"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRankPlacement.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto q=maximize_forced_forward_swap_matches({1,1,2},{1,2,3});
    assert(q.matches==2);
    auto r=possible_ranks_from_differences(3,{ {0,1,2} });
    assert(r && (*r)[0]==4 && (*r)[1]==1 && (*r)[2]==2);
}
~~~

<a id="maximum-matches-after-forced-forward-swaps"></a>

## 逐次後方交換を必ず行う再配置で一致数最大

2列A,Bが与えられる。各i=0,…,N−2の順でj>iを必ず選びA[i],A[j]を交換する。最終的にBと一致する位置の個数を最大化する。

`maximize_forced_forward_swap_matches(a,b)`：最大一致数と各iの選択j。

このSattolo型交換列が生成する位置置換は単一サイクルであり、逆に各単一サイクルは値を順に確定させて実現できる。位置iをラベルB[i]→A[i]の有向辺とし、単一サイクルで辺iから辺jへ繋ぐときA[i]=B[j]なら1一致。各辺を一度使う最小本数の有向trail被覆を作れば、trail内の継ぎ目は全て一致し、全辺を循環連結して不一致を最小化できる（1本のEuler閉路なら全一致）。trail被覆の最小性は不一致で切ったtrail本数から下界を与える。ラベル圧縮、Euler被覆、サイクルから交換列を復元。時間 $O(N\log N)$、空間 $O(N)$。[ARC220 B](https://atcoder.jp/contests/arc220/tasks/arc220_b)。

<a id="possible-ranks-from-pairwise-rank-differences"></a>

## 順位差制約を満たす各要素の可能な順位

N人の順位が0,…,N−1で相異なり、指定された人ペアの順位差が完全に与えられる。全条件を満たす順位付けのうち各人の取り得る順位集合を求める。

`possible_ranks_from_differences(n,constraints)`：各人の可能順位のビット集合、または nullopt（解なし）。N≤18。

差分グラフの各連結成分は全順位の相対値が確定する。矛盾・相対順位重複を検査し、正規化した成分の順位集合を平行移動する全候補を用意。成分順の前方・後方の到達使用順位集合DPを計算し、ある成分候補の前後で互いに重ならず全順位を埋められるかを検査する。各成分の全可行移動から各人の順位集合を得る。時間 $O(N^2 2^N+M)$、空間 $O(N2^N+M)$。[ABC352 F](https://atcoder.jp/contests/abc352/tasks/abc352_f)。
