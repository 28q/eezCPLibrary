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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationDynamicSortability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationDynamicSortability.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationDynamicSortability.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationDynamicSortability.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationDynamicSortability.hpp\n\
    #pragma once\n#include \"PermutationArrangementCounting.hpp\"\n#include \"PermutationRestrictedMovePlans.hpp\"\
    \n#include <bit>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <string>\n#include <vector>\n\nnamespace eez::daily::arrangement {\n\
    // Minimum k such that arbitrary exchanges of indices i,j with (i xor j)<=k\n\
    // suffice to sort the current array. Supports persistent element updates.\nclass\
    \ DynamicXorIndexSortThreshold {\n    struct Node{int lo=0,hi=0;unsigned answer=0;bool\
    \ valid=false;};\n    int n_;std::size_t leaves_;std::vector<Node> tree_;\n  \
    \  static Node merge(Node a,Node b,unsigned half){\n        if(!a.valid)return\
    \ b;\n        if(!b.valid)return a;\n        return {std::min(a.lo,b.lo),std::max(a.hi,b.hi),a.hi>b.lo?half:std::max(a.answer,b.answer),true};\n\
    \    }\npublic:\n    explicit DynamicXorIndexSortThreshold(const std::vector<int>&\
    \ a):n_(detail::size(a.size())),leaves_(std::bit_ceil(std::max(std::size_t(1),a.size()))),tree_(2*leaves_){\n\
    \        for(int i=0;i<n_;++i)tree_[leaves_+i]={a[i],a[i],0,true};\n        for(std::size_t\
    \ i=leaves_-1;i>0;--i){\n            unsigned half=unsigned(leaves_/(std::size_t(1)<<std::bit_width(i)));\n\
    \            tree_[i]=merge(tree_[2*i],tree_[2*i+1],half);\n        }\n    }\n\
    \    unsigned minimum_threshold()const{return tree_[1].answer;}\n    unsigned\
    \ assign(int i,int value){\n        if(i<0||i>=n_)throw std::out_of_range(\"xor\
    \ sorting position\");\n        std::size_t v=leaves_+i;tree_[v]={value,value,0,true};unsigned\
    \ half=1;\n        for(v/=2;v;v/=2,half*=2)tree_[v]=merge(tree_[2*v],tree_[2*v+1],half);\n\
    \        return minimum_threshold();\n    }\n};\n\n// Find the largest K for which\
    \ exchanges of values with absolute difference\n// >=K permit sorting. nullopt\
    \ = already sorted, so K is unbounded.\ninline std::optional<std::uint64_t> maximum_value_gap_sort_threshold(const\
    \ std::vector<int>& a){\n    using U=std::uint64_t;using I=std::int64_t;\n   \
    \ auto b=a;std::sort(b.begin(),b.end());if(a==b)return std::nullopt;\n    U out=std::numeric_limits<U>::max();\n\
    \    for(std::size_t i=0;i<a.size();++i)if(a[i]!=b[i])out=std::min(out,U(std::max(I(a[i])-b.front(),I(b.back())-a[i])));\n\
    \    return out;\n}\n\n// Check whether one optional distance-two exchange (cost\
    \ 1), plus arbitrary\n// adjacent exchanges, strictly improves the shortest sort\
    \ distance in a range.\nclass DistanceTwoSortShortcutIndex {\n    int n_;std::vector<int>\
    \ first_bad_end_;\npublic:\n    explicit DistanceTwoSortShortcutIndex(const std::vector<int>&\
    \ p):n_(detail::size(p.size())),first_bad_end_(p.size()+1,n_+1){\n        detail::permutation(p);std::vector<int>\
    \ previous(n_,-1),stack;\n        for(int i=0;i<n_;++i){while(!stack.empty()&&p[stack.back()]<p[i])stack.pop_back();if(!stack.empty())previous[i]=stack.back();stack.push_back(i);}\n\
    \        stack.clear();\n        for(int i=n_-1;i>=0;--i){while(!stack.empty()&&p[stack.back()]>p[i])stack.pop_back();if(!stack.empty()&&previous[i]>=0)first_bad_end_[previous[i]]=std::min(first_bad_end_[previous[i]],stack.back()+1);stack.push_back(i);}\n\
    \        for(int i=n_-1;i>=0;--i)first_bad_end_[i]=std::min(first_bad_end_[i],first_bad_end_[i+1]);\n\
    \    }\n    bool shortcut_improves(int l,int r)const{\n        if(l<0||l>r||r>n_)throw\
    \ std::out_of_range(\"sort shortcut range\");\n        return first_bad_end_[l]<=r;\n\
    \    }\n    bool perfect(int l,int r)const{return !shortcut_improves(l,r);}\n\
    };\n\n// Independent +k mod m operations may change each element any number of\
    \ times.\n// Persistent point assignments, independent sortability queries.\n\
    class DynamicModularAdditionSortability {\n    int modulus_;std::vector<int> a_,divisors_,descents_;\n\
    public:\n    explicit DynamicModularAdditionSortability(std::vector<int> a,int\
    \ modulus):modulus_(modulus),a_(std::move(a)){\n        if(modulus<=0||modulus>1000000000)throw\
    \ std::invalid_argument(\"modular sorting modulus\");\n        for(int x:a_)if(x<0||x>=modulus_)throw\
    \ std::invalid_argument(\"residue range\");\n        for(int d=1;d<=modulus_/d;++d)if(modulus_%d==0){divisors_.push_back(d);if(d!=modulus_/d)divisors_.push_back(modulus_/d);}\n\
    \        std::sort(divisors_.begin(),divisors_.end());descents_.resize(divisors_.size());\n\
    \        for(std::size_t t=0;t<divisors_.size();++t){int g=divisors_[t];for(std::size_t\
    \ i=1;i<a_.size();++i)descents_[t]+=a_[i-1]%g>a_[i]%g;}\n    }\n    void assign(int\
    \ i,int value){\n        if(i<0||std::size_t(i)>=a_.size()||value<0||value>=modulus_)throw\
    \ std::out_of_range(\"modular sorting assignment\");\n        for(std::size_t\
    \ t=0;t<divisors_.size();++t){\n            int g=divisors_[t],old=a_[i]%g,x=value%g;\n\
    \            if(i)descents_[t]+=int(a_[i-1]%g>x)-int(a_[i-1]%g>old);\n       \
    \     if(std::size_t(i+1)<a_.size())descents_[t]+=int(x>a_[i+1]%g)-int(old>a_[i+1]%g);\n\
    \        }\n        a_[i]=value;\n    }\n    bool sortable(int k)const{\n    \
    \    if(k<0)throw std::invalid_argument(\"nonnegative modular increment\");\n\
    \        int g=std::gcd(k,modulus_);auto it=std::lower_bound(divisors_.begin(),divisors_.end(),g);\n\
    \        return descents_[it-divisors_.begin()]<modulus_/g;\n    }\n};\n\n// Original\
    \ permutation is restored after each independent sortability query.\n// A position\
    \ labeled L/R allows exchanging with its left/right neighbor.\nclass DynamicDirectionalNeighborSortability\
    \ {\n    std::string direction_;std::vector<unsigned char> required_;int blocked_=0;\n\
    \    int bad(int i)const{return i>=0&&std::size_t(i)<required_.size()&&required_[i]&&direction_[i]=='L'&&direction_[i+1]=='R';}\n\
    public:\n    DynamicDirectionalNeighborSortability(const std::vector<int>& p,std::string\
    \ direction):direction_(std::move(direction)){\n        detail::permutation(p);int\
    \ n=int(p.size());if(int(direction_.size())!=n)throw std::invalid_argument(\"\
    direction length\");\n        for(char c:direction_)if(c!='L'&&c!='R')throw std::invalid_argument(\"\
    direction character\");\n        required_.resize(std::max(0,n-1));int mx=-1;for(int\
    \ i=0;i+1<n;++i){mx=std::max(mx,p[i]);required_[i]=mx>i;blocked_+=bad(i);}\n \
    \   }\n    bool sortable()const{return !blocked_;}\n    bool flip(int i){\n  \
    \      if(i<0||std::size_t(i)>=direction_.size())throw std::out_of_range(\"direction\
    \ position\");\n        blocked_-=bad(i-1)+bad(i);direction_[i]=direction_[i]=='L'?'R':'L';blocked_+=bad(i-1)+bad(i);return\
    \ sortable();\n    }\n};\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationDynamicSortability.hpp
  requiredBy:
  - tests/sequence_perm2_07_samples.cpp
  - tests/sequence_perm2_07.cpp
  timestamp: '2026-12-27 17:50:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationDynamicSortability.hpp
layout: document
title: "\u52D5\u7684\u6DFB\u5B57\u5236\u7D04\u30FB\u5270\u4F59\u5236\u7D04\u306B\u3088\
  \u308B\u6574\u5217\u53EF\u5426"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationDynamicSortability.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    DynamicXorIndexSortThreshold x({2,1,0});
    assert(x.minimum_threshold()==2);
    assert(x.assign(2,3)==1);
    DynamicDirectionalNeighborSortability d({1,0,2},"LRL");
    assert(!d.sortable() && d.flip(0));
}
~~~

<a id="dynamic-minimum-xor-index-sorting-threshold"></a>

## 添字XOR制約付き交換で整列可能な最小閾値の点更新

整数列 A に対して、添字 i,j の XOR が K 以下の2位置だけを自由に交換できる。点代入クエリごとに昇順整列を可能にする最小 K を求める。

`DynamicXorIndexSortThreshold(a); minimum_threshold(); assign(i,value)`：初期の閾値と点更新後の閾値。

$2^b\le K<2^{b+1}$ のとき、同じ高位ビットを持つブロック内だけが交換グラフの連結成分になる。各ブロック独立ソートで整列できるかはブロック境界の最大値・最小値の大小で決まる。完全二分木の各節に区間最小・最大と内部で必要な閾値を保持し、左右の逆転があれば区間半長の2冪を採用する。時間 構築 $O(N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。[CF2247 D2](https://codeforces.com/problemset/problem/2247/D2)。

<a id="maximum-value-gap-threshold-sort"></a>

## 値差が閾値以上の交換で整列できる最大閾値

整数列 A の相異なる2位置にある値 x,y の絶対差が K 以上の場合のみ交換できる。非減少に整列可能となる最大 K を求める。

`maximum_value_gap_sort_threshold(a)`：最大 K（64ビット）、既に整列済みなら無制限を表す nullopt。

差がK以上の任意交換グラフは全最小値・全最大値を基点とする。値xに辺があるのは $\max(x-\min A,\max A-x)\ge K$ のときで、その全頂点は同じ連結成分に入る。それ以外は動けないため、整列結果と異なる全位置の現在値が非孤立であることが必要十分。最小の許容差を取る。時間 $O(N\log N)$、空間 $O(N)$。[CF2187 A](https://codeforces.com/problemset/problem/2187/A)。

<a id="subarray-perfect-with-one-distance-two-shortcut"></a>

## 距離2の交換を一度だけ追加しても最短整列が短縮しない区間

置換 P の区間 [l,r) に対し、隣接交換だけで整列する最短手数に比べて、距離2の交換を1手だけ使える場合に厳密に短縮できるかを問い合わせる。

`DistanceTwoSortShortcutIndex(p); perfect(l,r); shortcut_improves(l,r)`：perfect は短縮不可、shortcut_improves は短縮可。

距離2交換で転倒数を3減らせるのは3項が厳密降順のとき。降順3部分列が存在すれば、両端に挟まれた余計な値を転倒数を減らす隣接交換で移動させ、その3項を隣接化できる。逆に降順3部分列がない列は転倒除去だけで3逆転を作れず、逆転を増やす隣接交換をした場合は距離2交換による2手の節約を相殺する。各中点の直前大・直後小の最寄り添字を単調スタックで求め、区間内の3部分列存在を接尾辞最小で判定する。構築・空間 $O(N)$、照会 $O(1)$。[CF2138 B](https://codeforces.com/problemset/problem/2138/B)。

<a id="dynamic-independent-modular-addition-sortability"></a>

## 剰余加算で整列できるかを点更新と加算幅クエリで判定

法 M 内の剰余列 A を保持する。各項に独立して任意回数 K を mod M で加算できるとき、非減少にできるか問い合わせる。点代入は永続、整列操作自体は各照会独立。

`DynamicModularAdditionSortability(a,modulus); assign(i,value); sortable(k)`：点更新と可否照会。K≥0、M≤10^9。

$g=\gcd(K,M)$ とすると各値はmod g の剰余類内を自由に移動できる。最小可能な非減少列を左から作ると、剰余列の下降1回ごとに g の倍数部分を1増やす。下降数が $M/g$ 未満であることが必要十分。Mの全約数に対する下降数を保持し、点代入では隣接2組だけ更新する。約数数 $\tau(M)$ に対し構築 $O(\sqrt M+N\tau(M))$、更新 $O(\tau(M))$、照会 $O(\log M+\log\tau(M))$、空間 $O(N+\tau(M))$。[CF2123 G](https://codeforces.com/problemset/problem/2123/G)。

<a id="dynamic-directional-neighbor-swap-sortability"></a>

## 各位置の許可交換方向の反転更新後の整列可否

置換 P と各位置の方向 L/R が与えられる。L の位置では左隣、R の位置では右隣との交換が許可される。矢印を反転する各更新後、P の昇順整列可否を求める。

`DynamicDirectionalNeighborSortability(p,direction); sortable(); flip(i)`：sortable と flip(i) の真偽。端の外向き矢印は交換なし。

境界 i で P の先頭 i+1 項が最小 i+1 値でないなら、その境界を跨ぐ交換が必須。逆に必須の全境界が開いていれば各連結成分内ソートで達成できる。境界が閉じるのは方向が L,R のときだけなので、閉じた必須境界の個数を保持する。構築・空間 $O(N)$、1更新と照会 $O(1)$。[CF2030 D](https://codeforces.com/problemset/problem/2030/D)。
