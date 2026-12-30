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
    path: tests/sequence_perm2_08.cpp
    title: tests/sequence_perm2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_08_samples.cpp
    title: tests/sequence_perm2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedSortingCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedSortingCosts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstrainedSortingCosts.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedSortingCosts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedSortingCosts.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n\nnamespace eez::daily::arrangement {\n// K markers may be inserted anywhere.\
    \ Only items adjacent to a marker can\n// be removed and reinserted anywhere.\
    \ Return min moved items for K=1..N.\ninline std::vector<int> minimum_marker_guarded_relocation_counts(const\
    \ std::vector<int>& p,int limit=2000){\n    detail::permutation(p);int n=int(p.size());if(n>limit||n>4000)throw\
    \ std::length_error(\"marker relocation quadratic limit\");\n    if(!n)return\
    \ {};\n    // One max-Fenwick per number of moved runs. Insert end j only when\
    \ j<=i-2.\n    std::vector<int> bit(std::size_t(n+1)*(n+1)),before(n+1,-1),previous(n+1,-1),cur(n+1,-1),best(n+1,-1);\n\
    \    auto update=[&](int g,int value,int length){for(int i=value+1;i<=n;i+=i&-i){auto&\
    \ x=bit[std::size_t(g)*(n+1)+i];x=std::max(x,length);}};\n    auto query=[&](int\
    \ g,int value){int ans=0;for(int i=value;i>0;i-=i&-i)ans=std::max(ans,bit[std::size_t(g)*(n+1)+i]);return\
    \ ans;};\n    best[1]=0;\n    for(int i=0;i<n;++i){\n        if(i>=2)for(int g=0;g<=n;++g)if(before[g]>0)update(g,p[i-2],before[g]);\n\
    \        std::fill(cur.begin(),cur.end(),-1);cur[i>0]=1;\n        for(int g=0;g<=n;++g){\n\
    \            if(i>0&&p[i-1]<p[i]&&previous[g]>0)cur[g]=std::max(cur[g],previous[g]+1);\n\
    \            if(g>0){int x=query(g-1,p[i]);if(x)cur[g]=std::max(cur[g],x+1);}\n\
    \            if(cur[g]>=0&&g+(i+1<n)<=n)best[g+(i+1<n)]=std::max(best[g+(i+1<n)],cur[g]);\n\
    \        }\n        before.swap(previous);previous.swap(cur);\n    }\n    for(int\
    \ i=1;i<=n;++i)best[i]=std::max(best[i],best[i-1]);\n    std::vector<int> out(n);for(int\
    \ i=1;i<=n;++i)out[i-1]=n-best[i];return out;\n}\n\nstruct WeightedPermutationSeparationResult{std::uint64_t\
    \ cost;int cut,small_labels;};\n// Initially split into nonempty left/right consecutive\
    \ sections. Then move\n// individual elements across the split at specified costs,\
    \ minimizing cost\n// of all left labels less than all right labels (either final\
    \ side may be empty).\ninline WeightedPermutationSeparationResult minimum_weighted_permutation_separation(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& weight){\n    using I=std::int64_t;detail::permutation(p);int\
    \ n=int(p.size());if(n<2||int(weight.size())!=n)throw std::invalid_argument(\"\
    weighted separation dimensions\");\n    using Node=std::pair<I,int>;std::vector<Node>\
    \ tree(std::size_t(n)*4);std::vector<I> lazy(tree.size());\n    std::vector<I>\
    \ prefix(n);for(int i=1;i<n;++i)prefix[i]=prefix[i-1]+weight[i-1];\n    auto build=[&](auto&&self,int\
    \ v,int l,int r)->void{if(r-l==1){tree[v]={prefix[l],l};return;}int m=(l+r)/2;self(self,2*v,l,m);self(self,2*v+1,m,r);tree[v]=std::min(tree[2*v],tree[2*v+1]);};\n\
    \    auto add=[&](auto&&self,int v,int l,int r,int a,int b,I d)->void{\n     \
    \   if(a>=r||b<=l)return;\n        if(a<=l&&r<=b){tree[v].first+=d;lazy[v]+=d;return;}\n\
    \        int m=(l+r)/2;self(self,2*v,l,m,a,b,d);self(self,2*v+1,m,r,a,b,d);tree[v]=std::min(tree[2*v],tree[2*v+1]);tree[v].first+=lazy[v];\n\
    \    };\n    build(build,1,1,n);WeightedPermutationSeparationResult out{std::uint64_t(tree[1].first),tree[1].second,0};\n\
    \    auto pos=move_detail::inverse(p);for(int k=1;k<=n;++k){int i=pos[k-1];add(add,1,1,n,1,i+1,weight[i]);add(add,1,1,n,i+1,n,-I(weight[i]));\n\
    \        if(std::uint64_t(tree[1].first)<out.cost)out={std::uint64_t(tree[1].first),tree[1].second,k};}\n\
    \    return out;\n}\n\nstruct QuadraticEndSortResult{std::uint64_t cost;int prefix_length,suffix_length;bool\
    \ prefix_first;};\n// At most one prefix sort and one suffix sort, chosen lengths\
    \ may overlap.\n// A length L sort costs L^2.\ninline QuadraticEndSortResult minimum_quadratic_prefix_suffix_sort(const\
    \ std::vector<int>& a){\n    using U=std::uint64_t;int n=detail::size(a.size());std::vector<int>\
    \ order(n),rank(n);std::iota(order.begin(),order.end(),0);\n    std::stable_sort(order.begin(),order.end(),[&](int\
    \ i,int j){return a[i]<a[j];});for(int i=0;i<n;++i)rank[order[i]]=i;\n    auto\
    \ solve=[&](const std::vector<int>& p,bool prefix_first){\n        std::vector<unsigned\
    \ char> used(n);std::vector<int> next_wrong(n+1,n);for(int i=n-1;i>=0;--i)next_wrong[i]=p[i]==i?next_wrong[i+1]:i;\n\
    \        int mex=0;QuadraticEndSortResult best{std::numeric_limits<U>::max(),0,0,prefix_first};\n\
    \        for(int len=0;len<=n;++len){\n            if(len){used[p[len-1]]=1;while(mex<n&&used[mex])++mex;}\n\
    \            int s=mex==len?next_wrong[len]:mex,other=n-s;U cost=U(len)*len+U(other)*other;\n\
    \            if(cost<best.cost){best.cost=cost;best.prefix_length=prefix_first?len:other;best.suffix_length=prefix_first?other:len;}\n\
    \        }\n        return best;\n    };\n    auto x=solve(rank,true);std::reverse(rank.begin(),rank.end());for(int&\
    \ v:rank)v=n-1-v;auto y=solve(rank,false);return x.cost<=y.cost?x:y;\n}\n} //\
    \ namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstrainedSortingCosts.hpp
  requiredBy:
  - tests/sequence_perm2_08_samples.cpp
  - tests/sequence_perm2_08.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstrainedSortingCosts.hpp
layout: document
title: "\u96A3\u63A5\u30DE\u30FC\u30AB\u30FC\u4ED8\u304D\u518D\u633F\u5165\u30FB\u4E8C\
  \u7FA4\u306E\u5024\u5206\u96E2\u30FB\u533A\u9593\u30BD\u30FC\u30C8\u8CBB\u7528"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstrainedSortingCosts.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimum_marker_guarded_relocation_counts({2,0,1})==std::vector<int>({1,1,1}));
    auto s=minimum_weighted_permutation_separation({2,0,1},{7,1,4});
    assert(s.cost==4);
    assert(minimum_quadratic_prefix_suffix_sort({1,0}).cost==4);
}
~~~

<a id="minimum-relocations-with-inserted-marker-budgets"></a>

## 指定マーカーの隣接要素のみを再挿入する最小整列回数

置換 P に対し、K個までの固定マーカーを任意位置に挿入できる。マーカーに隣接した値のみを任意位置へ再挿入し、最後はマーカーを捨てて整列する。全K=1,…,Nについて最小移動数を求める。

`minimum_marker_guarded_relocation_counts(p,limit=2000)`：各Kの最小移動数。既定N≤2000、上限4000。

移動しない値は増加部分列でなければならない。元の連続した移動対象runは未移動値の間にあり、各runから取り出すためには少なくとも1個のマーカーが必要。逆にrun内に1個置けば全部移動できる。末尾位置と削除run数のDPにおいて、直前の保持位置との隣接遷移は無料、離れた増加遷移はrun数1増加。後者の最大値を配列状BITで値ごとに求める。時間 $O(N^2\log N)$、空間 $O(N^2)$。[CF1839 D](https://codeforces.com/problemset/problem/1839/D)。

<a id="weighted-two-group-permutation-separation"></a>

## 接頭辞・接尾辞の二群を値で分離する最小移動費用

置換 P を非空の接頭辞・接尾辞の2群に分けた後、各項を指定費用で他方へ移せる。最終的に左群の全値が右群の全値より小さい状態へする最小費用を求める（最終一方空も可）。

`minimum_weighted_permutation_separation(p,weight)`：最小費用、初期切断境界、最終左群の値個数。

最終左群の値を $0,\ldots,k-1$ に固定する。初期切断候補すべての現在費用を区間木に載せ、kを増やすと値kの位置より左の切断は費用を加算、右の切断は減算する。この一括更新と最小値・最小位置を保持して全kを走査。時間 $O(N\log N)$、空間 $O(N)$。[CF1295 E](https://codeforces.com/problemset/problem/1295/E)。

<a id="minimum-quadratic-cost-one-prefix-one-suffix-sort"></a>

## 接頭辞・接尾辞ソートを各高々一度使う最小二乗費用

整数列 A を長さLの接頭辞・接尾辞ソートで整列する。各種類は高々1回、費用はソート長の二乗。実行順序と長さを選んで総費用を最小化する。

`minimum_quadratic_prefix_suffix_sort(a)`：最小費用、接頭辞・接尾辞長（0なら省略）と実行順。

安定順位に置換化し、先に接頭辞長Lを整列したとき、冒頭から正しい最大範囲を調べる。先頭L項に含まれる最小の欠損順位mexまでは一致し、mex=Lなら以降元から正しい項も延長できる。残る接尾辞だけを整列する最小長が決まるので、全Lを走査する。逆順の操作は順位と添字をともに反転して同じ方法。時間 $O(N\log N)$、空間 $O(N)$。[CF2041 M](https://codeforces.com/problemset/problem/2041/M)。
