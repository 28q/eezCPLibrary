---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_10.cpp
    title: tests/sequence_perm2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_10_samples.cpp
    title: tests/sequence_perm2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInversionCodeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInversionCodeIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationInversionCodeIndex.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInversionCodeIndex.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInversionCodeIndex.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"InversionCount.hpp\"\
    \n#include <array>\n#include <map>\n#include <algorithm>\n#include <bit>\n#include\
    \ <cmath>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\nnamespace eez::daily::arrangement {\n// code[i] = # greater values before\
    \ position i. Dynamic point changes.\nclass OnlineInversionCodePermutation {\n\
    \    int n_,b_;std::vector<int> code_,bit_;std::vector<std::vector<int>> skip_;\n\
    \    void add(int p,int d){for(;p<=n_;p+=p&-p)bit_[p]+=d;}\n    int kth_available(int\
    \ k)const{\n        int i=0;\n        for(unsigned s=std::bit_floor(unsigned(n_));s;s>>=1){\n\
    \            int j=i+int(s);if(j<=n_&&int(s)-bit_[j]<k){k-=int(s)-bit_[j];i=j;}\n\
    \        }\n        return i+1;\n    }\n    void rebuild(int t){\n        auto&\
    \ v=skip_[t];v.clear();int l=t*b_,r=std::min(n_,l+b_);\n        for(int j=r-1;j>=l;--j){int\
    \ rank=j+1-code_[j];int h=kth_available(rank);v.push_back(h);add(h,1);}\n    \
    \    for(int h:v)add(h,-1);\n        std::sort(v.begin(),v.end());for(int i=0;i<int(v.size());++i)v[i]-=i;\n\
    \    }\npublic:\n    explicit OnlineInversionCodePermutation(std::vector<int>\
    \ code,int block_size=0)\n        :n_(detail::size(code.size())),b_(block_size?block_size:std::max(1,int(std::sqrt(n_)))),code_(std::move(code)),bit_(n_+1){\n\
    \        if(b_<1||b_>std::max(n_,1))throw std::invalid_argument(\"inversion code\
    \ block size\");\n        for(int i=0;i<n_;++i)if(code_[i]<0||code_[i]>i)throw\
    \ std::invalid_argument(\"inversion code digit\");\n        skip_.resize((n_+b_-1)/b_);for(int\
    \ t=0;t<int(skip_.size());++t)rebuild(t);\n    }\n    void set(int i,int x){if(i<0||i>=n_||x<0||x>i)throw\
    \ std::out_of_range(\"inversion code edit\");code_[i]=x;rebuild(i/b_);}\n    int\
    \ at(int i)const{\n        if(i<0||i>=n_)throw std::out_of_range(\"inversion code\
    \ index\");\n        int rank=i+1-code_[i],t=i/b_,r=std::min(n_,(t+1)*b_);\n \
    \       for(int j=i+1;j<r;++j)if(j+1-code_[j]<=rank)++rank;\n        for(++t;t<int(skip_.size());++t)rank+=int(std::upper_bound(skip_[t].begin(),skip_[t].end(),rank)-skip_[t].begin());\n\
    \        return rank-1;\n    }\n};\n// Positive array. Count subarrays consisting\
    \ exactly of 1..length.\ninline std::uint64_t count_standard_permutation_subarrays(const\
    \ std::vector<int>& a){\n    int n=detail::size(a.size());std::vector<int> last(n+1,-1),distinct(n),mx(n);int\
    \ l=0;\n    for(int i=0;i<n;++i){\n        if(a[i]<=0)throw std::invalid_argument(\"\
    positive standard permutation values\");\n        if(a[i]<=n){l=std::max(l,last[a[i]]+1);last[a[i]]=i;}else\
    \ l=i+1;\n        distinct[i]=l;\n    }\n    auto solve=[&](auto&& self,int lo,int\
    \ hi)->std::uint64_t {\n        if(hi-lo<=1)return hi>lo&&a[lo]==1;\n        int\
    \ mid=(lo+hi)/2;\n        auto ans=self(self,lo,mid)+self(self,mid,hi);\n    \
    \    mx[mid-1]=a[mid-1];for(int i=mid-2;i>=lo;--i)mx[i]=std::max(mx[i+1],a[i]);\n\
    \        mx[mid]=a[mid];for(int i=mid+1;i<hi;++i)mx[i]=std::max(mx[i-1],a[i]);\n\
    \        for(int i=lo;i<mid;++i){auto j=std::int64_t(i)+mx[i]-1;if(j>=mid&&j<hi&&mx[j]<=mx[i]&&distinct[j]<=i)++ans;}\n\
    \        for(int j=mid;j<hi;++j){auto i=std::int64_t(j)-mx[j]+1;if(i>=lo&&i<mid&&mx[i]<mx[j]&&distinct[j]<=i)++ans;}\n\
    \        return ans;\n    };\n    return solve(solve,0,n);\n}\n// Value 1..N endpoint\
    \ sum equals segment maximum; input is a 0-based permutation.\ninline std::uint64_t\
    \ count_endpoint_sum_maximum_segments(const std::vector<int>& p){\n    detail::permutation(p);int\
    \ n=int(p.size());std::vector<int> pos(n),left(n,-1),right(n,-1),stack;\n    for(int\
    \ i=0;i<n;++i){pos[p[i]]=i;int prev=-1;while(!stack.empty()&&p[stack.back()]<p[i]){prev=stack.back();stack.pop_back();}\n\
    \        if(!stack.empty())right[stack.back()]=i;\n        left[i]=prev;stack.push_back(i);\n\
    \    }\n    if(!n)return 0;\n    std::vector<std::array<int,3>> todo{ {stack.front(),0,n}\
    \ };std::uint64_t ans=0;\n    while(!todo.empty()){auto [root,l,r]=todo.back();todo.pop_back();\n\
    \        if(root-l<r-1-root){for(int i=l;i<root;++i){int x=p[root]-p[i]-1;if(x>=0&&pos[x]>root&&pos[x]<r)++ans;}}\n\
    \        else{for(int i=root+1;i<r;++i){int x=p[root]-p[i]-1;if(x>=0&&pos[x]>=l&&pos[x]<root)++ans;}}\n\
    \        if(left[root]>=0)todo.push_back({left[root],l,root});\n        if(right[root]>=0)todo.push_back({right[root],root+1,r});\n\
    \    }\n    return ans;\n}\n// Swap every inversion position-pair of the original\
    \ input exactly once.\ninline std::vector<Swap> sort_by_all_original_inversion_swaps(const\
    \ std::vector<int>& a,\n        std::uint64_t max_output=10000000){\n    int n=detail::size(a.size());std::vector<int>\
    \ order(n);std::iota(order.begin(),order.end(),0);\n    std::stable_sort(order.begin(),order.end(),[&](int\
    \ i,int j){return a[i]<a[j];});\n    std::set<int> used;std::vector<Swap> out;\n\
    \    for(int i:order){auto end=used.upper_bound(i);for(auto it=used.end();it!=end;){\n\
    \        --it;if(out.size()>=max_output)throw std::length_error(\"inversion swap\
    \ output cap\");out.emplace_back(i,*it);\n    }used.insert(i);}\n    return out;\n\
    }\ninline std::uint64_t minimum_different_color_adjacent_sort_cost(const std::vector<int>&\
    \ value,const std::vector<int>& color){\n    if(value.size()!=color.size())throw\
    \ std::invalid_argument(\"color size mismatch\");\n    std::map<int,std::vector<int>>\
    \ group;for(std::size_t i=0;i<value.size();++i)group[color[i]].push_back(value[i]);\n\
    \    auto ans=eez::daily::inversion_count(value);for(auto& [c,v]:group){(void)c;ans-=eez::daily::inversion_count(v);}return\
    \ ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationInversionCodeIndex.hpp
  requiredBy:
  - tests/sequence_perm2_10.cpp
  - tests/sequence_perm2_10_samples.cpp
  timestamp: '2026-12-27 18:30:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationInversionCodeIndex.hpp
