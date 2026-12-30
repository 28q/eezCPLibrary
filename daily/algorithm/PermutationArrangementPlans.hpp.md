---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/permutation_arrangements.cpp
    title: tests/sequence_transforms/permutation_arrangements.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArrangementPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArrangementPlans.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationArrangementPlans.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArrangementPlans.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArrangementPlans.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily::arrangement {\n\n\n// Each swap of items x,y\
    \ costs w[x]+w[y]. p[i] is the target index of item at i.\ninline std::uint64_t\
    \ minimum_weighted_swap_cost(const std::vector<int>& p,\n                    \
    \                             const std::vector<std::uint32_t>& w) {\n    detail::permutation(p);\n\
    \    if(p.size()!=w.size()) throw std::invalid_argument(\"weight count\");\n \
    \   if(p.empty()) return 0;\n    const auto global=*std::min_element(w.begin(),w.end());\n\
    \    std::vector<unsigned char> seen(p.size());\n    std::uint64_t answer=0;\n\
    \    for(int i=0;i<static_cast<int>(p.size());++i) if(!seen[i]){\n        std::uint64_t\
    \ k=0,sum=0,small=std::numeric_limits<std::uint32_t>::max();\n        for(int\
    \ v=i;!seen[v];v=p[v]){\n            seen[v]=1;++k;sum+=w[v];small=std::min<std::uint64_t>(small,w[v]);\n\
    \        }\n        if(k>1) answer+=std::min(sum+(k-2)*small,sum+small+(k+1)*global);\n\
    \    }\n    return answer;\n}\n\nstruct Gather { std::uint64_t cost; int left;\
    \ int first_mark; }; // rank of selected mark in original line\ninline std::optional<Gather>\
    \ gather_k_marks(const std::vector<int>& marks,int k) {\n    const int n=detail::size(marks.size());\n\
    \    if(k<0) throw std::invalid_argument(\"negative k\");\n    std::vector<int>\
    \ z;\n    for(int i=0;i<n;++i){\n        if(marks[i]!=0&&marks[i]!=1) throw std::invalid_argument(\"\
    binary mask\");\n        if(marks[i]) z.push_back(i-static_cast<int>(z.size()));\n\
    \    }\n    if(k==0) return Gather{0,0,0};\n    const int m=static_cast<int>(z.size());\
    \ if(k>m) return {};\n    std::vector<std::int64_t> pref(m+1);\n    for(int i=0;i<m;++i)\
    \ pref[i+1]=pref[i]+z[i];\n    Gather best{std::numeric_limits<std::uint64_t>::max(),0,0};\n\
    \    for(int l=0;l+k<=m;++l){\n        int r=l+k,h=l+k/2;std::int64_t v=z[h];\n\
    \        const auto cost=static_cast<std::uint64_t>(v*(h-l)-(pref[h]-pref[l])+(pref[r]-pref[h])-v*(r-h));\n\
    \        if(cost<best.cost) best={cost,z[h]+l,l};\n    }\n    return best;\n}\n\
    \ninline std::vector<Swap> seat_couples(std::vector<int> seats){\n    detail::permutation(seats);const\
    \ int n=static_cast<int>(seats.size());\n    if(n%2) throw std::invalid_argument(\"\
    seat count must be even\");\n    std::vector<int> pos(n);\n    for(int i=0;i<n;++i)\
    \ pos[seats[i]]=i;\n    std::vector<Swap> out;\n    for(int i=0;i<n;i+=2){\n \
    \       const int j=pos[seats[i]^1]; if(j==i+1) continue;\n        pos[seats[i+1]]=j;pos[seats[j]]=i+1;\n\
    \        std::swap(seats[i+1],seats[j]);out.emplace_back(i+1,j);\n    }\n    return\
    \ out;\n}\n\ninline std::vector<Swap> join_permutation_cycles(const std::vector<int>&\
    \ p){\n    if(p.empty()) throw std::invalid_argument(\"one-cycle target requires\
    \ a nonempty permutation\");\n    detail::permutation(p);std::vector<Swap> out;std::vector<unsigned\
    \ char> seen(p.size());\n    for(int i=0;i<static_cast<int>(p.size());++i) if(!seen[i]){\n\
    \        if(i) out.emplace_back(0,i);\n        for(int v=i;!seen[v];v=p[v]) seen[v]=1;\n\
    \    }\n    return out;\n}\n\ninline int minimum_left_to_right_swap_passes(const\
    \ std::vector<int>& p){\n    detail::permutation(p);\n    int answer=0;\n    for(int\
    \ i=0;i<static_cast<int>(p.size());++i) answer=std::max(answer,i-p[i]);\n    return\
    \ answer;\n}\n\n// Signed labels \xB11..\xB1N; a flip reverses a prefix and negates\
    \ its elements.\ninline std::vector<int> burnt_pancake_plan(std::vector<int> p){\n\
    \    const int n=detail::size(p.size());std::vector<int> ids;ids.reserve(n);\n\
    \    for(int x:p){\n        const auto a=x<0?-static_cast<std::int64_t>(x):static_cast<std::int64_t>(x);\n\
    \        if(a<1||a>n) throw std::invalid_argument(\"signed label range\");\n \
    \       ids.push_back(static_cast<int>(a)-1);\n    }\n    detail::permutation(ids);std::vector<int>\
    \ out;\n    auto flip=[&](int k){\n        std::reverse(p.begin(),p.begin()+k);for(int\
    \ j=0;j<k;++j) p[j]=-p[j];out.push_back(k);\n    };\n    for(int k=n;k>0;--k){\n\
    \        if(p[k-1]==k) continue;\n        int j=0;while(p[j]!=k&&p[j]!=-k) ++j;\n\
    \        if(j) flip(j+1);\n        if(p[0]==k) flip(1);\n        flip(k);\n  \
    \  }\n    return out;\n}\n\n// Return exclusive ends of the finest partition whose\
    \ independently sorted blocks sort p globally.\ntemplate<class T> std::vector<int>\
    \ independent_sort_chunks(const std::vector<T>& p) {\n    const int n=detail::size(p.size());if(!n)\
    \ return {};\n    std::vector<T> low(p);for(int i=n-1;i>0;--i) low[i-1]=std::min(low[i-1],low[i]);\n\
    \    T high=p.front();std::vector<int> end;\n    for(int i=0;i<n;++i){high=std::max(high,p[i]);if(i+1==n||!(low[i+1]<high))\
    \ end.push_back(i+1);}\n    return end;\n}\n\nstruct ColorBlocks {std::uint64_t\
    \ cost;std::vector<int> order;};\ninline ColorBlocks group_color_blocks(const\
    \ std::vector<int>& p,int c) {\n    detail::size(p.size());if(c<0||c>20) throw\
    \ std::invalid_argument(\"supported color count: 0..20\");\n    std::vector<std::vector<std::uint64_t>>\
    \ before(c,std::vector<std::uint64_t>(c));\n    std::vector<std::uint64_t> seen(c);\n\
    \    for(int x:p){\n        if(x<0||x>=c) throw std::invalid_argument(\"color\
    \ outside [0,C)\");\n        for(int i=0;i<c;++i) before[i][x]+=seen[i];\n   \
    \     ++seen[x];\n    }\n    const int split=c/2,lo=1<<split,hi=1<<(c-split),all=1<<c;\n\
    \    auto table=[&](int offset,int size){\n        std::vector<std::vector<std::uint64_t>>\
    \ a(c,std::vector<std::uint64_t>(size));\n        for(int x=0;x<c;++x) for(unsigned\
    \ s=1;s<static_cast<unsigned>(size);++s)\n            a[x][s]=a[x][s&(s-1)]+before[x][offset+std::countr_zero(s)];\n\
    \        return a;\n    };\n    auto small=table(0,lo),big=table(split,hi);\n\
    \    std::vector<std::uint64_t> dp(all,std::numeric_limits<std::uint64_t>::max());dp[0]=0;\n\
    \    std::vector<int> last(all,-1);\n    for(int s=1;s<all;++s) for(unsigned rest=s;rest;rest&=rest-1){\n\
    \        const int x=std::countr_zero(rest),t=s^(1<<x);\n        const auto v=dp[t]+small[x][t&(lo-1)]+big[x][t>>split];\n\
    \        if(v<dp[s]){dp[s]=v;last[s]=x;}\n    }\n    std::vector<int> order;\n\
    \    for(int s=all-1;s;s^=1<<last[s]) order.push_back(last[s]);\n    std::reverse(order.begin(),order.end());return\
    \ {dp.back(),std::move(order)};\n}\n\ntemplate<class T> std::optional<std::vector<T>>\
    \ strict_wiggle(std::vector<T> p){\n    const int n=detail::size(p.size());std::sort(p.begin(),p.end());\n\
    \    int low=(n+1)/2,high=n;\n    auto out=p;\n    for(int i=0;i<n;++i) out[i]=\
    \ (i%2==0) ? p[--low] : p[--high];\n    for(int i=1;i<n;i+=2)\n        if(!(out[i-1]<out[i])||(i+1<n&&!(out[i+1]<out[i])))\
    \ return {};\n    return out;\n}\n\n// In order k=N,...,1 rotate the first k entries\
    \ to the right t[k-1] times.\ninline std::vector<int> descending_prefix_rotations(const\
    \ std::vector<int>& p){\n    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<int>\
    \ pos(n),bit(n+1),out(n);\n    for(int i=0;i<n;++i){pos[p[i]]=i;bit[i+1]=(i+1)&-(i+1);}\n\
    \    auto count=[&](int end){int s=0;for(int i=end;i>0;i-=i&-i)s+=bit[i];return\
    \ s;};\n    int start=0;\n    for(int k=n;k>0;--k){\n        int j=pos[k-1];const\
    \ int idx=(count(j)-count(start)+k)%k;out[k-1]=k-1-idx;\n        for(int i=j+1;i<=n;i+=i&-i)--bit[i];\n\
    \        start=j+1; // boundary in the original array, not necessarily a live\
    \ position\n    }\n    return out;\n}\n\ntemplate<class T> Interval lexicographic_one_reversal(const\
    \ std::vector<T>& a){\n    const int n=detail::size(a.size());if(n<2) return {0,0};\n\
    \    int low=n-1,left=-1;\n    for(int i=n-2;i>=0;--i){if(a[low]<a[i]) left=i;\
    \ if(a[i]<a[low]) low=i;}\n    if(left<0) return {0,0};\n    int best=left;\n\
    \    for(int r=left+1;r<n;++r){\n        if(a[best]<a[r]) continue;\n        if(a[r]<a[best])\
    \ {best=r;continue;}\n        for(int j=left;j<=r;++j){\n            const auto&\
    \ x=a[left+(r-j)];\n            const auto& y=j<=best?a[left+(best-j)]:a[j];\n\
    \            if(x<y){best=r;break;} if(y<x) break;\n        }\n    }\n    return\
    \ {left,best+1};\n}\n\ntemplate<class T> std::optional<std::vector<Interval>>\
    \ minimum_disjoint_reversals(const std::vector<T>& a,\n                      \
    \                                                             const std::vector<T>&\
    \ b){\n    if(a.size()!=b.size()) return {};\n    const int n=detail::size(a.size()),inf=n+1;std::vector<int>\
    \ dp(n+1,inf),prev(n+1,-1);\n    std::vector<unsigned char> eq(n+1);dp[0]=0;\n\
    \    for(int r=0;r<n;++r){\n        if(a[r]==b[r]&&dp[r]<inf){dp[r+1]=dp[r];prev[r+1]=r;}\n\
    \        for(int l=0;l<=r;++l){\n            eq[l]=(a[l]==b[r]&&a[r]==b[l]&&(r-l<=1||eq[l+1]));\n\
    \            if(l<r&&eq[l]&&dp[l]<inf&&dp[l]+1<dp[r+1]){dp[r+1]=dp[l]+1;prev[r+1]=l;}\n\
    \        }\n    }\n    if(dp[n]==inf) return {};\n    std::vector<Interval> out;\n\
    \    for(int r=n;r;){const int l=prev[r];if(r-l>1)out.emplace_back(l,r);r=l;}\n\
    \    std::reverse(out.begin(),out.end());return out;\n}\n\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationArrangementPlans.hpp
  requiredBy:
  - tests/sequence_transforms/permutation_arrangements.cpp
  timestamp: '2026-12-25 01:57:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationArrangementPlans.hpp
layout: document
title: "\u9806\u5217\u30FB\u4E26\u3079\u66FF\u3048\u306E\u56FA\u5B9A\u64CD\u4F5C12\u7A2E"
---

**入力規約。** 名前空間は `eez::daily::arrangement`。置換 `p[i]` は通常「位置 $i$ の要素が行くべき目標位置」で、値は $[0,N)$ の相異なる整数。パンケーキと座席だけは各節の表現を使う。入力長上限は $10^8$。不正な置換・値域・負の $K$ は `invalid_argument`、長さ上限は `length_error`。返す位置は 0 始まり。

~~~cpp
#include "daily/algorithm/PermutationArrangementPlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto g = gather_k_marks({1,0,0,1,1}, 3);
    assert(g && g->cost == 2 && g->left == 2);
    assert(seat_couples({0,2,1,3}).size() == 1);
}
~~~

<a id="weighted-swap-cost"></a>

## 交換2要素の重み和を費用とする最小整列費用

各要素に重みがある置換に対し、2要素の重みの和を毎回支払って整列する最小費用を求める。

`minimum_weighted_swap_cost(p,w)`：最小費用。手数最小とは異なる。

目標位置 $x$ を持つ要素の料金を $w_x$ とする（現在の位置に課す料金ではない）。長さ $k>1$ のサイクルで重みの和を $S$、その最小を $m$、全体の最小を $g$ とする。内部の最小要素を仲介すれば $S+(k-2)m$、全体の最小を一度入れて戻せば $S+m+(k+1)g$。サイクル内だけで直すには各要素を少なくとも一度動かして計 $k-1$ 回の交換が必要。外から仲介を入れると元の内部最小を余分に一度動かし、外部の仲介を入出のぶん余分に動かす。この二方式の小さい方を各非自明サイクルについて足す。時間・空間 $O(N)$。重みは非負の `uint32_t`。

<a id="gather-k-consecutive-marks"></a>

## 二値列に K 個連続する1を作る最小隣接交換数

二値列と K に対し、どこかに K 個連続する 1 を作る最小隣接交換数を求める。

`gather_k_marks(marks,k)`：最小手数・移動後の左端・選んだ印の初期順位。

印同士を交換する必要はなく、採用するのは元の出現順で連続した $K$ 個でよい。印の元位置を $x_j$ として $x_j-j$ に変換すると、候補窓に対する費用は中央値からの絶対偏差和になる。全窓を累積和で比較する。時間・空間 $O(N)$。印が足りなければ `nullopt`、$K=0$ は費用 0。

<a id="seat-couples-together"></a>

## 各ペアを (2i,2i+1) に配置する最小任意交換回数

相異なる要素の列とペアの分割に対し、各ペアが添字対 (0,1),(2,3),… のいずれかを占めるよう、任意の2要素の交換で並べ替える。

`seat_couples(seats)`：任意交換の最短手順。

ラベル $2i,2i+1$ がペア。各座席ペアを頂点として、一組の人がいる席を結ぶと、各連結成分はサイクルになる。長さ $s$ の成分は $s-1$ 回以上の交換が必要（1 回でサイクル数は高々 1 増える）。左から相方を呼ぶと毎回 1 座席ペアを切り離すため下界に一致。座席数は偶数、時間・空間 $O(N)$。

<a id="join-permutation-cycles"></a>

## 置換を一つのサイクルにまとめる交換

空でない置換の2位置の行き先を交換し、全頂点が1サイクルになる最小手順を求める。

`join_permutation_cycles(p)`：最小交換回数とその手順。

目標置換は固定しない。相異なるサイクル間で行き先を交換すれば 2 サイクルが 1 本につながる。各サイクルの代表と頂点 0 を一度ずつ交換するので、初めのサイクル数を $C$ として最適の $C-1$ 回。時間・空間 $O(N)$。空の置換では単一サイクルを作れないので例外。

<a id="left-to-right-swap-passes"></a>

## 左から右への隣接交換の走査による最小整列回数

1パスで隣接辺を左から順に1回ずつ訪れ、各辺で交換するか選んで整列する。

`minimum_left_to_right_swap_passes(p)`：必要なパスの最小数。空の確認パスは含めない。

各要素は 1 パスで左へ高々 1。従って位置 $i$、目標位置 $p_i$ の左変位 $i-p_i$ は下界を与える。逆転対を必ず交換する通常のバブルパスを考える。左に自身より大きい要素があれば、走査中の最大値に出会って 1 個左へ動く。右へ運ばれた要素は、そこまでに現れた要素中の最大なので、確定した新位置は目標を越えて右にはならない。よって正の最大左変位は毎パス 1 減り、最大値が 0 なら既に整列済み。時間・空間 $O(N)$（入力検査を含む）。

<a id="burnt-pancake-plan"></a>

## 符号付き置換の接頭辞反転と符号反転による整列

符号付き置換に対し、接頭辞の順序と全符号を同時に反転して正の昇順に整列する。

`burnt_pancake_plan(p)`：長さの列として 3N 回以下の手順。最短保証なし。

各絶対値 $1,\ldots,N$ が 1 回ずつ出現する。大きい順に、値を先頭へ運び、必要なら長さ 1 の反転で負向きにして、最後に長さ $k$ の反転で正向きの所定位置に置く。確定済みの末尾は以後動かない。時間 $O(N^2)$、空間 $O(N)$。

<a id="independent-sort-chunks"></a>

## 独立にソートできる最も細かい区間分割

比較可能な列に対し、各区間を個別に昇順ソートすると全列が整列する最大個数の連続区間を求める。

`independent_sort_chunks(p)`：各区間の排他的右端。重複可。

境界をまたぐ逆転があればその位置では分割できない。なければ左側の最大値が右側の最小値以下。条件を満たすすべての境界を同時に採っても逆転は生じないのでこれが最も細かい分割。時間・空間 $O(N)$。

<a id="minimum-color-block-order"></a>

## 各値の出現を連続区間にまとめる最小隣接交換数

各色の出現を1つの連続区間にまとめる。色ブロックの順序を自由に選んだときの最小隣接交換数を求める。

`group_color_blocks(p,c)`：最小手数と最適な色順。色数20以下。

色は $[0,C)$、空の色も許す。異色 $x,y$ ごとに元列で $x$ が $y$ より前にある組数 $B_{xy}$ を集計する。確定済み色集合 $S$ の末尾に $x$ を足す費用は $\sum_{y\in S} B_{xy}$。各逆転はちょうど 1 回寄与し、安定な隣接交換でこの下界を達成できる。集合 DP の部分和は集合を上下 2 分割して表引きする。時間 $O(NC+C2^C)$、空間 $O(2^C+C2^{\lceil C/2\rceil}+C^2)$。

<a id="strict-wiggle-arrangement"></a>

## 厳密な谷・山交互の並べ替え

重複を許す列を並べ替え、偶数位置を谷、奇数位置を山とする厳密不等式をすべて満たす列を求める。

`strict_wiggle(p)`：可能なら実際の順列、無理なら nullopt。

昇順で前半 $\lceil N/2\rceil$ 個を谷、後半を山にし、各々を大きい順に交互に置く。必要性は次の通り。解があるなら、大きい谷と小さい山を入れ替えても大小関係を壊さないので、谷に前半を置く解がある。任意の真部分集合の $r$ 個の谷には少なくとも $r$ 個の異なる隣の山がある（直線の連続区間ごとに数える）。偶数長で谷全部を取る場合にも同数の山がある。ゆえに大きい方から $r$ 番目の山は $r$ 番目の谷より厳密に大きくなければならない。この条件は上の構成が検査するものに等しい。時間 $O(N\log N)$、空間 $O(N)$。

<a id="descending-prefix-rotations"></a>

## 長い接頭辞から順に回して整列

長さ N,N−1,…,1 の順に各接頭辞を一度ずつ右巡回シフトして置換を整列する。

`descending_prefix_rotations(p)`：各長さに対する一意な正規化回転量。

長さ $k$ の段では値 $k-1$ を現在の末尾に合わせるしかない。残りの相対的な巡回順は変わらないので、元の配列上で生きている要素を Fenwick 木で数える。現在先頭からの順位 $j$ に対し右回転量は $k-1-j$。配列の添字 $k-1$ に量を入れて返す。時間 $O(N\log N)$、空間 $O(N)$。

<a id="least-one-interval-reversal"></a>

## 1区間の反転で辞書順最小化

重複を許す列に対し、高々1回の区間反転後に得られる辞書順最小列の反転区間を求める。

`lexicographic_one_reversal(p)`：半開区間。無操作が最適なら空区間。

右により小さい値がある最初の位置 $l$ は最優先で改善できる。反転の外側で値が変わらない対は削って同じ結果にできるので $l$ を左端にしてよい。右端候補はそれ以降の最小値の出現位置。候補間の辞書順同点を、配列をコピーせず反転後の添字を参照して解決する。最悪時間 $O(N^2)$、追加空間 $O(1)$。

<a id="minimum-disjoint-reversals"></a>

## 重ならない区間反転の最小個数

2列に対し、互いに素な区間を各1回反転して目標列に一致させる。

`minimum_disjoint_reversals(p,q)`：最小個数の区間列。無理なら nullopt。

右端を 1 つ進めるごとに、すべての左端について「この区間は逆順で一致するか」を更新する。両端が交差して一致し、残る内側が逆順一致すればよい（長さ 1,2 は直接）。前方 DP は 1 要素をそのまま残すか、末尾の逆順一致区間を 1 回で作るかを選ぶ。重ねて反転する問題は対象外。時間 $O(N^2)$、空間 $O(N)$。
