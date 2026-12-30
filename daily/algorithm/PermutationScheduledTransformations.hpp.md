---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_02.cpp
    title: tests/sequence_perm2_02.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_02_samples.cpp
    title: tests/sequence_perm2_02_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationScheduledTransformations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationScheduledTransformations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationScheduledTransformations.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationScheduledTransformations.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationScheduledTransformations.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"InversionCount.hpp\"\
    \n#include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <iterator>\n#include <optional>\n#include\
    \ <vector>\n\nnamespace eez::daily::arrangement {\n// Query a token's final position\
    \ if the half-open interval [l,r) of a fixed\n// arbitrary-transposition schedule\
    \ is omitted. Tokens start at their labels.\nclass OmittedSwapIntervalIndex {\n\
    \    using Event=std::pair<int,int>;\n    int n_,q_;\n    std::vector<std::vector<Event>>\
    \ prefix_,suffix_;\npublic:\n    OmittedSwapIntervalIndex(int n,const std::vector<Swap>&\
    \ swaps)\n        : n_(n),q_(detail::size(swaps.size())) {\n        if(n<0||n>100000000)\
    \ throw std::length_error(\"swap index N\");\n        prefix_.resize(n);suffix_.resize(n);std::vector<int>\
    \ state(n);std::iota(state.begin(),state.end(),0);\n        for(int i=0;i<n;++i){prefix_[i].emplace_back(0,i);suffix_[i].emplace_back(q_,i);}\n\
    \        for(int t=0;t<q_;++t) {\n            auto [i,j]=swaps[t];if(i<0||j<0||i>=n||j>=n)throw\
    \ std::out_of_range(\"scheduled swap index\");\n            if(i==j)continue;\n\
    \            std::swap(state[i],state[j]);prefix_[state[i]].emplace_back(t+1,i);prefix_[state[j]].emplace_back(t+1,j);\n\
    \        }\n        std::iota(state.begin(),state.end(),0);\n        for(int t=q_-1;t>=0;--t)\
    \ {\n            auto [i,j]=swaps[t];if(i==j)continue;\n            std::swap(state[i],state[j]);suffix_[i].emplace_back(t,state[i]);suffix_[j].emplace_back(t,state[j]);\n\
    \        }\n        for(auto& v:suffix_)std::reverse(v.begin(),v.end());\n   \
    \ }\n    int position(int token,int l,int r) const {\n        if(token<0||token>=n_||l<0||l>r||r>q_)throw\
    \ std::out_of_range(\"omission query\");\n        const auto& pre=prefix_[token];\n\
    \        auto i=std::upper_bound(pre.begin(),pre.end(),Event{l,n_});\n       \
    \ int at=std::prev(i)->second;\n        const auto& suf=suffix_[at];\n       \
    \ auto j=std::lower_bound(suf.begin(),suf.end(),Event{r,-1});\n        return\
    \ j->second;\n    }\n};\n\n// For each stride k=1..N, repeated free cyclic left\
    \ rotations by k.\n// Return the minimum inversion count for stride k at result[k-1].\n\
    inline std::vector<std::uint64_t> minimum_rotation_inversions_all_strides(const\
    \ std::vector<int>& a) {\n    int n=detail::size(a.size());if(!n)return {};\n\
    \    auto sorted=a;std::sort(sorted.begin(),sorted.end());\n    std::vector<std::uint64_t>\
    \ cost(n),by_divisor(n+1),out(n);\n    std::int64_t inv=static_cast<std::int64_t>(eez::daily::inversion_count(a));\n\
    \    for(int i=0;i<n;++i) {\n        cost[i]=std::uint64_t(inv);\n        int\
    \ smaller=int(std::lower_bound(sorted.begin(),sorted.end(),a[i])-sorted.begin());\n\
    \        int greater=int(sorted.end()-std::upper_bound(sorted.begin(),sorted.end(),a[i]));\n\
    \        inv+=greater-smaller;\n    }\n    for(int d=1;d<=n;++d) if(n%d==0) {\n\
    \        auto best=cost[0];for(int s=d;s<n;s+=d)best=std::min(best,cost[s]);by_divisor[d]=best;\n\
    \    }\n    for(int k=1;k<=n;++k)out[k-1]=by_divisor[std::gcd(n,k)];\n    return\
    \ out;\n}\n\nstruct CyclicMatchMaximum {int matches,left_shift;};\ninline CyclicMatchMaximum\
    \ maximum_cyclic_permutation_matches(const std::vector<int>& p,const std::vector<int>&\
    \ q) {\n    if(p.size()!=q.size())throw std::invalid_argument(\"rotation lengths\"\
    );\n    detail::permutation(p);detail::permutation(q);int n=int(p.size());\n \
    \   if(!n)return {0,0};\n    std::vector<int> pos(n),count(n);\n    for(int i=0;i<n;++i)pos[p[i]]=i;\n\
    \    for(int i=0;i<n;++i)++count[(pos[q[i]]-i+n)%n];\n    int shift=int(std::max_element(count.begin(),count.end())-count.begin());\n\
    \    return {count[shift],shift};\n}\n\n// List all pairs (i,j),i<j, lexicographically,\
    \ apply swaps on [l,r) of that list.\ninline std::vector<int> apply_lexicographic_pair_swap_interval(std::vector<int>\
    \ a,std::uint64_t l,std::uint64_t r) {\n    int n=detail::size(a.size());std::uint64_t\
    \ total=std::uint64_t(n)*(n?n-1:0)/2;\n    if(l>r||r>total)throw std::out_of_range(\"\
    lex pair interval\");\n    if(l==r)return a;\n    std::uint64_t start=0;int full_l=-1,full_r=-1;\n\
    \    auto flush=[&]() {\n        if(full_l<0)return;\n        int k=full_r-full_l;\n\
    \        std::rotate(a.begin()+full_l,a.end()-k,a.end());\n        std::reverse(a.begin()+full_l,a.begin()+full_l+k);\n\
    \        full_l=full_r=-1;\n    };\n    for(int i=0;i+1<n;++i) {\n        auto\
    \ end=start+std::uint64_t(n-i-1);\n        auto lo=std::max(l,start),hi=std::min(r,end);\n\
    \        if(lo<hi) {\n            if(lo==start&&hi==end) {\n                if(full_l<0)full_l=i;\n\
    \                full_r=i+1;\n            } else {\n                flush();\n\
    \                for(int j=i+1+int(lo-start);j<i+1+int(hi-start);++j)std::swap(a[i],a[j]);\n\
    \            }\n        }\n        start=end;if(start>=r)break;\n    }\n    flush();return\
    \ a;\n}\n\n// Sweep each given prefix left to right with adjacent compare-exchanges\
    \ once.\n// Prefix lengths must be nondecreasing. Return the inversion count after\
    \ each.\ninline std::vector<std::uint64_t> nondecreasing_prefix_bubble_inversions(\n\
    \        const std::vector<int>& p,const std::vector<int>& lengths) {\n    detail::permutation(p);int\
    \ n=int(p.size()),m=detail::size(lengths.size());\n    auto prof=eez::daily::inversion_profile(p);auto\
    \ inv=prof.total;\n    std::vector<int> expire(m+1);std::vector<std::uint64_t>\
    \ out;out.reserve(m);\n    int active=0,added=0;\n    for(int t=0;t<m;++t) {\n\
    \        int k=lengths[t];\n        if(k<added||k>n)throw std::invalid_argument(\"\
    prefix lengths\");\n        active-=expire[t];\n        while(added<k) {\n   \
    \         auto d=prof.greater_before[added++];\n            if(d) {\n        \
    \        ++active;\n                if(d<=std::size_t(m-t))++expire[t+d];\n  \
    \          }\n        }\n        inv-=std::uint64_t(active);out.push_back(inv);\n\
    \    }\n    return out;\n}\n\n// O(1) queries, swapping positions and replacing\
    \ the whole permutation by its inverse.\nclass InverseSwapPermutation {\n    std::vector<int>\
    \ p_,inv_;bool inverse_=false;\npublic:\n    explicit InverseSwapPermutation(std::vector<int>\
    \ p):p_(std::move(p)),inv_(p_.size()) {\n        detail::permutation(p_);for(int\
    \ i=0;i<int(p_.size());++i)inv_[p_[i]]=i;\n    }\n    void invert(){inverse_=!inverse_;}\n\
    \    int value_at(int i) const {return current().at(std::size_t(i));}\n    int\
    \ position_of(int x) const {return (inverse_?p_:inv_).at(std::size_t(x));}\n \
    \   void swap_positions(int i,int j) {\n        auto& a=inverse_?inv_:p_;auto&\
    \ b=inverse_?p_:inv_;\n        int x=a.at(std::size_t(i)),y=a.at(std::size_t(j));std::swap(a[i],a[j]);b[x]=j;b[y]=i;\n\
    \    }\n    const std::vector<int>& current() const {return inverse_?inv_:p_;}\n\
    };\n\n// Each query swaps the positions of the minimum and maximum value in [l,r).\n\
    class IntervalExtremaSwapPermutation {\n    using X=std::pair<int,int>;\n    struct\
    \ Op {X operator()(X a,X b)const{return {std::min(a.first,b.first),std::max(a.second,b.second)};}};\n\
    \    std::vector<int> p_,pos_;\n    eez::daily::SegmentTree<X,Op> tree_;\n   \
    \ static std::vector<X> data(const std::vector<int>& p) {\n        detail::permutation(p);std::vector<X>\
    \ v;v.reserve(p.size());for(int x:p)v.emplace_back(x,x);return v;\n    }\npublic:\n\
    \    explicit IntervalExtremaSwapPermutation(std::vector<int> p)\n        :p_(std::move(p)),pos_(p_.size()),tree_(data(p_),{int(p_.size()),-1},Op{})\
    \ {\n        for(int i=0;i<int(p_.size());++i)pos_[p_[i]]=i;\n    }\n    std::optional<Swap>\
    \ swap_extrema(int l,int r) {\n        if(l<0||r<l||r>int(p_.size()))throw std::out_of_range(\"\
    extrema interval\");\n        if(r-l<2)return std::nullopt;\n        auto [x,y]=tree_.fold(l,r);int\
    \ i=pos_[x],j=pos_[y];\n        std::swap(p_[i],p_[j]);pos_[x]=j;pos_[y]=i;\n\
    \        tree_.set(i,{y,y});tree_.set(j,{x,x});return Swap{i,j};\n    }\n    const\
    \ std::vector<int>& current() const {return p_;}\n};\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationScheduledTransformations.hpp
  requiredBy:
  - tests/sequence_perm2_02_samples.cpp
  - tests/sequence_perm2_02.cpp
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationScheduledTransformations.hpp
layout: document
title: "\u4EA4\u63DB\u5217\u30FB\u5DE1\u56DE\u30B7\u30D5\u30C8\u30FB\u9006\u7F6E\u63DB\
  \u306E\u6642\u7CFB\u5217\u30AF\u30A8\u30EA"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationScheduledTransformations.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    OmittedSwapIntervalIndex index(3,{ {0,1},{1,2} });
    assert(index.position(0,0,1)==0);
    InverseSwapPermutation p({2,0,1});
    p.invert();
    assert(p.value_at(0)==1);
}
~~~

