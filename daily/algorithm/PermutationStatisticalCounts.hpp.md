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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationStatisticalCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationStatisticalCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationStatisticalCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationStatisticalCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationStatisticalCounts.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationWeightedCounting.hpp\"\
    \n#include <map>\n\nnamespace eez::daily::arrangement {\n// Minimum operations\
    \ sorting each permutation of length 3N using prefix/suffix\n// sorts of exactly\
    \ 2N elements. Sum minima over all permutations.\n// The modulus must be a prime\
    \ greater than 3N.\ninline std::uint32_t sum_shortest_equal_prefix_suffix_sorts(int\
    \ n,std::uint32_t mod){\n    using namespace counting_detail;\n    if(n<=0||n>1000000||U(mod)<=3*U(n))throw\
    \ std::invalid_argument(\"prefix suffix sum bounds/prime\");\n    auto fac=factorials(3*n,mod);std::vector<M>\
    \ ifac(3*n+1);ifac[3*n]=M(wide_pow(fac[3*n],mod-2,mod));\n    for(int i=3*n;i>0;--i)ifac[i-1]=mul(ifac[i],i,mod);\n\
    \    auto choose=[&](int a,int b){return mul(mul(fac[a],ifac[b],mod),ifac[a-b],mod);};\n\
    \    M both=0;for(int a=0;a<=n;++a){M x=choose(n,a);both=add(both,mul(mul(x,x,mod),choose(n+a,n),mod),mod);}\n\
    \    both=mul(both,mul(mul(fac[n],fac[n],mod),fac[n],mod),mod);\n    M one_direction=mul(mul(fac[2*n],fac[2*n],mod),ifac[n],mod);\n\
    \    return add(add(sub(sub(mul(3,fac[3*n],mod),mul(2,fac[2*n],mod),mod),mul(2,one_direction,mod),mod),both,mod),sub(fac[n],1%mod,mod),mod);\n\
    }\n\n// Count strictly increasing then strictly decreasing permutations, both\
    \ sides\n// of the unique maximum nonempty, under two specified position/value\
    \ pairs.\ninline std::uint32_t count_bitonic_permutations_with_two_entries(int\
    \ n,int i,int j,int x,int y){\n    using namespace counting_detail;constexpr M\
    \ mod=1000000007;\n    if(n<0||n>1000000||i<0||i>=n||j<0||j>=n||x<0||x>=n||y<0||y>=n||i==j||x==y)throw\
    \ std::invalid_argument(\"bitonic fixed entries\");\n    if(n<3)return 0;\n  \
    \  auto fac=factorials(n,mod);std::vector<M> ifac(n+1);ifac[n]=M(wide_pow(fac[n],mod-2,mod));for(int\
    \ k=n;k>0;--k)ifac[k-1]=mul(ifac[k],k,mod);\n    auto choose=[&](int a,int b){return\
    \ b<0||b>a?M(0):mul(mul(fac[a],ifac[b],mod),ifac[a-b],mod);};\n    M result=0;\n\
    \    for(int sx=0;sx<(x==n-1?1:2);++sx)for(int sy=0;sy<(y==n-1?1:2);++sy){\n \
    \       std::map<int,int> constraints{{0,0}};\n        auto put=[&](int prefix,int\
    \ count){if(count<0||count>prefix)return false;auto [it,ok]=constraints.emplace(prefix,count);return\
    \ ok||it->second==count;};\n        auto fix=[&](int index,int value,bool left){\n\
    \            if(value==n-1)return index>0&&index<n-1&&put(n-1,index);\n      \
    \      int less=left?index:value-(n-1-index);\n            return put(value,less)&&put(value+1,less+left);\n\
    \        };\n        if(!fix(i,x,sx==0)||!fix(j,y,sy==0))continue;\n        int\
    \ prev=0,sum=0;M ans=1;bool all_empty=true,all_full=true;\n        for(auto [pos,c]:constraints){ans=mul(ans,choose(pos-prev,c-sum),mod);prev=pos;sum=c;all_empty&=c==0;all_full&=c==pos;}\n\
    \        if(!ans)continue;\n        if(prev<n-1)ans=mul(ans,wide_pow(2,unsigned(n-1-prev),mod),mod);\n\
    \        if(all_empty)ans=sub(ans,1,mod);\n        if(all_full)ans=sub(ans,1,mod);\n\
    \        result=add(result,ans,mod);\n    }\n    return result;\n}\n\n// Uniform\
    \ random unordered pair of indices, compare-exchange if inverted.\n// Count failed/no-op\
    \ attempts as operations; exact expectation modulo 998244353.\ninline std::uint32_t\
    \ expected_random_binary_sort_attempts(const std::vector<int>& a){\n    using\
    \ namespace weighted_count_detail;int n=detail::size(a.size());if(n>=int(prime))throw\
    \ std::length_error(\"binary expectation modulus\");\n    int z=0;for(int x:a){if(x!=0&&x!=1)throw\
    \ std::invalid_argument(\"binary sorting value\");z+=x==0;}\n    int wrong=std::accumulate(a.begin(),a.begin()+z,0);if(!wrong)return\
    \ 0;\n    std::vector<M> inverse(wrong+1,1);M sum=1;\n    for(int i=2;i<=wrong;++i){inverse[i]=sub(0,mul(prime/i,inverse[prime%i]));sum=add(sum,mul(inverse[i],inverse[i]));}\n\
    \    return mul((U(n)*(n-1)/2)%prime,sum);\n}\n\n// Count distinct permutations\
    \ reachable from identity in exactly j arbitrary\n// transpositions, for all j=0..K.\
    \ K<=200, n may be large.\ninline std::vector<std::uint32_t> count_exact_transposition_outcomes(int\
    \ n,int k,std::uint32_t mod=1000000007){\n    using namespace counting_detail;\n\
    \    if(n<0||n>1000000000||k<0||k>200||mod<=std::uint32_t(2*k))throw std::invalid_argument(\"\
    transposition distribution bounds/prime\");\n    std::vector<M> ans(k+1);ans[0]=1%mod;if(n<2)return\
    \ ans;\n    int max_support=std::min(n,2*k);\n    std::vector<M> choose(max_support+1,1),inverse(max_support+1,1);\n\
    \    for(int s=1;s<=max_support;++s){if(s>1)inverse[s]=sub(0,mul(mod/s,inverse[mod%s],mod),mod);choose[s]=mul(mul(choose[s-1],n-s+1,mod),inverse[s],mod);}\n\
    \    std::vector<std::vector<M>> dp(max_support+1,std::vector<M>(k+1));dp[0][0]=1;\n\
    \    for(int s=2;s<=max_support;++s)for(int d=1;d<=k;++d){dp[s][d]=mul(s-1,add(dp[s-1][d-1],dp[s-2][d-1],mod),mod);ans[d]=add(ans[d],mul(choose[s],dp[s][d],mod),mod);}\n\
    \    for(int d=2;d<=k;++d)ans[d]=add(ans[d],ans[d-2],mod);\n    return ans;\n\
    }\n\n// Uniformly fill the distinct missing labels of a partial permutation.\n\
    // Expected inversion count modulo 998244353.\ninline std::optional<std::uint32_t>\
    \ expected_partial_permutation_inversions(const std::vector<int>& a){\n    using\
    \ namespace weighted_count_detail;int n=detail::size(a.size());if(n>=int(prime))throw\
    \ std::length_error(\"partial expectation modulus\");\n    std::vector<unsigned\
    \ char> used(n);int holes=0;\n    for(int x:a)if(x==-1)++holes;else{if(x<0||x>=n||used[x])return\
    \ std::nullopt;used[x]=1;}\n    M expected=mul((U(holes)*(holes?U(holes-1):0)/2)%prime,(prime+1)/2);\n\
    \    M inv_h=holes?power(M(holes),prime-2):0;std::vector<int> missing(n+1);for(int\
    \ i=0;i<n;++i)missing[i+1]=missing[i]+!used[i];\n    FenwickTree<int> bit(n);int\
    \ left_holes=0,known=0;\n    for(int x:a){\n        if(x==-1){++left_holes;continue;}\n\
    \        expected=add(expected,M(known-bit.prefix_sum(x+1)));\n        M mixed=add(mul(left_holes,holes-missing[x]),mul(holes-left_holes,missing[x]));\n\
    \        expected=add(expected,mul(inv_h,mixed));++known;bit.add(x,1);\n    }\n\
    \    return expected;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationStatisticalCounts.hpp
  requiredBy:
  - tests/sequence_perm2_07_samples.cpp
  - tests/sequence_perm2_07.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationStatisticalCounts.hpp
