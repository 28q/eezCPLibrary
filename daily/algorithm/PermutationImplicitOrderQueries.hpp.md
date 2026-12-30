---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_09.cpp
    title: tests/sequence_perm2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_09_samples.cpp
    title: tests/sequence_perm2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationImplicitOrderQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationImplicitOrderQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationImplicitOrderQueries.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationImplicitOrderQueries.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationImplicitOrderQueries.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\nnamespace eez::daily::arrangement {\n// Long permutation starting\
    \ from identity, advanced by an unsigned 64-bit lexicographic rank.\nclass LexPermutationAdvanceRangeSum\
    \ {\n    int n_,m_;std::uint64_t rank_=0;std::array<std::uint64_t,21> fac_{};std::vector<int>\
    \ tail_;\n    void rebuild(){\n        tail_.clear();std::vector<int> free(m_);std::iota(free.begin(),free.end(),n_-m_);\n\
    \        auto rank=rank_;for(int i=m_-1;i>=0;--i){auto d=rank/fac_[i];rank%=fac_[i];tail_.push_back(free[d]);free.erase(free.begin()+std::ptrdiff_t(d));}\n\
    \    }\n    static std::int64_t triangular(int n){return std::int64_t(n)*(n-1)/2;}\n\
    public:\n    explicit LexPermutationAdvanceRangeSum(int n):n_(n),m_(std::min(n,21)){\n\
    \        if(n<0||n>100000000)throw std::invalid_argument(\"long permutation size\"\
    );\n        fac_[0]=1;for(int i=1;i<=20;++i)fac_[i]=fac_[i-1]*i;rebuild();\n \
    \   }\n    std::uint64_t rank()const{return rank_;}\n    void advance(std::uint64_t\
    \ delta){\n        if(delta>std::numeric_limits<std::uint64_t>::max()-rank_||(n_<=20&&rank_+delta>=fac_[n_]))throw\
    \ std::out_of_range(\"lexicographic rank\");\n        rank_+=delta;rebuild();\n\
    \    }\n    int at(int i)const{if(i<0||i>=n_)throw std::out_of_range(\"permutation\
    \ position\");return i<n_-m_?i:tail_[i-(n_-m_)];}\n    std::int64_t sum(int l,int\
    \ r)const{\n        if(l<0||l>r||r>n_)throw std::out_of_range(\"permutation range\"\
    );\n        int end=std::min(r,n_-m_);std::int64_t s=l<end?triangular(end)-triangular(l):0;\n\
    \        for(int i=std::max(l,n_-m_);i<r;++i)s+=at(i);\n        return s;\n  \
    \  }\n};\nclass XorIndexRangeSum {\n    int n_,mask_=0;std::vector<std::int64_t>\
    \ tree_;\n    std::int64_t query(int node,int lo,int hi,int l,int r)const{\n \
    \       if(l<=lo&&hi<=r)return tree_[node];\n        if(r<=lo||hi<=l)return 0;\n\
    \        int mid=(lo+hi)/2,flip=bool(mask_&(mid-lo));\n        return query(2*node+flip,lo,mid,l,r)+query(2*node+(flip^1),mid,hi,l,r);\n\
    \    }\npublic:\n    explicit XorIndexRangeSum(const std::vector<int>& a):n_(detail::size(a.size())){\n\
    \        if(n_<=0||!std::has_single_bit(unsigned(n_))||n_>(1<<26))throw std::invalid_argument(\"\
    XOR range size\");\n        tree_.resize(2*n_);std::copy(a.begin(),a.end(),tree_.begin()+n_);\n\
    \        for(int i=n_-1;i;--i)tree_[i]=tree_[2*i]+tree_[2*i+1];\n    }\n    void\
    \ reverse_blocks(int bits){if(bits<0||bits>std::countr_zero(unsigned(n_)))throw\
    \ std::out_of_range(\"reverse bits\");mask_^=(1<<bits)-1;}\n    void swap_halves(int\
    \ bit){if(bit<0||bit>=std::countr_zero(unsigned(n_)))throw std::out_of_range(\"\
    swap bit\");mask_^=1<<bit;}\n    int mask()const{return mask_;}\n    void set(int\
    \ i,int x){if(i<0||i>=n_)throw std::out_of_range(\"XOR range index\");i=(i^mask_)+n_;tree_[i]=x;for(i/=2;i;i/=2)tree_[i]=tree_[i*2]+tree_[i*2+1];}\n\
    \    std::int64_t sum(int l,int r)const{if(l<0||l>r||r>n_)throw std::out_of_range(\"\
    XOR sum range\");return l==r?0:query(1,0,n_,l,r);}\n};\ninline std::vector<int>\
    \ maximum_prefix_difference_weighted_inversion_permutation(const std::vector<int>&\
    \ weights) {\n    int n=detail::size(weights.size());std::vector<std::int64_t>\
    \ s(n);std::vector<int> pos(n),p(n);\n    for(int i=1;i<n;++i)s[i]=s[i-1]+weights[i-1];\n\
    \    std::iota(pos.begin(),pos.end(),0);\n    std::sort(pos.begin(),pos.end(),[&](int\
    \ i,int j){return s[i]!=s[j]?s[i]>s[j]:i<j;});\n    for(int i=0;i<n;++i)p[pos[i]]=i;\n\
    \    return p;\n}\ninline std::vector<int> even_window_balanced_permutation(int\
    \ n,int k){\n    if(n<1||k<2||k>n||k%2)throw std::invalid_argument(\"even window\
    \ size\");\n    detail::size(n);std::vector<int> p(n);int next=0;\n    for(int\
    \ r=0;r<k;++r){int m=(n-1-r)/k+1;for(int i=0;i<m;++i)p[r+i*k]=next+(r%2?m-1-i:i);next+=m;}\n\
    \    return p;\n}\ninline std::vector<int> arrange_nondecreasing_neighbor_gaps(std::vector<int>\
    \ a){\n    int n=detail::size(a.size());if(n<=1)return a;\n    std::sort(a.begin(),a.end());std::vector<int>\
    \ b;b.reserve(n);int l=(n-1)/2,r=l+1;b.push_back(a[l--]);\n    while(l>=0||r<n){if(r<n)b.push_back(a[r++]);if(l>=0)b.push_back(a[l--]);}return\
    \ b;\n}\n// 1-based rank and label, for 1..n sorted by v_2 then magnitude.\ninline\
    \ std::uint64_t kth_label_by_two_adic_order(std::uint64_t n,std::uint64_t k){\n\
    \    if(!k||k>n)throw std::out_of_range(\"two-adic order rank\");\n    std::uint64_t\
    \ f=1;\n    for(;;){auto odds=n/2+n%2;if(k<=odds)return f*(2*(k-1)+1);k-=odds;n/=2;f*=2;}\n\
    }\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationImplicitOrderQueries.hpp
  requiredBy:
  - tests/sequence_perm2_09.cpp
  - tests/sequence_perm2_09_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationImplicitOrderQueries.hpp
layout: document
title: "\u6697\u9ED9\u8F9E\u66F8\u9806\u30FB\u6DFB\u5B57XOR\u66F4\u65B0\u30FB\u96A3\
  \u63A5\u5DEE\u69CB\u6210"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationImplicitOrderQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    LexPermutationAdvanceRangeSum q(4);
    q.advance(3);
    assert(q.sum(0,2)==2);
    XorIndexRangeSum x({7,4,9,9});
    x.set(1,8); x.swap_halves(1);
    assert(x.sum(1,4)==24);
    assert(kth_label_by_two_adic_order(7,5)==2);
}
~~~

<a id="lexicographic-permutation-advance-range-sum"></a>

## 辞書順を進める長大置換の区間和

長さNの恒等置換から始め、辞書順でdelta番後へ進む更新と、現在置換の区間和照会を行う。累積順位は64bit非負整数に収まるものとする。

`LexPermutationAdvanceRangeSum(n); advance(delta); sum(l,r); at(i)`：rank(), advance(delta), at(i), sum(l,r)。存在しない順位への更新は例外。N≤10^8。

21! は64bit非負整数の最大値より大きいので、どの指定順位でも先頭N−21項は恒等。残りを階乗進法で復元する。更新 $O(B^2)$、区間和 $O(B)$、1点照会 $O(1)$、空間 $O(B)$、$B=\min(N,21)$。0始まりの値の和を返し、1始まりが必要なら区間長を加える。[CF1443 E](https://codeforces.com/problemset/problem/1443/E)。

<a id="xor-index-point-update-range-sum"></a>

## 添字XOR並べ替えと点更新のオンライン区間和

長さ2^Bの整数列に対し、下位kビットを全反転するブロック反転、指定1ビット反転の半ブロック交換、現在の論理位置での点代入を行う。論理順の区間和を求める。

`XorIndexRangeSum(a); reverse_blocks(k); swap_halves(k); set(i,x); sum(l,r)`：reverse_blocks(k), swap_halves(k), set(i,x), sum(l,r)。B≤26、値はint。

現在の置換は元添字とmaskのXORだけで表せる。二分区間木は元順で集計を持ち、論理順での下降時には対応ビットが1なら左右の子を交換して辿る。点代入はi xor maskの葉を更新する。構築・空間 $O(N)$、並べ替え $O(1)$、点変更と区間和 $O(\log N)$。[CF1401 F](https://codeforces.com/problemset/problem/1401/F)。

<a id="maximum-prefix-difference-weighted-inversions"></a>

## 区間和重み付き転倒総和最大の順列

整数列 A が与えられる。長さNの置換 P の転倒対(i,j)に $\sum_{k=i}^{j-1}A_k$ の重みを付け、全転倒の重み総和を最大にする P を求める。

`maximum_prefix_difference_weighted_inversion_permutation(weights)`：最適置換。Aの末尾要素はどの対にも寄与しない。

接頭辞和Sにより(i,j)の重みは $S_j-S_i$。この重みが正の対を全て転倒にし、負の対を全て非転倒にできれば各対の個別上界を達成する。Sの降順で相対順位を割り当てればその通りになり、同値は任意順。時間 $O(N\log N)$、空間 $O(N)$。[CF2222 D](https://codeforces.com/problemset/problem/2222/D)。

<a id="construct-even-window-balanced-permutation"></a>

## 偶数幅の全区間和が均衡する置換構成

N と偶数K（2≤K≤N）が与えられる。幅Kの全連続区間の和が最大でも1しか違わない置換を構成する。

`even_window_balanced_permutation(n,k)`：条件を満たす置換。

添字をKで割った余りごとに連続する値域を割り当て、各クラスは交互に昇順・降順とする。幅Kの窓を1つ進める差は同じ余りの隣接2値の差で、+1と−1が交互に現れる。Kが偶数なので余りの周期境界でも交互性が保たれる。時間・空間 $O(N)$。[CF1927 E](https://codeforces.com/problemset/problem/1927/E)。

<a id="arrange-by-nondecreasing-neighbor-absolute-differences"></a>

## 隣接絶対差を非減少にする並べ替え

整数多重列 A を任意に並べ替え、隣接2項の絶対差の列が非減少になる配置を求める。

`arrange_nondecreasing_neighbor_gaps(a)`：元と同じ多重集合を持つ1つの配置。

値をソートし、中央から左右交互に外側へ進む。各段階で既に取り出した連続範囲の端から反対側さらに1つ外に移動するので、隣接絶対差は包含される値範囲の長さとして減らない。時間 $O(N\log N)$、空間 $O(N)$。[CF1339 B](https://codeforces.com/problemset/problem/1339/B)。

<a id="kth-permutation-label-in-two-adic-order"></a>

## 2進付値と値で昇順ソートした整数の K 番目

1,…,Nを2で割り切れる回数の昇順、同じ場合は値の昇順に並べる。K番目の値を求める。

`kth_label_by_two_adic_order(n,k)`：1始まり順位・1始まり値。N,Kはuint64。

最初のグループは奇数で $\lceil N/2\rceil$ 個。Kがこれを超えるなら、その個数を引き、残る値を全て2で割ると同じ問題になる。該当グループまで反復し、倍率を戻す。時間 $O(\log N)$、空間 $O(1)$。[CF1926 E](https://codeforces.com/problemset/problem/1926/E)。
