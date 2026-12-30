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
    path: daily/algorithm/PermutationClassicConstructs.hpp
    title: "\u57FA\u672C\u69CB\u6210\u30FB\u7F6E\u63DB\u9806\u4F4D\u30FB\u56FA\u5B9A\
      \u56DE\u6570\u51E6\u7406"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationSearchAndRankCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationSearchAndRankCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationSearchAndRankCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationSearchAndRankCounts.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationSearchAndRankCounts.hpp\n\
    #pragma once\n#include \"PermutationOrderExpectation.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <map>\n#include <array>\nnamespace eez::daily::arrangement {\n// Swap\
    \ every unordered pair in the identity separately; count successful\n// ordinary\
    \ binary-search targets after that swap, grouped by success count.\ninline std::vector<std::uint64_t>\
    \ binary_search_hit_counts_after_one_swap(int n){\n    if(n<0||n>10000000)throw\
    \ std::invalid_argument(\"binary search histogram output size\");\n    using U=std::uint64_t;using\
    \ Hist=std::map<int,U>;\n    struct Stats {Hist left,right;};\n    std::map<int,Stats>\
    \ memo;\n    auto get=[&](auto&& self,int s)->const Stats&{\n        auto it=memo.find(s);if(it!=memo.end())return\
    \ it->second;\n        Stats q;\n        if(s){int l=(s-1)/2,r=s-1-l;auto& a=self(self,l);auto&\
    \ b=self(self,r);\n            for(auto [k,v]:a.left)q.left[k]+=v;\n         \
    \   for(auto [k,v]:b.left)q.left[k]+=v;\n            for(auto [k,v]:a.right)q.right[k]+=v;\n\
    \            for(auto [k,v]:b.right)q.right[k]+=v;\n            ++q.left[l];++q.right[r];\n\
    \        }\n        return memo.emplace(s,std::move(q)).first->second;\n    };\n\
    \    get(get,n);\n    std::map<int,U,std::greater<int>> count;count[n]=1;\n  \
    \  std::vector<std::int64_t> diff(n+2);std::vector<U> misses(n+1),out(n+1);\n\
    \    for(auto [s,mult]:count)if(s){\n        int l=(s-1)/2,r=s-1-l;\n        if(l){count[l]+=mult;diff[1]+=std::int64_t(mult);diff[l+1]-=std::int64_t(mult);}\n\
    \        if(r){count[r]+=mult;diff[1]+=std::int64_t(mult);diff[r+1]-=std::int64_t(mult);}\n\
    \        for(auto [x,a]:memo[l].right)for(auto [y,b]:memo[r].left)misses[x+y+2]+=mult*a*b;\n\
    \    }\n    std::int64_t now=0;for(int i=0;i<=n;++i){now+=diff[i];out[n-i]=misses[i]+U(now);}\n\
    \    return out;\n}\n// For each (k,l,r), l<= #prefixes needing <=k bubble sweeps\
    \ <=r.\ninline std::uint32_t count_prefix_bubble_round_constraints(int n,const\
    \ std::vector<std::array<int,3>>& constraints){\n    using namespace counting_detail;constexpr\
    \ M p=998244353;\n    if(n<0||n>3000000||constraints.size()>3000)throw std::invalid_argument(\"\
    bubble constraint size\");\n    std::map<int,int> upper{{n,n}},failure;\n    for(auto\
    \ [k,l,r]:constraints){\n        if(k<0||k>=n||l<0||l>r||r>n)return 0;\n     \
    \   if(l){auto [it,newkey]=upper.try_emplace(l,k+1);if(!newkey)it->second=std::min(it->second,k+1);}\n\
    \        if(r<n){auto [it,newkey]=failure.try_emplace(r+1,k+1);if(!newkey)it->second=std::max(it->second,k+1);}\n\
    \    }\n    if(!n)return 1;\n    std::vector<std::pair<int,int>> segments(upper.begin(),upper.end());\n\
    \    for(int i=int(segments.size())-2;i>=0;--i)segments[i].second=std::min(segments[i].second,segments[i+1].second);\n\
    \    std::vector<int> times,caps;int high=0;\n    for(auto [t,cap]:failure)if(cap>high){times.push_back(t);caps.push_back(cap);high=cap;}\n\
    \    expectation_detail::PrimeBinomial comb(n,p);\n    auto products=[&](const\
    \ std::vector<int>& queries,int limit){\n        std::vector<M> res;res.reserve(queries.size());int\
    \ i=1,seg=0;M value=1;\n        for(int t:queries){\n            while(i<=t){auto\
    \ [end,c]=segments[seg];int r=std::min(t,end),cap=std::min(c,limit),s=std::min(r,cap);\n\
    \                if(i<=s)value=mul(value,mul(comb.fac[s],comb.ifac[i-1],p),p);\n\
    \                int l=std::max(i,cap+1);if(l<=r)value=mul(value,wide_pow(cap,unsigned(r-l+1),p),p);\n\
    \                i=r+1;if(r==end)++seg;\n            }\n            res.push_back(value);\n\
    \        }\n        return res;\n    };\n    std::vector<M> bad(times.size());std::vector<int>\
    \ prefix;\n    for(int j=0;j<int(times.size());++j){\n        prefix.push_back(times[j]);auto\
    \ f=products(prefix,caps[j]);M remain=1;\n        for(int i=0;i<j;++i)remain=sub(remain,mul(bad[i],wide_pow(f[i],p-2,p),p),p);\n\
    \        bad[j]=mul(remain,f[j],p);\n    }\n    prefix.push_back(n);auto f=products(prefix,n);M\
    \ remain=1;\n    for(int i=0;i<int(times.size());++i)remain=sub(remain,mul(bad[i],wide_pow(f[i],p-2,p),p),p);\n\
    \    return mul(remain,f.back(),p);\n}\nnamespace permutation_rank_detail {\n\
    inline std::vector<int> digits(const std::vector<int>& p){\n    detail::permutation(p);int\
    \ n=int(p.size());eez::daily::FenwickTree<int> bit(std::vector<int>(n,1));std::vector<int>\
    \ d(n);\n    for(int i=0;i<n;++i){d[i]=bit.prefix_sum(p[i]);bit.add(p[i],-1);}return\
    \ d;\n}\ninline std::vector<int> from_digits(const std::vector<int>& d){\n   \
    \ int n=detail::size(d.size());eez::daily::FenwickTree<int> bit(std::vector<int>(n,1));std::vector<int>\
    \ p(n);\n    for(int i=0;i<n;++i){if(d[i]<0||d[i]>=n-i)throw std::invalid_argument(\"\
    factoradic digit\");p[i]=int(bit.lower_bound(d[i]+1));bit.add(p[i],-1);}return\
    \ p;\n}\n}\ninline std::vector<int> add_lexicographic_permutation_ranks(const\
    \ std::vector<int>& a,const std::vector<int>& b){\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"rank addition sizes\");\n    auto d=permutation_rank_detail::digits(a),e=permutation_rank_detail::digits(b);int\
    \ n=int(d.size()),carry=0;\n    for(int i=n-1;i>=0;--i){int x=d[i]+e[i]+carry;d[i]=x%(n-i);carry=x/(n-i);}\n\
    \    return permutation_rank_detail::from_digits(d);\n}\ninline std::uint32_t\
    \ sum_inversions_of_lexicographic_prefix(const std::vector<int>& p){\n    using\
    \ namespace counting_detail;constexpr M mod=1000000007;auto d=permutation_rank_detail::digits(p);int\
    \ n=int(p.size());\n    auto f=factorials(n,mod);M pref=0,ans=0,inv2=(mod+1)/2,inv4=mul(inv2,inv2,mod);\n\
    \    for(int i=0;i<n;++i){M x=M(d[i]);int m=n-1-i;M common=add(mul(x,pref,mod),mul(U(x)*(x?x-1:0),inv2,mod),mod);\n\
    \        M sumrest=mul(mul(U(m)*U(m?m-1:0),inv4,mod),f[m],mod);\n        ans=add(ans,add(mul(f[m],common,mod),mul(x,sumrest,mod),mod),mod);\n\
    \        pref=add(pref,x,mod);\n    }\n    return add(ans,pref,mod);\n}\n// Histogram\
    \ for paired completions of partial permutations (-1 unknown),\n// indexed by\
    \ their minimum unrestricted transposition distance.\ninline std::vector<std::uint32_t>\
    \ count_partial_permutation_pairs_by_swap_distance(\n        const std::vector<int>&\
    \ a,const std::vector<int>& b){\n    using namespace counting_detail;constexpr\
    \ M p=998244353;\n    int n=detail::size(a.size());if(b.size()!=a.size()||n>400)throw\
    \ std::invalid_argument(\"partial pairs size\");\n    std::vector<int> pa(n,-1),pb(n,-1),next(n,-1),prev(n,-1);int\
    \ bothfree=0;\n    for(int i=0;i<n;++i){\n        if(a[i]!=-1){if(a[i]<0||a[i]>=n||pa[a[i]]!=-1)throw\
    \ std::invalid_argument(\"partial permutation A\");pa[a[i]]=i;}\n        if(b[i]!=-1){if(b[i]<0||b[i]>=n||pb[b[i]]!=-1)throw\
    \ std::invalid_argument(\"partial permutation B\");pb[b[i]]=i;}\n    }\n    for(int\
    \ v=0;v<n;++v)if(pa[v]>=0&&pb[v]>=0){next[pa[v]]=pb[v];prev[pb[v]]=pa[v];}\n \
    \   else if(pa[v]<0&&pb[v]<0)++bothfree;\n    int m=0,A=0,B=0,C=0,closed=0;std::vector<char>\
    \ seen(n);\n    for(int i=0;i<n;++i)if(prev[i]<0){int u=i;while(next[u]>=0){seen[u]=1;u=next[u];}seen[u]=1;\n\
    \        bool x=a[u]>=0,y=b[i]>=0;A+=x;B+=y;C+=x&&y;++m;\n    }\n    for(int i=0;i<n;++i)if(!seen[i]){++closed;for(int\
    \ u=i;!seen[u];u=next[u])seen[u]=1;}\n    expectation_detail::PrimeBinomial c(n,p);\n\
    \    auto rising=[&](int s,int shift){std::vector<std::vector<M>> out(s+1);out[0]={1};\n\
    \        for(int i=1;i<=s;++i){out[i].assign(i+1,0);M k=c.signed_residue(i-1+shift);\n\
    \            for(int j=0;j<i;++j){out[i][j]=add(out[i][j],mul(out[i-1][j],k,p),p);out[i][j+1]=add(out[i][j+1],out[i-1][j],p);}\n\
    \        }return out;\n    };\n    auto rise=rising(m,0),shift=rising(C,-1);std::vector<M>\
    \ poly(m+1);\n    for(int k=0;k<=std::min(A,B);++k){std::vector<M> w(k+1);\n \
    \       for(int t=0;t<=std::min(C,k);++t){\n            M coef=mul(c.choose(C,t),mul(c.choose(A-t,k-t),mul(c.choose(B-t,k-t),c.fac[k-t],p),p),p);\n\
    \            for(int j=0;j<=t;++j)w[j]=add(w[j],mul(coef,shift[t][j],p),p);\n\
    \        }\n        for(int i=0;i<=k;++i)for(int j=0;j<=m-k;++j){M z=mul(w[i],rise[m-k][j],p);poly[i+j]=k%2?sub(poly[i+j],z,p):add(poly[i+j],z,p);}\n\
    \    }\n    std::vector<M> out(n);for(int j=0;j<=m;++j)if(closed+j>0)out[n-closed-j]=mul(poly[j],c.fac[bothfree],p);\n\
    \    return out;\n}\n// Full profile of exact counts of locations with |p_i-i|=1.\n\
    inline std::vector<std::uint32_t> count_unit_displacement_permutations(int n){\n\
    \    using namespace counting_detail;constexpr M p=1000000007;\n    if(n<0||n>4000)throw\
    \ std::invalid_argument(\"unit displacement count size\");\n    expectation_detail::PrimeBinomial\
    \ c(n,p);std::vector<M> rook(n+1),ans(n+1);\n    for(int i=0;i<=n/2;++i)for(int\
    \ j=0;j<=n/2;++j)rook[i+j]=add(rook[i+j],mul(c.choose(n-i,i),c.choose(n-j,j),p),p);\n\
    \    for(int k=0;k<=n;++k)for(int j=k;j<=n;++j){M z=mul(c.choose(j,k),mul(rook[j],c.fac[n-j],p),p);ans[k]=(j-k)%2?sub(ans[k],z,p):add(ans[k],z,p);}\n\
    \    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/PermutationOrderExpectation.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationSearchAndRankCounts.hpp
  requiredBy:
  - daily/algorithm/PermutationClassicConstructs.hpp
  - tests/sequence_perm2_12_samples.cpp
  - tests/sequence_perm2_11_samples.cpp
  - tests/sequence_perm2_12.cpp
  - tests/sequence_perm2_11.cpp
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationSearchAndRankCounts.hpp
layout: document
title: "\u4E8C\u5206\u63A2\u7D22\u4E00\u4EA4\u63DB\u30FB\u63A5\u982D\u30D0\u30D6\u30EB\
  \u30FB\u8F9E\u66F8\u9806\u4F4D\u3068\u88DC\u5B8C\u8A08\u6570"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationSearchAndRankCounts.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(binary_search_hit_counts_after_one_swap(4)==std::vector<std::uint64_t>({0,0,3,3,0}));
    assert(add_lexicographic_permutation_ranks({0,2,1},{0,2,1})==std::vector<int>({1,0,2}));
    assert(sum_inversions_of_lexicographic_prefix({1,0})==1);
    assert(count_partial_permutation_pairs_by_swap_distance({0,-1,-1},{-1,1,-1})==std::vector<std::uint32_t>({1,2,1}));
}
~~~

<a id="binary-search-hit-count-histogram-after-one-swap"></a>

## 一交換した昇順列で二分探索が成功する値数分布

長さNの恒等置換の全位置対(i,j)をそれぞれ1回交換した列を考える。各列で普通の中点二分探索が成功する値がK個である位置対数をK=0,…,Nについて求める。

`binary_search_hit_counts_after_one_swap(n)`：成功値数別の64bitヒストグラム。N≤10^7。

昇順時の二分探索木を考える。交換したi<jが祖先子孫関係なら、失敗数は距離j−i。各祖先について左右部分木区間の全距離へ範囲加算する。非祖先なら、失敗するのはiの右部分木、jの左部分木、i,j自身で、最小共通祖先の左右に選んだ2点の部分木幅分布の畳み込みになる。中点分割木では各深さの部分木サイズは高々2種類であり、部分木サイズ別の出現数・左右幅の疎なヒストグラムを再利用する。時間 $O(N+\log^3 N\log\log N)$（疎mapの保守上界）、空間 $O(N+\log^2 N)$。[CF2203 F](https://codeforces.com/problemset/problem/2203/F)。

<a id="count-permutations-with-prefix-bubble-round-distributions"></a>

## 各接頭辞のバブル整列回数分布制約を満たす置換数

置換の各非空接頭辞を左から右の隣接逆転交換反復で整列する必要掃引数を考える。各(k,l,r)制約が掃引数≤kの接頭辞数を[l,r]に制限するとき、全条件を満たす置換を数える。

`count_prefix_bubble_round_constraints(n,constraints)`：個数 mod 998244353。N≤3,000,000、M≤3000。

位置別先行大値数の独立な転倒表bに対し、接頭辞の掃引数はそのbの最大（各掃引で非零桁が1減る）。「個数≥l」は先頭l桁への上限、「個数≤r」は先頭r+1桁の最大がkを超える条件になる。上限制約を位置ごとの階段状の上限にまとめ、下限制約を時刻・閾値とも昇順になるよう冗長条件を除く。最初に違反する下限制約を一意に分けてDPし、その時刻までの選択数積から先行違反の寄与を引く。階乗と冪乗で階段の積をまとめる。時間 $O(N+M^2(\log N+\log p))$、空間 $O(N+M)$（p=998244353）。[CF2146 F](https://codeforces.com/problemset/problem/2146/F)。

<a id="add-lexicographic-permutation-ranks-mod-factorial"></a>

## 順列の辞書順位の和 mod N! に対応する順列

同じ長さの置換P,Qの0始まり辞書順順位を足し、法N!で剰余を取った順位の置換を求める。

`add_lexicographic_permutation_ranks(a,b)`：辞書順位和を表す長さNの置換。巨大階乗の整数表現は不要。

各位置の残り値中の相対順位が辞書順順位の階乗進法の桁となる。Fenwick木で残り小値数を調べながら桁へ変換し、右から基数1,2,…,Nで繰り上げ加算する。最上位繰り上がりを捨てればN!での剰余。その桁を残存値のk番目選択で置換に戻す。時間 $O(N\log N)$、空間 $O(N)$。[CF501 D](https://codeforces.com/problemset/problem/501/D)。

<a id="sum-inversions-over-lex-prefix-permutations"></a>

## 辞書順閾値以下の全置換転倒数総和

指定置換Pを辞書順で超えないすべての長さN置換の転倒数を求め、その総和を計算する。

`sum_inversions_of_lexicographic_prefix(p)`：総和 mod 10^9+7。

最初にPと異なる位置iで、残り値中の順位がPより小さいd[i]通りの値を選ぶ。それ以前の寄与は固定、iでの転倒寄与総和は0〜d[i]−1の和、残りm値は任意置換で転倒数総和 $m!m(m-1)/4$。この区分は互いに素で全辞書順真小の置換を覆う。P自身の転倒数も加える。階乗進法の桁はFenwick木で取得。時間 $O(N\log N)$、空間 $O(N)$。[CF396 D](https://codeforces.com/problemset/problem/396/D)。

<a id="count-paired-partial-permutation-completions-by-swap-distance"></a>

## 二つの部分置換補完の任意交換距離分布

2本の部分置換P,Q（−1は未指定）の全補完対に対し、PからQへの無制限の任意二点交換による最少手数がちょうどkとなる対の個数を全kについて求める。

`count_partial_permutation_pairs_by_swap_distance(a,b)`：各k=0,…,N−1の個数 mod 998244353。N≤400。

両方既知のラベルをP位置→Q位置の辺にすると道と閉路の集合になる。閉路数は固定。各道を縮約すると、道末端がPのみ既知の集合Aから道先端がQのみ既知の集合Bへは繋げられない。この禁止辺の包除でk本を仮固定すると残る自由接続はm−k成分上の順列となる。仮固定閉路に重みxを付けて、各閉路重みを1+(x−1)と展開する。区別された閉路の頂点t個はA∩Bから選び、上昇階乗 $(x-1)^{\overline t}$、残るk−t辺はA,Bの残りから部分マッチングを選ぶ。自由接続は $x^{\overline{m-k}}$。これらを符号付き多項式として積和し、両方未指定のラベル割当階乗を掛け、サイクル数を交換距離N−サイクル数へ写す。時間 $O(N^3)$、空間 $O(N^2)$。[CF715 E](https://codeforces.com/problemset/problem/715/E)。

<a id="count-permutations-by-unit-position-displacements"></a>

## 位置値の絶対差1となる個数別置換数

長さNの置換について、位置と値の絶対差が1になる位置数k別に置換個数を求める。

`count_unit_displacement_permutations(n)`：k=0,…,Nの個数 mod 10^9+7。N≤4000。

許容セル $(i,i\pm1)$ の二部グラフはN頂点の道2本。道でj本の辺を互いに端点を共有せず選ぶ個数は $\binom{N-j}{j}$。2本道分のrook多項式を畳み込み、係数r_jに残り(N−j)!を掛けると、j個の条件を指定して満たすペア数。二項包除でちょうどk個を数え上げる。時間 $O(N^2)$、空間 $O(N)$。[CF285 E](https://codeforces.com/problemset/problem/285/E)。