layout: document
title: "\u6700\u77ED\u64CD\u4F5C\u56DE\u6570\u5206\u5E03\u3068\u90E8\u5206\u7F6E\u63DB\
  \u306E\u671F\u5F85\u8EE2\u5012\u6570"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationStatisticalCounts.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_shortest_equal_prefix_suffix_sorts(1,998244353)==9);
    assert(count_bitonic_permutations_with_two_entries(3,0,1,0,2)==1);
    auto x=count_exact_transposition_outcomes(3,2);
    assert(x==std::vector<std::uint32_t>({1,3,3}));
}
~~~

<a id="sum-shortest-prefix-suffix-sorts-over-all-permutations"></a>

## 全置換で指定長の接頭辞・接尾辞ソート最短手数総和

長さ 3N の置換を、長さ 2N の接頭辞または接尾辞を昇順ソートする2種類の操作だけで整列する。全置換について最小手数の総和を求める。

`sum_shortest_equal_prefix_suffix_sorts(n,mod)`：3N より大きい素数 mod での総和。N≤10^6。

全置換は3手以内で整列できる。0手は1個、1手以内は $2(2N)!-N!$（両操作共通は中央N項のみ未整列）。先に接頭辞ソートする2手以内の条件は最小N値が先頭2N位置にあることなので、その個数は $(2N)!^2/N!$。逆順操作と共通の個数は $N!^3\sum_{a=0}^N\binom Na^2\binom{N+a}N$（最初のN位置の最小値群の個数をaとする）。包除原理で2手以内を数え、総数の3倍から高々0,1,2手の各個数を引く。時間・空間 $O(N)$。[CF1768 E](https://codeforces.com/problemset/problem/1768/E)。

<a id="count-bitonic-permutations-with-two-fixed-entries"></a>

## 2位置の値が指定された厳密山型置換数

2位置 i,j の値をそれぞれ x,y と指定する。最大値まで厳密増加し、その後厳密減少する置換（両側非空）の個数を求める。

`count_bitonic_permutations_with_two_entries(n,i,j,x,y)`：個数 mod 1000000007。添字・値0始まり。

最大値未満の値を左上り側へ選ぶ部分集合が置換を一意に決める。指定の各値が左右どちらに所属するかを高々4通り調べる。左側の指定位置はそれ未満の選択数、右側なら未選択数、最大値の位置なら全選択数を強制する。この接頭辞個数制約の隙間を二項係数で数えて掛け、片側が空の解を除く。時間・空間 $O(N)$。[CF1763 D](https://codeforces.com/problemset/problem/1763/D)。

<a id="expected-random-inversion-swaps-to-binary-sort"></a>

## ランダム逆転対交換で二値列を整列する期待操作数

二値列 A が与えられる。毎回 i<j を一様に選び、逆転していれば交換する（逆転していなくても1試行と数える）。整列までの試行回数の期待値を求める。

`expected_random_binary_sort_attempts(a)`：期待値 mod 998244353。

0の個数をZ、先頭Z項にある1の個数をbとする。これが1減る試行は先頭の誤った1と後半の誤った0を交換するときだけなので確率 $b^2/\binom N2$。各bでの幾何待ち時間の期待値を足すと $\binom N2\sum_{i=1}^b i^{-2}$。時間 $O(N)$、空間 $O(b)$。[CF1753 C](https://codeforces.com/problemset/problem/1753/C)。

<a id="count-outcomes-after-each-exact-arbitrary-swap-count"></a>

## 全手数ごとに任意交換で到達する置換数

初期恒等置換から任意2位置の交換を厳密に j 回行う。j=0,…,K のそれぞれで到達できる相異なる置換の個数を求める。

`count_exact_transposition_outcomes(n,k,mod=1000000007)`：各個数の素数 mod（mod>2K）。N≤10^9、K≤200。

置換の最小交換数がdなら、非固定点数sは高々2d。長さsの固定点無し置換で最小交換数dの個数は、循環の新項挿入または2サイクル形成で $F(s,d)=(s-1)(F(s-1,d-1)+F(s-2,d-1))$。元のN位置からs個選んで掛ける。厳密j回の到達にはd≤jかつ同じ偶奇が必要十分（2回の同じ交換で調整、N≥2）。時間・空間 $O(K^2)$。[CF1516 E](https://codeforces.com/problemset/problem/1516/E)。

<a id="expected-inversions-in-random-partial-permutation-completion"></a>

## 部分置換を一様補完したときの期待転倒数

各値0,…,N−1が高々1回指定され、未指定を−1とした部分置換を与える。残る値の全補完を等確率として期待転倒数を求める。

`expected_partial_permutation_inversions(a)`：期待値 mod 998244353、不正な部分置換は nullopt。

指定済み同士は通常のBIT転倒数。穴同士は大小が半々なので各対の寄与1/2。指定値xと穴の対は、穴が左なら未使用の大きい値数、右なら小さい値数を全穴数で割った確率。未使用値の接頭辞個数と穴の左右個数でまとめて加算する。時間 $O(N\log N)$、空間 $O(N)$。[CF1096 F](https://codeforces.com/problemset/problem/1096/F)。
