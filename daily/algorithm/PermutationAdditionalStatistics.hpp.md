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
    path: tests/sequence_perm2_08.cpp
    title: tests/sequence_perm2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_08_samples.cpp
    title: tests/sequence_perm2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdditionalStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdditionalStatistics.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationAdditionalStatistics.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdditionalStatistics.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdditionalStatistics.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationWeightedCounting.hpp\"\
    \n#include <bit>\n#include <map>\n\nnamespace eez::daily::arrangement {\n// Inversion\
    \ count of concatenated blocks p[i]*2^q[j]. p is permutation\n// of 1,3,...,2N-1;\
    \ q a permutation of 0..K-1.\ninline std::uint32_t inversion_count_dyadic_product_permutations(const\
    \ std::vector<int>& p,const std::vector<int>& q){\n    using namespace weighted_count_detail;int\
    \ n=detail::size(p.size()),k=detail::size(q.size());\n    std::vector<int> labels;labels.reserve(n);for(int\
    \ x:p){if(x<=0||!(x&1)||x>2*n-1)throw std::invalid_argument(\"dyadic odd permutation\"\
    );labels.push_back((x-1)/2);}\n    detail::permutation(labels);detail::permutation(q);if(!n||!k)return\
    \ 0;\n    FenwickTree<int> bitq(k);U invq=0;for(int i=0;i<k;++i){invq+=i-bitq.prefix_sum(q[i]+1);bitq.add(q[i],1);}\n\
    \    M ans=mul(n,invq%prime);int width=int(std::bit_width(unsigned(2*n-1)));FenwickTree<int>\
    \ bit(n);\n    auto greater=[&](int i,U threshold){return i-bit.prefix_sum(std::min(U(n),(threshold+1)/2));};\n\
    \    for(int i=0;i<n;++i){U x=p[i];\n        for(int d=0;d<k&&d<width;++d)ans=add(ans,mul(k-d,greater(i,x>>d)));\n\
    \        if(k>width){U a=k-width;ans=add(ans,mul(i,(a*(a+1)/2)%prime));}\n   \
    \     for(int d=1;d<k&&d<=width;++d){U threshold=x<<d;if(threshold>=U(2*n-1))break;ans=add(ans,mul(k-d,greater(i,threshold)));}\n\
    \        bit.add(labels[i],1);\n    }\n    return ans;\n}\n\n// Count N-wide windows\
    \ of sum N(N+1)/2 in the lexicographic concatenation of\n// all permutations (no\
    \ need to construct the concatenation).\ninline std::uint32_t count_full_sum_windows_in_lex_concatenation(int\
    \ n,std::uint32_t mod=998244353){\n    using namespace counting_detail;require_mod(mod);if(n<1||n>100000000)throw\
    \ std::invalid_argument(\"lex concatenation length\");\n    M product=1%mod,bad=0;for(int\
    \ i=n;i>=2;--i){product=mul(product,i,mod);bad=add(bad,product,mod);}\n    return\
    \ sub(mul(n,product,mod),bad,mod);\n}\n\n// Append rotations of 1..s to make a\
    \ length-n word. Forbidden pairs are\n// (0-based position, 1-based value). Count\
    \ distinct words, not decompositions.\ninline std::uint32_t count_forbidden_cyclic_block_concatenations(int\
    \ n,const std::vector<Swap>& forbidden,int limit=100){\n    using namespace weighted_count_detail;if(n<0||n>limit||n>250)throw\
    \ std::invalid_argument(\"cyclic concatenation size\");\n    std::vector<std::vector<unsigned\
    \ char>> bad(n,std::vector<unsigned char>(n+1));\n    for(auto [i,x]:forbidden){if(i<0||i>=n||x<=0||x>n)throw\
    \ std::out_of_range(\"cyclic word forbidden\");bad[i][x]=1;}\n    std::vector<std::vector<M>>\
    \ normal(n+1,std::vector<M>(n+1));std::vector<M> total(n+1);total[0]=1;\n    for(int\
    \ i=0;i<n;++i)for(int s=1;i+s<=n;++s)for(int r=1;r<=s;++r){\n        M ways=sub(total[i],r>1?normal[i][r-1]:0);if(!ways)continue;\n\
    \        bool ok=true;for(int j=0;j<s;++j)if(bad[i+j][(j+r-1)%s+1]){ok=false;break;}if(!ok)continue;\n\
    \        total[i+s]=add(total[i+s],ways);if(r==1)normal[i+s][s]=add(normal[i+s][s],ways);\n\
    \    }\n    return total[n];\n}\n\n// Count i<j with (p[i]+1)*(p[j]+1) divisible\
    \ by (i+1)*(j+1).\ninline std::uint64_t count_permutation_index_product_divisibility_pairs(const\
    \ std::vector<int>& p){\n    using U=std::uint64_t;detail::permutation(p);int\
    \ n=int(p.size());std::vector<int> smallest(n+1);\n    for(int i=2;i<=n;++i)if(!smallest[i]){smallest[i]=i;if(i<=n/i)for(int\
    \ j=i*i;j<=n;j+=i)if(!smallest[j])smallest[j]=i;}\n    std::vector<Swap> keys;std::vector<int>\
    \ divisors;\n    for(int i=1;i<=n;++i){\n        int x=p[i-1]+1,g=std::gcd(i,x),a=x/g,b=i/g;divisors={1};\n\
    \        for(;a>1;){int prime=smallest[a],power=1,old=int(divisors.size());while(a%prime==0){a/=prime;power*=prime;for(int\
    \ j=0;j<old;++j)divisors.push_back(divisors[j]*power);}}\n        for(int d:divisors)keys.emplace_back(b,d);\n\
    \    }\n    std::sort(keys.begin(),keys.end());std::vector<std::pair<Swap,int>>\
    \ count;\n    for(auto x:keys){if(count.empty()||count.back().first!=x)count.emplace_back(x,1);else\
    \ ++count.back().second;}\n    U ans=0;for(auto [key,num]:count){auto [b,d]=key;if(b>d)continue;if(b==d){ans+=U(num)*(num-1)/2;continue;}\n\
    \        auto it=std::lower_bound(count.begin(),count.end(),Swap{d,b},[](const\
    \ auto& r,Swap key){return r.first<key;});if(it!=count.end()&&it->first==Swap{d,b})ans+=U(num)*it->second;}\n\
    \    return ans;\n}\n\n// Values 1..N (p is zero-based). Count all 1<=L<=R<=2N\
    \ such that\n// swapping labels x,y only when L<=x+y<=R permits sorting.\ninline\
    \ std::uint64_t count_value_sum_ranges_allowing_sort(const std::vector<int>& p){\n\
    \    using U=std::uint64_t;detail::permutation(p);int n=int(p.size()),lo=n+1,hi=0,same=-1;bool\
    \ single=true;\n    for(int i=0;i<n;++i)if(p[i]!=i){lo=std::min(lo,i+1);hi=std::max(hi,i+1);int\
    \ sum=i+p[i]+2;if(same<0)same=sum;else if(same!=sum)single=false;}\n    if(hi==0)return\
    \ U(2*n)*(2*n+1)/2;\n    U ans=single;for(int l=1;l<=lo+n;++l){int r=std::max(l+1,hi+1);if(r<=2*n)ans+=2*n-r+1;}return\
    \ ans;\n}\n\n// One optional arbitrary interval shuffle containing exactly K ones\
    \ in a\n// binary word. Count distinct outcomes modulo 998244353.\ninline std::uint32_t\
    \ count_binary_shuffle_exactly_k_ones(const std::vector<int>& a,int k){\n    using\
    \ namespace weighted_count_detail;int n=detail::size(a.size());if(n>=int(prime)||k<0)throw\
    \ std::invalid_argument(\"binary shuffle bounds\");\n    std::vector<int> pos{-1};for(int\
    \ i=0;i<n;++i){if(a[i]==1)pos.push_back(i);else if(a[i]!=0)throw std::invalid_argument(\"\
    binary shuffle value\");}\n    int m=int(pos.size())-1;pos.push_back(n);if(!k||k>m)return\
    \ 1;\n    Binomial bin(n);M ans=0;\n    for(int i=1;i+k-1<=m;++i){int l=pos[i-1]+1,r=pos[i+k];ans=add(ans,bin.choose(r-l,k));if(i>1)ans=sub(ans,bin.choose(pos[i+k-1]-l,k-1));}\n\
    \    return ans;\n}\n\n// Count subsequences split into at most two nondecreasing\
    \ subsequences\n// (equivalently no strictly decreasing triple), including the\
    \ empty one.\ninline std::uint32_t count_two_monotone_rail_subsequences(const\
    \ std::vector<int>& a,int limit=3000){\n    using namespace counting_detail;constexpr\
    \ M mod=1000000007;int n=detail::size(a.size());if(n>limit||n>5000)throw std::length_error(\"\
    two rail subsequences quadratic limit\");\n    std::vector<int> values=a;std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());int\
    \ m=int(values.size()),width=m+2;\n    std::vector<M> row(std::size_t(m+1)*width),col(row.size());\n\
    \    auto update=[&](auto& bit,int r,int k,M x){for(int i=k+1;i<width;i+=i&-i){auto&\
    \ v=bit[std::size_t(r)*width+i];v=add(v,x,mod);}};\n    auto prefix=[&](const\
    \ auto& bit,int r,int k){M ans=0;for(int i=k+1;i;i-=i&-i)ans=add(ans,bit[std::size_t(r)*width+i],mod);return\
    \ ans;};\n    auto put=[&](int x,int y,M c){update(row,x,y,c);update(col,y,x,c);};\n\
    \    put(0,0,1);M total=1;std::vector<M> ways(m+1);\n    for(int x:a){\n     \
    \   int v=int(std::lower_bound(values.begin(),values.end(),x)-values.begin())+1;\n\
    \        for(int smaller=0;smaller<=v;++smaller)ways[smaller]=prefix(row,smaller,v);\n\
    \        for(int larger=v+1;larger<=m;++larger)ways[larger]=prefix(col,larger,v);\n\
    \        for(int i=0;i<=m;++i){total=add(total,ways[i],mod);if(ways[i]){if(i<=v)put(i,v,ways[i]);else\
    \ put(v,i,ways[i]);}}\n    }\n    return total;\n}\n\n// Sum the maximum packing\
    \ count of pairwise disjoint length-K permutation\n// windows over all words of\
    \ length N on K symbols modulo 998244353.\ninline std::uint32_t sum_disjoint_permutation_window_packing(int\
    \ n,int k,int limit=4000){\n    using namespace weighted_count_detail;if(n<0||k<=0||n>limit||k>=int(prime))throw\
    \ std::invalid_argument(\"permutation window packing bounds\");\n    if(k>n)return\
    \ 0;\n    std::vector<M> count(k),score(k),nc(k),ns(k);count[0]=1;\n    for(int\
    \ i=0;i<n;++i){\n        std::fill(nc.begin(),nc.end(),0);std::fill(ns.begin(),ns.end(),0);\n\
    \        M suffix_count=0,suffix_score=0;\n        for(int j=k-1;j>=0;--j){\n\
    \            suffix_count=add(suffix_count,count[j]);suffix_score=add(suffix_score,score[j]);\n\
    \            if(j){nc[j]=add(nc[j],suffix_count);ns[j]=add(ns[j],suffix_score);}\n\
    \            int next=(j+1)%k;M mult=M(k-j);\n            nc[next]=add(nc[next],mul(count[j],mult));ns[next]=add(ns[next],mul(add(score[j],next==0?count[j]:0),mult));\n\
    \        }\n        count.swap(nc);score.swap(ns);\n    }\n    M ans=0;for(M x:score)ans=add(ans,x);return\
    \ ans;\n}\n\n// Count ordered pairs p<q lexicographically but inv(p)>inv(q), arbitrary\n\
    // positive modulus. N<=50 by default.\ninline std::uint32_t count_abnormal_permutation_pairs(int\
    \ n,std::uint32_t mod,int limit=50){\n    using namespace counting_detail;require_mod(mod);if(n<0||n>limit||n>100)throw\
    \ std::invalid_argument(\"abnormal permutation pairs bounds\");\n    std::vector<M>\
    \ prefix_ways(n+1,1%mod);for(int m=n-1;m>=0;--m)prefix_ways[m]=mul(prefix_ways[m+1],m+1,mod);\n\
    \    std::vector<M> hist{M(1%mod)};M answer=0;\n    for(int m=2;m<=n;++m){\n \
    \       // Extend the histogram from m-2 labels to m-1 labels.\n        std::vector<M>\
    \ next(hist.size()+m-2);M window=0;\n        for(int x=0;x<int(next.size());++x){if(x<int(hist.size()))window=add(window,hist[x],mod);if(x>=m-1&&x-(m-1)<int(hist.size()))window=sub(window,hist[x-(m-1)],mod);next[x]=window;}\n\
    \        hist.swap(next);std::vector<M> prefix(hist.size());M sum=0;for(std::size_t\
    \ i=0;i<hist.size();++i){sum=add(sum,hist[i],mod);prefix[i]=sum;}\n        M ways=0;for(int\
    \ gap=1;gap<m;++gap){M d=0;for(int x=gap+1;x<int(hist.size());++x)d=add(d,mul(hist[x],prefix[x-gap-1],mod),mod);ways=add(ways,mul(m-gap,d,mod),mod);}\n\
    \        answer=add(answer,mul(prefix_ways[m],ways,mod),mod);\n    }\n    return\
    \ answer;\n}\n\n// Sum over permutations of the count of nonempty consecutive\
    \ subarrays whose\n// values form an interval of consecutive integers. Arbitrary\
    \ positive mod.\ninline std::uint32_t sum_framed_segments_over_permutations(int\
    \ n,std::uint32_t mod){\n    using namespace counting_detail;require_mod(mod);if(n<0||n>100000000)throw\
    \ std::invalid_argument(\"framed segment length\");\n    auto fac=factorials(n,mod);M\
    \ ans=0;for(int k=1;k<=n;++k){M x=mul(n-k+1,n-k+1,mod);ans=add(ans,mul(x,mul(fac[k],fac[n-k],mod),mod),mod);}return\
    \ ans;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationAdditionalStatistics.hpp
  requiredBy:
  - tests/sequence_perm2_08_samples.cpp
  - tests/sequence_perm2_08.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationAdditionalStatistics.hpp
