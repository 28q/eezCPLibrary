---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_11.cpp
    title: tests/sequence_perm2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_11_samples.cpp
    title: tests/sequence_perm2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExactReordering.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExactReordering.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationExactReordering.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationExactReordering.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationExactReordering.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"../graph/EulerTrailCover.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <functional>\n#include <limits>\n\
    #include <array>\n#include <cstdint>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <queue>\n#include <set>\nnamespace eez::daily::arrangement\
    \ {\n// For each right endpoint other than 0, exactly one segment ending there\n\
    // (length>=2) is supplied as an unordered set. Segment list order arbitrary.\n\
    inline std::optional<std::vector<int>> permutation_from_unordered_ending_segments(int\
    \ n,const std::vector<std::vector<int>>& segments){\n    if(n<1||n>400||int(segments.size())!=n-1)throw\
    \ std::invalid_argument(\"ending segment input size\");\n    std::vector<std::vector<int>>\
    \ member(n);\n    for(int i=0;i<n-1;++i){if(segments[i].size()<2||int(segments[i].size())>n)return\
    \ std::nullopt;std::vector<char> seen(n);\n        for(int x:segments[i]){if(x<0||x>=n||seen[x])return\
    \ std::nullopt;seen[x]=1;member[x].push_back(i);}\n    }\n    for(int first=0;first<n;++first){std::vector<int>\
    \ left(n-1),lo(n-1,n),p,where(n,-1);std::queue<int> q;bool fail=false;\n     \
    \   for(int i=0;i<n-1;++i)left[i]=int(segments[i].size());\n        auto append=[&](int\
    \ x){int i=int(p.size());p.push_back(x);where[x]=i;\n            for(int e:member[x]){lo[e]=std::min(lo[e],i);if(--left[e]==1)q.push(e);}\n\
    \        };\n        append(first);\n        for(int i=1;i<n;++i){\n         \
    \   while(!q.empty()&&left[q.front()]!=1)q.pop();\n            if(q.empty()){fail=true;break;}\n\
    \            int e=q.front();q.pop();int x=-1;for(int v:segments[e])if(where[v]==-1)x=v;\n\
    \            if(x<0||i-lo[e]+1!=int(segments[e].size())){fail=true;break;}\n \
    \           append(x);\n        }\n        if(!fail)return p;\n    }\n    return\
    \ std::nullopt;\n}\n// A[i],B[i] may be swapped once; after the swaps multisets\
    \ must be equal.\ninline std::optional<std::vector<int>> equal_multisets_by_column_swaps(const\
    \ std::vector<int>& a,const std::vector<int>& b){\n    int n=detail::size(a.size());if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"column swap sizes\");\n    std::vector<int> v=a;v.insert(v.end(),b.begin(),b.end());std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());\n\
    \    auto id=[&](int x){return int(std::lower_bound(v.begin(),v.end(),x)-v.begin());};\n\
    \    std::vector<int> degree(v.size());std::vector<std::pair<int,int>> edges;edges.reserve(n);\n\
    \    for(int i=0;i<n;++i){int x=id(a[i]),y=id(b[i]);edges.emplace_back(x,y);++degree[x];++degree[y];}\n\
    \    for(int d:degree)if(d%2)return std::nullopt;\n    auto trails=eez::daily::minimum_euler_trail_cover(int(v.size()),edges,eez::daily::EulerGraph::undirected);\n\
    \    std::vector<int> plan;for(auto& t:trails)for(std::size_t i=0;i<t.edges.size();++i){int\
    \ e=int(t.edges[i]);if(t.vertices[i]!=edges[e].first)plan.push_back(e);}\n   \
    \ return plan;\n}\ninline std::vector<int> lex_min_permutation_with_fixed_lis(int\
    \ n,const std::vector<int>& lis){\n    if(n<1||n>100000000||lis.empty()||int(lis.size())>n)throw\
    \ std::invalid_argument(\"fixed LIS input\");\n    std::vector<char> used(n);for(std::size_t\
    \ i=0;i<lis.size();++i)if(lis[i]<0||lis[i]>=n||(i&&lis[i]<=lis[i-1]))throw std::invalid_argument(\"\
    LIS strictly increasing labels\");\n    std::vector<int> p;int least=0;\n    auto\
    \ emit=[&](int x){used[x]=1;p.push_back(x);while(least<n&&used[least])++least;};\n\
    \    for(std::size_t i=0;i+1<lis.size();++i){int x=lis[i];emit(x);if(least<x)emit(least);}\n\
    \    for(int x=n-1;x>=0;--x)if(!used[x])p.push_back(x);\n    return p;\n}\ninline\
    \ int prefix_records_to_tail_sort_rounds(const std::vector<int>& p){\n    detail::permutation(p);int\
    \ n=int(p.size());if(n<=1)return 0;\n    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;\n\
    \    int rounds=0,f=n-1;\n    for(int x=n-2;x>=0;--x){\n        if(!rounds){if(pos[x]>pos[x+1]){rounds=1;f=x+1;}}\n\
    \        else{\n            int a=pos[f],b=pos[x],c=pos[x+1];\n            bool\
    \ same=(a<b&&b<c)||(b<c&&c<a)||(c<a&&a<b);\n            if(!same){++rounds;f=x+1;}\n\
    \        }\n    }\n    return rounds;\n}\nusing TwoBlocks=std::array<int,4>; //\
    \ [l,m),[r,s)\ninline std::optional<std::vector<TwoBlocks>> equal_length_equal_sum_binary_swap_plan(\n\
    \        const std::vector<int>& a,const std::vector<int>& b){\n    int n=detail::size(a.size());if(a.size()!=b.size())return\
    \ std::nullopt;\n    auto binary=[](const auto& v){return std::all_of(v.begin(),v.end(),[](int\
    \ x){return x==0||x==1;});};\n    if(!binary(a)||!binary(b))throw std::invalid_argument(\"\
    binary blocks\");\n    int one=int(std::count(a.begin(),a.end(),1));if(one!=std::count(b.begin(),b.end(),1))return\
    \ std::nullopt;\n    int bit=one<=n-one?1:0;std::vector<int>x,y;for(int i=0;i<n;++i){if(a[i]==bit)x.push_back(i);if(b[i]==bit)y.push_back(i);}\n\
    \    auto sum=[](const auto& v){return std::accumulate(v.begin(),v.end(),std::int64_t(0));};if(sum(x)!=sum(y))return\
    \ std::nullopt;\n    std::vector<int> right,left;for(int i=0;i<int(x.size());++i){if(x[i]<y[i])right.push_back(i);if(x[i]>y[i])left.push_back(i);}std::reverse(left.begin(),left.end());\n\
    \    std::vector<TwoBlocks> plan;while(!right.empty()){\n        int i=right.back(),j=left.back(),d=std::min(y[i]-x[i],x[j]-y[j]);\n\
    \        TwoBlocks z{x[i],x[i]+d+1,x[j]-d,x[j]+1};if(z[0]>z[2]){std::swap(z[0],z[2]);std::swap(z[1],z[3]);}\n\
    \        if(z[1]>z[2])throw std::logic_error(\"disjoint equal blocks invariant\"\
    );\n        plan.push_back(z);x[i]+=d;x[j]-=d;if(x[i]==y[i])right.pop_back();if(x[j]==y[j])left.pop_back();\n\
    \    }\n    return plan;\n}\ninline std::optional<std::vector<TwoBlocks>> equal_sum_variable_length_binary_swap_plan(\n\
    \        const std::vector<int>& a,const std::vector<int>& b){\n    int n=detail::size(a.size());if(a.size()!=b.size())return\
    \ std::nullopt;\n    std::vector<int>x,y;for(int i=0;i<n;++i){if(a[i]<0||a[i]>1||b[i]<0||b[i]>1)throw\
    \ std::invalid_argument(\"binary blocks\");if(a[i])x.push_back(i);if(b[i])y.push_back(i);}\n\
    \    if(x.size()!=y.size())return std::nullopt;\n    if(x==y)return std::vector<TwoBlocks>{};\n\
    \    if(x.size()==1){\n        int i=x[0],j=y[0];if(i==0||i==n-1||j==0||j==n-1)return\
    \ std::nullopt;\n        if(i<j)return std::vector<TwoBlocks>{ {0,1,i+1,i+1+(j-i+1)}\
    \ };\n        return std::vector<TwoBlocks>{ {0,i-j+1,i+1,i+2} };\n    }\n   \
    \ auto pack=[&](const std::vector<int>& pos){std::vector<TwoBlocks> out;int k=int(pos.size());std::vector<int>\
    \ gaps(k);\n        int lead=pos[0],last=pos.back();for(int i=1;i<k;++i)gaps[i]=pos[i]-pos[i-1]-1;\n\
    \        if(lead){out.push_back({0,lead+1,last,last+1});gaps.back()+=lead;}\n\
    \        for(int i=0;i+1<k;++i){int gap=gaps[i+1];if(gap){out.push_back({i,i+gap+1,last,last+1});last-=gap;}}\n\
    \        return out;\n    };\n    auto p=pack(x),q=pack(y);for(auto it=q.rbegin();it!=q.rend();++it){auto[l,m,r,s]=*it;int\
    \ len1=m-l,len2=s-r;p.push_back({l,l+len2,r+len2-len1,s});}\n    return p;\n}\n\
    // Exact mergesort calls when recursion stops at already-sorted intervals.\ninline\
    \ std::optional<std::vector<int>> permutation_with_early_stop_mergesort_calls(int\
    \ n,int calls){\n    if(n<1||n>100000000)throw std::invalid_argument(\"merge calls\
    \ size\");\n    if(calls<1||calls>2*n-1||!(calls&1))return std::nullopt;\n   \
    \ std::vector<int> p(n);std::iota(p.begin(),p.end(),0);int remaining=(calls-1)/2;std::vector<std::pair<int,int>>\
    \ todo{{0,n}};\n    while(remaining){auto[l,r]=todo.back();todo.pop_back();if(r-l<=1)continue;int\
    \ m=(l+r)/2;std::swap(p[m-1],p[m]);--remaining;todo.emplace_back(m,r);todo.emplace_back(l,m);}\n\
    \    return p;\n}\nstruct PermutationReplacementPlan {int replacements{};std::vector<int>\
    \ permutation;};\ninline PermutationReplacementPlan minimum_replacements_lex_min_permutation(std::vector<int>\
    \ a){\n    int n=detail::size(a.size());std::vector<int> freq(n),missing;std::vector<char>\
    \ keep(n);\n    for(int x:a){if(x<0||x>=n)throw std::invalid_argument(\"replacement\
    \ label\");++freq[x];}\n    for(int x=0;x<n;++x)if(!freq[x])missing.push_back(x);\n\
    \    std::size_t j=0;for(int& x:a){--freq[x];\n        if(keep[x]||(freq[x]&&j<missing.size()&&missing[j]<x))x=missing[j++];\n\
    \        else keep[x]=1;\n    }\n    return {int(missing.size()),a};\n}\ninline\
    \ std::vector<std::vector<int>> extract_repeated_prefix_record_piles(const std::vector<int>&\
    \ a){\n    std::vector<int> tails;std::vector<std::vector<int>> out;\n    for(int\
    \ x:a){int i=int(std::upper_bound(tails.begin(),tails.end(),x,std::greater<int>())-tails.begin());if(i==int(tails.size())){tails.push_back(x);out.push_back({x});}else{tails[i]=x;out[i].push_back(x);}}\n\
    \    return out;\n}\ninline std::optional<std::vector<int>> kth_self_cycle_flattened_permutation(int\
    \ n,std::uint64_t k){\n    if(n<0||n>100000000||!k)throw std::invalid_argument(\"\
    cycle flatten rank\");\n    std::vector<std::uint64_t> f(n+1,1);for(int i=2;i<=n;++i){auto\
    \ mx=std::numeric_limits<std::uint64_t>::max();f[i]=mx-f[i-1]<f[i-2]?mx:f[i-1]+f[i-2];}\n\
    \    if(k>f[n])return std::nullopt;\n    std::vector<int> p;int i=0;while(i<n){auto\
    \ count=f[n-i-1];if(k<=count)p.push_back(i++);else{k-=count;p.push_back(i+1);p.push_back(i);i+=2;}}\n\
    \    return p;\n}\n// Exactly target unrestricted distance to identity; lexicographically\
    \ least shortest swap list.\ninline std::vector<Swap> lex_min_swap_plan_for_exact_sort_distance(std::vector<int>\
    \ p,int target){\n    detail::permutation(p);int n=int(p.size());if(n<1||n>10000||target<0||target>=n)throw\
    \ std::invalid_argument(\"exact distance target\");\n    std::vector<Swap> plan;\n\
    \    for(;;){std::vector<int> g(n,-1);int c=0;for(int i=0;i<n;++i)if(g[i]<0){for(int\
    \ j=i;g[j]<0;j=p[j])g[j]=c;++c;}\n        int d=n-c;if(d==target)return plan;int\
    \ l=-1,r=-1;\n        if(d<target){l=0;r=1;while(g[l]==g[r])++r;}\n        else{std::vector<int>\
    \ last(c,-1);for(int i=0;i<n;++i){int x=g[i];if(last[x]<0)last[x]=i;else if(l<0||last[x]<l){l=last[x];r=i;}}}\n\
    \        std::swap(p[l],p[r]);plan.emplace_back(l,r);\n    }\n}\ninline std::optional<std::vector<int>>\
    \ lex_min_permutation_from_gap_predecessor_counts(\n        const std::vector<int>&\
    \ counts,int gap){\n    int n=detail::size(counts.size());if(gap<=0||n>10000)throw\
    \ std::invalid_argument(\"gap predecessor count size\");std::vector<int> p;\n\
    \    for(int x=n-1;x>=0;--x){int need=counts[x];if(need<0)return std::nullopt;auto\
    \ it=p.begin();\n        while(it!=p.end()&&need>0){if(*it-x>=gap)--need;++it;}\n\
    \        if(need)return std::nullopt;\n        p.insert(it,x);\n    }\n    return\
    \ p;\n}\ninline std::optional<std::vector<int>> permutation_with_exact_gcd_aligned_count(int\
    \ n,int k){\n    if(n<1||n>100000000||k<0||k>=n)return std::nullopt;\n    std::vector<int>\
    \ p(n);std::iota(p.begin(),p.end(),0);std::rotate(p.begin(),p.begin()+1,p.begin()+n-k);return\
    \ p;\n}\nstruct AndConstrainedDerangements {std::optional<std::vector<int>> zero,nonzero;};\
    \ // 1-based values.\ninline AndConstrainedDerangements construct_and_constrained_derangements(int\
    \ n){\n    if(n<1||n>100000000)throw std::invalid_argument(\"AND permutation size\"\
    );\n    AndConstrainedDerangements out;\n    if(n%2==0){std::vector<int> p(n);for(int\
    \ r=n;r>0;){unsigned h=std::bit_floor(unsigned(r)),mask=(h<<1)-1;int l=int(mask)-r;for(int\
    \ i=l;i<=r;++i)p[i-1]=int(mask)-i;r=l-1;}out.zero=std::move(p);}\n    if(n>=6&&!std::has_single_bit(unsigned(n))){std::vector<int>\
    \ q(n);\n        int r=n;while(r>7){int h=int(std::bit_floor(unsigned(r)));for(int\
    \ i=h;i<r;++i)q[i-1]=i+1;q[r-1]=h;r=h-1;}\n        q[0]=3;q[2]=1;q[1]=6;q[5]=2;\n\
    \        if(r==6){q[3]=5;q[4]=4;}\n        else{q[3]=5;q[4]=7;q[6]=4;}\n     \
    \   out.nonzero=std::move(q);\n    }\n    return out;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/graph/EulerTrailCover.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationExactReordering.hpp
  requiredBy:
  - tests/sequence_perm2_11.cpp
  - tests/sequence_perm2_11_samples.cpp
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationExactReordering.hpp
layout: document
title: "\u533A\u9593\u4EA4\u63DB\u30FB\u9806\u4F4D\u69CB\u6210\u30FB\u6307\u5B9A\u6574\
  \u5217\u30D7\u30ED\u30BB\u30B9"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationExactReordering.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(lex_min_permutation_with_fixed_lis(3,{1,2})==std::vector<int>({1,0,2}));
    assert(prefix_records_to_tail_sort_rounds({2,4,0,1,3})==3);
    auto c=equal_multisets_by_column_swaps({1,1},{2,2}); assert(c && c->size()==1);
    auto p=equal_sum_variable_length_binary_swap_plan({0,1,0,0},{0,0,1,0}); assert(p && p->size()==1);
}
~~~

