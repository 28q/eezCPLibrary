---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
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
    path: daily/algorithm/PermutationRankAndMergePlans.hpp
    title: "\u9806\u4F4D\u6307\u5B9A\u30FB\u4E8C\u5217\u306E\u30DE\u30FC\u30B8\u30FB\
      \u9806\u5217\u306E\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: tests/sequence_perm2_04.cpp
    title: tests/sequence_perm2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_04_samples.cpp
    title: tests/sequence_perm2_04_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_05.cpp
    title: tests/sequence_perm2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_05_samples.cpp
    title: tests/sequence_perm2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructiveProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructiveProfiles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstructiveProfiles.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstructiveProfiles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstructiveProfiles.hpp\n\
    #pragma once\n#include \"PermutationRestrictedMovePlans.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cmath>\n#include <cstdint>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <vector>\n\nnamespace eez::daily::arrangement\
    \ {\n\n// S[i] = sum of (p[j]+1) over j<i with p[j]<p[i], for a 0-based permutation.\n\
    inline std::optional<std::vector<int>> permutation_from_smaller_predecessor_sums(const\
    \ std::vector<std::uint64_t>& s) {\n    using I=std::int64_t;int n=detail::size(s.size());FenwickTree<I>\
    \ bit(n);std::vector<int> p(n);\n    for(int i=0;i<n;++i)bit.add(i,I(i)+1);\n\
    \    for(int i=n-1;i>=0;--i){\n        I total=bit.prefix_sum(n);if(s[i]>=std::uint64_t(total))return\
    \ std::nullopt;\n        int x=int(bit.lower_bound(I(s[i])+1));\n        if(x>=n||bit.prefix_sum(x)!=I(s[i]))return\
    \ std::nullopt;\n        p[i]=x;bit.add(x,-(I(x)+1));\n    }\n    return p;\n\
    }\n\nstruct TwoRowLexSwapResult {std::uint64_t count;int first_index,second_index;};\n\
    // Values of the two rows must be disjoint. Independently adjacent-swap each row\n\
    // to achieve strict lexicographic order A < B.\ninline std::optional<TwoRowLexSwapResult>\
    \ minimum_two_row_adjacent_swaps_for_lex_order(\n        const std::vector<int>&\
    \ a,const std::vector<int>& b) {\n    if(a.size()!=b.size())throw std::invalid_argument(\"\
    lex rows must have same length\");\n    int n=detail::size(a.size());std::vector<std::pair<int,int>>\
    \ sorted(n);\n    for(int i=0;i<n;++i)sorted[i]={b[i],i};\n    std::sort(sorted.begin(),sorted.end());std::vector<int>\
    \ indices(n+1,n);\n    for(int i=n-1;i>=0;--i)indices[i]=std::min(indices[i+1],sorted[i].second);\n\
    \    std::optional<TwoRowLexSwapResult> answer;\n    for(int i=0;i<n;++i){\n \
    \       auto low=std::lower_bound(sorted.begin(),sorted.end(),std::pair<int,int>{a[i],-1});\n\
    \        if(low!=sorted.end()&&low->first==a[i])throw std::invalid_argument(\"\
    disjoint row values required\");\n        int j=indices[low-sorted.begin()];if(j==n)continue;\n\
    \        std::uint64_t cost=std::uint64_t(i)+j;\n        if(!answer||cost<answer->count)answer=TwoRowLexSwapResult{cost,i,j};\n\
    \    }\n    return answer;\n}\n\nstruct DirectedGcdReorderResult {std::uint64_t\
    \ score;std::vector<int> values;};\n// Maximize number of i<j with gcd(a[i],2*a[j])>1\
    \ by arbitrary reordering.\ninline DirectedGcdReorderResult maximum_directed_gcd_pair_reorder(std::vector<int>\
    \ a,int quadratic_limit=10000) {\n    int n=detail::size(a.size());if(n>quadratic_limit)throw\
    \ std::length_error(\"gcd pair quadratic limit\");\n    for(int x:a)if(x<=0)throw\
    \ std::invalid_argument(\"positive gcd values\");\n    std::stable_partition(a.begin(),a.end(),[](int\
    \ x){return x%2==0;});\n    std::uint64_t score=0;\n    for(int i=0;i<n;++i)for(int\
    \ j=i+1;j<n;++j)\n        score+=a[i]%2==0||std::gcd(a[i],a[j])>1;\n    return\
    \ {score,std::move(a)};\n}\n\nnamespace constructive_profile_detail {\ninline\
    \ std::vector<int> compose(const std::vector<int>& a,const std::vector<int>& b){\n\
    \    std::vector<int> q(a.size());for(int i=0;i<int(q.size());++i)q[i]=a[b[i]];return\
    \ q;\n}\ninline std::vector<int> permutation_power(const std::vector<int>& p,std::uint64_t\
    \ k){\n    int n=int(p.size());std::vector<int> result(n);std::vector<unsigned\
    \ char> seen(n);\n    for(int i=0;i<n;++i)if(!seen[i]){\n        std::vector<int>\
    \ cycle;for(int j=i;!seen[j];j=p[j]){seen[j]=1;cycle.push_back(j);}\n        auto\
    \ shift=std::size_t(k%cycle.size());for(std::size_t j=0;j<cycle.size();++j)result[cycle[j]]=cycle[(j+shift)%cycle.size()];\n\
    \    }\n    return result;\n}\n} // namespace constructive_profile_detail\n\n\
    // Recurrence A_1=p, A_2=q, A_{t+2}=A_{t+1} composed with A_t^{-1}.\ninline std::vector<int>\
    \ inverse_compose_recurrence(const std::vector<int>& p,const std::vector<int>&\
    \ q,std::uint64_t k) {\n    using namespace constructive_profile_detail;\n   \
    \ detail::permutation(p);detail::permutation(q);if(p.size()!=q.size()||!k)throw\
    \ std::invalid_argument(\"permutation recurrence\");\n    std::array<std::vector<int>,6>\
    \ initial;initial[0]=p;initial[1]=q;\n    for(int i=2;i<6;++i)initial[i]=compose(initial[i-1],move_detail::inverse(initial[i-2]));\n\
    \    auto c=compose(compose(compose(q,move_detail::inverse(p)),move_detail::inverse(q)),p);\n\
    \    auto power=permutation_power(c,(k-1)/6);return compose(compose(power,initial[(k-1)%6]),move_detail::inverse(power));\n\
    }\n\n// Given the prescribed first label, maximize LIS of adjacent absolute gaps.\n\
    inline std::vector<int> maximize_gap_lis_permutation(int n,int first) {\n    if(n<1||n>100000000||first<0||first>=n)throw\
    \ std::invalid_argument(\"gap LIS bounds\");\n    auto alternating_reverse=[](const\
    \ std::vector<int>& labels){\n        std::vector<int> out;int l=0,r=int(labels.size())-1;\n\
    \        while(l<=r){out.push_back(labels[l++]);if(l<=r)out.push_back(labels[r--]);}\n\
    \        std::reverse(out.begin(),out.end());return out;\n    };\n    std::vector<int>\
    \ values(n);std::iota(values.begin(),values.end(),0);\n    auto a=alternating_reverse(values);if(a.front()==first)return\
    \ a;\n    if(n-1-a.front()==first){for(int& x:a)x=n-1-x;return a;}\n    values.erase(values.begin()+first);a=alternating_reverse(values);a.insert(a.begin(),first);return\
    \ a;\n}\n\nstruct ProbabilisticPrefixSort {int length;long double probability;};\n\
    // Independent Bernoulli decisions, in the supplied order, to sort each prefix.\n\
    inline long double probability_sorted_after_prefix_sorts(const std::vector<int>&\
    \ p,\n        const std::vector<ProbabilisticPrefixSort>& steps) {\n    detail::permutation(p);int\
    \ n=int(p.size()),last=n;\n    while(last>0&&p[last-1]==last-1)--last;\n    long\
    \ double success=last==0?1:0;\n    for(auto [length,prob]:steps) {\n        if(length<0||length>n||!std::isfinite(prob)||prob<0||prob>1)throw\
    \ std::invalid_argument(\"prefix sort probability\");\n        if(length>=last)success+=(1-success)*prob;\n\
    \    }\n    return success;\n}\n\nstruct EndpointRotationResult {std::int64_t\
    \ difference;Interval interval;int left_shift;};\n// Exactly one arbitrary nonempty\
    \ interval cyclic rotation, maximize back-front.\ninline EndpointRotationResult\
    \ maximum_endpoint_difference_after_rotation(const std::vector<int>& a) {\n  \
    \  int n=detail::size(a.size());if(!n)throw std::invalid_argument(\"nonempty rotation\
    \ array\");\n    EndpointRotationResult out{std::int64_t(a.back())-a.front(),{0,1},0};\n\
    \    auto consider=[&](std::int64_t cost,int l,int r,int k){if(cost>out.difference)out={cost,{l,r},k};};\n\
    \    for(int i=0;i<n-1;++i)consider(std::int64_t(a.back())-a[i],0,i+1,i);\n  \
    \  for(int i=1;i<n;++i)consider(std::int64_t(a[i])-a.front(),i,n,(n-i>1)?1:0);\n\
    \    for(int i=0;i<n;++i)consider(std::int64_t(a[(i+n-1)%n])-a[i],0,n,i);\n  \
    \  return out;\n}\n\nstruct BalancedIncreasingDecreasingResult {int score;std::vector<int>\
    \ values;};\n// Maximize min(LIS,LDS) over arbitrary rearrangements of the input\
    \ multiset.\ninline BalancedIncreasingDecreasingResult maximum_balanced_lis_lds_reorder(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());std::map<int,int> count;for(int\
    \ x:a)++count[x];\n    std::vector<int> singles,inc,dec,extra;\n    for(auto [x,c]:count)if(c==1)singles.push_back(x);else\
    \ {\n        inc.push_back(x);dec.push_back(x);for(int i=2;i<c;++i)extra.push_back(x);\n\
    \    }\n    bool shared=singles.size()%2;\n    int half=int(singles.size()/2);std::optional<int>\
    \ pivot;\n    if(shared)pivot=singles.back();\n    for(int i=0;i<half;++i)inc.push_back(singles[i]);\n\
    \    for(int i=half;i<int(singles.size())-int(shared);++i)dec.push_back(singles[i]);\n\
    \    std::sort(inc.begin(),inc.end());std::sort(dec.begin(),dec.end(),std::greater<int>());\n\
    \    BalancedIncreasingDecreasingResult out{int(inc.size())+int(shared),{}};out.values.reserve(n);\n\
    \    if(pivot){\n        auto i=std::lower_bound(inc.begin(),inc.end(),*pivot);\n\
    \        auto j=std::lower_bound(dec.begin(),dec.end(),*pivot,std::greater<int>());\n\
    \        out.values.insert(out.values.end(),inc.begin(),i);out.values.insert(out.values.end(),dec.begin(),j);\n\
    \        out.values.push_back(*pivot);out.values.insert(out.values.end(),i,inc.end());out.values.insert(out.values.end(),j,dec.end());\n\
    \    }else{\n        out.values.insert(out.values.end(),inc.begin(),inc.end());out.values.insert(out.values.end(),dec.begin(),dec.end());\n\
    \    }\n    out.values.insert(out.values.end(),extra.begin(),extra.end());return\
    \ out;\n}\n\n// records[t] is the number of prefix maxima of the t-th right cyclic\
    \ rotation.\n// Construct any compatible 0-based permutation.\ninline std::optional<std::vector<int>>\
    \ permutation_from_cyclic_record_counts(const std::vector<int>& records) {\n \
    \   int n=detail::size(records.size());if(!n)return std::vector<int>{};\n    int\
    \ root=-1,turn=-1;\n    for(int t=0;t<n;++t){\n        if(records[t]<1||records[t]>n)return\
    \ std::nullopt;\n        if(records[t]==1){if(turn>=0)return std::nullopt;turn=t;root=(n-t)%n;}\n\
    \    }\n    if(turn<0)return std::nullopt;\n    std::vector<int> parent(n,-1),stack{root};\n\
    \    for(int off=1;off<n;++off){\n        int t=(turn+off)%n,idx=(n-t)%n,len=records[t];\n\
    \        if(len<2||len>int(stack.size())+1)return std::nullopt;\n        int popped=-1;\n\
    \        while(int(stack.size())>=len){popped=stack.back();stack.pop_back();}\n\
    \        if(popped>=0)parent[popped]=idx;\n        parent[idx]=stack.back();stack.push_back(idx);\n\
    \    }\n    std::vector<std::vector<int>> children(n);\n    for(int i=0;i<n;++i)if(parent[i]>=0)children[parent[i]].push_back(i);\n\
    \    std::vector<int> q{root},p(n);int label=n-1;\n    while(!q.empty()){int v=q.back();q.pop_back();p[v]=label--;for(int\
    \ u:children[v])q.push_back(u);}\n    return p;\n}\n\n// A path on distinct labels\
    \ is given only as unordered neighboring pairs.\ninline std::optional<std::vector<int>>\
    \ restore_distinct_path_from_adjacent_pairs(const std::vector<Swap>& pairs) {\n\
    \    if(pairs.empty())return std::vector<int>{};\n    std::map<int,std::vector<int>>\
    \ adj;\n    for(auto [x,y]:pairs){\n        if(x==y)return std::nullopt;\n   \
    \     for(auto [u,v]:std::array<Swap,2>{Swap{x,y},Swap{y,x}}){\n            auto&\
    \ list=adj[u];if(list.size()>=2||std::find(list.begin(),list.end(),v)!=list.end())return\
    \ std::nullopt;list.push_back(v);\n        }\n    }\n    if(adj.size()!=pairs.size()+1)return\
    \ std::nullopt;\n    std::optional<int> start;int leaves=0;for(auto& [x,list]:adj)if(list.size()==1){++leaves;if(!start)start=x;}\n\
    \    if(leaves!=2)return std::nullopt;\n    std::vector<int> q;std::optional<int>\
    \ before;int v=*start;\n    for(;;){q.push_back(v);std::optional<int> next;for(int\
    \ u:adj.at(v))if(!before||u!=*before)next=u;\n        if(!next)break;\n      \
    \  if(q.size()>=adj.size())return std::nullopt;\n        before=v;v=*next;\n \
    \   }\n    if(q.size()!=adj.size())return std::nullopt;\n    return q;\n}\n} //\
    \ namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstructiveProfiles.hpp
  requiredBy:
  - daily/algorithm/PermutationRankAndMergePlans.hpp
  - tests/sequence_perm2_05_samples.cpp
  - tests/sequence_perm2_05.cpp
  - tests/sequence_perm2_04.cpp
  - tests/sequence_perm2_04_samples.cpp
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstructiveProfiles.hpp
layout: document
title: "\u5C40\u6240\u6761\u4EF6\u30FB\u8F9E\u66F8\u9806\u30FBLIS/LDS \u306B\u3088\
  \u308B\u9806\u5217\u69CB\u6210"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstructiveProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(permutation_from_smaller_predecessor_sums({0,0,1})==std::vector<int>({2,0,1}));
    assert(maximum_endpoint_difference_after_rotation({3,1,2}).difference==2);
    assert(maximize_gap_lis_permutation(5,2).front()==2);
}
~~~

<a id="restore-from-smaller-predecessor-value-sums"></a>

## 小さい先行値の総和から置換を復元

置換 P の各位置 i に対し、先行する値のうち P[i] より小さい値の1始まり値の総和が与えられる。符合する置換を求める。

`permutation_from_smaller_predecessor_sums(s)`：0始まり置換の一意の解、または nullopt。

右から P を確定する。未使用値の1始まり数値をFenwick木に持つと、その値より小さい未使用値の和は与えられた位置の総和そのもの。累積和が指定値を厳密に超える最初の使用可能値を選び、直前の和が正確に一致するか確認する。時間 $O(N\log N)$、空間 $O(N)$。 [CF1208 D](https://codeforces.com/problemset/problem/1208/D)。

<a id="minimum-two-row-adjacent-swaps-for-lex-comparison"></a>

## 互いに交差しない値集合の2列を隣接交換で辞書順比較

長さが等しく値集合が交差しない2列 A,B が与えられる。各列を独立に隣接交換し、A を B より辞書順で厳密に小さくする最小手数を求める。

`minimum_two_row_adjacent_swaps_for_lex_order(a,b)`：最小手数 count、各列で先頭へ移す元位置 first_index,second_index、実現不能なら nullopt。

どの位置同士も値が等しくならないので先頭の比較だけで決まる。元位置 i,j の値を先頭へ移す費用は i+j 以上で、直接左に引くことで達成する。B 側を値順にソートして、自分より大きい値の元位置最小をsuffix最小で照会する。時間 $O(N\log N)$、空間 $O(N)$。 [CF1573 B](https://codeforces.com/problemset/problem/1573/B)。

<a id="maximize-directed-gcd-pair-score"></a>

## gcd(A[i],2A[j])>1 となる i<j の個数を最大化する並べ替え

正整数列を自由に並べ替える。i<j について gcd(A[i],2A[j])>1 が成立する組数を最大化する。

`maximum_directed_gcd_pair_reorder(a,quadratic_limit=10000)`：最大組数 score と実現する列 values。既定 N≤10000。

偶数が前なら後ろの値に関係なく成立。両方奇数なら条件は通常のgcdに還元され順序に依存しない。奇数と偶数の対は常に偶数を先に置けば成立するため、偶数全体を前へ送ると同時に全対の上界を達成する。構成は安定分割、組数は全対を数える。時間 $O(N^2\log V)$（V は最大値）、空間 $O(N)$。[CF1535 B](https://codeforces.com/problemset/problem/1535/B)。

<a id="inverse-compose-permutation-recurrence"></a>

## 逆写像を含む二段階置換漸化式の第K項

初項 P,Q の2置換が与えられ、次項を A[t+2]=A[t+1]∘A[t]^{-1} とする。正整数 K 番目の置換を求める。

`inverse_compose_recurrence(p,q,k)`：0始まり置換。K は64ビット、合成は右写像を先に適用。

最初の6項を直接展開し、$C=QP^{-1}Q^{-1}P$ と置くと $A_7=CA_1C^{-1}$、$A_8=CA_2C^{-1}$ となる。漸化式は共役で不変なので $A_{6m+r}=C^mA_rC^{-m}$。置換のべきはサイクル内で指数の剰余だけ回せばよい。時間・空間 $O(N)$（64ビット K）。 [AGC031 D](https://atcoder.jp/contests/agc031/tasks/agc031_d)。

<a id="maximize-lis-of-gaps-with-fixed-first"></a>

## 先頭指定置換の隣接絶対差LIS最大構成

N と先頭の値 X が与えられる。P[0]=X を満たす N 項の置換に対し、隣接値の絶対差列の狭義LIS長を最大にする置換を構成する。

`maximize_gap_lis_permutation(n,first)`：最適な0始まり置換の一例。

LIS長 N−1 を実現するには差が $1,2,\ldots,N-1$ の順である必要がある。末尾から差 N−1,N−2,… を辿ると両端極値を交互に取る以外にないため、この2パターンの先頭だけが実現可能。他の先頭なら X を先に固定し、残りの値を両端から交互に取って逆順に置く。残り同士の差は区間が毎回広がるため狭義増加し、N−2 の上界を達成する。時間・空間 $O(N)$。[ARC140 C](https://atcoder.jp/contests/arc140/tasks/arc140_c)。

<a id="probability-sort-success-by-random-prefix-operations"></a>

## 確率付き接頭辞ソートの整列成功確率

置換 P と、各時点で指定長の接頭辞を独立な確率で昇順ソートする操作の列が与えられる。最終的に全列が昇順となる確率を求める。

`probability_sorted_after_prefix_sorts(p,steps)`：long double の確率。各長さ0〜N、各確率0〜1。

最後の不一致位置を含む接頭辞のソートが一度でも成功すれば全列が整列する。それより短いソートでは最後の不一致位置自体が変わらない。従って対象となる独立事象の和事象確率を $s\gets s+(1-s)p$ で更新すればよい。初期から整列なら1。時間 $O(N+Q)$、空間 $O(N)$（置換検査）。[CF1461 C](https://codeforces.com/problemset/problem/1461/C)。

<a id="maximum-endpoint-difference-after-one-segment-rotation"></a>

## 1区間の循環シフトで両端差最大

非空整数列に対し、連続区間を1つ選んで任意量循環シフトする操作を1回だけ行う。末尾値−先頭値を最大化する。

`maximum_endpoint_difference_after_rotation(a)`：最大64ビット差 difference、区間 interval、左回転量 left_shift（0も可、正の倍数回転と等価）。

区間が両端どちらにも触れなければ得点不変。接頭辞だけなら新しい先頭候補、接尾辞だけなら新しい末尾候補を全て検査できる。全体回転では元円環上で前後に並ぶ2値が新たな末尾・先頭の組。これらを全走査し最善の合法回転を記録する。時間 $O(N)$、補助空間 $O(1)$。[CF1726 A](https://codeforces.com/problemset/problem/1726/A)。

<a id="maximize-balanced-lis-lds-reordering"></a>

## LISとLDSの小さい方を並べ替えで最大化

重複可能整数列を任意に並べ替え、狭義LISと狭義LDSの長さのうち小さい方を最大化する。

`maximum_balanced_lis_lds_reorder(a)`：最大スコア score とそれを実現する並び values。

2本の狭義増加・減少部分列は位置の共通部分を高々1個しか持たず、各値をそれぞれ高々1回しか使えない。よって各値の出現を2個で切り詰めた総数に1を足した半分が上界。重複値は双方へ1個、単独値は同数ずつ分配し、単独値が奇数個なら余り1値を共有点にする。それぞれの共有点より前後に置くべき部分を組み合わせれば両単調列を保てる。残る余剰出現も追加でき、上界を達成。時間 $O(N\log N)$、空間 $O(N)$。[CF1682 C](https://codeforces.com/problemset/problem/1682/C)。

<a id="restore-circular-prefix-record-counts"></a>

## 巡回シフトごとの接頭辞最大値更新回数から順列を復元

0,…,N−1 回右循環させたそれぞれの接頭辞最大値更新数が与えられる。全更新数を実現する置換を求める。

`permutation_from_cyclic_record_counts(records)`：0始まり置換の構成例または nullopt。

最大値を先頭にする回転だけが記録数1。そこから元列を左へ1項ずつ眺め、次の先頭が加わると先頭からの記録最大列の小さい側がいくつか消え、新項が1個入る。従って連続する記録数は1を超えて増加できない。指定された個数になるよう単調スタックをpopし、新項を消えた項の親かつ残った先頭の子とした最大Cartesian木を構築する。親を子より大きくラベル付けすれば全指定を満たす。時間・空間 $O(N)$。[CF1658 C](https://codeforces.com/problemset/problem/1658/C)。

<a id="restore-path-from-unordered-adjacent-pairs"></a>

## 順不同の隣接2項情報から列を復元

相異なる値からなる列について、すべての隣接2値を順不同のペア集合として与える。これを満たす列の順序を求める。

`restore_distinct_path_from_adjacent_pairs(pairs)`：向きを除いて一意な復元列または nullopt。辺が0個なら空列を返す（単項のラベルは観測不能）。

ペアを無向辺とすれば、各ラベルは頂点、元列は単純なパスになる。自己ループ・重複辺・次数3以上を拒否し、端点2個のうち一方から前頂点でない隣接先を辿る。全頂点に到達したか検査する。時間 $O(N\log N)$、空間 $O(N)$。[LC1743](https://leetcode.com/problems/restore-the-array-from-adjacent-pairs/)。
