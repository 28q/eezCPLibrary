---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_02.cpp
    title: tests/sequence_perm2_02.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_02_samples.cpp
    title: tests/sequence_perm2_02_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdvancedMoves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdvancedMoves.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationAdvancedMoves.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdvancedMoves.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdvancedMoves.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"InversionCount.hpp\"\
    \n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstdint>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <vector>\n\nnamespace eez::daily::arrangement {\n// Inversions\
    \ may be swapped at ANY distance, always in the decreasing direction.\ninline\
    \ bool arbitrary_inversion_swaps_reachable(const std::vector<int>& p,const std::vector<int>&\
    \ q) {\n    if(p.size()!=q.size()) return false;\n    detail::permutation(p);detail::permutation(q);int\
    \ n=int(p.size());\n    auto tree=eez::daily::make_lazy_segment_tree<int>(std::vector<int>(n),n+1,\n\
    \        [](int a,int b){return std::min(a,b);},[](int f,int s){return s+f;},[](int\
    \ a,int b){return a+b;});\n    for(int i=0;i<n;++i) {\n        tree.apply(q[i],n,1);tree.apply(p[i],n,-1);\n\
    \        if(tree.all_fold()<0) return false;\n    }\n    return true;\n}\nstruct\
    \ ArbitraryInversionSwapPlan {bool reachable,complete;std::vector<Swap> moves;};\n\
    inline ArbitraryInversionSwapPlan arbitrary_inversion_swap_plan(std::vector<int>\
    \ p,const std::vector<int>& q,\n        std::size_t move_budget=1000000) {\n \
    \   if(!arbitrary_inversion_swaps_reachable(p,q)) return {false,true,{}};\n  \
    \  std::vector<Swap> moves;int n=int(p.size());\n    for(int i=0;i<n;++i) while(p[i]!=q[i])\
    \ {\n        if(moves.size()>=move_budget) return {true,false,std::move(moves)};\n\
    \        int j=i+1;\n        while(j<n&&(p[j]<q[i]||p[j]>=p[i])) ++j;\n      \
    \  if(j==n) throw std::logic_error(\"inversion swap invariant\");\n        std::swap(p[i],p[j]);moves.emplace_back(i,j);\n\
    \    }\n    return {true,true,std::move(moves)};\n}\n\n// A location can participate\
    \ only while its current token weighs less than cap[i].\ninline std::optional<std::vector<Swap>>\
    \ minimum_capacity_guarded_sort(std::vector<int> p,\n        const std::vector<int>&\
    \ cap,const std::vector<int>& weight) {\n    detail::permutation(p);int n=int(p.size());\n\
    \    if(cap.size()!=p.size()||weight.size()!=p.size()) throw std::invalid_argument(\"\
    capacity shape\");\n    std::vector<int> pos(n),order(n);std::iota(order.begin(),order.end(),0);\n\
    \    for(int i=0;i<n;++i) {\n        if(p[i]!=i&&weight[p[i]]>=cap[i]) return\
    \ std::nullopt;\n        pos[p[i]]=i;\n    }\n    std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){return cap[i]<cap[j];});\n    std::vector<Swap> ops;\n    for(int i:order)\
    \ if(p[i]!=i) {\n        int j=pos[i],x=p[i];std::swap(p[i],p[j]);pos[i]=i;pos[x]=j;ops.emplace_back(i,j);\n\
    \    }\n    return ops;\n}\n\n// At step t insert the chosen zero-based position\
    \ j itself at position j.\ninline std::optional<std::vector<int>> position_valued_insertion_history(const\
    \ std::vector<int>& goal) {\n    int n=detail::size(goal.size());using X=std::pair<int,int>;\n\
    \    std::vector<X> data;data.reserve(n);\n    for(int i=0;i<n;++i) {\n      \
    \  if(goal[i]<0||goal[i]>i) return std::nullopt;\n        data.emplace_back(goal[i]-i,i);\n\
    \    }\n    const X dead{-2*n-1,-1};\n    auto tree=eez::daily::make_lazy_segment_tree<int>(std::move(data),dead,\n\
    \        [](X a,X b){return std::max(a,b);},[](int f,X s){s.first+=f;return s;},[](int\
    \ a,int b){return a+b;});\n    std::vector<int> ops;\n    for(int t=0;t<n;++t)\
    \ {\n        auto [d,i]=tree.all_fold();\n        if(d!=0||i<0) return std::nullopt;\n\
    \        ops.push_back(goal[i]);tree.set(i,dead);tree.apply(i+1,n,1);\n    }\n\
    \    std::reverse(ops.begin(),ops.end());return ops;\n}\n\n// Select l<r with\
    \ equal endpoint VALUES; rotate [l,r] left by one.\ninline bool equal_endpoint_left_rotations_reachable(const\
    \ std::vector<int>& a,const std::vector<int>& b) {\n    if(a.size()!=b.size())\
    \ return false;\n    int n=detail::size(a.size()),i=n-1,j=n-1;\n    std::map<int,int>\
    \ reserve;\n    while(i>=0) {\n        if(j>=0&&a[i]==b[j]) {--i;--j;}\n     \
    \   else if(j>=0&&j+1<n&&b[j]==b[j+1]) {++reserve[b[j]];--j;}\n        else if(reserve[a[i]]>0)\
    \ {--reserve[a[i]];--i;}\n        else return false;\n    }\n    return j<0;\n\
    }\n\nstruct DisjointSwapLexOrder {std::vector<int> permutation;std::vector<Swap>\
    \ swaps;};\n// At most k arbitrary swaps and no position may participate twice.\n\
    inline DisjointSwapLexOrder least_permutation_disjoint_swap_budget(std::vector<int>\
    \ p,std::uint64_t k) {\n    detail::permutation(p);int n=int(p.size());std::vector<int>\
    \ pos(n);\n    std::vector<unsigned char> used(n);std::set<int> avail;std::vector<Swap>\
    \ ops;\n    for(int i=0;i<n;++i){pos[p[i]]=i;avail.insert(i);}\n    for(int i=0;i<n;++i)\
    \ if(!used[i]) {\n        int x=p[i],v=*avail.begin();\n        if(k&&v<x) {\n\
    \            int j=pos[v];used[j]=1;std::swap(p[i],p[j]);ops.emplace_back(i,j);avail.erase(v);--k;\n\
    \        }\n        avail.erase(x);\n    }\n    return {std::move(p),std::move(ops)};\n\
    }\n\nstruct ArbitraryLexBoundPlan {std::vector<int> result;std::vector<Swap> swaps;};\n\
    // Minimum arbitrary swaps to make p lexicographically strictly smaller than q.\n\
    inline std::optional<ArbitraryLexBoundPlan> minimum_arbitrary_swaps_below_lex_bound(\n\
    \        std::vector<int> p,const std::vector<int>& q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    detail::permutation(p);detail::permutation(q);int\
    \ n=int(p.size());\n    std::vector<int> pos(n),start(n),end(n);std::iota(start.begin(),start.end(),0);end=start;\n\
    \    std::set<int> unused;\n    for(int i=0;i<n;++i){pos[p[i]]=i;unused.insert(i);}\n\
    \    int cost=0,best=n+1,cut=-1,want=-1;\n    // Earlier fixed targets are directed\
    \ arcs from original token positions to\n    // their required destinations. Open\
    \ paths have unique free head and tail.\n    for(int i=0;i<n;++i) {\n        int\
    \ close_value=p[end[i]];\n        if(close_value<q[i]) {\n            if(cost<best){best=cost;cut=i;want=close_value;}\n\
    \        } else if(!unused.empty()&&*unused.begin()<q[i]&&cost+1<best) {\n   \
    \         best=cost+1;cut=i;want=*unused.begin();\n        }\n        int src=pos[q[i]],tail=end[i];\n\
    \        if(src!=tail) {\n            ++cost; int head=start[src];end[head]=tail;start[tail]=head;\n\
    \        }\n        unused.erase(q[i]);\n    }\n    if(cut<0) return std::nullopt;\n\
    \    std::vector<Swap> ops;\n    for(int i=0;i<=cut;++i) {\n        int v=i==cut?want:q[i];\n\
    \        if(p[i]!=v) {\n            int j=pos[v],old=p[i];std::swap(p[i],p[j]);pos[v]=i;pos[old]=j;ops.emplace_back(i,j);\n\
    \        }\n    }\n    return ArbitraryLexBoundPlan{std::move(p),std::move(ops)};\n\
    }\n\n// Binary input, arbitrary swaps; each operation crosses any pair of positions.\n\
    inline std::optional<std::vector<Swap>> minimum_binary_alternating_arbitrary_swaps(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());for(int x:a)if(x!=0&&x!=1)throw\
    \ std::invalid_argument(\"binary sequence\");\n    std::optional<std::vector<Swap>>\
    \ best;\n    for(int bit:{0,1}) {\n        std::vector<int> wrong[2];\n      \
    \  for(int i=0;i<n;++i) if(a[i]!=(bit^(i&1))) wrong[a[i]].push_back(i);\n    \
    \    if(wrong[0].size()!=wrong[1].size()) continue;\n        std::vector<Swap>\
    \ moves;\n        for(std::size_t j=0;j<wrong[0].size();++j)moves.emplace_back(wrong[0][j],wrong[1][j]);\n\
    \        if(!best||moves.size()<best->size()) best=std::move(moves);\n    }\n\
    \    return best;\n}\n\nstruct WeightedReinsertionSort {\n    std::int64_t cost;\n\
    \    std::vector<int> kept; // increasing VALUES which never move\n};\ninline\
    \ WeightedReinsertionSort minimum_weighted_reinsertion_sort(const std::vector<int>&\
    \ p,\n        const std::vector<int>& any,const std::vector<int>& front,const\
    \ std::vector<int>& back) {\n    detail::permutation(p);int n=int(p.size());\n\
    \    if(any.size()!=p.size()||front.size()!=p.size()||back.size()!=p.size()) throw\
    \ std::invalid_argument(\"cost shape\");\n    std::vector<int> pos(n),parent(n,-1);\n\
    \    std::vector<std::int64_t> pref(n+1),left(n+1),right(n+1),dp(n);\n    for(int\
    \ i=0;i<n;++i) {\n        if(any[i]<0||front[i]<0||back[i]<0) throw std::invalid_argument(\"\
    negative movement cost\");\n        pos[p[i]]=i;pref[i+1]=pref[i]+any[i];left[i+1]=left[i]+std::min(any[i],front[i]);\n\
    \    }\n    for(int i=n-1;i>=0;--i)right[i]=right[i+1]+std::min(any[i],back[i]);\n\
    \    if(!n)return {0,{}};\n    using Entry=std::pair<std::int64_t,int>;\n    const\
    \ Entry inf{std::int64_t(1)<<60,-1};\n    auto op=[](Entry a,Entry b){return std::min(a,b);};\n\
    \    eez::daily::SegmentTree<Entry,decltype(op)> tree(n,inf,op);\n    std::int64_t\
    \ best=inf.first;int finish=-1;\n    for(int i=0;i<n;++i) {\n        dp[i]=left[i];\n\
    \        auto t=tree.fold(0,pos[i]);\n        if(t.second>=0&&pref[i]+t.first<dp[i])\
    \ {dp[i]=pref[i]+t.first;parent[i]=t.second;}\n        tree.set(pos[i],{dp[i]-pref[i+1],i});\n\
    \        if(dp[i]+right[i+1]<best){best=dp[i]+right[i+1];finish=i;}\n    }\n \
    \   std::vector<int> anchors;\n    for(int i=finish;i>=0;i=parent[i])anchors.push_back(i);\n\
    \    std::reverse(anchors.begin(),anchors.end());\n    return {best,std::move(anchors)};\n\
    }\n\nstruct StableMergeInversionPlan {std::uint64_t inversions;std::vector<bool>\
    \ from_second;};\n// Merge two fixed sequences without changing either one's internal\
    \ order.\ninline StableMergeInversionPlan minimum_inversion_stable_merge(const\
    \ std::vector<int>& a,const std::vector<int>& b,\n        std::size_t cell_budget=10000000)\
    \ {\n    int n=detail::size(a.size()),m=detail::size(b.size());\n    if(std::size_t(n+1)>cell_budget/std::size_t(m+1))\
    \ throw std::length_error(\"merge DP cell budget\");\n    std::vector<unsigned\
    \ char> parent(std::size_t(n+1)*(m+1));\n    std::vector<std::uint64_t> prev(m+1),cur(m+1);\n\
    \    std::vector<int> greater_a(m);\n    for(int j=1;j<=m;++j)parent[j]=2;\n \
    \   for(int i=1;i<=n;++i) {\n        for(int j=0;j<m;++j) greater_a[j]+=a[i-1]>b[j];\n\
    \        int greater_b=0;cur[0]=0;parent[std::size_t(i)*(m+1)]=1;\n        for(int\
    \ j=1;j<=m;++j) {\n            greater_b+=b[j-1]>a[i-1];\n            auto x=prev[j]+greater_b,y=cur[j-1]+greater_a[j-1];\n\
    \            if(x<=y){cur[j]=x;parent[std::size_t(i)*(m+1)+j]=1;}\n          \
    \  else {cur[j]=y;parent[std::size_t(i)*(m+1)+j]=2;}\n        }\n        prev.swap(cur);\n\
    \    }\n    std::vector<bool> order;\n    for(int i=n,j=m;i||j;) {\n        bool\
    \ b_side=parent[std::size_t(i)*(m+1)+j]==2;\n        order.push_back(b_side);if(b_side)--j;else\
    \ --i;\n    }\n    std::reverse(order.begin(),order.end());\n    return {prev[m]+eez::daily::inversion_count(a)+eez::daily::inversion_count(b),std::move(order)};\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationAdvancedMoves.hpp
  requiredBy:
  - tests/sequence_perm2_02_samples.cpp
  - tests/sequence_perm2_02.cpp
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationAdvancedMoves.hpp
layout: document
title: "\u9006\u8EE2\u5BFE\u4EA4\u63DB\u30FB\u95BE\u5024\u4ED8\u304D\u4EA4\u63DB\u30FB\
  \u633F\u5165\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdvancedMoves.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(arbitrary_inversion_swaps_reachable({2,1,0},{0,1,2}));
    auto r = minimum_capacity_guarded_sort({2,3,1,0},{3,4,8,6},{5,3,1,3});
    assert(r && r->size()==3);
    auto h=position_valued_insertion_history({0,1,0});
    assert(h && h->size()==3);
}
~~~

