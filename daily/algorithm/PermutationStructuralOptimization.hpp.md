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
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_04.cpp
    title: tests/sequence_perm2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_04_samples.cpp
    title: tests/sequence_perm2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationStructuralOptimization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationStructuralOptimization.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationStructuralOptimization.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationStructuralOptimization.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationStructuralOptimization.hpp\n\
    #pragma once\n#include \"PermutationRestrictedMovePlans.hpp\"\n#include \"../graph/MaxFlow.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cstdint>\n\
    #include <cstdlib>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily::arrangement {\nstruct CutReorderEditResult\
    \ {std::int64_t cost;std::vector<Interval> block_order;};\n// Pay C per cut, reorder\
    \ blocks arbitrarily, then pay absolute element changes.\ninline CutReorderEditResult\
    \ minimum_cut_reorder_edit_cost(const std::vector<std::int64_t>& a,\n        const\
    \ std::vector<std::int64_t>& b,std::int64_t cut_cost) {\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"cut reorder lengths\");\n    int n=detail::size(a.size());\n\
    \    if(n>22)throw std::length_error(\"cut-reorder subset DP N>22\");\n    constexpr\
    \ std::int64_t lim=1000000000000000LL;\n    if(cut_cost<0||cut_cost>lim)throw\
    \ std::invalid_argument(\"cut cost\");\n    for(auto x:a)if(x<-lim||x>lim)throw\
    \ std::invalid_argument(\"cut reorder value\");\n    for(auto x:b)if(x<-lim||x>lim)throw\
    \ std::invalid_argument(\"cut reorder value\");\n    if(!n)return {0,{}};\n  \
    \  unsigned all=1U<<n;constexpr auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> dp(all,inf);std::vector<unsigned short> parent(all);\n\
    \    dp[0]=0;\n    for(unsigned mask=0;mask<all;++mask)if(dp[mask]!=inf) {\n \
    \       int k=std::popcount(mask);unsigned free=(all-1)^mask;\n        for(unsigned\
    \ starts=free;starts;starts&=starts-1) {\n            int l=std::countr_zero(starts);unsigned\
    \ to=mask;\n            std::int64_t cost=dp[mask]+(mask?cut_cost:0);\n      \
    \      for(int r=l;r<n&&((free>>r)&1U);++r) {\n                to|=1U<<r;cost+=std::abs(a[r]-b[k+r-l]);\n\
    \                if(cost<dp[to]){dp[to]=cost;parent[to]=static_cast<unsigned short>((l<<5)|(r+1));}\n\
    \            }\n        }\n    }\n    CutReorderEditResult out{dp.back(),{}};\n\
    \    for(unsigned s=all-1;s;) {\n        int l=parent[s]>>5,r=parent[s]&31;\n\
    \        out.block_order.emplace_back(l,r);s^=((1U<<(r-l))-1)<<l;\n    }\n   \
    \ std::reverse(out.block_order.begin(),out.block_order.end());return out;\n}\n\
    \nstruct DirectionRotationSortResult {std::uint64_t cost;std::vector<int> unmoved_values;};\n\
    // Left unit rotation moves the first element right (cost rightward_cost);\n//\
    \ right unit rotation moves the last element left (cost leftward_cost).\ninline\
    \ DirectionRotationSortResult minimum_directional_rotation_sort(const std::vector<int>&\
    \ p,\n        std::uint64_t rightward_cost,std::uint64_t leftward_cost,int limit=5000)\
    \ {\n    detail::permutation(p);int n=int(p.size());\n    if(n>limit||n>5000)throw\
    \ std::length_error(\"directional rotation quadratic budget\");\n    if(rightward_cost>1000000000000ULL||leftward_cost>1000000000000ULL)throw\
    \ std::invalid_argument(\"rotation cost bound\");\n    auto pos=move_detail::inverse(p);\n\
    \    std::size_t stride=std::size_t(n)+1;\n    std::vector<std::uint16_t> pref(stride*stride);\n\
    \    auto idx=[&](int v,int x){return std::size_t(v)*stride+std::size_t(x);};\n\
    \    for(int v=0;v<n;++v)for(int x=0;x<=n;++x)pref[idx(v+1,x)]=pref[idx(v,x)]+(pos[v]<x);\n\
    \    const std::uint64_t inf=std::numeric_limits<std::uint64_t>::max();\n    std::vector<std::uint64_t>\
    \ dp(n+2,inf);std::vector<int> parent(n+2,-1);dp[0]=0;\n    for(int a=-1;a<n;++a)\
    \ {\n        int x=a<0?-1:pos[a];\n        if(dp[a+1]==inf)continue;\n       \
    \ for(int b=a+1;b<=n;++b) {\n            int y=b==n?n:pos[b];if(x>=y)continue;\n\
    \            int total=b-a-1,left=x<0?0:pref[idx(b,x)]-pref[idx(a+1,x)];\n   \
    \         int y1=std::min(y+1,n),right=total-(pref[idx(b,y1)]-pref[idx(a+1,y1)]);\n\
    \            std::uint64_t cand=dp[a+1]+std::uint64_t(left)*rightward_cost+\n\
    \                std::uint64_t(right)*leftward_cost+std::uint64_t(total-left-right)*std::min(rightward_cost,leftward_cost);\n\
    \            if(cand<dp[b+1]){dp[b+1]=cand;parent[b+1]=a+1;}\n        }\n    }\n\
    \    DirectionRotationSortResult out{dp.back(),{}};\n    for(int at=parent.back();at>0;at=parent[at])out.unmoved_values.push_back(at-1);\n\
    \    std::reverse(out.unmoved_values.begin(),out.unmoved_values.end());return\
    \ out;\n}\n\nstruct CycleChoiceHammingResult {int distance;std::vector<int> first,second;};\n\
    // Each output entry chooses identity or supplied permutation; each output is\
    \ a permutation.\ninline CycleChoiceHammingResult maximum_cycle_choice_hamming_distance(const\
    \ std::vector<int>& a,const std::vector<int>& b) {\n    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"cycle choice lengths\");\n    int n=int(a.size()),count=0;\n\
    \    auto label=[&](const std::vector<int>& p){\n        std::vector<int> id(n,-1);\n\
    \        for(int i=0;i<n;++i)if(id[i]<0){for(int j=i;id[j]<0;j=p[j])id[j]=count;++count;}\n\
    \        return id;\n    };\n    auto x=label(a),y=label(b);int s=count,t=s+1,always=0;\n\
    \    MaxFlow flow(t+1);\n    for(int i=0;i<n;++i) {\n        bool af=a[i]==i,bf=b[i]==i;\n\
    \        if(af&&bf)++always;\n        else if(af)flow.add_edge(y[i],t,1);\n  \
    \      else if(bf)flow.add_edge(s,x[i],1);\n        else if(a[i]==b[i]){flow.add_edge(x[i],y[i],1);flow.add_edge(y[i],x[i],1);}\n\
    \        else flow.add_edge(y[i],x[i],1);\n    }\n    int equal=always+int(flow.flow(s,t));auto\
    \ reachable=flow.min_cut(s);\n    CycleChoiceHammingResult out{n-equal,std::vector<int>(n),std::vector<int>(n)};\n\
    \    for(int i=0;i<n;++i){out.first[i]=reachable[x[i]]?a[i]:i;out.second[i]=reachable[y[i]]?i:b[i];}\n\
    \    return out;\n}\n\nstruct MountainSwapResult {std::uint64_t count;std::vector<int>\
    \ mountain;};\n// Strictly rising up to the maximum, strictly falling afterwards.\n\
    // If peak_position is supplied, exactly that many values must be on its left.\n\
    inline MountainSwapResult minimum_adjacent_mountain_swaps(const std::vector<int>&\
    \ p,\n        std::optional<int> peak_position=std::nullopt) {\n    detail::permutation(p);int\
    \ n=int(p.size());\n    if(peak_position&&(*peak_position<0||*peak_position>=n))throw\
    \ std::invalid_argument(\"mountain peak position\");\n    if(!n)return {0,{}};\n\
    \    auto pos=move_detail::inverse(p);FenwickTree<int> bit(std::vector<int>(n,1));\n\
    \    std::vector<std::pair<int,int>> diff;std::uint64_t cost=0;\n    std::vector<unsigned\
    \ char> left(n-1);\n    for(int x=0;x<n-1;++x) {\n        int before=bit.prefix_sum(pos[x]),after=n-x-1-before;\n\
    \        cost+=after;diff.emplace_back(before-after,x);bit.add(pos[x],-1);\n \
    \   }\n    std::sort(diff.begin(),diff.end());\n    int k=peak_position.value_or(int(std::lower_bound(diff.begin(),diff.end(),std::pair<int,int>{0,-1})-diff.begin()));\n\
    \    std::int64_t signed_cost=static_cast<std::int64_t>(cost);\n    for(int i=0;i<k;++i){signed_cost+=diff[i].first;left[diff[i].second]=1;}\n\
    \    MountainSwapResult out{std::uint64_t(signed_cost),{}};out.mountain.reserve(n);\n\
    \    for(int x=0;x<n-1;++x)if(left[x])out.mountain.push_back(x);\n    out.mountain.push_back(n-1);for(int\
    \ x=n-2;x>=0;--x)if(!left[x])out.mountain.push_back(x);\n    return out;\n}\n\n\
    struct CircularArbitrarySortResult {int shift;std::vector<Swap> swaps;};\n// Target\
    \ can be any cyclic rotation of the increasing permutation.\ninline CircularArbitrarySortResult\
    \ minimum_circular_arbitrary_sort(const std::vector<int>& p,\n        std::uint64_t\
    \ cell_budget=100000000) {\n    detail::permutation(p);int n=int(p.size());if(!n)return\
    \ {0,{}};\n    if(std::uint64_t(n)*n>cell_budget)throw std::length_error(\"circular\
    \ transposition budget\");\n    int best=n,shift=0;std::vector<int> seen(n,-1);\n\
    \    for(int s=0;s<n;++s){\n        int cycles=0;\n        for(int i=0;i<n;++i)if(seen[i]!=s){\n\
    \            ++cycles;\n            for(int j=i;seen[j]!=s;){seen[j]=s;int k=p[j]-s;j=k<0?k+n:k;}\n\
    \        }\n        if(n-cycles<best){best=n-cycles;shift=s;}\n    }\n    CircularArbitrarySortResult\
    \ out{shift,{}};auto a=p,pos=move_detail::inverse(p);\n    for(int i=0;i<n;++i){int\
    \ x=(i+shift)%n;if(a[i]!=x){int j=pos[x];out.swaps.emplace_back(i,j);std::swap(a[i],a[j]);pos[a[i]]=i;pos[a[j]]=j;}}\n\
    \    return out;\n}\n\n// Each step adds a permutation of the integers 1,...,N,\
    \ componentwise.\ninline std::optional<std::vector<std::vector<int>>> equalize_by_permutation_additions(\n\
    \        const std::vector<int>& a,std::uint64_t witness_cells=10000000) {\n \
    \   int n=detail::size(a.size());std::vector<std::vector<int>> out;if(n<2)return\
    \ out;\n    std::vector<std::int64_t> b(a.begin(),a.end());\n    std::int64_t\
    \ sum=std::accumulate(b.begin(),b.end(),std::int64_t(0));\n    int rem=int(sum%n);if(rem<0)rem+=n;\n\
    \    auto push=[&](std::vector<int> p){\n        if(std::uint64_t(out.size()+1)*n>witness_cells)throw\
    \ std::length_error(\"permutation addition witness budget\");\n        out.push_back(std::move(p));\n\
    \    };\n    if(rem) {\n        if(n%2||rem!=n/2)return std::nullopt;\n      \
    \  std::vector<int> p(n);std::iota(p.begin(),p.end(),1);\n        for(int i=0;i<n;++i){b[i]+=p[i];sum+=p[i];}push(std::move(p));\n\
    \    }\n    std::int64_t average=sum/n;std::vector<int> deficit,surplus;\n   \
    \ for(int i=0;i<n;++i)if(b[i]<average)deficit.push_back(i);else if(b[i]>average)surplus.push_back(i);\n\
    \    while(!deficit.empty()){\n        int i=deficit.back(),j=surplus.back();std::int64_t\
    \ units=std::min(average-b[i],b[j]-average);\n        if(std::uint64_t(units)>(witness_cells/std::uint64_t(n)-out.size())/2)throw\
    \ std::length_error(\"permutation addition witness budget\");\n        std::vector<int>\
    \ p(n),q(n);p[i]=2;p[j]=1;int rank=3;\n        for(int k=0;k<n;++k)if(k!=i&&k!=j)p[k]=rank++;\n\
    \        for(int k=0;k<n;++k)q[k]=n+1-p[k];\n        std::swap(q[i],q[j]);\n \
    \       for(std::int64_t t=0;t<units;++t){push(p);push(q);}\n        b[i]+=units;b[j]-=units;if(b[i]==average)deficit.pop_back();if(b[j]==average)surplus.pop_back();\n\
    \    }\n    return out;\n}\n\nstruct ParityCompletionResult {int changes;std::vector<int>\
    \ permutation;};\n// -1 represents a missing label. Fill labels from [0,N) exactly\
    \ once.\ninline std::optional<ParityCompletionResult> minimum_parity_change_completion(const\
    \ std::vector<int>& a,\n        std::uint64_t cell_budget=20000000) {\n    int\
    \ n=detail::size(a.size());std::vector<unsigned char> used(n);std::array<std::vector<int>,2>\
    \ missing;\n    for(int x:a)if(x!=-1){if(x<0||x>=n)throw std::invalid_argument(\"\
    partial permutation label\");if(used[x])return std::nullopt;used[x]=1;}\n    for(int\
    \ i=0;i<n;++i)if(!used[i])missing[i&1].push_back(i);\n    int e=int(missing[0].size()),o=int(missing[1].size()),inf=n+1;\n\
    \    if(std::uint64_t(n+1)*(e+1)>cell_budget)throw std::length_error(\"parity\
    \ completion DP budget\");\n    std::vector<std::array<unsigned char,2>> parent(std::size_t(n+1)*(e+1));\n\
    \    auto id=[&](int i,int j){return std::size_t(i)*(e+1)+j;};\n    std::vector<std::array<int,2>>\
    \ dp(e+1,std::array<int,2>{inf,inf}),next=dp;\n    dp[0]={0,0};int holes=0;\n\
    \    for(int i=0;i<n;++i){\n        std::fill(next.begin(),next.end(),std::array<int,2>{inf,inf});\n\
    \        for(int j=0;j<=e;++j)for(int t=0;t<2;++t)if(dp[j][t]<inf)for(int b=0;b<2;++b){\n\
    \            if(a[i]>=0&&(a[i]&1)!=b)continue;\n            int k=j+(a[i]==-1&&b==0),odds=holes-j+(a[i]==-1&&b==1);\n\
    \            if(k>e||odds<0||odds>o)continue;\n            int c=dp[j][t]+(i>0&&b!=t);\n\
    \            if(c<next[k][b]){next[k][b]=c;parent[id(i+1,k)][b]=static_cast<unsigned\
    \ char>(t);}\n        }\n        holes+=a[i]==-1;dp.swap(next);\n    }\n    int\
    \ t=dp[e][0]<=dp[e][1]?0:1;\n    ParityCompletionResult out{dp[e][t],a};\n   \
    \ for(int i=n,j=e;i>0;--i){\n        int prev=parent[id(i,j)][t];\n        if(a[i-1]<0){out.permutation[i-1]=missing[t].back();missing[t].pop_back();if(t==0)--j;}\n\
    \        t=prev;\n    }\n    return out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationStructuralOptimization.hpp
  requiredBy:
  - tests/sequence_perm2_04.cpp
  - tests/sequence_perm2_04_samples.cpp
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationStructuralOptimization.hpp
layout: document
title: "\u30D6\u30ED\u30C3\u30AF\u30FB\u65B9\u5411\u4ED8\u304D\u56DE\u8EE2\u30FB\u30B5\
  \u30A4\u30AF\u30EB\u9078\u629E\u306E\u6700\u9069\u5316"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationStructuralOptimization.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimum_cut_reorder_edit_cost({1,2},{2,1},1).cost==1);
    assert(minimum_directional_rotation_sort({2,0,1},20,30).cost==20);
    assert(minimum_adjacent_mountain_swaps({0,2,1}).count==0);
}
~~~

