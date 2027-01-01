---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_13.cpp
    title: tests/sequence_perm2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_13_samples.cpp
    title: tests/sequence_perm2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArithmeticConstructions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArithmeticConstructions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationArithmeticConstructions.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArithmeticConstructions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArithmeticConstructions.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n\
    namespace eez::daily::arrangement {\n// These constructions with arithmetic predicates\
    \ return labels 1..N unless noted.\ninline std::vector<int> permutation_many_prime_prefix_averages(int\
    \ n) {\n    if(n<1||n>2000000)throw std::invalid_argument(\"N outside 1..2000000\"\
    );\n    if(n<=5){std::vector<int> p(n);std::iota(p.begin(),p.end(),1);return p;}\n\
    \    std::vector<bool> prime(n+1,true);prime[0]=prime[1]=false;\n    for(int x=2;x<=n/x;++x)if(prime[x])for(int\
    \ y=x*x;y<=n;y+=x)prime[y]=false;\n    int c=n/3+1;while(!prime[c])++c;\n    std::vector<int>\
    \ p{c};int k=std::min(c-1,n-c);\n    for(int d=1;d<=k;++d){p.push_back(c-d);p.push_back(c+d);}\n\
    \    for(int x=1;x<c-k;++x)p.push_back(x);\n    for(int x=c+k+1;x<=n;++x)p.push_back(x);\n\
    \    return p;\n}\nstruct ArithmeticPermutationCost {std::uint64_t cost{};std::vector<int>\
    \ permutation;};\ninline ArithmeticPermutationCost minimum_fixed_window_minima_sum(int\
    \ n,int k) {\n    if(n<1||k<1||k>n||n>100000000)throw std::invalid_argument(\"\
    invalid N,K\");\n    int w=n-k+1,q=(w+k-1)/k;ArithmeticPermutationCost r;\n  \
    \  r.permutation.resize(n);\n    for(int i=1;i<=q;++i)r.permutation[i*k-1]=i;\n\
    \    int next=q+1;for(int& x:r.permutation)if(!x)x=next++;\n    r.cost=std::uint64_t(q)*(q-1)/2*k+std::uint64_t(q)*(w-(q-1)*k);\n\
    \    return r;\n}\ninline std::optional<std::vector<int>> permutation_composite_neighbor_sums(int\
    \ n) {\n    if(n<1||n>100000000)throw std::invalid_argument(\"invalid N\");\n\
    \    if(n==1)return std::vector<int>{1};\n    if(n<5)return std::nullopt;\n  \
    \  std::vector<int> p;for(int x=2;x<=n;x+=2)if(x!=4)p.push_back(x);p.push_back(4);p.push_back(5);\n\
    \    for(int x=1;x<=n;x+=2)if(x!=5)p.push_back(x);\n    return p;\n}\ninline std::optional<std::vector<int>>\
    \ permutation_equal_directional_typewriter_resets(int n) {\n    if(n<1||n>100000000)throw\
    \ std::invalid_argument(\"invalid N\");\n    if(n%2==0)return std::nullopt;\n\
    \    std::vector<int> p(n);p[0]=0;for(int i=1;i<n;i+=2){p[i+1]=i;p[i]=i+1;}return\
    \ p; // 0-based\n}\ninline std::uint64_t divisor_swap_position_of_one(std::uint64_t\
    \ n) {\n    if(!n)throw std::invalid_argument(\"N must be positive\");\n    return\
    \ std::bit_floor(n); // 1-based\n}\ninline std::vector<int> divisor_swap_shuffle(int\
    \ n) {\n    if(n<1||n>20000000)throw std::invalid_argument(\"N outside 1..20000000\"\
    );\n    std::vector<int> p(n),spf(n+1),primes;std::iota(p.begin(),p.end(),1);\n\
    \    for(int i=2;i<=n;++i){if(!spf[i]){spf[i]=i;primes.push_back(i);}\n      \
    \  for(int x:primes){if(x>spf[i]||x>n/i)break;spf[i*x]=x;}\n        std::swap(p[i-1],p[i/spf[i]-1]);\n\
    \    }return p;\n}\ninline std::vector<int> divisibility_antichain_neighbor_permutation(int\
    \ n) {\n    if(n<1||n>100000000)throw std::invalid_argument(\"invalid N\");\n\
    \    std::vector<int> p;for(int l=1,r=n;l<=r;++l,--r){p.push_back(l);if(l!=r)p.push_back(r);}return\
    \ p;\n}\ninline Swap minimum_standard_permutation_subarrays_one_swap(const std::vector<int>&\
    \ p) {\n    detail::permutation(p);int n=detail::size(p.size());if(n<3)return\
    \ {0,0};\n    int a=-1,b=-1,z=-1;for(int i=0;i<n;++i){if(p[i]==0)a=i;if(p[i]==1)b=i;if(p[i]==n-1)z=i;}\n\
    \    if(a>b)std::swap(a,b);\n    if(z<a)return {z,a};\n    if(z>b)return {z,b};\n\
    \    return {z,z};\n}\ninline ArithmeticPermutationCost minimize_maximum_fixed_window_extrema_sum(int\
    \ n,int k) {\n    if(n<1||k<1||k>n||n>100000000)throw std::invalid_argument(\"\
    invalid N,K\");\n    ArithmeticPermutationCost r;r.cost=k==1?2ULL*n:std::uint64_t(n)+1;\n\
    \    for(int l=1,h=n;l<=h;++l,--h){r.permutation.push_back(h);if(l!=h)r.permutation.push_back(l);}return\
    \ r;\n}\ninline ArithmeticPermutationCost maximize_index_value_lcm_sum(int n)\
    \ {\n    if(n<1||n>1000000)throw std::invalid_argument(\"N outside 1..1000000\"\
    );\n    ArithmeticPermutationCost r;r.permutation.resize(n);if(n%2)r.permutation[0]=1;\n\
    \    for(int i=n%2;i<n;i+=2){r.permutation[i]=i+2;r.permutation[i+1]=i+1;}\n \
    \   for(int i=0;i<n;++i)r.cost+=std::uint64_t(i+1)/std::gcd(i+1,r.permutation[i])*r.permutation[i];\n\
    \    return r;\n}\ninline std::optional<std::vector<int>> circular_leader_walk_step_permutation(int\
    \ n,const std::vector<int>& leaders) {\n    if(n<1||n>100000000)throw std::invalid_argument(\"\
    invalid N\");\n    std::vector<int> p(n),owner(n+1,-1);\n    for(int x:leaders)if(x<0||x>=n)throw\
    \ std::invalid_argument(\"invalid leader\");\n    for(int i=1;i<int(leaders.size());++i){int\
    \ u=leaders[i-1],v=leaders[i],d=v-u;if(d<=0)d+=n;\n        if((p[u]&&p[u]!=d)||(owner[d]>=0&&owner[d]!=u))return\
    \ std::nullopt;\n        p[u]=d;owner[d]=u;\n    }int d=1;for(int& x:p)if(!x){while(owner[d]>=0)++d;x=d++;}return\
    \ p;\n}\ninline std::vector<int> assign_permutation_for_distinct_differences(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());std::vector<int> order(n),p(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});\n\
    \    for(int i=0;i<n;++i)p[order[i]]=n-i;\n    return p;\n}\n// Maximize the smallest\
    \ absolute difference between neighboring labels.\ninline ArithmeticPermutationCost\
    \ maximize_minimum_neighbor_gap(int n) {\n    if(n<1||n>100000000)throw std::invalid_argument(\"\
    invalid N\");\n    ArithmeticPermutationCost r;r.cost=std::uint64_t(n/2);\n  \
    \  int l=(n+1)/2,h=n;\n    while(l>=1){r.permutation.push_back(l--);if(h>(n+1)/2)r.permutation.push_back(h--);}\n\
    \    return r;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationArithmeticConstructions.hpp
  requiredBy:
  - tests/sequence_perm2_13.cpp
  - tests/sequence_perm2_13_samples.cpp
  timestamp: '2026-12-28 18:10:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationArithmeticConstructions.hpp
layout: document
title: "\u7D20\u6570\u30FBGCD\u30FB\u96A3\u63A5\u5024\u30FB\u56FA\u5B9A\u9577\u533A\
  \u9593\u306E\u6761\u4EF6\u4ED8\u304D\u9806\u5217\u69CB\u6210"
---

名前空間 `eez::daily::arrangement`。添字・通常の置換は $0$ 始まり。算術述語 API では明記された値開始番号に従う。区間は半開区間。操作規則を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationArithmeticConstructions.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto x=minimum_fixed_window_minima_sum(4,2);
    assert(x.cost==4);
    assert(divisor_swap_position_of_one(17)==16);
    assert(maximize_index_value_lcm_sum(3).cost==13);
    assert(permutation_composite_neighbor_sums(5));
}
~~~

<a id="construct-permutation-with-many-prime-prefix-ceil-averages"></a>

## 接頭平均切上げが多数素数となる置換構成

長さNの1始まり置換で、接頭平均を切り上げた値が素数となる接頭部を少なくとも $\lfloor N/3\rfloor-1$ 個持つ置換を求める。

`permutation_many_prime_prefix_averages(n)`：値1始まりの置換。$1\le N\le2\cdot10^6$。

Bertrandの仮説から、$N\ge6$ では $\lfloor N/3\rfloor$ とその2倍の間に素数cがある。c,c−1,c+1,c−2,c+2,…と対称に未使用値を追加すれば、対称範囲内の接頭平均の切上げは全てcになる。必要個数以上を作れたら余りを任意順に付加する。小Nは条件自明。時間 $O(N\log\log N)$、空間 $O(N)$。 [CF 2089 A](https://codeforces.com/problemset/problem/2089/A)。

<a id="minimum-sum-of-fixed-window-minima-permutation"></a>

## 固定窓の最小値総和を最小にする置換

1,…,Nの置換を構成し、全長Kの連続窓の最小値を合計した値を最小化する。

`minimum_fixed_window_minima_sum(n,k)`：最小 `cost` と値1始まりの置換。

各値は高々K窓で最小値となる。最小値1の窓を可能な限りK個、2を次にK個…と割り当てる場合が下界。小値1,2,…を位置K,2K,…へ置くと、それぞれが互いに異なるK窓を覆って下界を達成し、残る位置には大きな値を置けばよい。時間・空間 $O(N)$。 [CF 2048 B](https://codeforces.com/problemset/problem/2048/B)。

<a id="construct-permutation-with-composite-neighbor-sums"></a>

## 全隣接和が合成数となる置換構成

1,…,Nを並べ、全隣接2項の和が合成数となる置換を求める。

`permutation_composite_neighbor_sums(n)`：値1始まりの置換、または nullopt。

N≥5なら偶数を並べて4で終え、5から奇数群を続ける。同偶奇和は4以上の偶数、境界の和は9。N=2,3,4では偶数と奇数の全異偶奇対の和が素数なので不可、N=1は条件空。時間・空間 $O(N)$。 [CF 2037 C](https://codeforces.com/problemset/problem/2037/C)。

<a id="balanced-directional-typewriter-resets-permutation"></a>

## 各値を昇順に配置する左右の走査回数が等しい順列の構成

空列の位置を左端（または右端）から移動するカーソルで指定し、小さい値から未記入位置へ書く。逆方向へ移動するには初期端へリセットが必要。左右方式の最少リセット数が同じとなる置換を求める。

`permutation_equal_directional_typewriter_resets(n)`：0始まり置換または nullopt。

値が昇順に書かれるので逆置換の隣接下降が左方式のリセット、隣接上昇が右方式のリセットになる。両者の和はN−1、従ってNは奇数でなければならない。逆置換を [0,2,1,4,3,…] にすると両者が等しい。時間・空間 $O(N)$。 [CF 2001 B](https://codeforces.com/problemset/problem/2001/B)。

<a id="fixed-divisor-swap-shuffle-position"></a>

## 最大真約数との順次交換後の値位置

初期列1,…,Nに対し、i=2,…,Nの順で位置iとその最大真約数位置を交換する。最終配置または値1の位置を求める。

`divisor_swap_shuffle(n), divisor_swap_position_of_one(n)`：`divisor_swap_shuffle` は値1始まりの最終列（N≤2×10^7）、`divisor_swap_position_of_one` は値1の1始まり位置（uint64）。

最大真約数はiを最小素因数で割った商。線形篩で全交換を実行できる。値1が位置2^kにあるとき、この位置を真約数に持つ次の最小候補は2^{k+1}で、そこへ初めて移る。従って値1の最終位置はN以下最大の2冪。全配置は時間・空間 $O(N)$、単独照会は固定幅整数で $O(1)$。 [CF 1937 A](https://codeforces.com/problemset/problem/1937/A)。

<a id="construct-divisibility-antichain-of-adjacent-permutation-pairs"></a>

## 隣接値対が成分別整除で反鎖となる置換

1,…,Nの置換Pで、異なる2つの隣接対 $(P_i,P_{i+1}),(P_j,P_{j+1})$ の一方が他方を成分ごとに割り切ることがない配置を求める。

`divisibility_antichain_neighbor_permutation(n)`：値1始まりの置換。

小さい値と大きい値を交互に置く。大値群はいずれもN/2より大きいため相異なる2大値は互いを割り切れない。小→大同士または大→小同士は大値の次元で比較不能であり、逆向きの対の比較では大値が小値を割り切れない。時間・空間 $O(N)$。 [CF 1930 B](https://codeforces.com/problemset/problem/1930/B)。

<a id="single-swap-minimum-standard-permutation-subarrays"></a>

## 一交換で標準置換区間数を最小化

置換Pの任意位置対をちょうど1回（同位置でも可）交換する。値集合が1,…,Lである長さLの連続区間の個数を最小化する交換位置を求める。

`minimum_standard_permutation_subarrays_one_swap(p)`：0始まりの交換対。N≥1、通常の置換値は0始まり。

値1単独と全体は必ず標準置換区間。N≥3のとき、値Nが値1と値2の位置の間にあれば、他の長さでは標準置換区間を作れない。外側にあれば近い方の値1または2と交換して間へ入れる。時間 $O(N)$、追加空間 $O(N)$（置換入力検証を含む）。 [CF 1838 B](https://codeforces.com/problemset/problem/1838/B)。

<a id="minimize-maximum-window-extrema-sum-permutation"></a>

## 固定窓の最大値最小値和の最大を最小にする置換

1,…,Nの置換を構成し、全長Kの連続窓の最大値＋最小値のうち最大を最小化する。

`minimize_maximum_fixed_window_extrema_sum(n,k)`：最小 `cost` と値1始まりの置換。

K=1なら最大値2Nが強制。K≥2では値Nを含む窓から下界N+1を得る。N,1,N−1,2,…と交互に置けば、任意窓で最大値を含む隣接小値も窓内にあり、それらの和はN+1以下（最大値が小値群にある例外でも上界内）。時間・空間 $O(N)$。 [CF 1770 B](https://codeforces.com/problemset/problem/1770/B)。

<a id="maximum-index-value-lcm-permutation"></a>

## 位置値LCM総和最大の置換

値1始まりの置換Pを構成し、 $\sum_{i=1}^{N}\operatorname{lcm}(i,P_i)$ を最大化する。

`maximize_index_value_lcm_sum(n)`：最大 `cost` と値1始まりの置換。N≤10^6。

非固定点ではLCM≤積で、積和の恒等割当からの損失は $\frac12\sum_i(i-P_i)^2$。固定点i≥2ではさらにi²−iの損失を負う。従って最大値は二乗和から $\lfloor N/2\rfloor$ を引いた値以下。連続整数を対交換すればGCD=1で差1、奇数Nなら1だけ固定して下界を達成する。時間 $O(N\log N)$（GCDの保守上界）、空間 $O(N)$。 [CF 1712 B](https://codeforces.com/problemset/problem/1712/B)。

<a id="construct-permutation-step-lengths-from-circular-leader-walk"></a>

## 円環上の遷移列から移動距離が順列となる割当を復元

円環 N 位置の連続訪問位置列 L に対し、位置 i から時計回りに S[i] 進むと L を再現でき、S が 1,…,N の順列となる割当を求める。

`circular_leader_walk_step_permutation(n,leaders)`：値1始まりの歩数置換または nullopt。位置列は0始まり。

隣接する公開遷移u→vによって歩数は(v−u) mod Nで強制され、剰余0はNと読む。同じuに異なる歩数を要求する場合や異なる位置に同じ歩数を要求する場合は矛盾。それ以外の未指定位置には残り歩数を任意に割り当てられる。時間 $O(N+M)$、空間 $O(N)$。 [CF 818 B](https://codeforces.com/problemset/problem/818/B)。

<a id="maximum-distinct-differences-by-permutation-assignment"></a>

## 差 A[i]−P[i] の異値数を最大化する順列

任意整数列Aに対し、1,…,Nの置換Bを割り当てて差 $A_i-B_i$ の相異なる値の個数を最大化する。

`assign_permutation_for_distinct_differences(a)`：最大N種類を達成する、値1始まりの置換B。

Aの非減少順に添字を並べ、その順にN,N−1,…,1を割り当てれば、元値も差の加算項も非減少で後者は真に増加する。差は全て相異なるので最適。時間 $O(N\log N)$、空間 $O(N)$。 [CF 1867 A](https://codeforces.com/problemset/problem/1867/A)。

<a id="maximize-minimum-neighbor-gap-permutation"></a>

## 隣接絶対差の最小を最大化する置換

1,…,Nの置換を構成し、隣接する2値の絶対差のうち最小値を最大化する。

`maximize_minimum_neighbor_gap(n)`：最適値 cost と値1始まりの置換。N=1は費用0。

中央の値は他のどの値との差も高々⌊N/2⌋（N≥2）なので上界がある。小値側を中央から降順、大値側を最大値から降順に交互出力すると全隣接差が⌊N/2⌋以上になり上界に一致する。時間・空間 $O(N)$。[CF 1754 B](https://codeforces.com/problemset/problem/1754/B)。
