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
    path: daily/algorithm/PermutationSearchAndRankCounts.hpp
    title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\
      \u30EB\u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationClassicConstructs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationClassicConstructs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationClassicConstructs.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationClassicConstructs.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationClassicConstructs.hpp\n\
    #pragma once\n#include \"PermutationSearchAndRankCounts.hpp\"\n#include <set>\n\
    #include <optional>\n#include <array>\n#include <limits>\nnamespace eez::daily::arrangement\
    \ {\ninline std::vector<int> array_after_forward_bubble_rounds(const std::vector<int>&\
    \ a,std::uint64_t rounds){\n    int n=detail::size(a.size());std::vector<int>\
    \ id(n),rank(n),code(n),out(n);\n    std::iota(id.begin(),id.end(),0);std::stable_sort(id.begin(),id.end(),[&](int\
    \ i,int j){return a[i]<a[j];});\n    for(int i=0;i<n;++i)rank[id[i]]=i;\n    auto\
    \ v=eez::daily::inversion_profile(rank).greater_before;\n    int k=int(std::min(rounds,std::uint64_t(n)));\n\
    \    for(int i=0;i+k<n;++i)if(v[i+k]>std::size_t(k))code[i]=int(v[i+k])-k;\n \
    \   eez::daily::FenwickTree<int> bit(std::vector<int>(n,1));\n    for(int i=n-1;i>=0;--i){int\
    \ x=int(bit.lower_bound(i+1-code[i]));out[i]=a[id[x]];bit.add(x,-1);}\n    return\
    \ out;\n}\ninline std::optional<std::vector<int>> third_permutation_avoiding_two_labels(const\
    \ std::vector<int>& a,const std::vector<int>& b){\n    detail::permutation(a);detail::permutation(b);int\
    \ n=int(a.size());if(b.size()!=a.size())throw std::invalid_argument(\"third permutation\
    \ sizes\");\n    auto good=[&](int i,int x){return x!=a[i]&&x!=b[i];};\n    std::vector<int>\
    \ c(n),free(n);std::iota(c.begin(),c.end(),0);free=c;\n    if(n<=6){do{bool ok=true;for(int\
    \ i=0;i<n;++i)ok&=good(i,c[i]);if(ok)return c;}while(std::next_permutation(c.begin(),c.end()));return\
    \ std::nullopt;}\n    for(int i=0;i<n;++i){int j=0;while(j<int(free.size())&&!good(i,free[j]))++j;\n\
    \        if(j<int(free.size())){c[i]=free[j];free[j]=free.back();free.pop_back();}\n\
    \        else{\n            int x=free.back();free.pop_back();int t=0;while(t<i&&(!good(i,c[t])||!good(t,x)))++t;\n\
    \            if(t==i)throw std::logic_error(\"third permutation matching invariant\"\
    );\n            c[i]=c[t];c[t]=x;\n        }\n    }\n    return c;\n}\n// 1..N\
    \ permutation p with i+p[i] prime; returned values are 1-based.\ninline std::vector<int>\
    \ permutation_prime_position_sums(int n){\n    if(n<1||n>3000000)throw std::invalid_argument(\"\
    prime sum permutation size\");\n    std::vector<char> prime(2*n+2,1);prime[0]=prime[1]=0;\n\
    \    for(int i=2;i<=2*n/i;++i)if(prime[i])for(int j=i*i;j<=2*n;j+=i)prime[j]=0;\n\
    \    std::vector<int> p(n);for(int r=n;r>0;){int s=r+1;while(!prime[s])++s;int\
    \ l=s-r;for(int i=l;i<=r;++i)p[i-1]=s-i;r=l-1;}\n    return p;\n}\ninline std::optional<std::vector<int>>\
    \ lex_min_permutation_without_unit_gaps(int n){\n    if(n<0||n>3000000)throw std::invalid_argument(\"\
    beautiful permutation size\");\n    std::set<int> free;for(int i=0;i<n;++i)free.insert(free.end(),i);std::vector<int>\
    \ p;\n    while(free.size()>5){auto it=free.begin();while(!p.empty()&&std::abs(*it-p.back())==1)++it;p.push_back(*it);free.erase(it);}\n\
    \    std::vector<int> tail(free.begin(),free.end());\n    do{bool ok=p.empty()||tail.empty()||std::abs(p.back()-tail.front())!=1;for(std::size_t\
    \ i=1;i<tail.size();++i)ok&=std::abs(tail[i]-tail[i-1])!=1;\n        if(ok){p.insert(p.end(),tail.begin(),tail.end());return\
    \ p;}}while(std::next_permutation(tail.begin(),tail.end()));\n    return std::nullopt;\n\
    }\ninline std::uint32_t count_permutations_without_unit_neighbor_gaps(int n){\n\
    \    using namespace counting_detail;constexpr M p=1000000007;\n    if(n<0||n>4000)throw\
    \ std::invalid_argument(\"beautiful count size\");\n    expectation_detail::PrimeBinomial\
    \ c(n,p);M ans=c.fac[n];std::vector<M> powers(n+1,1);for(int i=1;i<=n;++i)powers[i]=mul(powers[i-1],2,p);\n\
    \    for(int k=1;k<n;++k){M x=0;for(int r=1;r<=std::min(k,n-k);++r)x=add(x,mul(powers[r],mul(c.choose(k-1,r-1),c.choose(n-k,r),p),p),p);\n\
    \        x=mul(x,c.fac[n-k],p);ans=k%2?sub(ans,x,p):add(ans,x,p);}\n    return\
    \ ans;\n}\ninline std::uint32_t permutation_positive_return_rounds_mod(const std::vector<int>&\
    \ a,std::uint32_t mod=1000000007){\n    using namespace counting_detail;require_mod(mod);detail::permutation(a);int\
    \ n=int(a.size());std::vector<int> spf(n+1),exp(n+1);std::vector<char>seen(n);\n\
    \    for(int i=2;i<=n;++i)if(!spf[i])for(int j=i;j<=n;j+=i)if(!spf[j])spf[j]=i;\n\
    \    for(int i=0;i<n;++i)if(!seen[i]){int len=0;for(int j=i;!seen[j];j=a[j]){seen[j]=1;++len;}while(len>1){int\
    \ p=spf[len],c=0;do{len/=p;++c;}while(len%p==0);exp[p]=std::max(exp[p],c);}}\n\
    \    M ans=1%mod;for(int i=2;i<=n;++i)if(exp[i])ans=mul(ans,wide_pow(i,unsigned(exp[i]),mod),mod);\n\
    \    return ans;\n}\ninline std::optional<std::uint64_t> permutation_lex_rank_uint64(const\
    \ std::vector<int>& p){\n    using U=std::uint64_t;auto d=permutation_rank_detail::digits(p);int\
    \ n=int(d.size());U rank=0;\n    for(int i=0;i<n;++i){int radix=n-i;if(rank>(std::numeric_limits<U>::max()-d[i])/radix)return\
    \ std::nullopt;rank=rank*radix+d[i];}\n    return rank;\n}\ninline std::optional<std::vector<int>>\
    \ permutation_from_lex_rank_uint64(int n,std::uint64_t rank){\n    if(n<0||n>100000000)throw\
    \ std::invalid_argument(\"lex unrank size\");\n    std::vector<int> d(n);\n  \
    \  for(int i=n-1;i>=0;--i){d[i]=int(rank%std::uint64_t(n-i));rank/=n-i;}\n   \
    \ if(rank)return std::nullopt;\n    return permutation_rank_detail::from_digits(d);\n\
    }\ninline std::optional<std::vector<int>> permutation_with_lis_lds_lengths(int\
    \ n,int l,int d){\n    if(n<1||n>100000000||l<1||d<1||l>n||d>n||l+d-1>n||std::int64_t(l)*d<n)return\
    \ std::nullopt;\n    std::vector<int> p;int left=n-d-(l-1),start=0;\n    for(int\
    \ i=0;i<l;++i){int size=d;if(i){int more=std::min(left,d-1);size=more+1;left-=more;}\n\
    \        for(int j=size-1;j>=0;--j)p.push_back(start+j);\n        start+=size;\n\
    \    }\n    return p;\n}\ninline std::optional<std::vector<int>> permutation_with_longest_monotone_length(int\
    \ n,int k){\n    if(n<1||k<1||k>n||std::int64_t(k)*k<n)return std::nullopt;\n\
    \    return permutation_with_lis_lds_lengths(n,(n-1)/k+1,k);\n}\ninline std::optional<std::vector<int>>\
    \ permutation_with_exact_manhattan_displacement(int n,std::uint64_t k){\n    if(n<1||n>100000000||(k&1)||k>std::uint64_t(n/2)*std::uint64_t(n-n/2)*2)return\
    \ std::nullopt;\n    std::vector<int> p(n);std::iota(p.begin(),p.end(),0);k/=2;\n\
    \    for(int i=0,j=n-1;i<j&&k;++i,--j){int d=int(std::min(k,std::uint64_t(j-i)));std::swap(p[i],p[i+d]);k-=d;}\n\
    \    return p;\n}\ninline std::int64_t maximum_divisibility_signed_permutation_weight(std::uint64_t\
    \ n,std::uint64_t x,std::uint64_t y){\n    if(!x||!y||n>1000000000)throw std::invalid_argument(\"\
    divisibility weight input\");\n    auto a=x/std::gcd(x,y);auto both=a>n/y?0:n/(a*y),pos=n/x-both,neg=n/y-both;\n\
    \    return std::int64_t(pos*(2*n-pos+1)/2)-std::int64_t(neg*(neg+1)/2);\n}\n\
    inline std::optional<std::vector<std::array<int,3>>> construct_modular_sum_permutation_triple(int\
    \ n){\n    if(n<1||n>100000000||n%2==0)return std::nullopt;\n    std::vector<std::array<int,3>>\
    \ a(n);for(int i=0;i<n;++i)a[i]={i,i,2*i%n};return a;\n}\ninline std::optional<std::vector<int>>\
    \ nonzero_neighbor_sum_permutation_array(int n){\n    if(n<1||n>100000000||n==1||n==3||n==5)return\
    \ std::nullopt;\n    if(n==2)return std::vector<int>{1,1};\n    std::vector<int>\
    \ p=n%2?std::vector<int>{-5,8,1,-3,-4,-2,5}:std::vector<int>{1,2,-2,-1};\n   \
    \ while(int(p.size())<n){int a=p[p.size()-2],b=p.back();p.push_back(-b);p.push_back(a-b);}\n\
    \    return p;\n}\nstruct ModuloPermutationReplacementPlan {std::vector<int> permutation;std::vector<std::pair<int,int>>\
    \ operations;}; // values 1..N, position and modulus\ninline std::optional<ModuloPermutationReplacementPlan>\
    \ minimum_modulo_permutation_replacements(std::vector<int> a){\n    int n=detail::size(a.size());std::vector<char>seen(n+1);std::vector<int>\
    \ missing,extra;\n    for(int i=0;i<n;++i){int x=a[i];if(x<=0)throw std::invalid_argument(\"\
    positive modulo replacement values\");if(x<=n&&!seen[x])seen[x]=1;else extra.push_back(i);}\n\
    \    for(int i=1;i<=n;++i)if(!seen[i])missing.push_back(i);\n    std::sort(extra.begin(),extra.end(),[&](int\
    \ i,int j){return a[i]<a[j];});ModuloPermutationReplacementPlan r;\n    for(int\
    \ i=0;i<int(extra.size());++i){int j=extra[i],x=missing[i];if(std::int64_t(a[j])<=2LL*x)return\
    \ std::nullopt;r.operations.emplace_back(j,a[j]-x);a[j]=x;}\n    r.permutation=std::move(a);return\
    \ r;\n}\n}\n"
  dependsOn:
  - daily/algorithm/PermutationSearchAndRankCounts.hpp
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationClassicConstructs.hpp
  requiredBy:
  - tests/sequence_perm2_12_samples.cpp
  - tests/sequence_perm2_12.cpp
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationClassicConstructs.hpp
layout: document
title: "\u57FA\u672C\u69CB\u6210\u30FB\u7F6E\u63DB\u9806\u4F4D\u30FB\u56FA\u5B9A\u56DE\
  \u6570\u51E6\u7406"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationClassicConstructs.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(array_after_forward_bubble_rounds({3,2,4,1,4},2)==std::vector<int>({2,1,3,4,4}));
    assert(lex_min_permutation_without_unit_gaps(5)==std::vector<int>({0,2,4,1,3}));
    assert(count_permutations_without_unit_neighbor_gaps(5)==14);
    assert(permutation_lex_rank_uint64({0,1,3,2})==1);
}
~~~

<a id="array-after-fixed-forward-bubble-rounds"></a>

## 固定回数のバブル掃引後の整数列

整数列Aを、毎回左から右に全隣接対を見て逆転対だけを交換する全列バブル掃引でK回処理した結果列を求める。

`array_after_forward_bubble_rounds(a,rounds)`：K回後の値列（重複可、Kはuint64）。

同値の出現を元位置順に区別すれば、厳密逆転交換は安定な全単射順位の交換として扱える。先行大値数の転倒表vについて、K回後の位置iのコードは元のv[i+K]からKを引いた正部分（末尾K桁は0）。非零コードの要素は各掃引で1つ左に動き値が1減るため。変換したコードを残存順位のFenwick選択で復元し、元の値に戻す。時間 $O(N\log N)$、空間 $O(N)$。[CSES 3152](https://cses.fi/problemset/task/3152)。

<a id="construct-third-permutation-avoiding-two-position-labels"></a>

## 各位置2禁止ラベルを避ける第三置換

長さNの置換A,Bが与えられる。全位置iでC_i≠A_iかつC_i≠B_iとなる第三置換Cを求める。

`third_permutation_avoiding_two_labels(a,b)`：置換または nullopt。A,Bの各対応値が同じでも可。

各位置が禁止する値は高々2つ、各値を禁止する位置も高々2つ。N≥7なら余り3値以上では必ず可行値を見つけられ、余り2値以下で失敗したときは既に割り当てた5位置から選んで交換する。現在値が禁止される既割当位置は高々2、現在位置が禁止する割当値を持つ位置も高々2なので、両方回避できる相方が存在する。N≤6は全探索。時間・空間 $O(N)$。[CSES 3422](https://cses.fi/problemset/task/3422)。

<a id="construct-permutation-with-prime-position-value-sums"></a>

## 位置と値の和を素数にする置換

1,…,Nの置換Pで、全位置i（1始まり）に対しi+P_iが素数となる配置を求める。

`permutation_prime_position_sums(n)`：条件を満たす置換（値1始まり）。N≤3,000,000。

Bertrandの仮説によりNより大きく2N以下の素数sがある（N=1はs=2）。区間[s−N,N]上でiをs−iに対応させれば、区間内置換で全和がsとなる。残り先頭領域は小さい同型問題。篩で2N以下の素数を調べる。時間 $O(N\log\log N)$、空間 $O(N)$。[CSES 3423](https://cses.fi/problemset/task/3423)。

<a id="lex-min-beautiful-permutation-without-unit-adjacent-gaps"></a>

## 隣接絶対差1禁止の辞書最小置換

長さNの置換で隣接絶対差1を含まないもののうち、辞書順最小を求める。

`lex_min_permutation_without_unit_gaps(n)`：辞書順最小置換または nullopt。N≤3,000,000。

未使用値が6個以上なら、現在値との差1を避ける最小値を選ぶ。選択後に残る値5個以上と現在の値を頂点にすると、許容隣接グラフの各頂点次数は頂点数−3以上。Diracの条件を満たすので現在位置から全未使用値を通る道が存在し、選択は必ず補完できる。残り5個以下は辞書順全探索で最初の可行列。順序付き集合で最小候補を管理する。時間 $O(N\log N)$（保守上界）、空間 $O(N)$。[CSES 3175](https://cses.fi/problemset/task/3175)。

<a id="count-beautiful-permutations-without-unit-adjacent-gaps"></a>

## 隣接絶対差1禁止全置換数

長さNの置換で隣接絶対差1を1個も含まない置換の個数を求める。

`count_permutations_without_unit_neighbor_gaps(n)`：個数 mod 10^9+7。N≤4000。

禁止隣接値対は値の道の辺である。k本の辺を指定して隣接させるには、選んだ辺の各連続runを一つのブロックとして順方向・逆方向を決めればよい。r個のrunとなる選択数は $\binom{k-1}{r-1}\binom{N-k}{r}$、その寄与は $2^r(N-k)!$。kの偶奇で包除して禁止対なしの個数を求める。時間 $O(N^2)$、空間 $O(N)$。[CSES 1075](https://cses.fi/problemset/task/1075)。

<a id="permutation-positive-return-rounds-modulo"></a>

## 置換の最小正周期を法で求める

固定置換Pを恒等置換から各手1回適用する。初めて恒等へ戻る正の手数を法modで求める。

`permutation_positive_return_rounds_mod(a,mod)`：最小正周期 mod（合成数も可）。

各サイクルが同時に初期位置へ戻る最初の正時刻は、全サイクル長の最小公倍数。積そのものは巨大になり得るため、最小素因子篩で各長さを因数分解し各素数の最大指数を保持し、素数冪を法の下で掛ける。時間 $O(N\log\log N+\log N\cdot\#p)$（#pは実際の素因子数）、空間 $O(N)$。[CSES 3398](https://cses.fi/problemset/task/3398)。

<a id="permutation-lex-rank-and-unrank-uint64"></a>

## 64bit辞書順位と置換の相互変換

長さNの置換の0始まり辞書順順位を求める、または指定64bit非負順位からその置換を構成する。

`permutation_lex_rank_uint64(p); permutation_from_lex_rank_uint64(n,rank)`：順位または置換の optional。順位が64bitを超える・置換が存在しないとき nullopt。

各値の未使用値中の相対順位が階乗進法の桁になり、Fenwick木でO(log N)ずつ得られる。順位は左から混合基数のHorner法で溢れ検査しながら復元。逆変換は右から基数1,2,…で割った剰余を桁にして未使用値のk番目を求める。時間 $O(N\log N)$、空間 $O(N)$。[CSES 3397](https://cses.fi/problemset/task/3397)。

<a id="construct-permutation-with-exact-lis-lds-lengths"></a>

## 指定LIS/LDS長を持つ置換構成

N とL,Dが与えられる。最長増加部分列長が厳密にL、最長減少部分列長が厳密にDである置換を求める。最長単調部分列長max(L,D)だけを指定する形式も提供。

`permutation_with_lis_lds_lengths(n,l,d); permutation_with_longest_monotone_length(n,k)`：置換または nullopt。

存在条件は $L+D-1\le N\le LD$。左右2種類の最長部分列の共有は高々1、各位置に増加・減少の最長末尾長の異なるペアが対応するので必要。十分性はL個の連続な値域ブロックを全体では小さい順、各内部では降順に置き、ブロック長を総和N・最大D・各1以上にして達成。単調最長KのみならN≤K²の場合にD=K,L=ceil(N/K)を選ぶ。時間・空間 $O(N)$。[CSES 2215](https://cses.fi/problemset/task/2215)。

<a id="construct-permutation-with-exact-manhattan-displacement"></a>

## 位置値L1距離の指定値を持つ置換構成

長さNの置換で位置値の絶対差の総和がちょうどKになる配置を求める。

`permutation_with_exact_manhattan_displacement(n,k)`：置換または nullopt。Kはuint64。

差の和は偶数で、閾値を横切る要素対の寄与から最大は $2\lfloor N/2\rfloor\lceil N/2\rceil$。恒等から未使用領域の左右端を交換するとその距離の2倍だけ総和が増える。残り目標が2倍距離未満なら、左端から必要距離の位置と交換すればぴったり達成し終了。時間・空間 $O(N)$。[CF1978 C](https://codeforces.com/problemset/problem/1978/C)。

<a id="maximum-signed-division-index-permutation-weight"></a>

## Xの倍数添字の値和−Yの倍数添字の値和を最大化する順列

1,…,Nの置換Pに対し、位置がXの倍数の値和からYの倍数の値和を引いた量を最大化する。

`maximum_divisibility_signed_permutation_weight(n,x,y)`：最大値（64bit）。N≤10^9。

両方の倍数位置は寄与0。正の寄与を持つ位置数a=N/X−N/lcm、負の寄与数b=N/Y−N/lcm。正位置へ最大a値、負位置へ最小b値を割り当てれば交換法で最適。等差数列和で値を計算する。時間 $O(\log\min(X,Y))$、空間 $O(1)$。[CF1872 D](https://codeforces.com/problemset/problem/1872/D)。

<a id="construct-modular-sum-permutation-triple"></a>

## 位置ごとの和modNが置換となる三置換構成

長さNの置換A,B,Cで、各位置C_iが(A_i+B_i) mod Nに等しくなる配置を求める。

`construct_modular_sum_permutation_triple(n)`：各位置の(A_i,B_i,C_i)または nullopt。N≥1。

全位置和を法Nで取るとCの全和はA+Bの全和と等しい必要があり、 $N(N-1)/2\equiv0\pmod N$ が必要、従ってN奇数。奇数ならA=Bは恒等、Cは値を2倍して法Nを取ると単射になる。時間・空間 $O(N)$。[CF303 A](https://codeforces.com/problemset/problem/303/A)。

<a id="construct-nonzero-array-permuted-by-neighbor-sums"></a>

## 左右近傍和が元列の並べ替えとなる非零整数列

長さNの非零整数列Aを構成し、各項を左右隣接値の和（端は片側のみ）で同時に更新した列がAと同じ多重集合になるようにする。

`nonzero_neighbor_sum_permutation_array(n)`：構成列または nullopt。

N=1,3では値和保存より不可能。N=5なら内側3値和が0となり、中間値cの更新値は−c。両端更新値を消去した後、−cが元のどちらかの端値である必要があるが、その端側の隣接和が0になってしまう。N=2,4,7の具体例から、末尾a,bが相異非零なら末尾に−b,a−bを付けて2項延長することで、更新列に新2値と旧末尾更新に欠けた値aを正しく加えられる。末尾対の写像は3周期で非零・相異を維持する。時間・空間 $O(N)$。[CF1918 G](https://codeforces.com/problemset/problem/1918/G)。

<a id="minimum-modulo-conversion-to-standard-permutation"></a>

## 剰余代入で標準置換にする最少回数

長さNの正整数列Aに対し、任意位置の値xを任意正整数mで割った剰余へ変更する。1,…,Nの置換へ変換する最少回数を求める。

`minimum_modulo_permutation_replacements(a)`：最小回数分の(位置,正の法)の操作列と完成置換、または nullopt。値1始まり。

元の標準域内の各存在値を1つ残す。変更値xが目標vになるにはx>2vが必要十分で、その場合m=x−vで1回。元の可用値uをさらに小さいvへ移すため別値xをuへ割り当てる解があれば、xを直接vへ移してuを残しても悪化しない。よって欠損値を埋めるだけでよく、余剰値・欠損値を昇順に対応させ全条件を検査する。時間 $O(N\log N)$、空間 $O(N)$。[CF1617 C](https://codeforces.com/problemset/problem/1617/C)。
