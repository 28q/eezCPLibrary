---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_17.cpp
    title: tests/sequence_perm2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_17_samples.cpp
    title: tests/sequence_perm2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StructuredPermutationSortStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StructuredPermutationSortStatistics.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StructuredPermutationSortStatistics.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StructuredPermutationSortStatistics.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StructuredPermutationSortStatistics.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <set>\n\n\
    namespace eez::daily::arrangement {\ninline bool all_stable_lower_middle_pivots_are_extreme(const\
    \ std::vector<int>& p){\n    detail::permutation(p);int n=int(p.size()); if(!n)return\
    \ true;\n    int pivot=(n-1)/2,l=pivot-1,r=pivot+1,lo=0,hi=n-1;\n    for(int m=n;m>1;--m){\n\
    \        if(p[pivot]==lo)++lo;else if(p[pivot]==hi)--hi;else return false;\n \
    \       pivot=m%2?l--:r++;\n    }\n    return true;\n}\ninline int minimum_expected_freeze_shuffle_rounds(const\
    \ std::vector<int>& p){\n    detail::permutation(p);int a=0;for(int i=0;i<int(p.size());++i)a+=p[i]!=i;return\
    \ a;\n}\ninline std::vector<int> pure_subset_rank_counts(int limit){\n    if(limit<0||limit>500)throw\
    \ std::invalid_argument(\"pure rank bound\");\n    constexpr int mod=100003;std::vector<std::vector<int>>\
    \ c(limit+1,std::vector<int>(limit+1));\n    for(int i=0;i<=limit;++i){\n    \
    \    c[i][0]=c[i][i]=1;\n        for(int j=1;j<i;++j)c[i][j]=(c[i-1][j-1]+c[i-1][j])%mod;\n\
    \    }\n    std::vector<std::vector<int>> f(limit+1,std::vector<int>(limit+1));std::vector<int>\
    \ out(limit+1);\n    for(int n=2;n<=limit;++n){\n        f[n][1]=out[n]=1;\n \
    \       for(int k=2;k<n;++k){\n            std::int64_t sum=0;\n            for(int\
    \ j=std::max(1,2*k-n);j<k;++j)sum+=std::int64_t(f[k][j])*c[n-k-1][k-j-1];\n  \
    \          f[n][k]=int(sum%mod);out[n]=(out[n]+f[n][k])%mod;\n        }\n    }\n\
    \    return out;\n}\ninline int squared_sortable_chunk_sum(int n,int mod){\n \
    \   if(n<0||n>10000||mod<1||mod>1000000000)throw std::invalid_argument(\"sortable\
    \ chunk bound\");\n    std::vector<std::int64_t> fac(n+1,1%mod);for(int i=1;i<=n;++i)fac[i]=i*fac[i-1]%mod;\n\
    \    std::int64_t ans=0;\n    for(int j=1;j<=n;++j){\n        std::int64_t both=0;for(int\
    \ i=1;i<j;++i)both=(both+fac[i]*fac[j-i])%mod;\n        ans=(ans+(fac[j]+2*both)%mod*fac[n-j])%mod;\n\
    \    }\n    return int(ans);\n}\ninline std::vector<std::pair<int,int>> shortest_rank_deck_top_pile_swaps(int\
    \ r,int s){\n    if(r<1||s<1||std::int64_t(r)*s>10000)throw std::invalid_argument(\"\
    rank deck bound\");\n    std::vector<std::pair<int,int>> ops;if(r==1||s==1)return\
    \ ops;\n    int n=r*s;std::vector<int> deck(n);for(int i=0;i<n;++i)deck[i]=i%r;\n\
    \    while(!std::is_sorted(deck.begin(),deck.end())){\n        int x=deck.front(),l=1;while(l<n&&deck[l]==x)++l;\n\
    \        int y=deck[l],a=l+1;while(a<n&&deck[a]==y)++a;\n        int end=a;while(end<n&&!(deck[end-1]==x&&deck[end]==y))++end;\n\
    \        if(end==n)a=l;\n        ops.emplace_back(a,end-a);std::rotate(deck.begin(),deck.begin()+a,deck.begin()+end);\n\
    \    }\n    return ops;\n}\nnamespace feature_order_detail {\nusing Pair=std::pair<std::int64_t,std::int64_t>;\n\
    inline std::int64_t det(Pair a,Pair b){return a.first*b.second-a.second*b.first;}\n\
    inline void check(const std::vector<std::pair<int,int>>& p){detail::size(p.size());for(auto\
    \ [x,y]:p)if(x<0||y<0||x>1000000000||y>1000000000)throw std::invalid_argument(\"\
    feature range [0,1e9]\");}\n}\ninline std::optional<std::pair<std::int64_t,std::int64_t>>\
    \ smallest_strict_feature_order_weights(const std::vector<std::pair<int,int>>&\
    \ p){\n    using namespace feature_order_detail;check(p);Pair lo{0,1},hi{1,0};\n\
    \    for(std::size_t i=1;i<p.size();++i){\n        int x=p[i].first-p[i-1].first,y=p[i].second-p[i-1].second;\n\
    \        if(x<=0&&y<=0)return std::nullopt;\n        if(x<=0&&y>0){Pair a{-x,y};if(det(a,lo)>0)lo=a;}\n\
    \        if(y<0&&x>0){Pair a{x,-y};if(det(a,hi)<0)hi=a;}\n    }\n    if(det(lo,hi)>=0)return\
    \ std::nullopt;\n    Pair l{0,1},r{1,0};\n    for(;;){\n        Pair m{l.first+r.first,l.second+r.second};\n\
    \        if(det(m,lo)<=0){auto t=det(lo,l)/det(r,lo);l={l.first+t*r.first,l.second+t*r.second};}\n\
    \        else if(det(m,hi)>=0){auto t=det(r,hi)/det(hi,l);r={r.first+t*l.first,r.second+t*l.second};}\n\
    \        else return Pair{m.second,m.first};\n    }\n}\ninline std::int64_t count_strict_positive_feature_orders(const\
    \ std::vector<std::pair<int,int>>& p){\n    feature_order_detail::check(p);std::set<std::pair<int,int>>\
    \ cross;int n=int(p.size());\n    for(int i=0;i<n;++i){\n        for(int j=0;j<i;++j){\n\
    \            int a=p[i].first-p[j].first,b=p[i].second-p[j].second;\n        \
    \    if(!a&&!b)return 0;\n            if((a>0&&b<0)||(a<0&&b>0)){\n          \
    \      if(a<0){a=-a;b=-b;} int g=std::gcd(a,-b);cross.emplace(a/g,-b/g);\n   \
    \         }\n        }\n    }\n    return std::int64_t(cross.size())+1;\n}\n}\
    \ // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/StructuredPermutationSortStatistics.hpp
  requiredBy:
  - tests/sequence_perm2_17_samples.cpp
  - tests/sequence_perm2_17.cpp
  timestamp: '2026-12-28 17:48:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StructuredPermutationSortStatistics.hpp
layout: document
title: "\u6574\u5217\u624B\u9806\u30FB\u9806\u4F4D\u306E\u671F\u5F85\u5024\u3068\u4EF6\
  \u6570\u30FB\u4E8C\u7279\u5FB4\u306E\u7DDA\u5F62\u9806\u4F4D"
---

名前空間は `eez::daily::arrangement`。添字・座席・順列値は記載のない限り0始まり。

<a id="stable-lower-middle-quicksort-extreme-pivots"></a>

## 安定分割クイックソートの全ピボットが端値かを判定する

順列を下側中央の値で大小に安定分割する。全ての非自明な再帰で片側が空かを求める。

- **API:** `all_stable_lower_middle_pivots_are_extreme(p)`。全分割が最悪かどうか。Pは0..N−1の順列。
- **根拠:** 条件が成立する間、中央を消した残りは元順序を保つ。偶数長で消した次の中央は右隣、奇数長なら左隣。順に残る最小・最大のどちらかと比較する。
- **計算量:** 入力検証込み $O(N)$ 時間・空間。
- **出典:** [KS2017 Kicksort](https://github.com/google/coding-competitions-archive/tree/main/kickstart/2017/round_f/kicksort)。

<a id="optimal-freeze-and-random-shuffle-expectation"></a>

## 固定する位置を選べる一様シャッフルの最適期待回数を求める

既知順列から始め、各手で任意の位置集合を一様ランダムに並べ替える。昇順になるまでの最小期待回数を求める。

- **API:** `minimum_expected_freeze_shuffle_rounds(p)`。整数に一致する最小期待回数。Pは0..N−1の順列。
- **根拠:** 選んだK席で新しく正解となる席の期待数は高々 $K/K=1$、従って不一致席数の期待減少は高々1。不一致席だけを全て選ぶと正解値の集合も一致し、毎回ちょうど1の期待減少となる。
- **計算量:** 入力検証込み $O(N)$ 時間・空間。
- **出典:** [GCJ2011 Gorosort](https://github.com/google/coding-competitions-archive/tree/main/codejam/2011/qualification_round/gorosort)。

<a id="pure-iterated-subset-rank-count"></a>

## 部分集合内の順位写像を反復して1に到達する部分集合数

各 $2\le n\le L$ に対し、$n$ を含む $\{2,\ldots,n\}$ の部分集合で、$n$ の順位を同じ集合で再び引き続けて1に至るものの個数を求める。

- **API:** `pure_subset_rank_counts(limit)`。各nの個数 modulo 100003。添字0,1は0。$0\le L\le500$、順位は1始まり。
- **根拠:** $f(n,k)$ を順位kで成功する集合数とする。k=1は1通り。k自身の順位がjならk以下に $f(k,j)$ 通りあり、残りはkとnの間で $k-j-1$ 個を自由に選ぶ。
- **計算量:** $O(L^3)$ 時間・$O(L^2)$ 空間。
- **出典:** [GCJ2010 Your Rank Is Pure](https://github.com/google/coding-competitions-archive/tree/main/codejam/2010/round_1b/your_rank_is_pure)。

<a id="square-sum-of-sortable-chunk-counts"></a>

## 全順列の独立整列できる最多ブロック数の二乗和を求める

長さNの各順列Pで、連続ブロックを個別にソートして全体を昇順にできる最多ブロック数をf(P)とする。全順列の $f(P)^2$ の和を求める。

- **API:** `squared_sortable_chunk_sum(n,mod)`。法Mでの二乗和。$N\le10000$, $1\le M\le10^9$。合成数も可。
- **根拠:** 切れ目iには先頭i個が最小i個を占めることが必要十分。二乗を展開し、末尾を含む各境界の $i!(N-i)!$ と、同時に成立する二境界の $2i!(j-i)!(N-j)!$ を足す。
- **計算量:** $O(N^2)$ 時間・$O(N)$ 空間。
- **出典:** [KS2016 Sherlock and Permutation Sorting](https://github.com/google/coding-competitions-archive/tree/main/kickstart/2016/round_b/sherlock_and_permutation_sorting)。

<a id="fewest-top-pile-swaps-to-group-card-ranks"></a>

## 先頭2連続区間の交換による周期列の同値区間への最小整列

(1,…,R) を S 回連結した列に対し、先頭の2つの非空連続区間を交換する操作を許す。同値要素をまとめて値順に整列する最短手順を求める。

- **API:** `shortest_rank_deck_top_pile_swaps(r,s)`。各手の二つの山の長さの列。正のR,Sで $RS\le10000$。同順位内は任意順。
- **根拠:** 一手で結合できる同順位境界は高々二つ。同順位をまとめたランの値は巡回順のまま、先頭二ランx,yを次のx,y境界へ挿入して二つ結合できる。最後の周回に足りないときは先頭ランを末尾に移す。一順位の場合を除き $\lceil R(S-1)/2\rceil$ 手で下界を達成する。
- **計算量:** $N=RS$ として $O(N^2)$ 時間・$O(N)$ 空間。
- **出典:** [GCJ2020 Join the Ranks](https://github.com/google/coding-competitions-archive/tree/main/codejam/2020/round_1b/join_the_ranks)。

<a id="positive-two-feature-ranking-weights"></a>

## 2変数の正整数線形結合による指定順位の実現

既知の特徴対が与えられる。$ux_i+vy_i$ が指定順で狭義増加する正整数係数(u,v)を辞書順最小にする。また、正の係数で実現できる狭義順位の総数を求める。

- **API:** `smallest_strict_feature_order_weights(points); count_strict_positive_feature_orders(points)`。最小(u,v)またはなし。順位総数は別API。各特徴は0..10億。重複点があれば狭義順位数は0。
- **根拠:** 隣接二点の不等式を比v/uの開区間で交差させる。Stern–Brocot木で最初に区間に入る媒介分数は分母・分子とも最小で、同側の移動は除算でまとめる。全順位数は二点が等しくなる相異なる正の比の個数+1。同じ対は二度逆転しない。
- **計算量:** 最大特徴B、相異なる境界Kに対し、係数は $O(N+\log(B+2))$ 時間・$O(1)$ 空間、計数は $O(N^2(\log(B+2)+\log(K+2)))$ 時間・$O(K)$ 空間。
- **出典:** [GCJ2019 New Elements](https://github.com/google/coding-competitions-archive/tree/main/codejam/2019/round_2)。

## 使用例

~~~cpp
#include "daily/algorithm/StructuredPermutationSortStatistics.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::arrangement;
    assert(all_stable_lower_middle_pivots_are_extreme({0,3,2,1}));
    assert(pure_subset_rank_counts(6)[6]==8);
    assert(squared_sortable_chunk_sum(3,7)==6);
    assert(shortest_rank_deck_top_pile_swaps(3,2).size()==2);
    auto w=smallest_strict_feature_order_weights({ {1,1},{1,2},{2,1} });
    assert(w && w->first==2 && w->second==1);
}
~~~