<a id="arbitrary-inversion-only-swap-reachability"></a>

## 逆転対 i<j, P[i]>P[j] の任意交換による到達判定

2置換 P,Q が与えられる。i<j かつ現在 P[i]>P[j] の任意位置交換だけで Q にできるか判定する。

`arbitrary_inversion_swaps_reachable(p,q); arbitrary_inversion_swap_plan(p,q,move_budget=1000000)`：到達判定。手順版は reachable・complete・交換列（予算超過は reachable=true, complete=false、途中までの列）。

必要十分条件は全prefix・値閾値で $P$ の閾値以下の要素数が $Q$ 以下であること（強Bruhat順序）。交換はこの差を改善する。各prefixを追加するたび2つの値suffixの加減算を行い、最小値が負にならないか検査する。十分性：先頭から一致させ、最初の不一致で $P_i>Q_i$。右の最初の $Q_i\le P_j<P_i$ と交換すると、間のprefixにこの値域のP項が存在しないため全閾値条件が保たれる。これを繰返して $Q_i$ に到達する。判定時間 $O(N\log N)$、空間 $O(N)$。手順出力は $K$ 手に対し $O(N\log N+NK)$、手数最小の保証なし。

<a id="capacity-fatigue-permutation-sort"></a>

## 位置・値ごとの不等式制約付き任意交換整列