<a id="recover-permutation-from-unordered-sorted-ending-segments"></a>

## 各右端の長さ2以上の区間の値集合から順列を復元

未知置換の各右端r=1,…,N−1に対し、rで終わる長さ2以上の区間の値集合が1つ与えられる。これらN−1集合の順序は不明。整合する置換を求める。

`permutation_from_unordered_ending_segments(n,segments)`：置換または nullopt。N≤400。

最初の値をN通り試す。正しい首値と接頭辞が確定したなら、次位置で終わる集合は未出値がちょうど1個であり、後の右端の集合には未出値が少なくとも2個ある。候補集合の未出数を値→集合の逆索引で更新し、その最左確定位置が次位置まで連続しているか検査する。全ての集合が終了すれば整合する。時間 $O(NL)$、空間 $O(N+L)$（Lは集合サイズ総和）。[CF1343 F](https://codeforces.com/problemset/problem/1343/F)。

<a id="column-swap-plan-to-equalize-two-multisets"></a>

## 対応位置swapで二列の多重集合を一致

同長整数列A,Bに対し、各添字でA[i],B[i]を高々1回交換できる。最終2列の多重集合が同じになる交換添字を求める。

`equal_multisets_by_column_swaps(a,b)`：交換添字列または nullopt。

値を頂点、各添字を端点A[i],B[i]の無向多重辺とする。左右で同じ頻度になることは入次数と出次数の一致と同値なので、全頂点次数が偶数であることが必要。偶数次数なら各連結成分のEuler閉路で辺を向き付ければ十分。辺向きが元と逆ならその添字を交換する。時間 $O(N\log N)$（値圧縮）、空間 $O(N)$。[CF2192 E](https://codeforces.com/problemset/problem/2192/E)。

<a id="lex-min-permutation-with-prescribed-lis"></a>

## 指定増加列を最長増加部分列に持つ辞書最小置換

Nおよび狭義増加する相異ラベル列Aが与えられる。Aが長さ最大の増加部分列となる置換のうち辞書順最小を求める。

`lex_min_permutation_with_fixed_lis(n,lis)`：辞書順最小置換。

まだ使っていない指定部分列の長さがK≥2のとき、それより小さい値を先に置くとK+1の増加部分列になるので、先頭に次の指定値xを置く。その後の未使用最小値がxより小さければ、それを続けて使っても最長長を増やさず、辞書順を改善できる。残る指定列で帰納し、長さ1になったら残り全値を降順にする。時間・空間 $O(N)$。[ARC125 C 原問題](https://atcoder.jp/contests/arc125/tasks/arc125_c)、[公式解説](https://atcoder.jp/contests/arc125/editorial/2541)。

<a id="prefix-records-to-tail-sort-rounds"></a>

## 接頭辞最大値を更新する要素を末尾に移す整列回数

置換Pから各回で左からの更新最大値を全て取り出し、相対順を保って末尾へ付ける。恒等置換になるまでの回数を求める。

`prefix_records_to_tail_sort_rounds(p)`：必要反復数。

最小値を無視しても残る全値の更新最大かどうかは変わらない。値i以上のみの整列にT_i回かかり、その1回前の先頭をf_iとする。値i+1以上が既整列ならiの元位置がi+1より後ろの場合だけ追加1回。そうでなければ元の円環順で(f_{i+1},i,i+1)がこの順に現れる場合は追加不要で、fを引き継ぐ。それ以外は追加1回・新しい先頭i+1。その3値の円環順が変わらない理由は、先頭以外の更新最大になった値は前の小さい更新最大値と連続し、再び先頭にはなれないことから、最終先頭fがそれ以外の位置では更新最大にならないため。各iの相対円環順だけを調べる。時間・空間 $O(N)$。[AGC014 F](https://atcoder.jp/contests/agc014/tasks/agc014_f)、[公式解説](https://img.atcoder.jp/agc014/editorial.pdf#page=10)。

<a id="equal-length-equal-sum-binary-block-swap-plan"></a>

## 同長同和二区間交換で二値列一致

同長二値列A,Bに対し、長さも1の個数も等しい重ならない二区間を交換する。高々N/2回でAをBにする手順を求める。

`equal_length_equal_sum_binary_swap_plan(a,b)`：半開区間(l,m,r,s)を並べた交換列または nullopt。

同長同和の交換では1の個数と1位置の総和（従って二値転倒数）が不変。少数側のビットを対象に、その各出現の元位置xと目標yを昇順で対応させる。右へ動かすべき最右出現i、左へ動かすべき最左出現jを選び、両必要移動距離の小さい方dだけ動かす。対応する2つの長さd+1の区間は対象ビットを各1個含み重ならないので、交換で両出現の移動を達成し少なくとも1つ確定する。位置総和が等しいので最後まで完了し、操作数≤少数ビット個数−1（不一致あり）。時間・空間 $O(N)$。[AGC074 B](https://atcoder.jp/contests/agc074/tasks/agc074_b)。

<a id="equal-sum-variable-length-binary-block-swap-plan"></a>

## 同和異長可二区間交換で二値列一致

同長二値列A,Bに対し、1の個数だけ等しい重ならない二区間（長さは自由）を交換する。AをBにする手順を求める。

`equal_sum_variable_length_binary_swap_plan(a,b)`：半開区間(l,m,r,s)の交換列または nullopt。異長交換を許す。

1個数が違えば不可。2個以上なら先頭0群を最初の1との区間として最後の1単体と交換し、先頭の1を確定させる。その後左の各1と直後の0群を最後の1単体と交換して0群を順に末尾へ送り、1群+0群を得られる。Bも同じ標準形にして逆操作を連結する。1個だけの場合、端にある1は他位置へ動かせないが、内側なら左右の0だけの長さ違い区間を1回交換して位置を調整できる。時間・空間 $O(N)$。[ARC203 B](https://atcoder.jp/contests/arc203/tasks/arc203_b)。

<a id="construct-permutation-by-early-stop-mergesort-call-count"></a>

## 整列済み区間停止merge sort呼出回数指定置換

長さNの置換に対し、区間が整列済みなら再帰をせず、それ以外なら中点で二分して両側を再帰整列するmerge sortを適用する。関数呼出総数がKになる置換を求める。

`permutation_with_early_stop_mergesort_calls(n,calls)`：置換または nullopt（不可能な呼出数）。

再帰木の各展開は子2個を増やすので呼出数は1〜2N−1の奇数。恒等列から始め、必要回数だけ区間中央の境界の2値を交換してその節の区間を未整列にする。この交換はそれぞれの子の内部の整列性を壊さず、後から子内だけを交換しても親の左右値集合間の逆転が残る。先行順で必要な節だけ展開する。時間・空間 $O(N)$。[CF873 D](https://codeforces.com/problemset/problem/873/D)。

<a id="lex-min-permutation-by-minimum-point-replacements"></a>

## 最少一点代入で辞書最小の標準置換

0,…,N−1の値を持つ重複可能な長さN列Aに対し、任意一点を任意未使用値へ置換して標準置換化する。変更回数最少かつ辞書順最小を求める。

`minimum_replacements_lex_min_permutation(a)`：最少置換回数と辞書順最小の置換。

欠損値の個数が必要最少回数。元の各存在値をちょうど1回残し、余る出現だけを欠損値に置き換える。左から処理して、既に残した値の再出現なら必ず欠損最小値へ、未残存で後にも同値があれば欠損最小が小さい場合のみ置換する。そうでなければその値を残す必要がある。各位置の辞書順最小な可行選択をしている。時間・空間 $O(N)$。[CF864 D](https://codeforces.com/problemset/problem/864/D)。

<a id="extract-repeated-prefix-record-increasing-piles"></a>

## 接頭辞最大値を更新する要素を毎回削除した全削除列

整数列Aを左から見て、その時点の未使用値のうち更新最大を出現順に取り去る。未使用がなくなるまで反復し、各反復で取り去った列を全て求める。

`extract_repeated_prefix_record_piles(a)`：反復順の狭義増加列の配列（同値は同じ反復で続けて取らない）。

元列を1回左から走査し、各値を「その時点で末尾値が現在値より小さい最初の群」へ割り当てる。これは最初に取り得る反復回であり、元の抽出過程と同じ。群の末尾値は群番号順で非増加になっているため、最初の条件を満たす群の二分探索ができる。時間 $O(N\log N)$、空間 $O(N)$。[CF847 B](https://codeforces.com/problemset/problem/847/B)。

<a id="kth-self-standard-cycle-flattened-permutation"></a>

## 最大値を先頭にしたサイクルの連結が自身になる辞書順 K 番目の順列

置換の各サイクルを最大値先頭に回転し、各サイクルを最大値の昇順に並べて連結すると元置換そのものとなる置換を考える。辞書順K番目の置換を求める。

`kth_self_cycle_flattened_permutation(n,k)`：置換または nullopt。Kは1始まりuint64順位。

最初のサイクルの長さmとするとその要素集合は0,…,m−1でなければならない。なぜなら元置換において、先頭m位置の値集合がそのサイクルなので、その逆像も同じ集合となるため。先頭値m−1の次の値は置換の位置m−1の値であり、平坦化と同一なら位置1の値でもある。置換の単射性よりm≤2。従って長さ1の固定点か長さ2の隣接交換ブロックを順に連結した列だけが可能。Fibonacci型の個数で分岐を辞書順unrankする。時間・空間 $O(N)$。[CF553 B](https://codeforces.com/problemset/problem/553/B)。

<a id="lex-minimum-swap-plan-for-exact-sort-distance"></a>

## 任意交換整列距離を指定値へ変える最少辞書手順

置換Pと目標Mが与えられる。無制限の任意二点交換による恒等置換への最小手数がMとなる別置換へ変換する。最少変換手数とその中で辞書順最小の交換列を求める。

`lex_min_swap_plan_for_exact_sort_distance(p,target)`：交換対の列。N≤10000。

恒等への距離はN−サイクル数。相異サイクルを交換すると距離+1、同一サイクル内を交換すると距離−1。本来の距離がdなら最低 $\lvert d-M\rvert$ 手必要で、必要向きの交換を選び続けて達成可能。各段階でその向きに変わる位置対の辞書順最小を選べば全最短手順の辞書最小。現在サイクルを毎回求める。時間 $O(N(1+\lvert d-M\rvert))$、空間 $O(N)$。[CF441 D](https://codeforces.com/problemset/problem/441/D)。

<a id="construct-permutation-with-given-gcd-aligned-count"></a>

## 位置と値のGCD>1の個数指定置換構成

1,…,N の置換で、位置iと値P_iの最大公約数が1より大きい位置がちょうどK個になる配置を求める。

`permutation_with_exact_gcd_aligned_count(n,k)`：置換（返却値0始まり）または nullopt。

位置1は必ず互いに素なのでK=Nは不可。それ以外は最初のN−K値を1つ左に単位循環し、残りK値を恒等のままにする。前部は連続整数対または値1で互いに素、後部は位置値が等しく2以上なので全てGCD>1。時間・空間 $O(N)$。[CF361 B](https://codeforces.com/problemset/problem/361/B)。

<a id="lex-min-permutation-from-gap-guarded-predecessor-counts"></a>

## 一定値差以上の先行数から辞書最小置換復元

各値xに対して、それより前に出現し値がx+K以上の要素数が指定される。満たす長さNの置換で辞書順最小を求める。

`lex_min_permutation_from_gap_predecessor_counts(counts,gap)`：辞書順最小置換または nullopt。K>0、N≤10000。

値を降順に1つずつ挿入する。既挿入のx+K以上の値の指定個数だけ左に来る最も左の挿入位置を選ぶ。新しいxは全既存値より小さく、最左が辞書順最小。この挿入写像は既存列の辞書順を保存する。なぜなら最初の相異位置より前は共通で、そこで目標先行数に達するかどうかも同じだから。誘導法で全体の辞書最小性を得る。時間 $O(N^2)$、空間 $O(N)$。[CF67 B](https://codeforces.com/problemset/problem/67/B)。

<a id="construct-and-constrained-derangements"></a>

## 各位置とのANDが零/非零になる攪乱置換

1,…,Nの固定点がない置換で、全位置iのビットAND i&P_iが0となる置換と、全位置で非0となる置換をそれぞれ構成する。

`construct_and_constrained_derangements(n)`：zero,nonzero の各 optional<置換>。値1始まり。

零版は奇数が全て偶数に写る必要がありN偶数が必要十分。最大の2冪境界に対応する全1マスクで、その補数対を含む最上位区間をまとめて交換して残りへ反復する。非零版はNが2冪なら最高ビットを共有する相手がいない。N≤5も不可（2,4など相手が一意な値の固定ペア制約）。N=6,7の具体構成から、最高ビットが同じ長さ2以上の上位区間を循環し残りの全1マスク領域へ帰着できる。時間・空間 $O(N)$。[CF909 F](https://codeforces.com/problemset/problem/909/F)。