layout: document
title: "\u52D5\u7684\u8EE2\u5012\u8868\u5FA9\u5143\u30FB\u5024\u57DF\u533A\u9593\u30FB\
  \u8EE2\u5012\u8FBA\u4EA4\u63DB"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationInversionCodeIndex.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    OnlineInversionCodePermutation q({0,0,0});
    q.set(1,1);
    assert(q.at(0)==1 && q.at(1)==0);
    assert(count_standard_permutation_subarrays({2,4,1,3,4,2,1,2})==7);
    assert(minimum_different_color_adjacent_sort_cost({3,2,1,2,1},{1,5,2,2,1})==6);
}
~~~

<a id="dynamic-inversion-code-permutation-rank"></a>

## 転倒表点更新と対応置換値の照会

各位置iについて、それより前に大きい値が存在する個数b[i]（0≤b[i]≤i）の列が与えられる。任意の桁を変更し、対応する置換の任意位置の値を照会する。

`OnlineInversionCodePermutation(code,block_size); set(i,x); at(i)`：OnlineInversionCodePermutation(code,B=0); set(i,x), at(i)。置換値0始まり。

先頭i+1項内での位置iの相対順位はi+1−b[i]。後続の位置jが挿入されるとき、その順位以下なら現在順位を1増やす。連続ブロックでこれらの挿入を合成すると、最終順位のうちブロック内挿入で占有された順位の集合を除く順位写像になる。Fenwick木でブロックを逆順再構築し、占有順位hの列をh[i]−iに変換して二分探索で写像を適用する。構築 $O(N\log N)$、点更新 $O(B\log N)$、照会 $O(B+(N/B)\log B)$、空間 $O(N)$。Bは既定で√N。[CF1540 D](https://codeforces.com/problemset/problem/1540/D)。

<a id="count-standard-permutation-subarrays"></a>

## 1..区間長の標準置換である区間の個数

正整数列 A の非空連続区間のうち、長さkのとき値集合がちょうど1,…,kとなる区間の個数を求める。

`count_standard_permutation_subarrays(a)`：個数（64bit）。

標準置換であることは、全値相異なり最大値=長さと同値。各右端の重複なし末尾区間の最左端を先に計算する。二分割統治で境界を跨ぐ区間を数える際、左側最大値が区間最大なら各左端から右端が一意に決まり、右側の接頭最大と重複なし境界で検査できる。右側最大の場合も同様（同値は片側でのみ数える）。時間 $O(N\log N)$、空間 $O(N)$。[CF1175 F](https://codeforces.com/problemset/problem/1175/F)。

<a id="count-permutation-segments-with-endpoint-sum-maximum"></a>

## 両端値和が区間最大値になる区間数

1,…,N の置換 P の長さ2以上の区間のうち、両端の値の和が区間内最大値と一致する区間数を求める。

`count_endpoint_sum_maximum_segments(p)`：個数（64bit）。API置換値は0始まりで、数式では1加える。

最大Cartesian木で各区間最大の位置を一意に担当させる。左右端は最大位置の異なる側にあり、小さい側の全位置を列挙すれば反対側の値は最大値−片方の値で一意。置換の逆位置表で相手が反対側範囲に入るか検査する。各項が小さい側に入る回数は対数回。時間 $O(N\log N)$、空間 $O(N)$。[CF1156 E](https://codeforces.com/problemset/problem/1156/E)。

<a id="sort-by-each-original-inversion-position-swap"></a>

## 元の各転倒対位置をちょうど1回交換して整列

整数列 A の初期転倒対(i,j)全てについて、位置i,jの任意交換をちょうど1度ずつ行う。最終列が非減少になる実行順を構成する。

`sort_by_all_original_inversion_swaps(a,max_output)`：位置交換列。出力手数は初期転倒数I。既定で最大10^7手。

同値を出現順で区別し、小さい値の位置から順に処理する。既処理位置に載る値はそれらの位置順で整列済み。次の値の元位置iより右にある既処理位置だけを右から左へiと交換すると、その値が正しい相対位置へ入り、既処理位置の順序も保つ。使った位置対は初期にiが大きい転倒対そのもの。順序付き集合で右側だけを出力する。時間 $O(N\log N+I)$、空間 $O(N+I)$。[CF1375 E](https://codeforces.com/problemset/problem/1375/E)。

<a id="minimum-different-color-adjacent-swap-cost-to-sort"></a>

## 異色だけ有料の隣接交換で整列する最小費用

各要素に整数値と色があり、隣接交換の費用は同色なら0、異色なら1。値が非減少になる最小総費用を求める。

`minimum_different_color_adjacent_sort_cost(value,color)`：最小費用（64bit）。

値で転倒している要素対は整列までに必ず交差する。異色の転倒対だけが1以上の費用を強制する。安定隣接整列を行えば、初期の厳密な転倒対だけを1回ずつ交差させるため下界を達成できる。従って全転倒数から色ごとの部分列内転倒数を引く。時間 $O(N\log N)$、空間 $O(N)$。[ABC261 F](https://atcoder.jp/contests/abc261/tasks/abc261_f)。
