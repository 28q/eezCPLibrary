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
    path: daily/algorithm/PermutationOrderExpectation.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\
      \u671F\u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_12.cpp
    title: tests/sequence_perm2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_12_samples.cpp
    title: tests/sequence_perm2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedOrderOptimization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedOrderOptimization.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstrainedOrderOptimization.hpp: line 3: #pragma\
    \ once found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedOrderOptimization.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedOrderOptimization.hpp\n\
    #pragma once\n#include \"PermutationOrderExpectation.hpp\"\n#include <bit>\n#include\
    \ <cmath>\nnamespace eez::daily::arrangement {\ninline std::uint32_t count_derangement_completions(const\
    \ std::vector<int>& a){\n    using namespace counting_detail;constexpr M p=1000000007;int\
    \ n=detail::size(a.size());if(n>3000000)throw std::length_error(\"derangement\
    \ size\");\n    std::vector<char> seen(n);int k=0,c=0;for(int i=0;i<n;++i)if(a[i]==-1)++k;else{int\
    \ x=a[i];if(x<0||x>=n||seen[x]||x==i)return 0;seen[x]=1;}\n    for(int i=0;i<n;++i)if(a[i]==-1&&!seen[i])++c;\n\
    \    expectation_detail::PrimeBinomial b(k,p);M ans=0;for(int j=0;j<=c;++j){M\
    \ z=mul(b.choose(c,j),b.fac[k-j],p);ans=j&1?sub(ans,z,p):add(ans,z,p);}return\
    \ ans;\n}\ninline std::vector<int> longest_common_subsequence_many_permutations(const\
    \ std::vector<std::vector<int>>& p){\n    if(p.empty())return {};\n    int n=detail::size(p[0].size());if(n>6000)throw\
    \ std::length_error(\"multiple permutations quadratic limit\");\n    std::vector<std::vector<int>>\
    \ pos;\n    for(auto& a:p){detail::permutation(a);if(a.size()!=p[0].size())throw\
    \ std::invalid_argument(\"common permutation size\");pos.emplace_back(n);for(int\
    \ i=0;i<n;++i)pos.back()[a[i]]=i;}\n    std::vector<int> dp(n,1),prev(n,-1);int\
    \ best=-1;\n    for(int i=0;i<n;++i){int x=p[0][i];for(int j=0;j<i;++j){int y=p[0][j];if(dp[j]+1<=dp[i])continue;bool\
    \ ok=true;for(auto& a:pos)if(a[y]>a[x]){ok=false;break;}if(ok){dp[i]=dp[j]+1;prev[i]=j;}}if(best<0||dp[i]>dp[best])best=i;}\n\
    \    std::vector<int> out;for(int i=best;i>=0;i=prev[i])out.push_back(p[0][i]);std::reverse(out.begin(),out.end());return\
    \ out;\n}\n// Uniform independent nonempty interval reversals. Uses a certified\n\
    // uniform-limit bound only when absolute error is <1e-12.\ninline long double\
    \ expected_inversions_after_random_interval_reversals(const std::vector<int>&\
    \ p,std::uint64_t steps,\n        std::uint64_t work_limit=200000000){\n    detail::permutation(p);int\
    \ n=int(p.size());if(n>100)throw std::invalid_argument(\"reversal expectation\
    \ size\");\n    int m=n*(n-1)/2,T=n*(n+1)/2;\n    if(!m)return 0;\n    if(steps&&std::log(static_cast<long\
    \ double>(m)/2)-2*static_cast<long double>(steps)/T < std::log(1e-12L))return\
    \ static_cast<long double>(m)/2;\n    if(steps&&std::uint64_t(m)*T>work_limit/steps)throw\
    \ std::length_error(\"reversal expectation work limit\");\n    std::vector<std::pair<int,int>>\
    \ pairs;std::vector<std::vector<int>> id(n,std::vector<int>(n));\n    for(int\
    \ i=0;i<n;++i)for(int j=i+1;j<n;++j){id[i][j]=int(pairs.size());pairs.emplace_back(i,j);}\n\
    \    std::vector<std::vector<std::pair<int,int>>> edges(m);std::vector<long double>d(m),next(m);\n\
    \    for(int k=0;k<m;++k){auto[i,j]=pairs[k];d[k]=p[i]>p[j]?1:-1;std::vector<int>\
    \ count(m);\n        for(int l=0;l<n;++l)for(int r=l;r<n;++r){int x=i,y=j;if(l<=i&&i<=r)x=l+r-i;if(l<=j&&j<=r)y=l+r-j;if(x<y)++count[id[x][y]];else\
    \ --count[id[y][x]];}\n        for(int i=0;i<m;++i)if(count[i])edges[k].emplace_back(i,count[i]);\n\
    \    }\n    for(std::uint64_t t=0;t<steps;++t){for(int i=0;i<m;++i){long double\
    \ x=0;for(auto[j,c]:edges[i])x+=c*d[j];next[i]=x/T;}d.swap(next);}\n    return\
    \ (m+std::accumulate(d.begin(),d.end(),0.0L))/2;\n}\n// Shortest path between\
    \ positions 0 and N-1 using jumps whose ends are\n// the maximum and minimum of\
    \ their inclusive span.\ninline std::vector<int> endpoint_extrema_jump_path(const\
    \ std::vector<int>& p){\n    detail::permutation(p);int n=int(p.size());if(!n)return\
    \ {};\n    int size=int(std::bit_ceil(unsigned(n)));std::vector<std::pair<int,int>>\
    \ tree(2*size,{n,-1});\n    auto merge=[](auto a,auto b){return std::pair(std::min(a.first,b.first),std::max(a.second,b.second));};\n\
    \    std::vector<int> pos(n);for(int i=0;i<n;++i){tree[size+i]={p[i],p[i]};pos[p[i]]=i;}for(int\
    \ i=size-1;i>0;--i)tree[i]=merge(tree[2*i],tree[2*i+1]);\n    auto prod=[&](int\
    \ l,int r){std::pair<int,int> out{n,-1};for(l+=size,r+=size;l<r;l/=2,r/=2){if(l&1)out=merge(out,tree[l++]);if(r&1)out=merge(out,tree[--r]);}return\
    \ out;};\n    std::vector<std::array<int,3>> todo{ {0,0,n-1} };std::vector<int>\
    \ path{0};\n    while(!todo.empty()){auto [type,l,r]=todo.back();todo.pop_back();if(type){path.push_back(r);continue;}if(l==r)continue;\n\
    \        auto [mn,mx]=prod(l,r+1);int a=pos[mn],b=pos[mx];if(a>b)std::swap(a,b);\n\
    \        todo.push_back({0,b,r});todo.push_back({1,a,b});todo.push_back({0,l,a});\n\
    \    }\n    return path;\n}\nstruct BoundedDropGlobalOrder {int swaps{};std::vector<int>\
    \ indices;};\n// Reorder p by q; all earlier values <= all later values + k.\n\
    inline BoundedDropGlobalOrder minimum_inversions_for_globally_bounded_drops(const\
    \ std::vector<int>& p,int k){\n    detail::permutation(p);int n=int(p.size());if(k<0||k>15||n>10000)throw\
    \ std::invalid_argument(\"bounded-drop state limit\");\n    if(!n)return {};\n\
    \    if(k>=n-1){std::vector<int> q(n);std::iota(q.begin(),q.end(),0);return {0,q};}\n\
    \    int W=1<<(k+1);if(std::uint64_t(n+1)*W>20000000)throw std::length_error(\"\
    bounded-drop DP limit\");\n    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;\n\
    \    std::vector<int> best((n+1)*W,std::numeric_limits<int>::max()/2),parent(best.size(),-1),choice(best.size(),-1);best[0]=0;\n\
    \    eez::daily::FenwickTree<int> bit(n);std::vector<int> cost(k+1),before(k+1);\n\
    \    for(int x=0;x<n;++x){int limit=std::min(k+1,n-x);\n        for(int r=0;r<limit;++r){cost[r]=pos[x+r]-bit.prefix_sum(pos[x+r]);before[r]=0;for(int\
    \ j=0;j<limit;++j)if(pos[x+j]<pos[x+r])before[r]|=1<<j;}\n        for(int mask=0;mask<(1<<limit);mask+=2){int\
    \ from=x*W+mask;if(best[from]>=std::numeric_limits<int>::max()/2)continue;\n \
    \           for(int r=0;r<limit;++r)if(!(mask>>r&1)){\n                int t=mask|(1<<r),shift=std::countr_one(unsigned(t)),to=(x+shift)*W+(t>>shift);\n\
    \                int val=best[from]+cost[r]-std::popcount(unsigned(mask&before[r]));if(val<best[to]){best[to]=val;parent[to]=from;choice[to]=pos[x+r];}\n\
    \            }\n        }\n        bit.add(pos[x],1);\n    }\n    BoundedDropGlobalOrder\
    \ ans;int i=n*W;ans.swaps=best[i];while(i){ans.indices.push_back(choice[i]);i=parent[i];}std::reverse(ans.indices.begin(),ans.indices.end());return\
    \ ans;\n}\nstruct CyclicRelativeWeightPlan {std::int64_t weight{};std::vector<int>\
    \ order;};\n// minimize sum |q_i - p[q_(i+1)]| over all cyclic orders.\ninline\
    \ CyclicRelativeWeightPlan minimum_cyclic_relative_permutation_weight(const std::vector<int>&\
    \ p){\n    detail::permutation(p);int n=int(p.size());if(!n)return {};\n    std::vector<int>\
    \ parent(n),pos(n),a=p;std::iota(parent.begin(),parent.end(),0);\n    auto find=[&](int\
    \ x){while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}return x;};\n\
    \    for(int i=0;i<n;++i){parent[find(i)]=find(p[i]);pos[p[i]]=i;}\n    CyclicRelativeWeightPlan\
    \ r;\n    for(int x=0;x+1<n;++x){int u=find(x),v=find(x+1);if(u!=v){parent[u]=v;std::swap(a[pos[x]],a[pos[x+1]]);std::swap(pos[x],pos[x+1]);}}\n\
    \    for(int i=0;i<n;++i)r.weight+=std::abs(a[i]-p[i]);\n    int x=0;for(int i=0;i<n;++i){r.order.push_back(x);x=pos[x];}return\
    \ r;\n}\ninline std::uint32_t expected_inversions_after_depth_limited_mergesort(int\
    \ n,int depth,std::uint32_t prime){\n    using namespace counting_detail;M p=prime;require_mod(p);\n\
    \    if(n<1||n>1000000||depth<0||p<=2*U(n))throw std::invalid_argument(\"merge\
    \ expectation needs prime >2N\");\n    int parts=1;while(depth--&&parts<n)parts=std::min(n,parts*2);\n\
    \    if(parts==n)return 0;\n    int a=n/parts,c=n%parts,b=a+1,d=parts-c;M inv2=(p+1)/2,inv4=mul(inv2,inv2,p);\n\
    \    std::vector<M> inv(2*b+1);inv[1]=1;for(int i=2;i<=2*b;++i)inv[i]=M(p-mul(p/i,inv[p%i],p));\n\
    \    auto cross=[&](int x,int y){M ans=mul(U(x)*y,inv2,p);for(int s=2;s<=x+y;++s){int\
    \ count=std::max(0,std::min(x,s-1)-std::max(1,s-y)+1);ans=sub(ans,mul(count,inv[s],p),p);}return\
    \ ans;};\n    M ans=mul(add(mul(U(a)*(a-1),d,p),mul(U(b)*(b-1),c,p),p),inv4,p);\n\
    \    ans=add(ans,mul(U(d)*(d-1)/2,cross(a,a),p),p);\n    ans=add(ans,mul(U(c)*(c?c-1:0)/2,cross(b,b),p),p);\n\
    \    ans=add(ans,mul(U(c)*d,cross(a,b),p),p);\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstrainedOrderOptimization.hpp
  requiredBy:
  - tests/sequence_perm2_12_samples.cpp
  - tests/sequence_perm2_12.cpp
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstrainedOrderOptimization.hpp
layout: document
title: "\u88DC\u5B8C\u6570\u30FB\u8907\u6570\u9806\u4F4D\u30FB\u30B8\u30E3\u30F3\u30D7\
  \u6700\u77ED\u30FB\u671F\u5F85\u7D71\u8A08"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstrainedOrderOptimization.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_derangement_completions({-1,-1,3,2,-1})==2);
    assert(endpoint_extrema_jump_path({0,3,1,2,4})==std::vector<int>({0,4}));
    assert(minimum_inversions_for_globally_bounded_drops({1,2,0},1).swaps==1);
    assert(expected_inversions_after_depth_limited_mergesort(3,1,998244353)==665496236);
}
~~~

<a id="count-derangements-completing-partial-permutation"></a>

## 部分置換の攪乱順列補完数

一部の位置値が指定された置換（−1未指定）に対し、すべての位置iでP_i≠iとなる補完数を求める。

`count_derangement_completions(a)`：個数 mod 10^9+7。N≤3,000,000。

既定の固定点・重複値があれば不可能。欠損位置と欠損値の個数mは同じで、追加固定点が起こり得るのは両集合の共通ラベルc個のみ。j個の固定点を指定した場合残り(m−j)!通りなので、c個の事象の包除で数える。時間・空間 $O(N)$。[CF340 E](https://codeforces.com/problemset/problem/340/E)。

<a id="longest-common-subsequence-of-many-permutations"></a>

## 複数置換の全てに共通する最長部分列

同じ値域を持つK本の置換に対し、全ての置換に共通して現れる最長部分列を求める。

`longest_common_subsequence_many_permutations(p)`：最長部分列の具体例。N≤6000。

1本目の位置順をトポロジカル順に用いる。各値対が全K置換で同じ前後関係なら、その前から後ろへ共通部分列を延長可能。各置換の逆位置表で全条件を調べ、DAG上の最長路DPによって最大長および前駆を求める。時間 $O(KN^2)$、空間 $O(KN)$。[CF463 D](https://codeforces.com/problemset/problem/463/D)。

<a id="expected-inversions-after-repeated-random-reversals"></a>

## 一様ランダム区間反転を反復した期待転倒数

置換Pの全非空連続区間から各回一様に1つ選び反転する。K回反転後の期待転倒数を求める。

`expected_inversions_after_random_interval_reversals(p,steps,work_limit)`：long double期待値。N≤100、既定の演算量上限2×10^8を超える中間ケースは例外。CF513G2の制約対応（G3の全域保証なし）。

各位置対(i,j)の大小符号±1の期待値だけを状態にする。反転後の2位置の元位置を全区間について数え、順序が逆なら負の遷移係数を加える。K回の線形変換後の符号期待値和を転倒数へ戻す。各対の区間[i,j]による符号反転と単点反転1個の恒等寄与は打ち消し合うので、絶対行和は高々1−2/T（T=N(N+1)/2）。一様極限からの誤差上界が10^-12未満なら極限値を直接返してよい。その他は時間 $O((K+1)N^4)$、空間 $O(N^4)$。[CF513 G2](https://codeforces.com/problemset/problem/513/G2)。

<a id="shortest-path-by-subarray-endpoint-extrema"></a>

## 区間両端が区間最小値・最大値のとき移動できる最短経路

置換P上の異なる位置i,jについて、その両端が区間全体の最小値と最大値であるときだけ1手で相互移動できる。先頭から末尾への最短経路を求める。

`endpoint_extrema_jump_path(p)`：最短経路の位置列。長さ−1が手数。

対象区間全体の最小位置と最大位置をx<yとすれば、左端から右端の経路はx,yをこの順に通らなければならない（それぞれを内部に跨ぐ辺は作れない）。x,y間は直接辺がある。よって左端→xとy→右端の部分問題に再帰分割でき、外側へ出る経路は極値位置を越えずに改善できない。区間最小最大を二分木で照会。時間 $O(N\log N)$、空間 $O(N)$。[CF1696 D](https://codeforces.com/problemset/problem/1696/D)。

<a id="minimum-inversions-of-reordering-with-bounded-global-drops"></a>

## 全逆転値差がK以内となる順序へ最小隣接交換

置換Pを隣接交換し、得た列Qの全i<jでQ_i≤Q_j+Kを満たすようにする。最小手数と達成する元位置順を求める。

`minimum_inversions_for_globally_bounded_drops(p,k)`：最小交換数と元位置の置換（順に読むと最適配置）。N≤10000、K≤15、DP状態上限2×10^7。

未配置最小値xが残る限り次の値は[x,x+K]からしか選べない。前線の配置済みビット集合を状態にし、次値vの元位置より前にある未配置要素数を追加費用とする（その全てを追い越すため）。x未満の値は全配置済みなのでFenwick木で基礎費用を求め、前線ビットのpopcountで補正する。xを配置したら連続配置済み分前線を移動。時間 $O(NK\log N+NK2^K)$、空間 $O(N2^K)$。[CF1730 F](https://codeforces.com/problemset/problem/1730/F)。

<a id="minimum-weight-cyclic-permutation-order-relative-to-permutation"></a>

## Σ|Q[i]−P[Q[i+1]]| を最小化する巡回順列

置換Pを参照し、巡回順Qの重み $\sum_i \lvert Q_i-P_{Q_{i+1}}\rvert$（末尾の次は先頭）を最小にするQを求める。

`minimum_cyclic_relative_permutation_weight(p)`：最小重みと巡回順。

巡回順の前者写像Fを考えるとFは単一サイクル置換で、重みはP,FのL1距離。Pのサイクル数をcとすると合成置換のL1は各非自明サイクルの値域幅の2倍以上、任意交換距離も必要なので重み下界は2(c−1)。現在異なるサイクルにある連続値x,x+1を入れ替えれば1成分合体しL1は高々2増える。全ラベル連鎖の隣接対でDSU合体させれば下界達成。Fの逆をたどって巡回順を得る。時間 $O(N\log N)$（DSUの保守上界）、空間 $O(N)$。[CF1685 D1](https://codeforces.com/problemset/problem/1685/D1)。

<a id="expected-inversions-after-depth-limited-mergesort"></a>

## 深さ制限merge sort後の全置換期待転倒数

一様ランダムな長さNの置換に対し、深さ制限dで再帰を止め、残った半列を通常merge（未整列でも先頭比較）する。最終列の期待転倒数を素数法pで求める。

`expected_inversions_after_depth_limited_mergesort(n,depth,prime)`：期待値 mod prime（prime>2N）。d=0は無操作。CF1081Gのルート深さ1始まりKならd=K−1。

再帰葉をbase列とする。各base列は前からの更新最大値を先頭とする連続ブロックに分解され、通常mergeはそれらの先頭最大値の昇順にブロックを連結する。base列内の相対順は不変なので内部期待転倒は長さaならa(a−1)/4。異なるbase列の位置i,j（1始まり）の対では、それぞれの接頭最大値で出力順が決まる。接頭i+j個の全最大が比較対象自身なら逆転なし、それ以外なら対象2値の大小は対称。寄与確率は1/2−1/(i+j)。base葉サイズは高々2種なので、各組の期待値をサイズ和ごとの個数で集計する。時間・空間 $O(N)$。[CF1081 G](https://codeforces.com/problemset/problem/1081/G)。