<a id="minimum-cut-reorder-and-point-edit-cost"></a>

## 区間分割並べ替えと値変更の最小合計費用

整数列 A,B が与えられる。A を任意位置で分割（1切断あたり C）しブロックを任意順に連結する操作と、1項に整数を加える操作（絶対値の費用）で B を実現する最小費用を求める。

`minimum_cut_reorder_edit_cost(a,b,cut_cost)`：最小64ビット費用 cost と元 A の半開区間の並べる順 block_order。N≤22、入力値絶対値・C≤10^15。

最終ラベル順の中に残らない元の隣接境界を各1回は切る必要がある。その最終順を連続な元区間へ分解すれば1回の分割で再現可能。点変更費用は最終対応の差の絶対値でよい。既に割り当てた元位置集合 $S$ をDP状態とし、連続未使用区間を次の B の位置に対応させる。全状態で候補区間の個数は $\sum_{d\ge1}(N-d+1)2^{N-d}=O(N2^N)$ なので時間 $O(N2^N)$、空間 $O(2^N)$。[ABC328 G](https://atcoder.jp/contests/abc328/tasks/abc328_g)。

<a id="minimum-direction-priced-unit-rotation-sort"></a>

## 左右の単位区間回転に異なる費用を設定した最小整列費用

置換 P と非負費用 A,B が与えられる。任意の区間を1つ左に回すと A、右に回すと B が掛かるとき、昇順整列の最小費用を求める。

`minimum_directional_rotation_sort(p,rightward_cost,leftward_cost,limit=5000)`：最小費用 cost と一度も自分を抜き出さない値の増加部分列 unmoved_values。N≤5000、費用≤10^12。

一度も直接移さない値を固定列とすると増加部分列になる。連続する固定値 $u<v$ の間に来るべき値で、初期位置が $u$ より左なら右移動、$v$ より右なら左移動が必要。両固定位置の間なら安い方でよい。安い方向の全要素をまずその方向で目標ギャップの端へ移す（右移動なら値の降順、左なら昇順）。残りは反対側の固定境界の外にあった値なので、逆方向の挿入で正しくできる。各固定値を終点としたDPと2次元累積個数で遷移費を計算する。時間・空間 $O(N^2)$。 [AGC032 D](https://atcoder.jp/contests/agc032/tasks/agc032_d)。

<a id="maximize-hamming-by-cycle-choices"></a>

## 各位置で恒等写像か指定置換を選ぶ二置換の最大ハミング距離

2置換 P,Q が与えられる。各位置 i で i または P[i] を選んで置換 A を、i または Q[i] で置換 B を作る。A,B の異なる位置数を最大化する。

`maximum_cycle_choice_hamming_distance(p,q)`：最大距離 distance と実現する2置換 first,second。

置換を保つためには同じ非自明サイクル内ではすべて P の値を選ぶか、すべて恒等値を選ぶかに限る。P側の選択を $x$、Q側の選択を反転した変数 $z$ とする。両値が非恒等で等しければ一致損失は $x\ne z$、異なれば $(x,z)=(0,1)$ のみ。片側が恒等なら1変数の損失、両恒等なら定数。これらは単位容量の有向辺として最小カットに載る。最大距離は N から最小一致数を引き、残余到達性で置換を復元する。頂点・辺数 $O(N)$、既存Dinic法の一般最悪時間 $O(N^3)$、空間 $O(N)$。[AGC038 F](https://atcoder.jp/contests/agc038/tasks/agc038_f)。

<a id="minimum-adjacent-swaps-to-mountain-order"></a>

## 隣接交換で山型置換にする最短

置換 P を隣接交換し、最大値までは狭義増加、以後は狭義減少となるようにする。最大値の位置を自由または指定した場合の最小交換数を求める。

`minimum_adjacent_mountain_swaps(p,peak_position=nullopt)`：最小64ビット count と最適な山型置換 mountain。端の山も可。

小さい値の順に山の左端または右端へ置くと、最大値以外は必ずどちらかに置かれる。未確定列における現在値より左の数と右の数がそれぞれの費用で、他の確定済みの値を除く状態はどちらに移しても同じ。位置自由なら各項の安い側、山頂位置固定なら左に置く個数が決まるので左右費用差の小さい順に選ぶ。Fenwick木で費用を求める。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimum-arbitrary-swaps-to-cyclic-sorted-order"></a>

## 任意交換で恒等置換の巡回シフトにする最小回数

置換 P を任意2位置の交換で、昇順置換のいずれかの循環回転にする。回転位置を選んだ最小交換数と手順を求める。

`minimum_circular_arbitrary_sort(p,cell_budget=100000000)`：回転目標の先頭値 shift と最短交換列 swaps。既定 N²≤100000000。

目標が先頭 $s$ の循環昇順なら対応写像は $i\mapsto(P_i-s)\bmod N$ で、最少任意交換数は N からサイクル数を引いたもの。全 s でサイクル数を直接調べて最小値を選び、その目標に通常の任意交換最短構成を行う。時間 $O(N^2)$、空間 $O(N)$。隣接交換での切れ目選択とは異なる。

<a id="equalize-via-permutation-additions"></a>

## 各回に 1,…,N の順列を加算して全項を等しくする可否

整数列 A が与えられる。各手で 1,…,N の置換を選んで全項に加算する。この操作を繰り返して等値化できるか判定し、可能な場合は操作列を求める。

`equalize_by_permutation_additions(a,witness_cells=10000000)`：1始まり加算順位列の列、または nullopt。既定出力要素数10000000、超過は length_error。最短保証なし。

各加算で総和は $N(N+1)/2$ 増えるので総和の N における剰余が0にできることが必要。Nが偶数なら剰余N/2も1手で0にできる。整数平均を確保した後、ある置換とその補数置換を加えると全項の増分は同じ。補数置換中の連続順位を2位置で交換すれば、その2位置間に追加の単位移送を作れる。平均に対する不足量が $D$ なら高々 $2D+1$ 手。時間・出力要素数 $O(N(D+1))$、補助空間 $O(N)$。[ARC159 C](https://atcoder.jp/contests/arc159/tasks/arc159_c)。

<a id="minimum-parity-changes-under-partial-permutation-fill"></a>

## 隣接する値の偶奇の変化数を最小化する部分順列補完

欠損値 −1 を含む長さ N の部分置換が与えられる。欠けた値を補完し、隣接2値の偶奇が異なる位置の個数を最小化する。

`minimum_parity_change_completion(a,cell_budget=20000000)`：最少変化数 changes と実現する置換 permutation、固定値重複なら nullopt。既定DPセル予算20000000。

欠損位置に置く値は、偶数と奇数のどちらを選んだかだけで費用が決まる。使用済み偶数の不足分の個数と直前の偶奇を状態にし、欠損数から使用済み奇数も分かる。実現可能な不足個数を超えない遷移で偶奇変化を最小化し、親から偶奇を戻して任意の未使用同偶奇値を入れる。欠けた偶数の個数を E とすると時間・空間 $O(N(E+1))$。[CF1287 C](https://codeforces.com/problemset/problem/1287/C)。