layout: document
title: "\u7F6E\u63DB\u5408\u6210\u5217\u30FB\u90E8\u5206\u5217\u30FB\u7A93\u306E\u6570\
  \u3048\u4E0A\u3052\u7D71\u8A08"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdditionalStatistics.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(inversion_count_dyadic_product_permutations({3,1},{0,1})==4);
    assert(count_full_sum_windows_in_lex_concatenation(3)==9);
    assert(count_forbidden_cyclic_block_concatenations(3,{})==7);
    assert(sum_disjoint_permutation_window_packing(2,2)==2);
}
~~~

<a id="inversions-of-dyadic-product-permutations"></a>

## 奇数置換と2冪置換の直積展開列の転倒数

奇数1,3,…,2N−1の置換 P と0,…,K−1の置換 Q が与えられる。各i,jに対して長さNKの列 A[iK+j]=P[i]·2^Q[j] を作るときの転倒数を求める。

`inversion_count_dyadic_product_permutations(p,q)`：転倒数 mod 998244353。巨大な展開列を作らない。

同ブロック内の転倒数はQの転倒数をN倍。異なるブロックの比較では指数差dだけが問題で、各dの組数は $K-\lvert d\rvert$。dが小さい範囲は現在値を2の冪でスケーリングした閾値でBIT照会し、十分大きいdは大小が確定するので三角数でまとめる。時間 $O(K\log K+N\log^2N)$、空間 $O(N+K)$。[CF1917 D](https://codeforces.com/problemset/problem/1917/D)。

<a id="count-full-sum-windows-in-lex-permutation-concatenation"></a>

## 全辞書順置換の連結中で標準置換総和と等しい窓個数

1,…,N の全置換を辞書順に連結した巨大列のうち、長さNの連続区間の和が N(N+1)/2 となるものを数える。

`count_full_sum_windows_in_lex_concatenation(n,mod=998244353)`：個数 mod。長さn!Nの列は生成しない。

各完結ブロックは必ず条件を満たす。隣接辞書順置換を跨る窓が等和なのは、境界の両接頭辞が最初の相違より前にある場合のみ（next_permutationで入れ替える降順・昇順接尾辞の部分和差より）。同じ先頭t項の各グループサイズは $(N-t)!$ なので、内部境界数を足すと答えは $NN!-\sum_{s=1}^{N-1}N!/s!$。時間 $O(N)$、追加空間 $O(1)$。[CF1091 D](https://codeforces.com/problemset/problem/1091/D)。

<a id="count-concatenated-cyclic-permutation-blocks"></a>

## 循環置換ブロック連結の位置禁止条件下で相異列数

任意の正整数sに対して1,…,sの循環回転列を末尾に連結できる。最終長Nで各禁止位置・値条件に従う相異列の個数を数える。

`count_forbidden_cyclic_block_concatenations(n,forbidden,limit=100)`：個数 mod 998244353。禁止対は0始まり位置と1始まり値。既定N≤100。

1始まりブロックの直後が次の連続値で始まる回転ブロックなら、先頭の増加runを延長して同じ列を表現できる。これを禁止する最長増加runによる一意分解を採用する。前ブロックが回転なしだった場合の長さ別個数を保持し、新回転の開始値rに対して前長r−1の曖昧な遷移のみ除外する。全長・回転・禁止制約を直接検査するDP。時間 $O(N^4+M)$、空間 $O(N^2)$。[CF2124 F1](https://codeforces.com/problemset/problem/2124/F1)。

<a id="count-permutation-index-product-divisibility-pairs"></a>

## 値の積が添字の積で割り切れる対の個数

1始まりの添字と値を持つ置換 P に対して i<j かつ i·j が P[i]·P[j] を割り切る添字対数を求める。

`count_permutation_index_product_divisibility_pairs(p)`：64ビットの個数。APIの置換値0始まり。

各分数 $P_i/i$ を既約 $a_i/b_i$ に直すと条件は $b_i\mid a_j$ かつ $b_j\mid a_i$。各iで分子の全約数dを列挙してキー $(b_i,d)$ を数え、逆キーとの積を足す。同じキーは組合せで数える。分子の約数列挙総数は元置換値の約数総数以下。最小素因数表とソートを使用し、時間 $O(N\log^2N)$、空間 $O(N\log N)$。[CF1986 G1](https://codeforces.com/problemset/problem/1986/G1)、[CF1986 G2](https://codeforces.com/problemset/problem/1986/G2)。

<a id="count-value-sum-intervals-allowing-permutation-sort"></a>

## 値和が区間内の交換で整列できる全閾値対数

1,…,N の置換に対して L≤x+y≤R を満たす異なる2値 x,y だけ交換できる。1≤L≤R≤2N のうち昇順整列できる閾値対を数える。

`count_value_sum_ranges_allowing_sort(p)`：個数（64ビット）。置換値はAPIでは0始まり。

L<Rなら、動ける値の領域 $[\max(1,L-N),\min(N,R-1)]$ は連結になる。隣接する2値は共通の交換相手（または直接辺）を持つためで、その他は孤立。よって未正位置の全値をこの領域に含む閾値対を数える。L=Rでは補数との1辺だけなので、未正位置の対応値和が全て等しい場合だけ1個追加する。時間・空間 $O(N)$。[CF1973 E](https://codeforces.com/problemset/problem/1973/E)。

<a id="count-binary-single-shuffle-with-exact-ones"></a>

## 1をK個含む一区間を自由整列して得られる相異二値列数

二値列 A に対し、1をちょうどK個含む連続区間を1つ選んで高々1回自由に並べ替えられる。相異なる結果列を数える。

`count_binary_shuffle_exactly_k_ones(a,k)`：個数 mod 998244353。K=0または該当区間なしでは1。

1の連続するK個の選択ごとに、前後の次の1に挟まれた最大区間だけを考えれば全結果を覆う。各区間ではK個の1の配置数（二項係数）。隣の最大区間との共通結果は重なり区間のK−1個の1の自由配置だけ。より離れた区間との共通集合は間の区間にも含まれるので、走査中に直前との共通個数のみ引く。時間・空間 $O(N)$。[CF1622 D](https://codeforces.com/problemset/problem/1622/D)。

<a id="count-subsequences-partitionable-into-two-increasing-rails"></a>

## 2非減少部分列へ分割できる部分列の個数

整数列 A の各部分列を、2本の非減少部分列に分割可能か判定し、そのような添字部分列を数える（空も含む）。

`count_two_monotone_rail_subsequences(a,limit=3000)`：個数 mod 1000000007。既定N≤3000、上限5000。

2非減少列に分けられることは厳密減少3部分列を含まないことと同値。選択値vは2本の末尾のうちv以下で最大のものに入れる貪欲法が正しいので、この末尾2値を昇順でDP状態とする。座標圧縮し行・列ごとのBITに状態個数を保持すると、追加時に変わる行1本・列1本へ合計を一括計算できる。種類数Mとして時間 $O(NM\log M)$、空間 $O(M^2)$。[CF2143 D1](https://codeforces.com/problemset/problem/2143/D1)、[CF2143 D2](https://codeforces.com/problemset/problem/2143/D2)。

<a id="sum-disjoint-permutation-window-packing-over-all-words"></a>

## 全 K 値列における重ならない長さ K の順列区間最大数の総和

長さN、値1,…,Kの全整数列について、1,…,Kの置換である長さK区間を互いに重ならないように最大個数選ぶ。その最大個数の全列総和を求める。

`sum_disjoint_permutation_window_packing(n,k,limit=4000)`：総和 mod 998244353。既定N≤4000。

同長の良区間を最大個数選ぶには左から最も早く終了する区間を貪欲に取る。直前の選択後の相異値接尾辞長を状態jとして、既出j種類を追加する場合には新長1,…,jが各1通り、残りK−j種類は長さj+1。Kに達したら得点1加算して状態0に戻す。各状態の列数と得点総和をDPし、既出遷移を接尾辞和でまとめる。時間 $O(NK)$、空間 $O(K)$。[CF1861 E](https://codeforces.com/problemset/problem/1861/E)。

<a id="count-lex-inversion-order-disagreeing-permutation-pairs"></a>

## 辞書順と転倒数の大小関係が反対になる置換対数

長さNの置換2つ P,Q に対し、Pが辞書順でQより小さく、転倒数はPの方が厳密に大きい順序付き組数を求める。

`count_abnormal_permutation_pairs(n,mod,limit=50)`：個数 mod。合成数も可。既定N≤50、上限100。

共通接頭辞までの転倒寄与は両者で等しい。残りm値の最初の相対順位差をd>0とすると、その先頭の転倒差を打ち消す条件は残りm−1値の転倒数差がdを超えること。相対順位差dの選択はm−d通り。転倒数分布をMahonian DPで作って接頭辞和から転倒数差条件を数え、共通接頭辞の順序数を掛ける。時間 $O(N^4)$、空間 $O(N^2)$。[CF1542 E1](https://codeforces.com/problemset/problem/1542/E1)。

<a id="sum-consecutive-value-subsegments-over-all-permutations"></a>

## 全置換の値域連続区間の個数総和

長さNの全置換について、非空区間[l,r) 内の最大値−最小値が r−l−1 となる区間を数え、その総和を求める。

`sum_framed_segments_over_permutations(n,mod)`：総和 mod。合成数も可。

長さkの相異値区間が条件を満たすのは、その値集合が連続k値である場合。位置区間と値区間はそれぞれN−k+1通り、選んだ値内の順序はk!、残りは(N−k)!。全kについて $(N-k+1)^2k!(N-k)!$ を加算する。時間・空間 $O(N)$。[CF1284 C](https://codeforces.com/problemset/problem/1284/C)。
