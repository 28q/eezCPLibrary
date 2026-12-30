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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstraintCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstraintCompletion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstraintCompletion.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstraintCompletion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstraintCompletion.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n#include <map>\n#include <set>\n\nnamespace eez::daily::arrangement {\n// The\
    \ cut profile is min(max on left, max on right); values 0..N-1.\ninline std::uint32_t\
    \ count_permutations_from_cut_maxima(const std::vector<int>& cuts){\n    using\
    \ namespace counting_detail;constexpr M mod=998244353;\n    int n=detail::size(cuts.size())+1;if(n==1)return\
    \ 1;\n    if(n>=int(mod))throw std::length_error(\"cut maxima modulus\");\n  \
    \  int first=n,last=-1;\n    for(int i=0;i<n-1;++i){if(cuts[i]<0||cuts[i]>=n)return\
    \ 0;if(cuts[i]==n-2){first=std::min(first,i);last=i;}}\n    if(last<0)return 0;\n\
    \    auto count=[&](int t){\n        std::vector<unsigned char> used(n);std::vector<int>\
    \ upper(n);\n        used[n-1]=1;int prior=-1;\n        for(int i=0;i<t;++i){\n\
    \            int x=cuts[i];if(x<prior)return M(0);\n            if(x>prior){if(used[x])return\
    \ M(0);used[x]=1;}else ++upper[x];\n            prior=x;\n        }\n        prior=-1;\n\
    \        for(int i=n-1;i>t;--i){\n            int x=cuts[i-1];if(x<prior)return\
    \ M(0);\n            if(x>prior){if(used[x])return M(0);used[x]=1;}else ++upper[x];\n\
    \            prior=x;\n        }\n        M ans=1;int available=0;\n        for(int\
    \ i=0;i<n;++i){available+=!used[i];for(int j=0;j<upper[i];++j){if(!available)return\
    \ M(0);ans=mul(ans,available--,mod);}}\n        return ans;\n    };\n    return\
    \ add(count(first),count(last+1),mod);\n}\n\n// Restore a lexicographically least\
    \ permutation b commuting with p,\n// whose specified entries are given, -1 marks\
    \ any hole.\ninline std::optional<std::vector<int>> complete_commuting_permutation(const\
    \ std::vector<int>& p,std::vector<int> b){\n    detail::permutation(p);int n=int(p.size());if(int(b.size())!=n)throw\
    \ std::invalid_argument(\"partial commuting length\");\n    std::vector<int> comp(n,-1),position(n),target,offset;\n\
    \    std::vector<std::vector<int>> cycles;\n    for(int i=0;i<n;++i)if(comp[i]<0){\n\
    \        int c=int(cycles.size());cycles.emplace_back();\n        for(int j=i;comp[j]<0;j=p[j]){comp[j]=c;position[j]=int(cycles[c].size());cycles[c].push_back(j);}\n\
    \    }\n    int m=int(cycles.size());target.assign(m,-1);offset.assign(m,-1);\n\
    \    std::vector<int> used(m,-1);std::vector<unsigned char> specified(n);\n  \
    \  for(int i=0;i<n;++i)if(b[i]!=-1){\n        int j=b[i];if(j<0||j>=n||specified[j])return\
    \ std::nullopt;specified[j]=1;\n        int x=comp[i],y=comp[j],len=int(cycles[x].size());if(len!=int(cycles[y].size()))return\
    \ std::nullopt;\n        int off=(position[j]-position[i]+len)%len;\n        if(target[x]>=0&&(target[x]!=y||offset[x]!=off))return\
    \ std::nullopt;\n        if(used[y]>=0&&used[y]!=x)return std::nullopt;\n    \
    \    target[x]=y;offset[x]=off;used[y]=x;\n    }\n    std::map<int,std::set<int>>\
    \ free;\n    for(int c=0;c<m;++c)if(used[c]<0)free[int(cycles[c].size())].insert(c);\n\
    \    for(int x=0;x<m;++x){\n        int len=int(cycles[x].size());\n        if(target[x]<0){auto&\
    \ options=free[len];if(options.empty())return std::nullopt;target[x]=*options.begin();offset[x]=0;options.erase(options.begin());}\n\
    \        for(int j=0;j<len;++j)b[cycles[x][j]]=cycles[target[x]][(j+offset[x])%len];\n\
    \    }\n    return b;\n}\n\n// For a permutation, exchange i<->i+2 and i+1<->i+3\
    \ simultaneously.\n// Return lexicographically least reachable permutation.\n\
    inline std::vector<int> least_quartet_swap_permutation(const std::vector<int>&\
    \ p){\n    detail::permutation(p);int n=int(p.size());if(n<4)return p;\n    std::array<std::vector<int>,2>\
    \ rail;\n    for(int i=0;i<n;++i)rail[i%2].push_back(p[i]);\n    for(auto& a:rail)std::sort(a.begin(),a.end());\n\
    \    std::vector<int> q(n);for(int i=0;i<n;++i)q[i]=rail[i%2][i/2];\n    auto\
    \ inverse=move_detail::inverse(q);std::vector<int> relative(n);for(int i=0;i<n;++i)relative[i]=inverse[p[i]];\n\
    \    std::vector<unsigned char> visited(n);int cycles=0;\n    for(int i=0;i<n;++i)if(!visited[i]){++cycles;for(int\
    \ j=i;!visited[j];j=relative[j])visited[j]=1;}\n    if((n-cycles)&1)std::swap(q[n-1],q[n-3]);\n\
    \    return q;\n}\n\n// Initially p is known. Erase the given positions persistently.\
    \ For each\n// prefix of erasures return minimum # independent writes A[i]=i to\
    \ an arbitrary permutation.\ninline std::vector<int> repair_counts_for_permutation_erasures(const\
    \ std::vector<int>& p,const std::vector<int>& erasures){\n    detail::permutation(p);int\
    \ n=int(p.size());\n    std::vector<int> cycle(n,-1),length;for(int i=0;i<n;++i)if(cycle[i]<0){\n\
    \        int c=int(length.size()),l=0;for(int j=i;cycle[j]<0;j=p[j]){cycle[j]=c;++l;}length.push_back(l);}\n\
    \    std::vector<unsigned char> touched(length.size());std::vector<int> answer;int\
    \ count=0;\n    for(int i:erasures){if(i<0||i>=n)throw std::out_of_range(\"erased\
    \ position\");int c=cycle[i];if(!touched[c]){touched[c]=1;count+=length[c];}answer.push_back(count);}\n\
    \    return answer;\n}\n\nstruct CrossedColumnSortResult {std::vector<int> first,second;};\n\
    // Operation on two distinct columns: cross-swap the four entries.\n// Labels\
    \ in both rows are all distinct; row values may be arbitrary integers.\ninline\
    \ std::optional<CrossedColumnSortResult> sort_two_rows_by_crossed_column_swaps(const\
    \ std::vector<int>& a,const std::vector<int>& b){\n    int n=detail::size(a.size());if(int(b.size())!=n)throw\
    \ std::invalid_argument(\"cross-column length\");\n    std::set<int> labels(a.begin(),a.end());labels.insert(b.begin(),b.end());if(labels.size()!=std::size_t(n)*2)throw\
    \ std::invalid_argument(\"distinct crossed-column values\");\n    if(std::is_sorted(a.begin(),a.end())&&std::is_sorted(b.begin(),b.end()))return\
    \ CrossedColumnSortResult{a,b};\n    if(n==2){if(a[0]>a[1]&&b[0]>b[1])return CrossedColumnSortResult{{b[1],b[0]},{a[1],a[0]}};return\
    \ std::nullopt;}\n    int parity=0;std::vector<Swap> pairs;for(int i=0;i<n;++i){parity^=a[i]>b[i];pairs.emplace_back(std::min(a[i],b[i]),std::max(a[i],b[i]));}\n\
    \    std::sort(pairs.begin(),pairs.end());for(int i=1;i<n;++i)if(pairs[i-1].second>pairs[i].second)return\
    \ std::nullopt;\n    CrossedColumnSortResult out;out.first.resize(n);out.second.resize(n);\n\
    \    for(int i=0;i<n;++i){out.first[i]=pairs[i].first;out.second[i]=pairs[i].second;}\n\
    \    if(!parity)return out;\n    for(int l=0;l<n;){int r=l+1;while(r<n&&pairs[r-1].second>pairs[r].first)++r;\n\
    \        if((r-l)&1){for(int i=l;i<r;++i)std::swap(out.first[i],out.second[i]);return\
    \ out;}l=r;}\n    return std::nullopt;\n}\n\n// The lexicographic K-th permutation\
    \ maximizing sum of minima of all nonempty\n// subarrays, rank is 1-based and\
    \ saturates at uint64_t's maximum representable rank.\ninline std::optional<std::vector<int>>\
    \ kth_max_subarray_minima_permutation(int n,std::uint64_t rank){\n    using U=std::uint64_t;if(n<0||n>100000000||!rank)throw\
    \ std::invalid_argument(\"subarray minima rank\");\n    auto ways=[](int n)->U{return\
    \ n<=1?1:n>64?std::numeric_limits<U>::max():U(1)<<(n-1);};\n    if(rank>ways(n))return\
    \ std::nullopt;\n    std::vector<int> out(n);int l=0,r=n-1;\n    for(int x=0;x<n;++x){U\
    \ first=ways(n-x-1);if(rank<=first)out[l++]=x;else{rank-=first;out[r--]=x;}}\n\
    \    return out;\n}\n\n// K distinct permutations of labels 1..N, having equal\
    \ sum in every column.\ninline std::optional<std::vector<std::vector<int>>> harmonious_distinct_permutations(int\
    \ n,int k,std::size_t output_limit=1000000){\n    if(n<1||k<1)throw std::invalid_argument(\"\
    harmonious dimensions\");\n    if(std::size_t(n)>output_limit/std::size_t(k))throw\
    \ std::length_error(\"harmonious output limit\");\n    if(n==1)return k==1?std::optional<std::vector<std::vector<int>>>(std::vector<std::vector<int>>{{1}}):std::nullopt;\n\
    \    std::uint64_t fac=1;for(int i=2;i<=n&&fac<=std::uint64_t(k)+1;++i)fac*=i;\n\
    \    if(fac<std::uint64_t(k)||((k&1)&&(!(n&1)||k==1||fac==std::uint64_t(k)+1)))return\
    \ std::nullopt;\n    std::vector<std::vector<int>> out;std::set<std::vector<int>>\
    \ banned;\n    auto complement=[&](std::vector<int> p){for(int& x:p)x=n+1-x;return\
    \ p;};\n    if(k&1){\n        int h=n/2;std::vector<int> p(n),q(n),r(n);\n   \
    \     for(int i=0;i<n;++i){p[i]=i+1;q[i]=(i+h)%n+1;r[i]=3*(h+1)-p[i]-q[i];}\n\
    \        for(auto a:{p,q,r}){banned.insert(a);banned.insert(complement(a));out.push_back(std::move(a));}\n\
    \    }\n    std::vector<int> p(n);std::iota(p.begin(),p.end(),1);\n    while(int(out.size())<k){auto\
    \ q=complement(p);if(p<q&&!banned.contains(p)){out.push_back(p);out.push_back(std::move(q));}\n\
    \        if(int(out.size())<k&&!std::next_permutation(p.begin(),p.end()))throw\
    \ std::logic_error(\"harmonious enumeration\");}\n    return out;\n}\n\n// Simultaneously\
    \ keep only entries greater than all their existing neighbors.\n// Construct a\
    \ permutation whose size becomes one exactly at round k.\ninline std::optional<std::vector<int>>\
    \ permutation_for_exact_peak_erosion_rounds(int n,int k){\n    if(n<=0||n>100000000||k<0)throw\
    \ std::invalid_argument(\"peak erosion dimensions\");\n    if(k==0)return n==1?std::optional<std::vector<int>>(std::vector<int>{0}):std::nullopt;\n\
    \    int min_size=2;for(int i=1;i<k;++i){if(min_size>n/2+1)return std::nullopt;min_size=2*min_size-1;}\n\
    \    if(min_size>n)return std::nullopt;\n    auto make=[&](auto&&self,int length,int\
    \ rounds)->std::vector<int>{\n        if(rounds==1){std::vector<int> a(length);std::iota(a.begin(),a.end(),0);return\
    \ a;}\n        int survivors=(1<<(rounds-2))+1;\n        auto p=self(self,survivors,rounds-1);std::vector<int>\
    \ a;int low=length-survivors-1;\n        for(int i=0;i<survivors;++i){a.push_back(p[i]+length-survivors);if(i+1<survivors)a.push_back(low--);}\n\
    \        while(low>=0)a.push_back(low--);\n        return a;\n    };\n    return\
    \ make(make,n,k);\n}\n\n// Both inv(q) and inv(q[p[i]]) are counted; find a permutation\
    \ with sum K.\ninline std::optional<std::vector<int>> permutation_for_composite_inversion_sum(const\
    \ std::vector<int>& p,std::uint64_t k){\n    using U=std::uint64_t;detail::permutation(p);int\
    \ n=int(p.size());\n    auto pos=move_detail::inverse(p);FenwickTree<int> bit(n);std::vector<int>\
    \ block(n);U inversions=0;\n    for(int i=0;i<n;++i){block[i]=bit.prefix_sum(pos[i]);inversions+=i-block[i];bit.add(pos[i],1);}\n\
    \    U total=U(n)*(n?U(n-1):0)/2;if(k<inversions||k>2*total-inversions||((k-inversions)&1))return\
    \ std::nullopt;\n    U need=(k-inversions)/2;std::vector<int> order;int x=n-1;\n\
    \    while(x>=0&&need>=U(block[x])){need-=block[x];order.push_back(x--);}\n  \
    \  if(x>=0){int at=x;while(need){--at;need-=pos[at]<pos[x];}\n        for(int\
    \ i=0;i<at;++i)order.push_back(i);\n        order.push_back(x);for(int i=at;i<x;++i)order.push_back(i);}\n\
    \    std::vector<int> q(n);for(int i=0;i<n;++i)q[order[i]]=i;return q;\n}\n\n\
    // A permutation of 1..N whose N nonempty prefix sums modulo N are all distinct.\n\
    inline std::optional<std::vector<int>> permutation_with_distinct_prefix_residues(int\
    \ n){\n    if(n<=0||n>100000000)throw std::invalid_argument(\"prefix residues\
    \ length\");\n    if(n==1)return std::vector<int>{1};\n    if(n&1)return std::nullopt;\n\
    \    std::vector<int> p(n);p[0]=n;for(int i=1;i<n;++i)p[i]=(i&1)?i:n-i;return\
    \ p;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstraintCompletion.hpp
  requiredBy:
  - tests/sequence_perm2_07_samples.cpp
  - tests/sequence_perm2_07.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstraintCompletion.hpp
layout: document
title: "\u7F6E\u63DB\u306E\u5408\u540C\u30FB\u53EF\u63DB\u5236\u7D04\u3068\u7279\u6B8A\
  \u69CB\u6210"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstraintCompletion.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto q=complete_commuting_permutation({1,0,2},{-1,-1,2});
    assert(q && *q==std::vector<int>({0,1,2}));
    assert(count_permutations_from_cut_maxima({1,1})==2);
    assert(permutation_with_distinct_prefix_residues(4));
}
~~~

<a id="count-permutations-from-cut-min-maxima"></a>

## 全切断で左右最大の小さい方を指定した置換数

長さ N−1 の指定列 A が与えられる。各隣接境界で置換 P の左右を分け、両側最大値のうち小さい方が A[i] となる置換の個数を求める。

`count_permutations_from_cut_maxima(cuts)`：個数 mod 998244353。置換値とA[i]は0始まり。

全最大値 $N-1$ の位置より左側は接頭辞最大、右側は接尾辞最大になる。第二最大値 $N-2$ の現れる指定値区間は最大値位置を跨げないので、最大位置候補はその両端の高々2個。候補ごとに記録更新値を固定し、残る各位置は上限以下の未使用値から選ぶ。上限昇順で選択肢数を掛ければ個数が決まる。上限頻度を配列で処理するため時間・空間 $O(N)$。[CF2249 B](https://codeforces.com/problemset/problem/2249/B)。

<a id="complete-commuting-partial-permutation"></a>

## 指定置換と可換になる欠損置換の辞書順最小補完

長さ N の置換 P と、未指定を−1とした部分置換 B が与えられる。全位置で P[B[i]]=B[P[i]] を満たす辞書順最小の完全置換 B を求める。

`complete_commuting_permutation(p,b)`：最小の補完例、または nullopt。

可換性によりPの同じサイクルに属する全位置は、同長の像サイクルと1つの循環オフセットで写される。指定された1点から像サイクル・オフセットを強制し、衝突を検査する。残りのサイクルは最小添字の順に、同長未使用像の最小値を対応させるのが辞書順最小。時間 $O(N\log N)$、空間 $O(N)$。[CF2237 E](https://codeforces.com/problemset/problem/2237/E)。

<a id="least-permutation-by-coupled-quartet-swaps"></a>

## 隣接4項の前後ペアを同時交換する辞書最小置換

置換 P の任意連続4項 (a,b,c,d) を (c,d,a,b) に交換できる。この操作を繰り返して得られる辞書順最小置換を求める。

`least_quartet_swap_permutation(p)`：辞書順最小の到達置換。N<4では元列。

添字偶奇ごとの値集合は不変で、2個の転置を同時に行うから全置換偶奇も保存される。各偶奇列の隣接転置の対を生成でき、その組合せから偶置換部分と両側1転置を生成するため、この2条件が十分。偶奇列を別々にソートし、全相対置換の偶奇が合わなければ辞書順への影響が最小の末尾側距離2ペアを交換する。時間 $O(N\log N)$、空間 $O(N)$。[CF2101 B](https://codeforces.com/problemset/problem/2101/B)。

<a id="repair-permutation-after-progressive-erasure"></a>

## 順列の欠損位置を増やすとき P[i]←i で復元する最小回数

元置換 P と消失添字列が与えられる。各接頭辞の指定位置の値を欠損とし、位置 i に値 i を書く操作だけで任意の置換に戻す最小回数を求める。

`repair_counts_for_permutation_erasures(p,erasures)`：各消失クエリ後の最小書込数。消失は永続だが復元は独立。

欠損位置 i は必ず書き直す必要がある。i を書くと元の i の値を持つ位置も矛盾を避けるために書き直すことになり、同じ置換サイクル全体が強制される。その和が最小書込数で、影響したサイクルを初回だけ加算する。時間 $O(N+Q)$、空間 $O(N+Q)$。[CF2086 C](https://codeforces.com/problemset/problem/2086/C)。

<a id="sort-two-rows-by-crossed-double-column-swaps"></a>

## 2列の交差した二重交換で両列を整列

長さ N の2列 A,B の全2N値は相異なる。異なる2列番号 i,j を選び A[i]↔B[j] と B[i]↔A[j] を同時交換する。両列を昇順にできるか求める。

`sort_two_rows_by_crossed_column_swaps(a,b)`：可否と到達可能な整列済み2列。個々の操作列は返さない。

各列の2値は組のまま移動し、列交換時に両方の向きが反転する。N≥3なら3交換の共役で純粋な列交換を作れ、さらに任意2列の向きだけを反転できる。必要十分条件は向きの反転回数が偶数。組を小さい値順に並べ、大きい値も増加していなければ不可。隣接組の値区間が重なる場合は向きが同じに強制されるため、奇数長の重なり連結区間があれば向き偶奇を調整できる。N≤2は直接判定。時間 $O(N\log N)$、空間 $O(N)$。[CF2060 G](https://codeforces.com/problemset/problem/2060/G)。

<a id="kth-permutation-maximizing-subarray-minima-sum"></a>

## 全区間最小値総和を最大にするK番目の置換

長さ N の全置換について、全非空連続区間の最小値を足した総和が最大となる置換の辞書順 K 番目を求める。

`kth_max_subarray_minima_permutation(n,rank)`：1始まり順位に対応する置換、または範囲外の nullopt。

最小値を内部に置くと、その値が区間最小となる区間数が端に置くより多い。従って最大化解では最小値が端にあり、残りにも同じ条件が再帰的に成立する（値閾値以上の全区間数を足し上げても示せる）。長さmで候補数は $2^{m-1}$、最小値を左端に置く解が辞書順で先なので順位を減らしながら左右を構成する。時間・空間 $O(N)$。[CF2040 C](https://codeforces.com/problemset/problem/2040/C)。

<a id="harmonious-distinct-permutations-with-equal-column-sums"></a>

## 各列の和が等しいK個の相異なる置換を構成

N,K が与えられる。長さ N の1始まり置換を相異なる K 個選び、どの位置でも K 個の値の和が同じになるように構成する。

`harmonious_distinct_permutations(n,k,output_limit=1000000)`：K個の置換、または nullopt。出力総項数は output_limit 以下。

偶数Kなら各置換と値の補数置換のペアを選べばよい。奇数KはNも奇数で、N>1ならK=1とK=N!−1を除く必要がある。長さ奇数の等和3置換を循環した2置換と残りの値和で構成し、残りはその3個・補数を除いたペアで補える。時間・空間 $O(NK)$（出力がこの大きさ）。[CF2034 E](https://codeforces.com/problemset/problem/2034/E)。

<a id="construct-permutation-for-exact-local-maximum-erosion-rounds"></a>

## 隣接の局所最大だけ残し指定回数で1項になる置換

置換の各項を同時に検査し、存在する全隣接項より大きい局所最大のみ残す。長さ1になるまで正確に K 回かかる長さ N の置換を求める。

`permutation_for_exact_peak_erosion_rounds(n,k)`：構成例または nullopt。K=0はN=1のみ。

1ラウンドで残れる項は高々 $\lceil N/2\rceil$ 個なので、K≥1では $N\ge 2^{K-1}+1$ が必要。K−1回に要する最小長さの達成列を高い値で表し、その間に低い値を挟み、余った低い値は末尾へ降順に置くと最初のラウンドで高い値だけが残る。再帰の長さは半減するため時間・空間 $O(N)$。[CF1958 E](https://codeforces.com/problemset/problem/1958/E)。

<a id="construct-permutation-with-prescribed-composition-inversions"></a>

## 置換と合成置換の転倒数和が指定値になる置換

置換 P と非負整数 K に対し、Q と列 R[i]=Q[P[i]] の両転倒数の和が K になる置換 Q を求める。

`permutation_for_composite_inversion_sum(p,k)`：具体例、または nullopt。

値対の順序が P で逆転していると常に寄与1、同順序ならQの順序選択に応じて0または2。そのため目標は $\mathrm{inv}(P)$ 以上、$N(N-1)-\mathrm{inv}(P)$ 以下で差が偶数であることが必要。Qラベルの並びを昇順から降順へ順次隣接転置すれば、同順序の交差を1組ずつ増やし全目標を実現できる。各値についてBITで一括交差数を求め、最後の部分だけ動かしQの逆写像を構成。時間 $O(N\log N)$、空間 $O(N)$。[CF1951 F](https://codeforces.com/problemset/problem/1951/F)。

<a id="construct-permutation-with-distinct-modular-prefix-sums"></a>

## 全接頭辞剰余和が相異なる置換を構成

N が与えられる。1,…,N の置換 P の N 個の非空接頭辞和を mod N で取ると全て相異なるような置換を求める。

`permutation_with_distinct_prefix_residues(n)`：1始まり構成例、または nullopt。

値Nは加えても剰余を変えないため、先頭にしか置けない。奇数N>1では全和の剰余も0になって矛盾。偶数Nなら N を先頭に置き、残りを奇数昇順の項と偶数降順の項を交互に並べると、接頭辞剰余は0,1,N−1,2,N−2,…となり全種類を覆う。時間・空間 $O(N)$。[CF1822 D](https://codeforces.com/problemset/problem/1822/D)。