置換 P と位置ごとの整数 A[i]、値ごとの整数 B[x] に対し、両端それぞれで B[P[i]]<A[i] を満たす2位置だけを交換して昇順にする。

`minimum_capacity_guarded_sort(p,cap,weight)`：可否と最短任意交換列。

初期状態で不一致かつ参加できない位置があれば不可。残りは耐荷重の小さい位置から、自分の正しい値を持つ未確定位置と交換する。一時的に相手へ渡る荷重は小さい耐荷重側で持てていたので相手でも持てる。確定位置は二度と使用しないので最後に疲れても問題ない。各交換は置換サイクルを1本増やし、$N-\#cycles$ 手の下界を達成。[ARC111 C](https://atcoder.jp/contests/arc111/tasks/arc111_c)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="inverse-position-valued-insertion"></a>

## 長さが増える列への位置 j・値 j の挿入列復元

空列から、現在の位置 j に値 j を挿入する操作を繰り返す（0始まり）。指定列と一致する手順を求める。

`position_valued_insertion_history(goal)`：時系列の挿入位置、または nullopt。

逆操作で取り除けるのは値が現在位置と一致する項。全項について値が現在位置以下であることは必要。最も右の一致項を消すと、それより右は不等号が狭義だったので位置が1減っても必要条件を保つ。左端は必ず値0なので、一致項が尽きない。値−位置の最大と最右位置を遅延セグ木で管理し、削除後のsuffixに1加える。[AGC032 A](https://atcoder.jp/contests/agc032/tasks/agc032_a)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="equal-endpoint-left-rotation-reachability"></a>

## 両端値が等しい区間の単位左回転で一致

整数列 A,B に対し、値が等しい両端 i<j の区間を左に1個回す操作を何度でも行い、A を B に一致できるか判定する。

`equal_endpoint_left_rotations_reachable(a,b)`：厳密な可否（最小手数は求めない）。

逆操作では隣接した同値の片方をさらに左へ動かせる。A,B を右から照合し、Bの同じ値の連続部分から余分な出現を保留できる。Aの次の値はBの次の値との直接一致を優先し、できなければ保留同値で満たす。この選択は右側での一致を失わず、保留は合法な逆操作で左へ移せるので必要十分。[CF1672 D](https://codeforces.com/problemset/problem/1672/D?mobile=false)。時間 $O(N\log N)$、空間 $O(N)$（値ごと保留数）。

<a id="least-permutation-disjoint-swaps-budget"></a>

## 各添字高々1回かつ任意交換高々 K 回の辞書順最小置換

置換 P と K に対し、任意の2位置を高々 K 回交換する。各位置は交換に高々一度しか使えない。

`least_permutation_disjoint_swap_budget(p,k)`：辞書順最小の置換と合法な交換列。

左から未使用位置を見て、その位置を改善できる未使用の最小値があれば交換する。最初の違いを小さくすることは残りのどんな選択にも優先し、その最小値との交換は一意。両位置を確定して候補集合から消す。既に最小なら交換しなくてよい。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimum-arbitrary-swaps-lex-bound"></a>

## 辞書順上界を厳密に下回る最小任意交換

2置換 P,Q が与えられる。P の任意2位置交換で、辞書順で厳密に Q 未満となる最小回数を求める。

`minimum_arbitrary_swaps_below_lex_bound(p,q)`：最少手の交換列と結果、または nullopt。

最初の不一致の前は Q のprefixと一致する必要がある。元トークン位置から確定先への部分写像を有向辺で考える。成分は有向道・閉サイクルで、必要最小交換数は辺数から閉サイクル数を引いた値。未確定位置 $i$ から後続する道の終点が持つトークンで閉路にすれば追加0手、その他の未使用値なら追加1手。prefixを1項伸ばすときも始終点を更新できる。各位置で Q より小さい値を使える最少費用を比較し、最適prefixと末尾値を通常交換で復元する。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimum-arbitrary-swaps-to-alternate-classes"></a>

## 二値列を任意交換で交互列にする最小回数

0と1の列を任意の2位置の交換によって交互列にする。最初のビットは自由。

`minimum_binary_alternating_arbitrary_swaps(a)`：最短任意交換の位置対列、または nullopt。

先頭のビットを固定すると全目標が決まる。各交換は異なる種類の2不一致位置を直すことができ、全不一致数の半分が下界。誤って0の位置・誤って1の位置をそれぞれ列挙し、数が同じなら一対一に交換して達成する。2種類の先頭を比較する。[LC1864](https://leetcode.com/problems/minimum-number-of-swaps-to-make-the-binary-string-alternating/)。隣接交換ではなく任意位置。時間・空間 $O(N)$。

<a id="weighted-end-or-arbitrary-reinsertion-sort"></a>

## 任意位置・先頭・末尾の値別移動費用による最小整列費用

置換に対し値ごとに任意位置・先頭・末尾に移動する3つの非負費用 A,B,C が与えられる。昇順整列の最小費用を求める。

`minimum_weighted_reinsertion_sort(p,any,front,back)`：最小費用と動かさずに残す値の増加列。

一度も移動しない値は元の列の増加部分列。最初の固定値より小さければ任意移動か先頭移動の安い方、最後より大きければ任意移動か末尾移動の安い方を使える。2固定値の間に入る動値は任意移動が必要。固定値 $i$ を末尾とするDPを値の昇順で処理し、前の固定値 $j<i$ かつ $pos(j)<pos(i)$ から区間の $A$ 費用和を追加する。累積和と位置セグ木の最小値で集約し、親を保存する。[ABC201 F](https://atcoder.jp/contests/abc201/tasks/abc201_f)。時間 $O(N\log N)$、空間 $O(N)$、費用は64ビット。

<a id="minimum-inversion-stable-interleaving"></a>

## 二列の相対順序を保つマージでの最小転倒数

2つの整数列 A,B を各列内部の順序を変えずに混ぜ、最終列の転倒数を最小化する。

`minimum_inversion_stable_merge(a,b,cell_budget=10000000)`：最小転倒数と各出力位置がB由来かのフラグ。既定DPセル予算10000000。

内部転倒数は不変。DPの状態 $(i,j)$ はA,Bから使った項数。次のA項を置くと既に置いたBのそれより大きい項との転倒が増える。Bを置く場合も同様。各行を走査するとこれらの個数を累積更新できる。最小遷移の親フラグで混ぜる順を戻す。時間 $O(NM+N\log N+M\log M)$、空間 $O((N+1)(M+1))$。空配列も可。
