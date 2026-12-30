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
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_03.cpp
    title: tests/sequence_perm2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_03_samples.cpp
    title: tests/sequence_perm2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstraintCounting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstraintCounting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstraintCounting.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstraintCounting.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstraintCounting.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <vector>\n\nnamespace eez::daily::arrangement {\nstruct\
    \ PrefixThresholdBound {\n    int length, below, minimum, maximum; // number of\
    \ labels < below among first length\n};\n\nnamespace constraint_count_detail {\n\
    inline std::uint64_t prefix_threshold_counts(int n,\n        const std::vector<PrefixThresholdBound>&\
    \ bounds,std::uint32_t mod) {\n    if(n<0||n>20)throw std::length_error(\"prefix\
    \ subset counting N>20\");\n    std::vector<std::vector<PrefixThresholdBound>>\
    \ by(n+1);\n    for(auto b:bounds) {\n        if(b.length<0||b.length>n||b.below<0||b.below>n||\n\
    \           b.minimum<0||b.maximum<b.minimum||b.maximum>b.length)\n          \
    \  throw std::invalid_argument(\"prefix threshold constraint\");\n        by[b.length].push_back(b);\n\
    \    }\n    unsigned all=1U<<n;std::vector<std::uint64_t> dp(all);dp[0]=mod?1%mod:1;\n\
    \    for(unsigned s=0;s<all;++s) {\n        if(!dp[s])continue;\n        int k=std::popcount(s);\n\
    \        for(auto b:by[k]) {\n            int count=std::popcount(s&((1U<<b.below)-1U));\n\
    \            if(count<b.minimum||count>b.maximum){dp[s]=0;break;}\n        }\n\
    \        if(dp[s]) for(unsigned rest=(all-1)^s;rest;rest&=rest-1) {\n        \
    \    unsigned t=s|(rest&(-rest));dp[t]+=dp[s];if(mod)dp[t]%=mod;\n        }\n\
    \    }\n    return dp.back();\n}\n} // namespace constraint_count_detail\ninline\
    \ std::uint32_t count_prefix_threshold_permutations(int n,\n        const std::vector<PrefixThresholdBound>&\
    \ bounds,std::uint32_t mod=998244353) {\n    counting_detail::require_mod(mod);\n\
    \    return static_cast<std::uint32_t>(constraint_count_detail::prefix_threshold_counts(n,bounds,mod));\n\
    }\ninline std::uint64_t count_prefix_threshold_permutations_exact(int n,const\
    \ std::vector<PrefixThresholdBound>& bounds) {\n    return constraint_count_detail::prefix_threshold_counts(n,bounds,0);\n\
    }\n\n// flags[k-1] says whether values 0,...,k-1 occupy a contiguous interval.\n\
    inline std::uint32_t count_contiguous_smallest_flags(const std::vector<int>& flags,\n\
    \        std::uint32_t mod=998244353,int quadratic_limit=10000) {\n    using namespace\
    \ counting_detail;require_mod(mod);int n=detail::size(flags.size());\n    if(n>quadratic_limit)throw\
    \ std::length_error(\"contiguous flags quadratic limit\");\n    for(int x:flags)if(x!=0&&x!=1)throw\
    \ std::invalid_argument(\"binary flag required\");\n    if(!n)return 1%mod;\n\
    \    if(!flags.front()||!flags.back())return 0;\n    std::vector<int> gaps;int\
    \ last=0,maxgap=0;\n    for(int i=1;i<n;++i)if(flags[i]){gaps.push_back(i-last);maxgap=std::max(maxgap,i-last);last=i;}\n\
    \    auto fac=factorials(maxgap+1,mod);std::vector<M> primitive(maxgap+1);\n \
    \   for(int d=1;d<=maxgap;++d) {\n        primitive[d]=fac[d+1];\n        for(int\
    \ j=1;j<d;++j)primitive[d]=sub(primitive[d],mul(primitive[j],fac[d-j+1],mod),mod);\n\
    \    }\n    M ans=1%mod;for(int d:gaps)ans=mul(ans,primitive[d],mod);return ans;\n\
    }\n\n// -1 denotes an unassigned position; every assigned value must be within\
    \ distance d.\ninline std::uint32_t count_banded_partial_permutations(const std::vector<int>&\
    \ partial,int d,\n        std::uint32_t mod=998244353,std::uint64_t work_limit=200000000)\
    \ {\n    using namespace counting_detail;require_mod(mod);int n=detail::size(partial.size());\n\
    \    if(d<0)throw std::invalid_argument(\"negative distance\");\n    if(!n)return\
    \ 1%mod;\n    d=std::min(d,n-1);\n    std::vector<int> seen(n,-1);\n    for(int\
    \ i=0;i<n;++i)if(partial[i]!=-1) {\n        int x=partial[i];if(x<0||x>=n)throw\
    \ std::invalid_argument(\"invalid assigned value\");\n        if(std::abs(i-x)>d||seen[x]>=0)return\
    \ 0;\n        seen[x]=i;\n    }\n    if(d==n-1){int k=std::count(partial.begin(),partial.end(),-1);M\
    \ ans=1%mod;\n        for(int i=1;i<=k;++i)ans=mul(ans,i,mod);\n        return\
    \ ans;\n    }\n    if(d>10)throw std::length_error(\"banded assignment width limit\"\
    );\n    int w=2*d+1;unsigned states=1U<<w;\n    if(U(n)*w*states>work_limit)throw\
    \ std::length_error(\"banded assignment work limit\");\n    std::vector<M> dp(states),next(states);unsigned\
    \ initial=0;\n    for(int b=0;b<w;++b)if(b-d<0||b-d>=n)initial|=1U<<b;\n    dp[initial]=1%mod;\n\
    \    for(int i=0;i<n;++i) {\n        std::fill(next.begin(),next.end(),0);\n \
    \       unsigned allowed=0;\n        for(int b=0;b<w;++b) {\n            int x=i-d+b;\n\
    \            if(x>=0&&x<n&&(partial[i]==-1?(seen[x]<0):(x==partial[i])))allowed|=1U<<b;\n\
    \        }\n        unsigned high=(i+d+1>=n)?(1U<<(w-1)):0;\n        for(unsigned\
    \ mask=0;mask<states;++mask)if(dp[mask])\n            for(unsigned free=allowed&~mask;free;free&=free-1)\
    \ {\n                unsigned filled=mask|(free&(-free));\n                if(!(filled&1U))continue;\n\
    \                unsigned to=(filled>>1)|high;next[to]=add(next[to],dp[mask],mod);\n\
    \            }\n        dp.swap(next);\n    }\n    return dp.back();\n}\n\n//\
    \ exact[len] gives the inversion count in a prefix of that length (-1 = unconstrained).\n\
    inline std::uint32_t count_prefix_inversion_checkpoints(const std::vector<int>&\
    \ exact,\n        std::uint32_t mod=998244353,std::uint64_t work_limit=100000000)\
    \ {\n    using namespace counting_detail;require_mod(mod);\n    if(exact.empty())throw\
    \ std::invalid_argument(\"supply N+1 checkpoints\");\n    int n=detail::size(exact.size()-1);\n\
    \    if(exact[0]!=-1&&exact[0]!=0)return 0;\n    int last=0;\n    for(int i=1;i<=n;++i)\
    \ {\n        if(exact[i]<-1)throw std::invalid_argument(\"negative inversion checkpoint\"\
    );\n        if(exact[i]>=0) {\n            if(U(exact[i])>U(i)*(i-1)/2)return\
    \ 0;\n            last=i;\n        }\n    }\n    if(!last) {M ans=1%mod;for(int\
    \ i=1;i<=n;++i)ans=mul(ans,i,mod);return ans;}\n    int cap=exact[last];if(cap==std::numeric_limits<int>::max())throw\
    \ std::length_error(\"prefix inversion cap\");\n    if(U(last)*(U(cap)+1)>work_limit)throw\
    \ std::length_error(\"prefix inversions DP budget\");\n    std::vector<M> dp(std::size_t(cap)+1),next(dp.size());dp[0]=1%mod;\n\
    \    for(int i=1;i<=last;++i) {\n        M s=0;for(int j=0;j<=cap;++j) {\n   \
    \         s=add(s,dp[j],mod);if(j>=i)s=sub(s,dp[j-i],mod);\n            next[j]=(exact[i]<0||j==exact[i])?s:0;\n\
    \        }\n        dp.swap(next);\n    }\n    M ans=dp[cap];for(int i=last+1;i<=n;++i)ans=mul(ans,i,mod);\n\
    \    return ans;\n}\n\n// Number of initial permutations yielding q by a minimum-length\
    \ sequence of\n// adjacent swaps whose final greater-predecessor count is <= k\
    \ for every label.\ninline std::uint32_t inversion_cap_sort_preimages(const std::vector<int>&\
    \ q,int k,std::uint32_t mod=998244353) {\n    using namespace counting_detail;require_mod(mod);detail::permutation(q);int\
    \ n=int(q.size());\n    if(k<0)throw std::invalid_argument(\"negative predecessor\
    \ cap\");\n    FenwickTree<int> bit(n);M ans=1%mod;\n    for(int i=0;i<n;++i)\
    \ {\n        int v=q[i],before=i-bit.prefix_sum(v+1);if(before>k)return 0;\n \
    \       if(before==k)ans=mul(ans,n-v-k,mod);\n        bit.add(v,1);\n    }\n \
    \   return ans;\n}\n\n// Counts permutations with exactly left and right record\
    \ maxima seen from the two ends.\ninline std::uint32_t count_two_sided_record_maxima(int\
    \ n,int left,int right,\n        std::uint32_t mod=998244353,std::uint64_t work_limit=100000000)\
    \ {\n    using namespace counting_detail;require_mod(mod);\n    if(n<0||left<0||right<0)throw\
    \ std::invalid_argument(\"record count bounds\");\n    if(!n)return left==0&&right==0?1%mod:0;\n\
    \    if(!left||!right||left>n||right>n||U(left)+right>U(n)+1)return 0;\n    U\
    \ cells=(U(left)+1)*(U(right)+1);\n    if(cells>work_limit/U(n)||cells>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"record DP budget\");\n    std::vector<M> dp(static_cast<std::size_t>(cells)),next(dp.size());\n\
    \    auto id=[&](int l,int r){return std::size_t(l)*(std::size_t(right)+1)+r;};\n\
    \    dp[id(1,1)]=1%mod;\n    for(int i=2;i<=n;++i) {\n        for(int l=1;l<=left;++l)for(int\
    \ r=1;r<=right;++r)\n            next[id(l,r)]=add(add(dp[id(l-1,r)],dp[id(l,r-1)],mod),mul(i-2,dp[id(l,r)],mod),mod);\n\
    \        dp.swap(next);\n    }\n    return dp[id(left,right)];\n}\n\nstruct ShuffleExpectationResidues\
    \ {std::uint32_t numerator,denominator;};\n// Exact rational identity modulo mod,\
    \ no modular division or assumption on mod.\ninline ShuffleExpectationResidues\
    \ inversion_expectation_after_window_shuffle(\n        const std::vector<int>&\
    \ p,int k,std::uint32_t mod=998244353) {\n    using namespace counting_detail;require_mod(mod);detail::permutation(p);int\
    \ n=int(p.size());\n    if(k<=0||k>n)throw std::invalid_argument(\"shuffle window\
    \ length\");\n    FenwickTree<int> bit(n);U inv=0,inside=0;M sum=0;\n    for(int\
    \ i=0;i<n;++i){\n        inside+=U(i-bit.prefix_sum(p[i]+1));bit.add(p[i],1);\n\
    \    }\n    inv=inside;bit=FenwickTree<int>(n);inside=0;\n    for(int i=0;i<n;++i)\
    \ {\n        if(i>=k){int x=p[i-k];bit.add(x,-1);inside-=U(bit.prefix_sum(x));}\n\
    \        inside+=U(std::min(i,k-1)-bit.prefix_sum(p[i]+1));bit.add(p[i],1);\n\
    \        if(i+1>=k)sum=add(sum,M(inside%mod),mod);\n    }\n    U w=n-k+1;\n  \
    \  return {add(sub(mul(mul(4,w,mod),inv,mod),mul(4,sum,mod),mod),mul(w,U(k)*(k-1),mod),mod),mul(4,w,mod)};\n\
    }\n\n// Every reflection reverses both halves of a nontrivial split. An adjacent\
    \ swap\n// update preserves the two aggregate statistics needed for all reflection\
    \ walks.\nclass SplitReversalInversionIndex {\n    using M=std::uint32_t;using\
    \ U=std::uint64_t;\n    std::vector<int> p_;M mod_,inv_=0,sum_=0,maximum_=0,n_=0;\n\
    \    M residue(std::int64_t x) const {\n        x%=std::int64_t(mod_);if(x<0)x+=mod_;return\
    \ M(x);\n    }\npublic:\n    explicit SplitReversalInversionIndex(std::vector<int>\
    \ p,M mod=998244353):p_(std::move(p)),mod_(mod) {\n        using namespace counting_detail;require_mod(mod);detail::permutation(p_);\n\
    \        int n=int(p_.size());if(n<2)throw std::invalid_argument(\"split requires\
    \ N>=2\");\n        n_=M(U(n)%mod_);maximum_=M((U(n)*(n-1)/2)%mod_);\n       \
    \ FenwickTree<int> bit(n);U inv=0;\n        for(int i=0;i<n;++i){inv+=U(i-bit.prefix_sum(p_[i]+1));bit.add(p_[i],1);}\n\
    \        inv_=M(inv%mod_);M cur=inv_;\n        for(int x:p_){sum_=add(sum_,cur,mod_);cur=add(cur,residue(std::int64_t(n)-1-2LL*x),mod_);}\n\
    \    }\n    void swap_adjacent(int i) {\n        using namespace counting_detail;int\
    \ n=int(p_.size());\n        if(i<0||i>=n-1)throw std::out_of_range(\"adjacent\
    \ swap\");\n        int x=p_[i],y=p_[i+1],sign=x<y?1:-1;\n        inv_=add(inv_,residue(sign),mod_);\n\
    \        sum_=add(sum_,residue(std::int64_t(sign)*(n-2LL*std::abs(x-y))),mod_);\n\
    \        std::swap(p_[i],p_[i+1]);\n    }\n    M total(U steps) const {\n    \
    \    using namespace counting_detail;\n        bool odd=steps&1U;int n=int(p_.size());\n\
    \        using Pair=std::pair<M,M>; // coefficient at shift zero and at each nonzero\
    \ shift\n        auto product=[&](Pair a,Pair b) {\n            M bb=mul(a.second,b.second,mod_);\n\
    \            return Pair{add(mul(a.first,b.first,mod_),mul(n-1,bb,mod_),mod_),\n\
    \                add(add(mul(a.first,b.second,mod_),mul(a.second,b.first,mod_),mod_),mul(n-2,bb,mod_),mod_)};\n\
    \        };\n        Pair a={1%mod_,0},b={0,1%mod_};\n        for(;steps;steps>>=1,b=product(b,b))if(steps&1U)a=product(a,b);\n\
    \        M base=odd?sub(maximum_,inv_,mod_):inv_;\n        M all=odd?sub(mul(n_,maximum_,mod_),sum_,mod_):sum_;\n\
    \        return add(mul(a.second,all,mod_),mul(sub(a.first,a.second,mod_),base,mod_),mod_);\n\
    \    }\n    const std::vector<int>& current() const{return p_;}\n};\n} // namespace\
    \ eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstraintCounting.hpp
  requiredBy:
  - tests/sequence_perm2_03_samples.cpp
  - tests/sequence_perm2_03.cpp
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstraintCounting.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u5236\u7D04\u4ED8\u304D\u9806\u5217\u306E\u500B\u6570\u30FB\
  \u8EE2\u5012\u6570\u96C6\u8A08"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstraintCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_prefix_threshold_permutations(3,{ {2,2,1,1} })==4);
}
~~~

<a id="count-permutations-with-prefix-threshold-bounds"></a>

## 接頭辞の閾値未満の個数制約を満たす置換数

N、各制約 (接頭辞長 L, 閾値 X, 下界 A, 上界 B) が与えられる。長さ L の接頭辞に X 未満の値を A 個以上 B 個以下含む置換の個数を求める。

`count_prefix_threshold_permutations(n,bounds,mod=998244353)`：正の法 mod での個数、または count_prefix_threshold_permutations_exact(n,bounds) による64ビット厳密個数。N≤20。制約の below は未満の閾値。

使った値集合 $S$ によるDP。接頭辞長は $|S|$、閾値条件は $|S\cap [0,X)|$ だけで判定でき、許可された状態から未使用値を追加する。上限だけの制約は下限0とすればよい。時間 $O((N+Q)2^N)$、空間 $O(2^N+Q)$。 [ABC199 E](https://atcoder.jp/contests/abc199/tasks/abc199_e)。

<a id="count-permutations-with-contiguous-smallest-flags"></a>

## 小さい K 個の値の位置が連続かを全 K で指定した順列数

長さ N の0/1フラグ F が与えられる。全 K=1,…,N について、小さい方から K 個の値の位置が連続することと F[K−1]=1 が同値になる置換数を求める。

`count_contiguous_smallest_flags(flags,mod=998244353,quadratic_limit=10000)`：正の法 mod での厳密個数。既定 N≤10000。

連続することが指定されたサイズ間の差を $d$ とする。前の連続区間を1要素に縮約すると $d+1$ 要素を並べる問題になる。中間で最小値集合が初めて連続する差を $j$ とすると、再び縮約できるので $(d+1)!=g_d+\sum_{j=1}^{d-1}g_j(d-j+1)!$。中間連続のない個数 $g_d$ を求め、全指定サイズ間の積を取る。最大差 $D$ に対し時間 $O(N+D^2)$、空間 $O(N+D)$。[ABC468 G](https://atcoder.jp/contests/abc468/tasks/abc468_g)。

<a id="count-partial-permutations-with-bounded-displacement"></a>

## |P[i]−i| の上限を満たす部分順列の補完数

未定値 −1 を含む長さ N の列 P と非負整数 D が与えられる。既知値を変えず、全位置 i の値と添字の距離を D 以下にする置換補完の個数を求める。

`count_banded_partial_permutations(partial,d,mod=998244353,work_limit=200000000)`：正の法 mod での個数。帯幅上限 D≤10（全幅許容時は階乗）、既定計算予算 200000000。

位置 $i$ では値 $i-D$ から $i+D$ までしか使えない。幅 $2D+1$ の使用済みビット集合を管理し、左端値を使った状態だけ次へ移す。固定値を他位置に使わず、指定位置ではその値だけを選ぶ。時間 $O(ND2^{2D+1})$（$D=0$ では $O(N)$）、空間 $O(2^{2D+1}+N)$。 [ARC132 C](https://atcoder.jp/contests/arc132/tasks/arc132_c)。

<a id="count-permutations-with-prefix-inversion-checkpoints"></a>

## 接頭辞の転倒数を複数指定した置換数

各接頭辞長 i=0,…,N の転倒数の指定（−1 は未指定）が与えられる。すべての指定値を満たす置換数を求める。

`count_prefix_inversion_checkpoints(exact,mod=998244353,work_limit=100000000)`：正の法 mod での個数。最後に指定された長さ L の転倒数 C に対し既定 L(C+1)≤100000000。

接頭辞長 $i$ へ値を1つ追加する際、既存 $i-1$ 項に対する相対順位は自由で、追加転倒数は $0,\ldots,i-1$ のいずれか。各追加順位列は最終置換と一対一。指定時点で異なる転倒数を消し、遷移の区間和は累積和で更新する。最後の制約以後は各追加順位が全て自由なので階乗比を掛ける。時間 $O(N+L(C+1))$、空間 $O(C+1)$。[LC3193](https://leetcode.com/problems/count-the-number-of-inversions/)。

<a id="roughly-sorted-inversion-cap-preimages"></a>

## 各値の大きい先行値数を制限する最短隣接整列の逆像数

置換 Q と非負整数 K が与えられる。すべての値についてそれより大きい先行値数が K 以下になるまで最短の隣接交換をした結果が Q となるような元置換の個数を求める。

`inversion_cap_sort_preimages(q,k,mod=998244353)`：正の法 mod での個数。Q 自体が上限条件を満たさなければ0。

値 $v$ の大きい先行値数 $L_v$ が置換を一意に決める。隣接逆転交換は小さい方の $L_v$ だけを1減らす。上限超過の値のうち最左位置では、直前が小さい値ならその値も上限超過となり矛盾する。従って必ず必要な減少操作ができ、最短終了時は全 $L'_v=\min(L_v,K)$。$L'_v=K$ のときのみ元の候補が $N-v-K$ 個。時間 $O(N\log N)$、空間 $O(N)$。[AGC054 C](https://atcoder.jp/contests/agc054/tasks/agc054_c)。

<a id="count-permutations-with-two-sided-records"></a>

## 左右から見える最大記録の個数を指定した置換数

N と左右の記録最大個数 L,R が与えられる。左から見てそれまでの最大値を更新する位置が L 個、右からも同様に R 個になる置換数を求める。

`count_two_sided_record_maxima(n,left,right,mod=998244353,work_limit=100000000)`：正の法 mod での個数。既定 DP 予算 N(L+1)(R+1)≤100000000。

最小値を消すと左右の他の最大記録は変わらない。最小値を左端に追加すれば L のみ1増え、右端なら R のみ1増える。内部ならどちらも変わらず $N-2$ 箇所。これをDPで数える。時間 $O(NLR)$、空間 $O(LR)$（不可能な端の条件は即答）。

<a id="random-window-shuffle-inversion-rational"></a>

## 一様乱択区間の一様ランダム並べ替え後の期待転倒数

置換 P と窓長 K が与えられる。長さ K の区間を一様ランダムに選び、その中を一様ランダムな置換で並べ替えた結果の期待転倒数を求める。

`inversion_expectation_after_window_shuffle(p,k,mod=998244353)`：分子・分母の正の法 mod での剰余 numerator, denominator。法の逆元があれば割ればよい（約分は行わない）。

窓外との転倒数は不変。窓内の転倒数の期待値は $K(K-1)/4$。各窓の元の内部転倒数の合計 $S$ をFenwick木の滑動更新で求め、初期転倒数 $I$ と窓数 $W$ に対して $[4WI-4S+WK(K-1)]/(4W)$ を返す。時間 $O(N\log N)$、空間 $O(N)$。[ABC380 G](https://atcoder.jp/contests/abc380/tasks/abc380_g)。

<a id="split-reversal-inversion-sum-index"></a>

## 1分割して両区間反転する操作を K 回行った転倒数の総和

置換 P に対し、各手で非空な2区間に分け、左右それぞれを反転する。この操作を K 回行う全操作列の最終転倒数の総和を求める。隣接交換で元置換を更新しながら繰り返し質問できる。

`SplitReversalInversionIndex(p,mod=998244353); swap_adjacent(i), total(k)`：SplitReversalInversionIndex(p,mod)。swap_adjacent(i)、total(k)。正の法 mod、N≥2。

分割左右反転は円環上の反射であり、全体反転を除いた $N-1$ 個の反射のいずれか。積は回転（偶数手）または反射（奇数手）。回転量0と各非零回転量の係数は一様性により2種類だけで、巡回群上の畳み込みを2係数で二分累乗する。全回転転倒数和と初期転倒数を持つ。隣接の値 $x<y$ が逆向きになると後者は1、前者は $N-2(y-x)$ 増える。奇数手では全反転による補数を取る。構築 $O(N\log N)$、更新 $O(1)$、質問 $O(\log K)$、空間 $O(N)$。[ARC218 E](https://atcoder.jp/contests/arc218/tasks/arc218_e)。
