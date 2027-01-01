---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_01.cpp
    title: tests/sequence_perm2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_01_samples.cpp
    title: tests/sequence_perm2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderOptimization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderOptimization.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationOrderOptimization.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderOptimization.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderOptimization.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily::arrangement {\nstruct ConsecutiveValueSpan\
    \ {int width,first_value;Interval interval;};\n// Choose k consecutive labels,\
    \ minimize the span (max position-min position).\ninline std::optional<ConsecutiveValueSpan>\
    \ minimum_consecutive_value_span(const std::vector<int>& p,int k) {\n    detail::permutation(p);int\
    \ n=int(p.size());\n    if(k<=0||k>n) return std::nullopt;\n    std::vector<int>\
    \ pos(n);\n    for(int i=0;i<n;++i) pos[p[i]]=i;\n    std::deque<int> low,high;ConsecutiveValueSpan\
    \ best{n,-1,{0,0}};\n    for(int v=0;v<n;++v) {\n        while(!low.empty()&&low.front()<=v-k)\
    \ low.pop_front();\n        while(!high.empty()&&high.front()<=v-k) high.pop_front();\n\
    \        while(!low.empty()&&pos[low.back()]>pos[v]) low.pop_back();\n       \
    \ while(!high.empty()&&pos[high.back()]<pos[v]) high.pop_back();\n        low.push_back(v);high.push_back(v);\n\
    \        if(v+1>=k) {\n            int l=pos[low.front()],r=pos[high.front()],w=r-l;\n\
    \            if(w<best.width) best={w,v-k+1,{l,r+1}};\n        }\n    }\n    return\
    \ best;\n}\n\nstruct TwoLISOrder {int score;std::vector<int> column_order;};\n\
    // A,B permutations of [0,N); reorder both rows by one common column order.\n\
    inline TwoLISOrder maximum_common_column_lis_sum(const std::vector<int>& a,const\
    \ std::vector<int>& b) {\n    if(a.size()!=b.size()) throw std::invalid_argument(\"\
    row size\");\n    detail::permutation(a);detail::permutation(b);int n=int(a.size());\n\
    \    std::vector<int> pos(n),tails;\n    for(int i=0;i<n;++i)pos[a[i]]=i;\n  \
    \  for(int i:pos) {\n        auto it=std::lower_bound(tails.begin(),tails.end(),b[i]);\n\
    \        if(it==tails.end()) tails.push_back(b[i]); else *it=b[i];\n    }\n  \
    \  return {n+int(tails.size()),std::move(pos)};\n}\n\nstruct DivisibleSubsequencePlan\
    \ {std::vector<Swap> positions;};\n// Equal-length subsequences such that (Q[j]+1)\
    \ is a multiple of (P[i]+1).\ninline DivisibleSubsequencePlan longest_divisible_permutation_subsequence(\n\
    \        const std::vector<int>& p,const std::vector<int>& q) {\n    if(p.size()!=q.size())\
    \ throw std::invalid_argument(\"permutation lengths\");\n    detail::permutation(p);detail::permutation(q);int\
    \ n=int(p.size());\n    struct Node {int i,j;std::size_t previous;};\n    const\
    \ std::size_t none=std::size_t(-1);\n    std::vector<Node> nodes;std::vector<int>\
    \ tails;std::vector<std::size_t> tail_nodes;\n    std::vector<int> pos(n),current;\n\
    \    for(int j=0;j<n;++j)pos[q[j]]=j;\n    for(int i=0;i<n;++i) {\n        current.clear();int\
    \ a=p[i]+1;\n        for(int x=a;x<=n;x+=a) current.push_back(pos[x-1]);\n   \
    \     std::sort(current.rbegin(),current.rend());\n        for(int j:current)\
    \ {\n            auto it=std::lower_bound(tails.begin(),tails.end(),j);\n    \
    \        std::size_t len=std::size_t(it-tails.begin()),id=nodes.size();\n    \
    \        nodes.push_back({i,j,len?tail_nodes[len-1]:none});\n            if(it==tails.end()){tails.push_back(j);tail_nodes.push_back(id);}\n\
    \            else {*it=j;tail_nodes[len]=id;}\n        }\n    }\n    DivisibleSubsequencePlan\
    \ out;\n    if(!tail_nodes.empty()) {\n        for(std::size_t k=tail_nodes.back();k!=none;k=nodes[k].previous)\n\
    \            out.positions.emplace_back(nodes[k].i,nodes[k].j);\n        std::reverse(out.positions.begin(),out.positions.end());\n\
    \    }\n    return out;\n}\n\nstruct RankedReversalOutcome {std::vector<int> permutation;Interval\
    \ interval;};\n// Sort the results of all N(N+1)/2 nonempty reversed intervals,\
    \ including\n// N copies of the identity (length 1). rank is zero-based.\ninline\
    \ std::optional<RankedReversalOutcome> ranked_single_reversal(std::vector<int>\
    \ p,std::uint64_t rank) {\n    detail::permutation(p);int n=int(p.size());\n \
    \   auto total=std::uint64_t(n)*(n+1)/2;\n    if(rank>=total) return std::nullopt;\n\
    \    FenwickTree<int> suffix(n);std::vector<int> lower(n),pos(n);\n    std::uint64_t\
    \ low_total=0;\n    for(int i=n-1;i>=0;--i) {\n        pos[p[i]]=i;lower[i]=suffix.prefix_sum(p[i]);low_total+=lower[i];suffix.add(p[i],1);\n\
    \    }\n    if(rank>=low_total&&rank<low_total+std::uint64_t(n)) {\n        int\
    \ i=int(rank-low_total);return RankedReversalOutcome{std::move(p),{i,i+1}};\n\
    \    }\n    int l=-1,rank_inside=0;\n    if(rank<low_total) {\n        for(int\
    \ i=0;i<n;++i) {\n            if(rank<std::uint64_t(lower[i])){l=i;rank_inside=int(rank);break;}\n\
    \            rank-=std::uint64_t(lower[i]);\n        }\n    } else {\n       \
    \ rank-=low_total+std::uint64_t(n);\n        for(int i=n-1;i>=0;--i) {\n     \
    \       int higher=n-i-1-lower[i];\n            if(rank<std::uint64_t(higher)){l=i;rank_inside=lower[i]+int(rank);break;}\n\
    \            rank-=std::uint64_t(higher);\n        }\n    }\n    std::vector<int>\
    \ present(n);\n    for(int i=l+1;i<n;++i) present[p[i]]=1;\n    FenwickTree<int>\
    \ choices(std::move(present));\n    int value=int(choices.lower_bound(rank_inside+1)),r=pos[value];\n\
    \    std::reverse(p.begin()+l,p.begin()+r+1);\n    return RankedReversalOutcome{std::move(p),{l,r+1}};\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationOrderOptimization.hpp
  requiredBy:
  - tests/sequence_perm2_01.cpp
  - tests/sequence_perm2_01_samples.cpp
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationOrderOptimization.hpp
layout: document
title: "\u540C\u6642\u4E26\u3079\u66FF\u3048\u30FB\u533A\u9593\u53CD\u8EE2\u306E\u8F9E\
  \u66F8\u9806\u4F4D\u30FB\u90E8\u5206\u5217\u6700\u9069\u5316"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrderOptimization.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto z = minimum_consecutive_value_span({1,2,0,3},2);
    assert(z && z->width==1);
    auto r = ranked_single_reversal({0,2,1},4);
    assert(r && r->permutation==std::vector<int>({1,2,0}));
}
~~~

<a id="minimum-span-of-consecutive-permutation-labels"></a>

## 連続したK個の値を含む最短位置区間

置換 P と K に対し、連続した K 個の値を含む区間で最短のものを求める。

`minimum_consecutive_value_span(p,k)`：位置差幅、連続値の始点、半開位置区間。K が範囲外なら nullopt。

値の逆写像を $pos$ とする。連続する $K$ 値の位置を全て含む最短区間の端は $pos$ の窓内の最小・最大で決まる。単調デック2本で全窓の幅を最小化する。[ABC352 D](https://atcoder.jp/contests/abc352/tasks/abc352_d)。時間・空間 $O(N)$。

<a id="max-two-lis-common-column-order"></a>

## 二列を同時に並べ替えてLIS長和最大

2つの置換 A,B に対し、同一の列順に並べ替えたときのそれぞれの狭義LIS長の合計を最大化する。

`maximum_common_column_lis_sum(a,b)`：最大合計とそれを実現する元の列番号の順。

任意の列順で選んだ2本のLISの共通列は、A と B の両方で値が昇順である。その共通部分の最大長は A を昇順に並べたときの B のLIS長 $L$。2本の和は集合和の上界 $N$ を足した $N+L$ 以下。その A の昇順で等号を得る。[ARC149 B](https://atcoder.jp/contests/arc149/tasks/arc149_b)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="divisible-two-permutation-subsequence"></a>

## 倍数条件の二順列部分列の最長対応

2つの置換 P,Q に対し、双方から同長の部分列を選ぶ。各対応で Q[j]+1 が P[i]+1 の倍数となる最大長を求める。

`longest_divisible_permutation_subsequence(p,q)`：選んだ元位置ペア列（長さが最大長）。両添字は狭義増加。

P の各値 $x$ に対応できる Q 側位置を倍数列挙で得る。同じ P 位置の候補は Q 位置降順で連結すると、狭義LISは同グループから高々1個しか選べない。連結列のLISを親ポインタ付きで復元する。対応候補数 $M=\sum_{x=1}^{N}\lfloor N/x\rfloor=O(N\log N)$。時間 $O(N\log^2 N)$、空間 $O(N\log N)$。[ARC133 B](https://atcoder.jp/contests/arc133/tasks/arc133_b)。

<a id="ranked-single-reversal-result"></a>

## 区間反転1回の全結果中で辞書順K番目

置換の全非空区間をそれぞれ一回反転した N(N+1)/2 本を辞書順に並べたとき、0始まり rank 番目を求める。

`ranked_single_reversal(p,rank)`：順位の置換と対応する区間、範囲外なら nullopt。同じ結果も区間ごとに数える。

初めて変わる位置 $l$ は反転区間の左端、その新しい値は右端 $r$ の元値。元列より小さくなる結果は $l$ 昇順・新値昇順、大きくなる結果は $l$ 降順・新値昇順。間には長さ1の反転結果が $N$ 本ある。各 $l$ で右側の小値・大値の個数を Fenwick 木で数えて区間グループを特定し、同グループ内順位から右端を選ぶ。[ARC160 A](https://atcoder.jp/contests/arc160/tasks/arc160_a)。時間 $O(N\log N)$、空間 $O(N)$。