<a id="swap-schedule-omitted-interval-index"></a>

## 交換操作列の区間省略後の指定要素の位置

時系列順の任意位置交換列 S に対し、操作番号の半開区間 [l,r) を省略して適用した後の初期要素 x の最終位置を求める。

`OmittedSwapIntervalIndex(n,swaps); position(token,l,r)`：OmittedSwapIntervalIndex(n,swaps) を構築。position(token,l,r) が最終位置。

prefixを進めると各交換は2トークンの現在位置だけを変えるため、時刻付き変更列を各トークンに記録する。suffixの位置写像も逆から交換を付加するたび2位置の値だけ変わるので同様。省略問は時刻 $l$ のprefix位置と、時刻 $r$ からのsuffix写像を2回二分探索して合成。前処理時間・空間 $O(N+Q)$、質問 $O(\log Q)$。

<a id="rotation-inversions-all-fixed-strides"></a>

## 固定長 K の巡回シフトで到達する最小転倒数（全 K）

重複可の整数列に対し各 K=1,…,N を固定する。K 個だけ左回転する操作を繰り返して得られる最小転倒数を全 K について求める。

`minimum_rotation_inversions_all_strides(a)`：result[K−1] がその歩幅の最少転倒数。

全回転の転倒数は、先頭値を末尾へ送るたび「それより大きい値の個数−小さい値の個数」だけ増える。固定歩幅 $K$ の到達回転量は $\gcd(N,K)$ の倍数。各約数について該当回転量の最小値を集計し、全 $K$ に割り当てる。計算量は $O(N\log N+\sum_{d\mid N}N/d)=O(N\log N)$、空間 $O(N)$。[CF Gym 105498 E](https://codeforces.com/gym/105498/problem/E)。

<a id="max-position-matches-cyclic-offset"></a>

## 円環一回回転で位置一致を最大化

同じラベルの二置換の一方を任意量だけ周期左回転し、一致する位置の個数を最大化する。

`maximum_cyclic_permutation_matches(p,q)`：最大一致数と左回転量。

各目標位置 $i$ の値は P に一度だけ現れる。その元位置との差を法 $N$ で取ると、その位置が一致する回転量は一意である。回転量ごとの票数の最大とその場所を求める。座席移動の総距離を小さくする目的とは異なる。時間・空間 $O(N)$。

<a id="lexicographic-pair-swap-subrange"></a>

## 辞書順位置ペア列の一部分だけ交換

全位置組 i<j を辞書順列挙し、その0始まり半開区間に属する交換を順に列へ適用する。

`apply_lexicographic_pair_swap_interval(a,l,r)`：N² 個の交換列挙なしで求めた最終列。

第1添字が同じ1群の交換をすべて実行すると、そこから末尾までのsuffixの右回転1回と等しい。連続して $K$ 群をすべて実行すると、最後の $K$ 要素を逆順に先頭へ出し、残りの順番を保つ。境界の2部分群だけは個別に処理し、中間の完結群は一括回転・逆転。時間・空間 $O(N)$。[ABC253 G](https://atcoder.jp/contests/abc253/tasks/abc253_g)。

<a id="nondecreasing-prefix-bubble-inversion-profile"></a>

## 接頭辞長が非減少なバブルソート1パス後の転倒数

置換 P と非減少の接頭辞長列を与える。各接頭辞の隣接対を左から右へ順に1回ずつ比較交換し、その直後の転倒数を求める。

`nondecreasing_prefix_bubble_inversions(p,lengths)`：各操作後の転倒数。prefix長は0〜N、降順の指定は例外。

各元要素について初期の大きい先行要素の個数 $d_i$ を数える。prefixに初めて含まれるまでは位置も転倒関係も変わらず、一度含まれれば非減少prefixなので後の全操作に含まれる。左から右の1掃引では大きい先行要素が残る各要素がちょうど1個と交換される。従って活性化時刻から $d_i$ 回だけ全転倒数を1減らす。活性要素数を開始・終了イベントで管理する。[ARC181 D](https://atcoder.jp/contests/arc181/tasks/arc181_d)。時間 $O(N\log N+Q)$、空間 $O(N+Q)$。

<a id="inverse-and-point-swap-permutation"></a>

## 逆置換化と点交換をオンライン処理

置換の全体を逆置換にする操作と2位置の交換を逐次処理する。任意時点の各値・位置・全置換が必要。

`InverseSwapPermutation(p); invert(), swap_positions(i,j)`：InverseSwapPermutation。invert(), swap_positions(i,j), value_at(i), position_of(x), current()。

置換と逆写像を常に対で保存する。どちらを現置換とするかのフラグを反転すれば全体逆写像化となり、2位置交換では現置換の2項と逆写像の対応2項だけを変える。構築時間・空間 $O(N)$、1操作・1照会 $O(1)$。current() は参照なので全値コピーは $O(N)$。[ABC470 D](https://atcoder.jp/contests/abc470/tasks/abc470_d)。

<a id="interval-extrema-position-swap"></a>

## 各区間の最小最大値の位置だけ交換

置換と区間列が与えられる。各指定区間の現在の最小値の位置と最大値の位置を交換する。

`IntervalExtremaSwapPermutation(p); swap_extrema(l,r)`：IntervalExtremaSwapPermutation。swap_extrema(l,r) は2位置または nullopt（長さ<2）。current() は現置換。

値の最小・最大を同時に集約するセグ木と値の位置逆写像を持つ。区間の両極値を取得した後にその2位置だけを交換して2葉を更新する。極値を書き込む区間更新ではなく、2個の既存値の置換。構築 $O(N)$、1操作 $O(\log N)$、空間 $O(N)$。[ABC476 E](https://atcoder.jp/contests/abc476/tasks/abc476_e)。
