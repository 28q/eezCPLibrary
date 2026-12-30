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
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrbitCounting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrbitCounting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationOrbitCounting.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrbitCounting.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrbitCounting.hpp\n\
    #pragma once\n#include \"PermutationAdvancedProcessQueries.hpp\"\n#include \"\
    ../convolution/ntt998.hpp\"\n#include <functional>\n\nnamespace eez::daily::arrangement\
    \ {\n// Swap adjacent values if their sum is divisible by k. Count all reachable\n\
    // distinct arrays, including duplicate-valued arrays as one outcome.\ninline\
    \ std::uint32_t count_divisible_sum_neighbor_swap_results(const std::vector<int>&\
    \ a,int k){\n    using namespace weighted_count_detail;\n    if(k<=0)throw std::invalid_argument(\"\
    positive swap modulus\");\n    int n=detail::size(a.size());if(n>=int(prime))throw\
    \ std::length_error(\"divisible swap count modulus\");\n    Binomial bin(n);M\
    \ ans=1;\n    auto residue=[&](int x){int r=x%k;return r<0?r+k:r;};\n    auto\
    \ group=[&](int x){int r=residue(x);return std::min(r,k-r);};\n    for(int l=0;l<n;){\n\
    \        int r=l+1,g=group(a[l]);while(r<n&&group(a[r])==g)++r;\n        if(g==0||g==k-g){\n\
    \            std::map<int,int> freq;for(int i=l;i<r;++i)++freq[a[i]];\n      \
    \      M ways=bin.fac[r-l];for(auto [x,c]:freq){(void)x;ways=mul(ways,bin.ifac[c]);}ans=mul(ans,ways);\n\
    \        }else{int c=0;for(int i=l;i<r;++i)c+=residue(a[i])==g;ans=mul(ans,bin.choose(r-l,c));}\n\
    \        l=r;\n    }\n    return ans;\n}\n\n// Sum the K-th power of the order\
    \ of every permutation of N items, N<=50.\ninline std::uint32_t sum_permutation_order_powers(int\
    \ n,std::uint64_t exponent){\n    using namespace weighted_count_detail;\n   \
    \ if(n<0||n>50)throw std::invalid_argument(\"cycle-partition enumeration N<=50\"\
    );\n    Binomial bin(n);std::vector<M> inv(n+1,1);for(int i=2;i<=n;++i)inv[i]=sub(0,mul(prime/i,inv[prime%i]));\n\
    \    M ans=0;auto dfs=[&](auto&& self,int remaining,int min_len,int repeats,U\
    \ order,M ways)->void{\n        if(!remaining){ans=add(ans,mul(ways,power(M(order%prime),exponent)));return;}\n\
    \        for(int len=min_len;len<=remaining;++len){\n            int next=len==min_len?repeats+1:1;\n\
    \            self(self,remaining-len,len,next,std::lcm(order,U(len)),mul(ways,mul(inv[len],inv[next])));\n\
    \        }\n    };\n    dfs(dfs,n,1,0,1,bin.fac[n]);return ans;\n}\n\n// Count\
    \ distinct outcomes after any even number of swaps on the given edges\n// that\
    \ is at least 2*N^2, with at least one edge. No huge integer input needed.\ninline\
    \ std::uint32_t count_saturated_even_edge_swap_orbit(const std::vector<int>& a,const\
    \ std::vector<Swap>& edges){\n    using namespace weighted_count_detail;\n   \
    \ int n=detail::size(a.size());if(n>=int(prime))throw std::length_error(\"even\
    \ swap orbit modulus\");\n    std::vector<int> parent(n,-1);auto root=[&](int\
    \ x){int r=x;while(parent[r]>=0)r=parent[r];while(x!=r){int y=parent[x];parent[x]=r;x=y;}return\
    \ r;};\n    for(auto [i,j]:edges){\n        if(i<0||i>=n||j<0||j>=n||i==j)throw\
    \ std::invalid_argument(\"swap graph edge\");\n        int x=root(i),y=root(j);if(x!=y){if(parent[x]>parent[y])std::swap(x,y);parent[x]+=parent[y];parent[y]=x;}\n\
    \    }\n    if(edges.empty())return 0;\n    Binomial bin(n);std::map<Swap,int>\
    \ frequency;bool duplicate=false;M ans=1;\n    for(int i=0;i<n;++i){int r=root(i);if(++frequency[{r,a[i]}]>=2)duplicate=true;}\n\
    \    for(int i=0;i<n;++i)if(parent[i]<0)ans=mul(ans,bin.fac[-parent[i]]);\n  \
    \  for(auto [key,c]:frequency){(void)key;ans=mul(ans,bin.ifac[c]);}\n    return\
    \ duplicate?ans:mul(ans,(prime+1)/2);\n}\n\nnamespace orbit_poly_detail {\nusing\
    \ F=ntt998::mint;using Poly=std::vector<F>;using Matrix=std::array<Poly,4>;\n\
    inline Poly plus(Poly a,const Poly& b){a.resize(std::max(a.size(),b.size()));for(std::size_t\
    \ i=0;i<b.size();++i)a[i]+=b[i];return a;}\ninline Matrix multiply(const Matrix&\
    \ a,const Matrix& b){\n    Matrix c;for(int i=0;i<2;++i)for(int j=0;j<2;++j)c[2*i+j]=plus(ntt998::convolution(a[2*i],b[j]),ntt998::convolution(a[2*i+1],b[2+j]));return\
    \ c;\n}\ninline Poly run_polynomial(int len){\n    if(!len)return {1};\n    //\
    \ A run of consecutive selected edges has two orientations.\n    Matrix transform{Poly{1},Poly{0,2},Poly{1},Poly{0,1}},power{Poly{1},Poly{},Poly{},Poly{1}};\n\
    \    for(;len;len>>=1){if(len&1)power=multiply(power,transform);if(len>1)transform=multiply(transform,transform);}\n\
    \    return plus(power[0],power[1]);\n}\ninline Poly pow_poly(Poly base,int exp){\n\
    \    Poly ans{1};for(;exp;exp>>=1){if(exp&1)ans=ntt998::convolution(ans,base);if(exp>1)base=ntt998::convolution(base,base);}return\
    \ ans;\n}\n} // namespace orbit_poly_detail\n\n// Distribution: number of adjacent\
    \ pairs whose absolute value difference is d,\n// over all permutations of N labels\
    \ (mod 998244353).\ninline std::vector<std::uint32_t> count_neighbor_difference_histogram(int\
    \ n,int d,int limit=250000){\n    using namespace orbit_poly_detail;\n    if(n<1||d<=0||n>limit||n>1000000)throw\
    \ std::invalid_argument(\"neighbor histogram N/d\");\n    int paths=std::min(n,d),len=n/paths,extra=n%paths;\n\
    \    Poly result=ntt998::convolution(pow_poly(run_polynomial(len-1),paths-extra),pow_poly(run_polynomial(len),extra));\n\
    \    int m=int(result.size())-1;\n    weighted_count_detail::Binomial bin(n);Poly\
    \ mom(m+1),sign(m+1);\n    for(int j=0;j<=m;++j){mom[m-j]=result[j]*F(bin.fac[n-j])*F(bin.fac[j]);sign[j]=F(bin.ifac[j]);if(j&1)sign[j]=-sign[j];}\n\
    \    Poly inv=ntt998::convolution(mom,sign);std::vector<std::uint32_t> out(n);\n\
    \    for(int k=0;k<=m;++k)out[k]=(inv[m-k]*F(bin.ifac[k])).val();\n    return\
    \ out;\n}\n\n// For labels 0,1,2 and N<=30, count distinct outcomes within K adjacent\
    \ swaps.\ninline std::uint64_t count_three_label_adjacent_swap_ball(const std::vector<int>&\
    \ a,int budget){\n    int n=detail::size(a.size());if(n>30||budget<0)throw std::invalid_argument(\"\
    three-label adjacent budget N<=30\");\n    int max_cost=std::min(budget,n*(n-1)/2);using\
    \ U=std::uint64_t;\n    std::array<std::vector<int>,3> positions;std::vector<std::array<int,3>>\
    \ before(n);\n    std::array<int,3> count{};\n    for(int i=0;i<n;++i){int x=a[i];if(x<0||x>=3)throw\
    \ std::invalid_argument(\"three-label value\");before[i]=count;++count[x];positions[x].push_back(i);}\n\
    \    std::size_t columns=std::size_t(max_cost)+1;\n    auto id=[&](std::array<int,3>\
    \ used,int cost){return ((std::size_t(used[0])*(count[1]+1)+used[1])*(count[2]+1)+used[2])*columns+cost;};\n\
    \    std::vector<U> dp(std::size_t(count[0]+1)*(count[1]+1)*(count[2]+1)*columns);dp[0]=1;\n\
    \    for(int i=0;i<=count[0];++i)for(int j=0;j<=count[1];++j)for(int k=0;k<=count[2];++k){\n\
    \        std::array<int,3> used{i,j,k};\n        for(int c=0;c<3;++c)if(used[c]<count[c]){\n\
    \            int x=positions[c][used[c]],extra=x;\n            for(int t=0;t<3;++t)extra-=std::min(used[t],before[x][t]);\n\
    \            auto next=used;++next[c];\n            for(int cost=extra;cost<=max_cost;++cost)dp[id(next,cost)]+=dp[id(used,cost-extra)];\n\
    \        }\n    }\n    U ans=0;for(int c=0;c<=max_cost;++c)ans+=dp[id(count,c)];return\
    \ ans;\n}\n\n// For labels 0,1,2, count distinct results within K arbitrary transpositions.\n\
    inline std::uint32_t count_three_label_arbitrary_swap_ball(const std::vector<int>&\
    \ a,int budget){\n    using namespace weighted_count_detail;\n    int n=detail::size(a.size());if(n>=int(prime)||budget<0||budget>100)throw\
    \ std::invalid_argument(\"three-label arbitrary swap budget 0..100\");\n    std::array<int,3>\
    \ c{};for(int x:a){if(x<0||x>=3)throw std::invalid_argument(\"three-label value\"\
    );++c[x];}\n    Binomial bin(n);M ans=0;\n    for(int x=0;x<=std::min({budget,c[0],c[1]});++x)\n\
    \    for(int y=0;y<=std::min({budget-x,c[0]-x,c[2]});++y)\n    for(int z=0;z<=std::min({budget-x-y,c[1]-x,c[2]-y});++z)\n\
    \    for(int t=0;t<=std::min({(budget-x-y-z)/2,c[0]-x-y,c[1]-x-z,c[2]-y-z});++t){\n\
    \        M common=mul(mul(bin.fac[c[0]],bin.fac[c[1]]),bin.fac[c[2]]);\n     \
    \   common=mul(common,mul(mul(bin.ifac[c[0]-x-y-t],bin.ifac[c[1]-x-z-t]),bin.ifac[c[2]-y-z-t]));\n\
    \        M v=mul(common,mul(mul(bin.ifac[x],bin.ifac[y]),bin.ifac[z]));v=mul(v,mul(mul(bin.ifac[x+t],bin.ifac[y+t]),bin.ifac[z+t]));\n\
    \        ans=add(ans,t?add(v,v):v);\n    }\n    return ans;\n}\n\n// Each tree\
    \ edge can be used for at most one transposition. Count distinct outcomes.\ninline\
    \ std::uint32_t count_single_use_tree_edge_swaps(int n,const std::vector<Swap>&\
    \ edges,int limit=3000){\n    using namespace weighted_count_detail;\n    if(n<0||n>limit||int(edges.size())!=std::max(0,n-1))throw\
    \ std::invalid_argument(\"single-use tree shape/size\");\n    if(!n)return 1;\n\
    \    std::vector<std::vector<int>> graph(n);for(auto [u,v]:edges){if(u<0||u>=n||v<0||v>=n||u==v)throw\
    \ std::invalid_argument(\"tree edge\");graph[u].push_back(v);graph[v].push_back(u);}\n\
    \    std::vector<int> parent(n,-2),order{0};parent[0]=-1;\n    for(std::size_t\
    \ i=0;i<order.size();++i)for(int x:graph[order[i]])if(x!=parent[order[i]]){if(parent[x]!=-2)throw\
    \ std::invalid_argument(\"tree cycle\");parent[x]=order[i];order.push_back(x);}\n\
    \    if(int(order.size())!=n)throw std::invalid_argument(\"tree disconnected\"\
    );\n    Binomial bin(n);std::vector<std::array<M,2>> f(n);\n    for(int k=n-1;k>=0;--k){\n\
    \        int v=order[k];std::vector<M> g{1};for(int x:graph[v])if(parent[x]==v){\n\
    \            g.push_back(0);for(int i=int(g.size())-1;i>=0;--i)g[i]=add(mul(g[i],f[x][0]),i?mul(g[i-1],f[x][1]):0);\n\
    \        }\n        for(int i=0;i<int(g.size());++i){f[v][0]=add(f[v][0],mul(g[i],bin.fac[i]));f[v][1]=add(f[v][1],mul(g[i],bin.fac[i+1]));}\n\
    \    }\n    return f[0][0];\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationOrbitCounting.hpp
  requiredBy:
  - tests/sequence_perm2_06.cpp
  - tests/sequence_perm2_06_samples.cpp
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationOrbitCounting.hpp
layout: document
title: "\u5C40\u6240\u4EA4\u63DB\u306B\u3088\u308B\u5230\u9054\u7D50\u679C\u3068\u9806\
  \u5217\u7D71\u8A08\u306E\u500B\u6570"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrbitCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_divisible_sum_neighbor_swap_results({1,2,1},3)==3);
    assert(sum_permutation_order_powers(3,1)==13);
    assert(count_three_label_adjacent_swap_ball({0,1,2},1)==3);
    std::vector<Swap> edges={ {0,1},{1,2} };
    assert(count_single_use_tree_edge_swaps(3,edges)==5);
}
~~~

