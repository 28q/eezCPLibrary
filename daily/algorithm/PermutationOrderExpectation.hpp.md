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
    path: daily/algorithm/PermutationClassicConstructs.hpp
    title: "\u57FA\u672C\u69CB\u6210\u30FB\u7F6E\u63DB\u9806\u4F4D\u30FB\u56FA\u5B9A\
      \u56DE\u6570\u51E6\u7406"
  - icon: ':warning:'
    path: daily/algorithm/PermutationConstrainedOrderOptimization.hpp
    title: "\u88DC\u5B8C\u6570\u30FB\u8907\u6570\u9806\u4F4D\u30FB\u30B8\u30E3\u30F3\
      \u30D7\u6700\u77ED\u30FB\u671F\u5F85\u7D71\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/PermutationInsertionCounting.hpp
    title: "\u633F\u5165\u64CD\u4F5C\u30FB\u90E8\u5206\u8EE2\u5012\u8868\u30FB\u7F6E\
      \u63DB\u7D71\u8A08\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationSearchAndRankCounts.hpp
    title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\
      \u30EB\u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
  - icon: ':warning:'
    path: tests/sequence_perm2_09.cpp
    title: tests/sequence_perm2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_09_samples.cpp
    title: tests/sequence_perm2_09_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10.cpp
    title: tests/sequence_perm2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10_samples.cpp
    title: tests/sequence_perm2_10_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_11.cpp
    title: tests/sequence_perm2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_11_samples.cpp
    title: tests/sequence_perm2_11_samples.cpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderExpectation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderExpectation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationOrderExpectation.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderExpectation.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderExpectation.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include <string>\n\
    namespace eez::daily::arrangement {\nnamespace expectation_detail {\nusing namespace\
    \ counting_detail;\nstruct PrimeBinomial {\n    M mod; std::vector<M> fac,ifac,inv;\n\
    \    PrimeBinomial(int n,M p):mod(p),fac(n+1,1),ifac(n+1,1),inv(n+1) {\n     \
    \   if (n>=int(p)) throw std::invalid_argument(\"factorial field pole\");\n  \
    \      if(n)inv[1]=1;\n        for(int i=2;i<=n;++i)inv[i]=M(p-mul(p/i,inv[p%i],p));\n\
    \        for(int i=1;i<=n;++i){fac[i]=mul(fac[i-1],i,p);ifac[i]=mul(ifac[i-1],inv[i],p);}\n\
    \    }\n    M choose(int n,int k)const{return k<0||k>n?0:mul(fac[n],mul(ifac[k],ifac[n-k],mod),mod);}\n\
    \    M signed_residue(std::int64_t x)const{return M((x%mod+mod)%mod);}\n};\n}\n\
    // At fixed index k, sum minimum signed inversions over all permutations,\n//\
    \ separately for each absolute value at k. Labels of absolute values are 1..N.\n\
    inline std::vector<std::uint32_t> sum_min_signed_inversions_by_fixed_label(int\
    \ n,int k) {\n    using namespace counting_detail; constexpr M p=998244353;\n\
    \    if(n<=0||n>=int(p)||n>3000000||k<0||k>=n)throw std::invalid_argument(\"signed\
    \ permutation size/index\");\n    expectation_detail::PrimeBinomial c(n,p);\n\
    \    std::vector<M> h(n+1),a(n+1),b(n+1),ans(n);\n    M E=0,S=0;\n    const int\
    \ L=k,R=n-1-k;const M delta=c.signed_residue(L-R);\n    for(int m=0;m<n;++m){\n\
    \        h[m+1]=mul(sub(M(m),E,p),(p+1)/2,p);\n        if(m+1==n)break;\n    \
    \    M probden=mul(c.ifac[n-1],mul(c.fac[m],c.fac[n-1-m],p),p);\n        auto\
    \ prob=[&](int l){return mul(mul(c.choose(L,l),c.choose(R,m-l),p),probden,p);};\n\
    \        M invrem=c.inv[n-1-m],p0=m%2?0:prob(m/2);\n        M en=add(add(mul(E,sub(1,invrem,p),p),mul(mul(delta,S,p),invrem,p),p),p0,p);\n\
    \        if(!(m%2)) S=add(S,mul(mul(delta,p0,p),invrem,p),p);\n        else {\n\
    \            int half=(m-1)/2;\n            M forward=mul(prob(half),c.signed_residue(L-half),p);\n\
    \            M backward=mul(prob(half+1),c.signed_residue(R-half),p);\n      \
    \      S=add(S,mul(sub(forward,backward,p),invrem,p),p);\n        }\n        E=en;\n\
    \    }\n    for(int v=1;v<=n;++v){M f=M((U(v-1)*U(v-1)/4)%p);a[v]=mul(f,c.inv[v],p);if(v>1)b[v]=mul(sub(f,h[v],p),c.inv[v-1],p);}\n\
    \    M pref=0,suff=0;for(int v=2;v<=n;++v)suff=add(suff,b[v],p);\n    for(int\
    \ v=1;v<=n;++v){ans[v-1]=mul(c.fac[n-1],add(add(pref,h[v],p),suff,p),p);pref=add(pref,a[v],p);if(v<n)suff=sub(suff,b[v+1],p);}\n\
    \    return ans;\n}\n\n// Uniform random order of affine operations; division\
    \ is field division.\ninline std::uint32_t expected_uniform_affine_operation_order(std::int64_t\
    \ x,\n        const std::vector<std::pair<char,std::int64_t>>& operations) {\n\
    \    using namespace counting_detail;constexpr M p=1000000007;\n    if(operations.size()>10000)throw\
    \ std::length_error(\"quadratic affine expectation limit\");\n    M shift=0;std::vector<M>\
    \ scale;\n    for(auto [op,y]:operations) {\n        M z=M((y%p+p)%p);\n     \
    \   if(op=='+')shift=add(shift,z,p);\n        else if(op=='-')shift=sub(shift,z,p);\n\
    \        else if(op=='x'||op=='*')scale.push_back(z);\n        else if(op=='/'){if(!z)throw\
    \ std::invalid_argument(\"division by zero in field\");scale.push_back(M(wide_pow(z,p-2,p)));}\n\
    \        else throw std::invalid_argument(\"affine operation symbol\");\n    }\n\
    \    int m=int(scale.size());std::vector<M> e(m+1);e[0]=1;\n    int count=0;\n\
    \    for(M z:scale){++count;for(int j=count;j>0;--j)e[j]=add(e[j],mul(z,e[j-1],p),p);}\n\
    \    expectation_detail::PrimeBinomial c(m+1,p);M coef=0;\n    for(int s=0;s<=m;++s)coef=add(coef,mul(e[s],mul(c.ifac[m],mul(c.fac[s],c.fac[m-s],p),p),p),p);\n\
    \    coef=mul(coef,c.inv[m+1],p);\n    return add(mul(c.signed_residue(x),e[m],p),mul(shift,coef,p),p);\n\
    }\n\ninline std::uint32_t count_permutations_with_record_position_lists(int n,\n\
    \        const std::vector<int>& prefix,const std::vector<int>& suffix) {\n  \
    \  using namespace counting_detail;constexpr M p=1000000007;\n    if(n<=0||n>3000000)return\
    \ 0;\n    if(prefix.empty()||suffix.empty()||prefix.front()!=0||suffix.back()!=n-1||prefix.back()!=suffix.front())return\
    \ 0;\n    auto valid=[&](const auto& v){for(std::size_t i=0;i<v.size();++i)if(v[i]<0||v[i]>=n||(i&&v[i-1]>=v[i]))return\
    \ false;return true;};\n    if(!valid(prefix)||!valid(suffix))return 0;\n    int\
    \ peak=prefix.back();expectation_detail::PrimeBinomial c(n,p);M ans=c.choose(n-1,peak);\n\
    \    std::vector<char> rec(n);\n    for(int i:prefix)rec[i]=1;\n    for(int i:suffix)rec[i]=1;\n\
    \    for(int i=0;i<peak;++i)if(!rec[i])ans=mul(ans,i,p);\n    for(int i=n-1;i>peak;--i)if(!rec[i])ans=mul(ans,n-1-i,p);\n\
    \    return ans;\n}\nstruct DfsBinaryInversionSummary {std::uint32_t zeros{},ones{},inversions{};};\n\
    // Every edge appends its bit then recursively expands its destination;\n// repeated\
    \ vertex visits are intentionally not suppressed.\ninline std::vector<DfsBinaryInversionSummary>\
    \ unfolded_dag_binary_inversions(\n        const std::vector<std::vector<std::pair<int,int>>>&\
    \ edges,std::uint32_t mod=998244353) {\n    using namespace counting_detail;require_mod(mod);int\
    \ n=detail::size(edges.size());\n    std::vector<std::vector<int>> prev(n);std::vector<int>\
    \ deg(n),q;\n    for(int i=0;i<n;++i){\n        deg[i]=detail::size(edges[i].size());\n\
    \        if(!deg[i])q.push_back(i);\n        for(auto [v,w]:edges[i]){if(v<0||v>=n||w<0||w>1)throw\
    \ std::invalid_argument(\"binary DAG edge\");prev[v].push_back(i);}\n    }\n \
    \   std::vector<DfsBinaryInversionSummary> out(n);\n    auto join=[&](DfsBinaryInversionSummary&\
    \ x,DfsBinaryInversionSummary y){\n        x.inversions=add(add(x.inversions,y.inversions,mod),mul(x.ones,y.zeros,mod),mod);\n\
    \        x.zeros=add(x.zeros,y.zeros,mod);x.ones=add(x.ones,y.ones,mod);\n   \
    \ };\n    for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto [v,w]:edges[u]){\n\
    \        join(out[u],{M(!w)%mod,M(w)%mod,0});join(out[u],out[v]);\n    }for(int\
    \ v:prev[u])if(!--deg[v])q.push_back(v);}\n    if(int(q.size())!=n)throw std::invalid_argument(\"\
    graph is not acyclic\");\n    return out;\n}\n}\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationOrderExpectation.hpp
  requiredBy:
  - daily/algorithm/PermutationClassicConstructs.hpp
  - daily/algorithm/PermutationSearchAndRankCounts.hpp
  - daily/algorithm/PermutationConstrainedOrderOptimization.hpp
  - daily/algorithm/PermutationInsertionCounting.hpp
  - tests/sequence_perm2_12_samples.cpp
  - tests/sequence_perm2_11_samples.cpp
  - tests/sequence_perm2_10.cpp
  - tests/sequence_perm2_09.cpp
  - tests/sequence_perm2_12.cpp
  - tests/sequence_perm2_11.cpp
  - tests/sequence_perm2_10_samples.cpp
  - tests/sequence_perm2_09_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationOrderExpectation.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u8EE2\u5012\u6700\u5C0F\u30FB\u64CD\u4F5C\u9806\u671F\
  \u5F85\u5024\u30FB\u5C55\u958B\u5217\u96C6\u8A08"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrderExpectation.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_min_signed_inversions_by_fixed_label(4,1)==std::vector<std::uint32_t>({3,3,6,8}));
    assert(expected_uniform_affine_operation_order(10, { {'x',2},{'-',10} })==5);
    assert(count_permutations_with_record_position_lists(4,{0,1},{1,2,3})==3);
}
~~~

<a id="sum-minimum-signed-permutation-inversions-by-fixed-value"></a>

## 絶対値 v の位置を固定した符号付き順列の最小転倒数総和

N と位置 K に対し、絶対値が1,…,Nの置換 P の各符号を独立に選べる。各 P の最小転倒数を、P[K] の絶対値 v=1,…,N 別に全置換で合計する。

`sum_min_signed_inversions_by_fixed_label(n,k)`：各 v の総和 mod 998244353。N≤3,000,000、Kは0始まり。

絶対値 v と他の小さい値との転倒は v の符号だけに依存し、最小寄与は左右の小値個数の小さい方。位置Kに固定された値について、v−1個の位置を一様抽出したときの左右個数差をDとすると $H_v=((v-1)-E[|D|])/2$。固定値より小さいvなら v の順位は一様で平均 $F_v/v$（$F_v=\lfloor(v-1)^2/4\rfloor$）、固定値より大きければ固定された順位を除き $(F_v-H_v)/(v-1)$。超幾何分布のD=0,±1の確率を二項係数から求め、$E[|D|]$ と正負確率の差を1抽出ごとに O(1) 更新する。接頭辞・接尾辞和で全固定値の答えを計算する。時間・空間 $O(N)$。[ARC213 D](https://atcoder.jp/contests/arc213/tasks/arc213_d)。

<a id="expected-final-value-under-uniform-affine-op-order"></a>

## 加減乗除操作のランダム順期待最終値

初期整数 X と操作列（+y,−y,×y,÷y）が与えられる。全操作を一様ランダムな順序で1回ずつ適用した最終値の期待値を求める。

`expected_uniform_affine_operation_order(x,operations)`：mod 10^9+7 の期待値。除数は法で非零、操作数≤10000。

乗除を倍率の列 c とすると初期値の係数は全積。加減の1操作より後にくる倍率の個数 s は0,…,Mに一様、その集合も同サイズで一様。従って加減値の係数期待値は $\frac1{M+1}\sum_s e_s(c)/\binom{M}{s}$。基本対称式 e を下降DPで計算する。時間 $O(N+M^2)$、空間 $O(M)$（Nは全操作数、Mは乗除数）。[CF2200 G](https://codeforces.com/problemset/problem/2200/G)。

<a id="count-permutations-with-exact-record-position-lists"></a>

## 接頭辞接尾辞最大の位置集合指定置換数

順列の左からの更新最大値の位置列 L、右からの更新最大値の位置列 R（どちらも位置の昇順）が完全に与えられる。条件を満たす置換を数える。

`count_permutations_with_record_position_lists(n,prefix,suffix)`：個数 mod 10^9+7。不正な位置列は0。N≤3,000,000。

全体最大位置 t はLの最後・Rの最初に一致しなければならない。他の値を左右へ分ける方法は $\binom{N-1}{t}$。左を先頭から走査し、現在までの相対順位の新規挿入位置は更新最大なら1通り、それ以外ならそれまでに挿入した個数。右も逆向きに同様。法の下で選択数を掛ける。時間・空間 $O(N)$。[CF1946 E](https://codeforces.com/problemset/problem/1946/E)。

<a id="count-inversions-of-unfolded-ordered-dag-dfs"></a>

## 順序付きDAG展開の二値転倒数

順序付き二値辺ラベルを持つDAGが与えられる。ある頂点の各出辺についてラベルを記録し、その先を再帰的に展開する（再訪問も展開）。各開始頂点から得る列の転倒数を求める。

`unfolded_dag_binary_inversions(edges,mod)`：各頂点の0数、1数、転倒数の3成分（mod）。グラフはDAG。

列X,Yを連結したとき増える転倒数はXの1数とYの0数の積。0数・1数・転倒数をまとめたモノイドで、辺の順番を保ちながら逆トポロジカル順に再利用する。展開列そのものは生成しない。時間・空間 $O(N+M)$。[CF1866 C](https://codeforces.com/problemset/problem/1866/C)。
