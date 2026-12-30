---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedProcessQueries.hpp
    title: "\u9806\u5217\u306E\u64CD\u4F5C\u9006\u50CF\u6570\u30FB\u533A\u9593\u4E26\
      \u3079\u66FF\u3048\u30FB\u6BD4\u8F03\u4EA4\u63DB\u6570\u3048\u4E0A\u3052"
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
    path: tests/sequence_perm2_06.cpp
    title: tests/sequence_perm2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_06_samples.cpp
    title: tests/sequence_perm2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedConstructs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedConstructs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationConstrainedConstructs.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstrainedConstructs.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstrainedConstructs.hpp\n\
    #pragma once\n#include \"PermutationAdvancedProcessQueries.hpp\"\n#include <functional>\n\
    #include <string>\n\nnamespace eez::daily::arrangement {\n// No contiguous block\
    \ may consist of exactly the smallest k labels, for each forbidden k.\ninline\
    \ std::optional<std::vector<int>> least_permutation_avoiding_contiguous_low_sets(int\
    \ n,const std::vector<int>& forbidden){\n    if(n<0||n>100000000)throw std::invalid_argument(\"\
    forbidden set permutation size\");\n    std::vector<unsigned char> bad(n+1);for(int\
    \ k:forbidden){if(k<=0||k>n)throw std::invalid_argument(\"forbidden low set size\"\
    );bad[k]=1;}\n    if(!n)return std::vector<int>{};\n    if(bad[1]||bad[n])return\
    \ std::nullopt;\n    std::vector<int> p(n);std::iota(p.begin(),p.end(),0);\n \
    \   for(int k=2;k<n;++k)if(bad[k])std::swap(p[k-1],p[k]);\n    return p;\n}\n\n\
    struct RepeatedAddSwap {int left;std::uint64_t repeat;};\nstruct OneSidedAddSwapSortResult\
    \ {std::uint64_t count;std::vector<RepeatedAddSwap> runs;};\n// (A[i],A[i+1])->(A[i+1]+K,A[i]).\
    \ Construct nondecreasing result.\n// Compressed runs; not a minimum count for\
    \ N>=3.\ninline std::optional<OneSidedAddSwapSortResult> one_sided_add_neighbor_sort(const\
    \ std::vector<int>& a,int k){\n    using U=std::uint64_t;using I=std::int64_t;\n\
    \    if(k<=0)throw std::invalid_argument(\"positive swap addition\");\n    int\
    \ n=detail::size(a.size());OneSidedAddSwapSortResult out{0,{}};\n    if(std::is_sorted(a.begin(),a.end()))return\
    \ out;\n    if(n==2){if(I(a[1])+k>a[0])return std::nullopt;return OneSidedAddSwapSortResult{1,{{0,1}}};}\n\
    \    U range=U(I(*std::max_element(a.begin(),a.end()))-*std::min_element(a.begin(),a.end())),m=(range+k-1)/k+1;\n\
    \    for(int i=1;i<n;++i){U repeat=2*U(i)*m+1;if(repeat>std::numeric_limits<U>::max()-out.count)throw\
    \ std::overflow_error(\"add swap plan count\");out.count+=repeat;out.runs.push_back({i-1,repeat});}\n\
    \    return out;\n}\n\nstruct ColorUnlockSortResult {std::uint64_t cost;std::vector<int>\
    \ recolored;};\n// Different-color adjacent swaps are free; paying the original\
    \ color value to\n// recolor an item to a label in [1,N] allows sorting with minimum\
    \ cost.\ninline ColorUnlockSortResult minimum_recolor_cost_for_adjacent_sort(const\
    \ std::vector<int>& p,const std::vector<int>& color){\n    detail::permutation(p);int\
    \ n=int(p.size());if(int(color.size())!=n)throw std::invalid_argument(\"color\
    \ length\");\n    std::vector<std::vector<int>> groups(n+1);for(int i=0;i<n;++i){int\
    \ c=color[i];if(c<1||c>n)throw std::invalid_argument(\"color label\");groups[c].push_back(i);}\n\
    \    std::vector<unsigned char> keep(n);std::vector<int> available,prev(n,-1);\n\
    \    ColorUnlockSortResult out{0,color};\n    for(int c=1;c<=n;++c)if(groups[c].empty())available.push_back(c);else{\n\
    \        std::vector<int> tails;\n        for(int i:groups[c]){\n            auto\
    \ it=std::lower_bound(tails.begin(),tails.end(),i,[&](int x,int y){return p[x]<p[y];});\n\
    \            if(it!=tails.begin())prev[i]=*std::prev(it);\n            if(it==tails.end())tails.push_back(i);else\
    \ *it=i;\n        }\n        for(int i=tails.back();i>=0;i=prev[i])keep[i]=1;\n\
    \    }\n    for(int i=0;i<n;++i)if(!keep[i]){out.cost+=color[i];out.recolored[i]=available.back();available.pop_back();}\n\
    \    return out;\n}\n\nstruct PreviousSmallerPermutationResult {std::uint32_t\
    \ count;std::vector<int> permutation;};\n// Previous strictly smaller index for\
    \ each entry; -1 if none.\ninline std::optional<PreviousSmallerPermutationResult>\
    \ count_permutations_from_previous_smaller(const std::vector<int>& previous){\n\
    \    using namespace weighted_count_detail;\n    int n=detail::size(previous.size());if(n>=int(prime))throw\
    \ std::length_error(\"previous smaller modulus\");\n    if(!n)return PreviousSmallerPermutationResult{1,{}};\n\
    \    std::vector<int> st,left(n,-1),right(n,-1);\n    for(int i=0;i<n;++i){\n\
    \        int x=previous[i],last=-1;if(x>=i||x< -1)throw std::invalid_argument(\"\
    previous smaller index\");\n        while(!st.empty()&&st.back()!=x){last=st.back();st.pop_back();}\n\
    \        if(x!=-1&&st.empty())return std::nullopt;\n        if(x!=-1)right[x]=i;\n\
    \        left[i]=last;st.push_back(i);\n    }\n    PreviousSmallerPermutationResult\
    \ out{1,std::vector<int>(n)};\n    std::vector<int> order{st.front()},size(n,1);for(std::size_t\
    \ i=0;i<order.size();++i){int v=order[i];if(left[v]>=0)order.push_back(left[v]);if(right[v]>=0)order.push_back(right[v]);}\n\
    \    if(int(order.size())!=n)throw std::logic_error(\"Cartesian tree disconnected\"\
    );\n    std::vector<M> inverse(n+1,1);for(int i=2;i<=n;++i)inverse[i]=sub(0,mul(prime/i,inverse[prime%i]));\n\
    \    for(int i=n-1;i>=0;--i){int v=order[i];if(left[v]>=0)size[v]+=size[left[v]];if(right[v]>=0)size[v]+=size[right[v]];out.count=mul(out.count,mul(i+1,inverse[size[v]]));out.permutation[v]=i;}\n\
    \    return out;\n}\n\n// Permit swapping two positions that are each a current\
    \ prefix minimum or maximum.\ninline std::optional<std::vector<Swap>> prefix_extrema_swap_sort(std::vector<int>\
    \ p,int limit=300){\n    detail::permutation(p);int n=int(p.size());if(n>limit||n>1000)throw\
    \ std::length_error(\"record swap construction limit\");\n    for(int i=0;i<n;++i)if(i>std::max(p[i],n-1-p[i]))return\
    \ std::nullopt;\n    struct Move{int i,j;bool minimum;};\n    auto solve=[&](auto&&\
    \ self,int l,int r)->std::vector<Move>{\n        if(r-l<2)return {};\n       \
    \ std::vector<Move> out;\n        auto exchange=[&](int i,int j,bool min){std::swap(p[i],p[j]);out.push_back({i,j,min});};\n\
    \        if(r-l==2){if(p[l]>p[r-1])exchange(l,r-1,true);return out;}\n       \
    \ bool min=p[r-1]==r-1;\n        std::vector<int> record{l};for(int i=l+1;i<r-1;++i)if(min?p[i]<p[record.back()]:p[i]>p[record.back()])record.push_back(i);\n\
    \        for(int i=int(record.size())-1;i>0;--i)exchange(record[i-1],record[i],min);\n\
    \        auto middle=self(self,l+1,r-1);\n        for(auto move:middle){\n   \
    \         if((p[l]==r-1)!=move.minimum)exchange(l,r-1,p[l]==r-1);\n          \
    \  out.push_back(move);\n        }\n        if(p[l]==r-1)exchange(l,r-1,true);\n\
    \        return out;\n    };\n    auto steps=solve(solve,0,n);std::vector<Swap>\
    \ out;out.reserve(steps.size());\n    for(auto [i,j,min]:steps){(void)min;out.emplace_back(i,j);}return\
    \ out;\n}\n\n// Restore a balanced-label word from the lexicographically least\
    \ and greatest\n// index permutations whose reading is a balanced bracket sequence.\n\
    inline std::optional<std::string> brackets_from_extreme_reading_orders(const std::vector<int>&\
    \ least,const std::vector<int>& greatest){\n    detail::permutation(least);detail::permutation(greatest);int\
    \ n=int(least.size());\n    if(n!=int(greatest.size())||n%2)throw std::invalid_argument(\"\
    bracket order shape\");\n    std::string s(n,'?');auto force=[&](int i,char c){if(s[i]!='?'&&s[i]!=c)return\
    \ false;s[i]=c;return true;};\n    for(int i=0;i<n;i+=2){\n        if(least[i]>least[i+1]&&(!force(least[i],'(')||!force(least[i+1],')')))return\
    \ std::nullopt;\n        if(greatest[i]<greatest[i+1]&&(!force(greatest[i],'(')||!force(greatest[i+1],')')))return\
    \ std::nullopt;\n    }\n    if(std::count(s.begin(),s.end(),'(')!=n/2||std::count(s.begin(),s.end(),')')!=n/2)return\
    \ std::nullopt;\n    auto verify=[&](const std::vector<int>& order,bool ascending){\n\
    \        std::vector<int> open,close;for(int i=0;i<n;++i)(s[i]=='('?open:close).push_back(i);\n\
    \        if(ascending){std::reverse(open.begin(),open.end());std::reverse(close.begin(),close.end());}\n\
    \        int balance=0;for(int predicted:order){\n            bool take_open=!open.empty()&&(!balance||close.empty()||(ascending?open.back()<close.back():open.back()>close.back()));\n\
    \            if(take_open){if(open.back()!=predicted)return false;open.pop_back();++balance;}\n\
    \            else {if(close.empty()||close.back()!=predicted)return false;close.pop_back();--balance;}\n\
    \        }\n        return balance==0;\n    };\n    return verify(least,true)&&verify(greatest,false)?std::optional<std::string>(s):std::nullopt;\n\
    }\n\nstruct ModularIncrementPermutationResult {std::uint64_t rounds;std::vector<std::uint64_t>\
    \ increments;};\n// Each round choose exactly m distinct positions and increment\
    \ mod N.\n// Target: all residues appear once. Return exact rounds and per-position\
    \ totals.\ninline std::optional<ModularIncrementPermutationResult> minimum_modular_increments_to_permutation(const\
    \ std::vector<int>& a,int m){\n    using I=std::int64_t;using U=std::uint64_t;\n\
    \    int n=detail::size(a.size());if(m<=0||m>=n||n>1000000)throw std::invalid_argument(\"\
    modular increment cardinality/size\");\n    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});\n\
    \    I sum=0,lo=0,hi=0;for(int i=0;i<n;++i){if(a[order[i]]<0||a[order[i]]>=n)throw\
    \ std::invalid_argument(\"residue range\");\n        I d=I(i)-a[order[i]];sum+=d;lo=std::min(lo,d);hi=std::max(hi,d);}\n\
    \    I bound=-lo,numerator=I(m)*hi-sum,den=n-m;\n    if(numerator>0)bound=std::max(bound,(numerator+den-1)/den);\n\
    \    I g=std::gcd(n,m);if(sum%g)return std::nullopt;\n    I mod=m/g,r=n/g,s=mod,x=1,y=0;\n\
    \    while(s){I q=r/s;r%=s;std::swap(r,s);x-=q*y;std::swap(x,y);}\n    I residue=((-sum/g)%mod*(x%mod))%mod;if(residue<0)residue+=mod;\n\
    \    I start=bound+(residue-bound%mod+mod)%mod;\n    ModularIncrementPermutationResult\
    \ out{U((sum+I(n)*start)/m),std::vector<U>(n)};\n    for(int i=0;i<n;++i)out.increments[order[i]]=U(start+i-a[order[i]]);\n\
    \    return out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationConstrainedConstructs.hpp
  requiredBy:
  - tests/sequence_perm2_06.cpp
  - tests/sequence_perm2_06_samples.cpp
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationConstrainedConstructs.hpp
layout: document
title: "\u6307\u5B9A\u6761\u4EF6\u304B\u3089\u306E\u7F6E\u63DB\u69CB\u6210\u30FB\u5C40\
  \u6240\u4EA4\u63DB\u8A08\u753B"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstrainedConstructs.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p=least_permutation_avoiding_contiguous_low_sets(3,{2});
    assert(p && *p==std::vector<int>({0,2,1}));
    auto s=one_sided_add_neighbor_sort({3,1},1);
    assert(s && s->count==1);
    assert(count_permutations_from_previous_smaller({-1,0})->count==1);
}
~~~

<a id="avoid-contiguous-smallest-label-sets"></a>

## 指定の小さい値集合が連続しない辞書順最小置換

N と禁止サイズの集合 K が与えられる。各 k∈K について最小 k 値のすべてが連続区間に収まることを禁止し、辞書順最小の置換を求める。

`least_permutation_avoiding_contiguous_low_sets(n,forbidden)`：辞書順最小置換、または nullopt。

サイズ1またはNは禁止できない。他の場合は最小値を先頭に置けるので、禁止される連続区間は必ず接頭辞になる。位置 $i$ までの値の集合が最小 $i$ 個で完結しないように、使用可能な最小値か、その次の値を貪欲に選ぶ。実装では整列列の各禁止境界で左から隣接交換する。時間・空間 $O(N+M)$（禁止数 $M$）。[ARC178 A](https://atcoder.jp/contests/arc178/tasks/arc178_a)。

<a id="sort-by-one-sided-additive-neighbor-swaps"></a>

## 右値へ定数加算して左に移す隣接交換整列

整数列 A と正整数 K が与えられる。隣接2値 (x,y) を (y+K,x) に変える操作で非減少列にできるか判定する。

`one_sided_add_neighbor_sort(a,k)`：可否と圧縮交換手順（同位置の連続回数、総回数）。N≥3 の手数は最小とは限らない。

2項の場合は2操作で両値に同じ K を加えるだけなので0回と1回を確認する。3項以上なら値域差をKで割った切り上げ+1を $M$ とし、左から第 $i$ 境界で $2iM+1$ 回操作すれば、左から順に元の右隣を十分増やして確定し、元先頭は最後へ運ばれて最大になる。圧縮計画は時間・空間 $O(N)$、展開は手数に比例。総回数の64ビット超過は overflow_error。[ARC187 A](https://atcoder.jp/contests/arc187/tasks/arc187_a)。

<a id="recolor-to-allow-different-color-adjacent-sort"></a>

## 異色隣接交換で整列可能にする最小再着色費用

置換 P と各位置の色 C（1,…,N）が与えられる。異なる色の隣接項だけを交換して整列できるように、一部の色を変更する。元の色の値を費用として総費用を最小化する。

`minimum_recolor_cost_for_adjacent_sort(p,color)`：最小費用と各項の新色。

残す同色項の相対順序は交換できないため、各色で元の値の増加部分列を残す必要がある。同色内の着色費用は等しいのでLISを残せば最適。変更する項には使用されていない色を1個ずつ割り当てる（色の種類数Nなので十分）。時間 $O(N\log N)$、空間 $O(N)$。[ARC206 B](https://atcoder.jp/contests/arc206/tasks/arc206_b)。

<a id="count-permutations-from-previous-smaller-positions"></a>

## すべての直前小要素位置から置換を数える

各位置 i について、その左側で値が P[i] より小さい最大の添字 prev[i] を指定する（存在しない場合−1）。この条件を満たす置換の個数を求める。

`count_permutations_from_previous_smaller(previous)`：可否、個数 mod 998244353、具体例。

最小Cartesian木を単調スタックで構成する。新しい位置 i を挿入する際、指定の直前小位置までスタックをpopし、その位置の右子をi、最後にpopされた頂点をiの左子にする。指定がスタック上に無ければ不可能。構成木の親値<子値のラベル付けは必要十分であり、部分木サイズ $s_v$ によるフック長公式 $N!/\prod_v s_v$ で個数、根からの順番で一例を作る。時間・空間 $O(N)$。[ARC186 B](https://atcoder.jp/contests/arc186/tasks/arc186_b)。

<a id="sort-via-prefix-extrema-swaps"></a>

## 接頭辞記録最大/最小だけを交換して整列

置換 P で自身までの接頭辞の最大値または最小値となっている2位置だけを任意交換できる。昇順にできるか判定し手順を求める。

`prefix_extrema_swap_sort(p,limit=300)`：可否と高々 N(N−1)/2 回の交換列。既定 N≤300、最大1000。

0始まり位置 i で $i>\max(P_i,N-1-P_i)$ ならその値は記録値になれず永久に動けないため不可。条件を満たす場合、末尾が最小か最大なので反対端の極値を対応する記録列に沿って先頭へ運ぶ。両極値を両端に置き中央 $N-2$ 項を再帰的に処理し、各記録最小（最大）交換前に両端を必要なら反転して中央を全体の記録にする。操作数 $O(N^2)$、実装は各深さで手順を写すため時間 $O(N^3)$、空間 $O(N^2)$。[AGC080 C](https://atcoder.jp/contests/agc080/tasks/agc080_c)。

<a id="recover-brackets-from-extreme-balanced-reading-orders"></a>

## 正しい括弧列を読む辞書順両端順列から原括弧列復元

偶数長の2置換 P,Q が与えられる。未知括弧列 S を添字の順に読むと正しい括弧列となる置換のうち、P が辞書式最小、Q が辞書式最大となるような S を求める。

`brackets_from_extreme_reading_orders(least,greatest)`：条件を満たす括弧列、または nullopt。

P の奇偶位置の対で前の添字が大きければ、その順を選ぶには開き括弧・閉じ括弧が強制される。Q の対で前が小さい場合も同様。解が存在すれば全括弧がこの2種の強制条件で確定する。候補の開・閉の添字列を保持し、残高0では開きのみ、それ以外は選べる小さい（大きい）添字を貪欲に読むことで両極端の置換が一致するか最終検査する。時間・空間 $O(N)$。[ARC141 C](https://atcoder.jp/contests/arc141/tasks/arc141_c)。

<a id="minimum-fixed-cardinality-modular-increments-to-permutation"></a>

## 指定個数ずつ剰余加算して置換化する最小回数

長さ N の剰余列 A に対し、毎回ちょうど M 個の相異なる位置を選んで1 mod Nを加える。全剰余が相異なる置換になる最小回数を求める。

`minimum_modular_increments_to_permutation(a,m)`：最小ラウンド数と各元位置の加算総回数、または nullopt。N≤1000000、1≤M<N。

整数として巻き戻さずに加算すると、最適解の一つはソート後 $B_i=x+i$（全剰余が相異なる連続整数列）にできる。$d_i=i-A_i$、$S=\sum_i d_i$ とすると非負増分・ラウンド内最大増分の制約は $x\ge-\min d_i$、$(N-M)x\ge M\max d_i-S$。総増分がMの倍数となる合同 $Nx\equiv-S\pmod M$ を満たす最小のxを取る。各項の増分はラウンド数以下なので毎回M位置の割当が存在する。時間 $O(N\log N)$、空間 $O(N)$。[ARC169 D](https://atcoder.jp/contests/arc169/tasks/arc169_d)。