<a id="count-reorders-by-divisible-neighbor-sum-swaps"></a>

## 隣接和が指定整数の倍数となる交換の相異結果数

整数列 A と正整数 K に対し、隣接2値の和がKで割り切れる場合のみその2項を交換できる。到達できる相異なる列の個数を求める。

`count_divisible_sum_neighbor_swap_results(a,k)`：個数 mod 998244353。負値、重複値も扱う。

交換可能な剰余は相補クラス $\{r,-r\}$ の内部だけなので、それぞれのクラスの極大連続区間が不変。相補剰余が相異なるときは各剰余内の順番が保存される2列の合流数（二項係数）になる。同じ剰余なら任意並べ替えが可能で重複頻度の階乗で割る。各区間の結果を掛け合わせる。時間 $O(N\log N)$、空間 $O(N)$。[ARC223 B](https://atcoder.jp/contests/arc223/tasks/arc223_b)。

<a id="sum-permutation-order-powers"></a>

## 全置換の反復周期のK乗総和

N と非負整数 K が与えられる。各置換 P を繰り返し適用して初めて恒等になる正の回数を L(P) とし、全置換について L(P)^K を足す。

`sum_permutation_order_powers(n,exponent)`：総和 mod 998244353。N≤50。

サイクル長 $l$ の個数を $c_l$ とすると反復周期は存在する長さの最小公倍数、同じサイクル長分布を持つ置換数は $N!/\prod_l(l^{c_l}c_l!)$。Nの整数分割を長さ非減少順で列挙し、周期のK乗と候補数を掛ける。整数分割数 $p(N)$ に対して時間 $O(Np(N)+p(N)\log K)$、空間 $O(N)$。[ABC226 F](https://atcoder.jp/contests/abc226/tasks/abc226_f)。

<a id="count-even-edge-swap-orbit-after-diameter"></a>

## 指定辺の十分大きい偶数回交換で得られる相異列数

N 項の列と許可される無向位置対が与えられる。許可辺での交換を厳密に偶数 T 回（T≥2N²）行ったときの相異なる列の個数を求める。

`count_saturated_even_edge_swap_orbit(a,edges)`：個数 mod 998244353。許可辺がなければ0。

連結成分内の任意交換は経路を使って高々 $2N-3$ 辺交換で実現でき、各成分の置換は高々サイズ−1回の任意交換で足りる。従って T の範囲なら偶奇以外の長さ制約は同じ辺を2回交換して調整できる。成分内に同値項があれば対応を入れ替えて偶奇を選べる。一つも同値の成分がなければ偶置換だけなので全列数の半分。時間 $O((N+M)\alpha(N)+N\log N)$、空間 $O(N)$（辺数M）。[ABC470 F](https://atcoder.jp/contests/abc470/tasks/abc470_f)。

<a id="count-permutation-neighbor-fixed-difference-histogram"></a>

## 絶対隣接差Mの個数分布

N と正整数 M が与えられる。各置換の隣接2値の絶対差がMである箇所の個数をKとし、すべての K=0,…,N−1 について置換数を求める。

`count_neighbor_difference_histogram(n,d,limit=250000)`：個数分布 mod 998244353。既定 N≤250000。

値差Mの候補辺は剰余ごとの道になる。辺部分集合を成立させる並べ替え数は、選択辺数 $j$、連続した選択辺の非空成分数 $c$ とすると $2^c(N-j)!$（各塊の向きと塊の並び）。各道で「直前辺を選んだか」の2状態生成多項式を行列累乗で求め、それらの積をNTTで計算する。階乗を掛けた結果は求める分布の二項モーメントなので、逆二項変換を1回の畳み込みで実行する。時間 $O(N\log^2 N)$、空間 $O(N)$。[ARC140 F](https://atcoder.jp/contests/arc140/tasks/arc140_f)。

<a id="count-three-label-reorders-within-adjacent-swap-budget"></a>

## 3種類ラベルで隣接交換予算内の全相異結果数

0,1,2 の3種類のラベル列 A が与えられる。隣接交換を高々K回行って作れる相異なる列の個数を求める。

`count_three_label_adjacent_swap_ball(a,budget)`：厳密個数（64ビット）。N≤30。

同じラベルの出現は元の順に対応させれば必要隣接交換数が最小。各ラベルの使用数 $(a,b,c)$ を状態とし、次のラベルの未使用先頭出現を出力すると、その前に残る未使用項数が加算交換費用になる。費用の次元を加えたDPで接頭辞を構成する道は1つの結果列につき1本。ラベルの個数を $f_0,f_1,f_2$、有効予算 $B=\min(K,N(N-1)/2)$ として時間・空間 $O((f_0+1)(f_1+1)(f_2+1)(B+1))$。[ABC227 E](https://atcoder.jp/contests/abc227/tasks/abc227_e)。

<a id="count-three-label-reorders-within-arbitrary-swap-budget"></a>

## 3種類ラベルで任意交換予算内の全相異結果数

0,1,2 の3種類のラベル列 A が与えられる。相異なる任意2位置の交換を高々K回行って作れる相異なる列を数える。

`count_three_label_arbitrary_swap_ball(a,budget)`：個数 mod 998244353。0≤K≤100。

元値・目標値ごとの不一致個数を3×3表とする。最小交換では対向する不一致を最初に相殺し、残りは一方向の3サイクルだけになる。3種の対向交換数とどちらかの向きの3サイクル数を列挙し、最小手数がK以下なら各元ラベルの目標割当を多項係数で数える。この表は各目標列から一意で、3サイクル0の場合は二重に数えない。時間 $O(N+K^4)$、空間 $O(N)$。[ARC168 C](https://atcoder.jp/contests/arc168/tasks/arc168_c)。

<a id="count-single-use-tree-edge-swap-permutations"></a>

## 木の各辺を一度まで使う交換の全結果数

N 頂点の木に相異なる N 個の駒を置く。辺を選んで両端駒を交換し、その辺を削除する操作を任意回数行う。最終配置の相異個数を求める。

`count_single_use_tree_edge_swaps(n,edges,limit=3000)`：個数 mod 998244353。既定 N≤3000。

使用した辺集合は森で、各連結成分が最終置換のサイクルになるため辺集合を区別できる。同じ森内の交換結果は各頂点に接続する使用辺の相対実行順で決まり、逆に結果から相対順を復元できる。従って使用部分グラフの各頂点次数の階乗の積を全辺集合で足せばよい。木DPで親辺の使用有無と選択子辺数を管理して次数階乗を掛ける。時間 $O(N+\sum_v\deg(v)^2)$、空間 $O(N)$。[ARC171 C](https://atcoder.jp/contests/arc171/tasks/arc171_c)。
