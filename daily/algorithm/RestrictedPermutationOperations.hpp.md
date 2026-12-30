---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/restricted_permutation_operations.cpp
    title: tests/sequence_transforms/restricted_permutation_operations.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedPermutationOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedPermutationOperations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RestrictedPermutationOperations.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedPermutationOperations.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedPermutationOperations.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <optional>\n#include <array>\n#include <cstdlib>\n\
    #include <map>\nnamespace eez::daily::arrangement {\n\n// Target: no element at\
    \ its own index, not a particular derangement.\ninline std::optional<std::vector<Swap>>\
    \ minimum_deranging_swaps(const std::vector<int>& p){\n    detail::permutation(p);const\
    \ int n=static_cast<int>(p.size());\n    std::vector<int> fixed;for(int i=0;i<n;++i)if(p[i]==i)fixed.push_back(i);\n\
    \    std::vector<Swap> ret;\n    if(fixed.size()==1){if(n==1)return {};int i=fixed.front();ret.emplace_back(i,i==0?1:0);return\
    \ ret;}\n    for(std::size_t i=1;i<fixed.size();i+=2)ret.emplace_back(fixed[i-1],fixed[i]);\n\
    \    if(fixed.size()%2)ret.emplace_back(fixed.back(),fixed.front());\n    return\
    \ ret;\n}\nnamespace detail {\ninline std::uint64_t arrangement_pow(std::uint64_t\
    \ a,int e){\n    constexpr std::uint64_t mod=998244353;std::uint64_t b=1;\n  \
    \  for(;e;e/=2,a=a*a%mod)if(e%2)b=b*a%mod;\n    return b;\n}\n} // namespace detail\n\
    inline std::uint32_t shortest_swap_sequences(const std::vector<int>& p){\n   \
    \ detail::permutation(p);const int n=static_cast<int>(p.size());constexpr std::uint64_t\
    \ mod=998244353;\n    std::vector<std::uint64_t> fac(n+1,1);for(int i=1;i<=n;++i)fac[i]=fac[i-1]*i%mod;\n\
    \    std::vector<unsigned char> seen(n);int d=0;std::uint64_t num=1,den=1;\n \
    \   for(int i=0;i<n;++i)if(!seen[i]){\n        int k=0;for(int v=i;!seen[v];v=p[v]){seen[v]=1;++k;}\n\
    \        if(k<2)continue;\n        d+=k-1;num=num*detail::arrangement_pow(k,k-2)%mod;den=den*fac[k-1]%mod;\n\
    \    }\n    return static_cast<std::uint32_t>(fac[d]*num%mod*detail::arrangement_pow(den,static_cast<int>(mod)-2)%mod);\n\
    }\ntemplate<class T> std::uint32_t one_round_adjacent_matchings(const std::vector<T>&\
    \ p,const std::vector<T>& q,\n                                               \
    \               std::uint32_t mod){\n    if(!mod)throw std::invalid_argument(\"\
    positive modulus required\");\n    if(p.size()!=q.size())return 0;\n    const\
    \ int n=detail::size(p.size());std::uint64_t older=0,prev=1%mod;\n    for(int\
    \ i=0;i<n;++i){\n        auto v=p[i]==q[i]?prev:0;\n        if(i&&p[i-1]==q[i]&&p[i]==q[i-1])v+=older;\n\
    \        older=prev;prev=v%mod;\n    }\n    return static_cast<std::uint32_t>(prev);\n\
    }\n\n// edges[t] gives the left index; selected schedule slots, not edge numbers.\n\
    inline std::optional<std::vector<int>> route_adjacent_schedule(std::vector<int>\
    \ p,const std::vector<int>& edges){\n    detail::permutation(p);const int n=static_cast<int>(p.size());const\
    \ int m=detail::size(edges.size());\n    std::vector<int> used;for(int t=0;t<m;++t){const\
    \ int i=edges[t];\n        if(i<0||i>=n-1)throw std::invalid_argument(\"invalid\
    \ boundary\");\n        if(p[i]>p[i+1]){std::swap(p[i],p[i+1]);used.push_back(t);}\n\
    \    }\n    if(!std::is_sorted(p.begin(),p.end()))return {};\n    return used;\n\
    }\ninline std::optional<std::vector<int>> single_use_boundary_sort(std::vector<int>\
    \ p,bool require_all=false){\n    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<int>\
    \ pos(n),ret;std::vector<unsigned char> seen(n);\n    for(int i=0;i<n;++i)pos[p[i]]=i;\n\
    \    for(int x=0;x<n;++x)while(pos[x]>x){const int j=pos[x]-1;\n        if(seen[j])return\
    \ {};\n        seen[j]=1;pos[p[j]]=j+1;pos[x]=j;std::swap(p[j],p[j+1]);ret.push_back(j);\n\
    \    }\n    if(require_all&&static_cast<int>(ret.size())!=std::max(n-1,0))return\
    \ {};\n    return ret;\n}\nusing Rotation3=std::array<int,3>; // right rotate\
    \ values at the ordered triple of positions\ninline std::optional<std::vector<Rotation3>>\
    \ minimum_three_cycles(const std::vector<int>& p){\n    detail::permutation(p);const\
    \ int n=static_cast<int>(p.size());std::vector<unsigned char> seen(n);\n    std::vector<Rotation3>\
    \ ret;std::vector<Swap> tails;\n    for(int i=0;i<n;++i)if(!seen[i]){\n      \
    \  std::vector<int> c;for(int v=i;!seen[v];v=p[v]){seen[v]=1;c.push_back(v);}\n\
    \        for(std::size_t j=1;j+1<c.size();j+=2)ret.push_back({i,c[j],c[j+1]});\n\
    \        if(c.size()%2==0)tails.emplace_back(i,c.back());\n    }\n    if(tails.size()%2)return\
    \ {};\n    for(std::size_t i=0;i<tails.size();i+=2){auto [a,b]=tails[i];auto [c,d]=tails[i+1];\n\
    \        ret.push_back({a,b,c});ret.push_back({a,d,c});}\n    return ret;\n}\n\
    struct RotatedSwaps{int left_shift;std::uint64_t swaps;};\ninline RotatedSwaps\
    \ choose_cut_for_adjacent_swaps(const std::vector<int>& p){\n    detail::permutation(p);const\
    \ int n=static_cast<int>(p.size());std::vector<int> bit(n+1);\n    std::int64_t\
    \ inv=0;for(int i=n-1;i>=0;--i){\n        for(int j=p[i];j>0;j-=j&-j)inv+=bit[j];\n\
    \        for(int j=p[i]+1;j<=n;j+=j&-j)++bit[j];\n    }\n    RotatedSwaps best{0,static_cast<std::uint64_t>(inv)};\n\
    \    for(int i=0;i+1<n;++i){inv+=(n-1)-2*p[i];\n        if(static_cast<std::uint64_t>(inv)<best.swaps)best={i+1,static_cast<std::uint64_t>(inv)};\n\
    \    }\n    return best;\n}\n\n// Reorder pairs of rows together; new a[i] must\
    \ equal new b[N-1-i] (not arbitrary swaps between rows).\ninline std::optional<std::vector<int>>\
    \ mirrored_pair_order(const std::vector<int>& a,const std::vector<int>& b) {\n\
    \    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())return\
    \ {};\n    int n=static_cast<int>(a.size()),left=0,mid=-1;std::vector<int> where(n),out(n);\n\
    \    for(int i=0;i<n;++i)where[a[i]]=i;\n    for(int i=0;i<n;++i){\n        int\
    \ j=where[b[i]];if(b[j]!=a[i])return {};\n        if(i==j){if(mid!=-1)return {};mid=i;}else\
    \ if(i<j){out[left]=i;out[n-1-left]=j;++left;}\n    }\n    if((mid>=0)!=(n%2!=0))return\
    \ {};\n    if(mid>=0)out[n/2]=mid;\n    return out;\n}\ninline std::optional<std::vector<Swap>>\
    \ distant_swap_sort(std::vector<int> p,int gap){\n    detail::permutation(p);if(gap<0)throw\
    \ std::invalid_argument(\"negative gap\");\n    const int n=static_cast<int>(p.size());std::vector<int>\
    \ at(n);for(int i=0;i<n;++i)at[p[i]]=i;\n    std::vector<Swap> out;\n    auto\
    \ end=[&](int i){return i>=gap?0:n-1-i>=gap?n-1:-1;};\n    for(int i=0;i<n;++i)if(p[i]!=i){\n\
    \        int j=at[i],x=end(i),y=end(j);if(x<0||y<0)return {};\n        std::array<int,4>\
    \ path={i,j,0,0};int k=2;\n        if(std::abs(i-j)<gap){\n            if(x==y){path={i,x,j,0};k=3;}else{path={i,x,y,j};k=4;}\n\
    \        }\n        for(int t=0;t+1<k;++t)out.emplace_back(path[t],path[t+1]);\n\
    \        for(int t=k-3;t>=0;--t)out.emplace_back(path[t],path[t+1]);\n       \
    \ at[p[i]]=j;at[i]=i;std::swap(p[i],p[j]);\n    }\n    return out;\n}\nstruct\
    \ OrientedBlocks{std::vector<int> source_order;std::vector<bool> reversed;int\
    \ flips=0;};\ntemplate<class T> std::optional<OrientedBlocks> reorder_and_reverse_blocks(\n\
    \    const std::vector<std::vector<T>>& a,const std::vector<std::vector<T>>& b){\n\
    \    if(a.size()!=b.size())return {};\n    const int n=detail::size(a.size());\n\
    \    std::map<std::vector<T>,std::vector<int>> pool;for(int i=0;i<n;++i)pool[a[i]].push_back(i);\n\
    \    OrientedBlocks out{std::vector<int>(n,-1),std::vector<bool>(n),0};\n    auto\
    \ take=[&](const std::vector<T>& key){auto it=pool.find(key);if(it==pool.end()||it->second.empty())return\
    \ -1;\n        int i=it->second.back();it->second.pop_back();return i;};\n   \
    \ for(int i=0;i<n;++i)out.source_order[i]=take(b[i]);\n    for(int i=0;i<n;++i)if(out.source_order[i]<0){\n\
    \        std::vector<T> key(b[i].rbegin(),b[i].rend());int v=take(key);if(v<0)return\
    \ {};\n        out.source_order[i]=v;out.reversed[i]=true;++out.flips;\n    }\n\
    \    return out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/RestrictedPermutationOperations.hpp
  requiredBy:
  - tests/sequence_transforms/restricted_permutation_operations.cpp
  timestamp: '2026-12-25 01:57:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RestrictedPermutationOperations.hpp
layout: document
title: "\u4F7F\u3048\u308B\u4EA4\u63DB\u30FB\u56DE\u8EE2\u306B\u5236\u7D04\u306E\u3042\
  \u308B\u9806\u5217\u64CD\u4F5C10\u7A2E"
---

**入力規約。** 名前空間 `eez::daily::arrangement`。特記のない置換は $[0,N)$ の各整数が1回ずつ。位置は0始まり。置換の不正・負の幅・範囲外の辺は `invalid_argument`、長さが $10^8$ を超える置換・時刻列は `length_error`。一般の操作を組み合わせるAPIではない。

~~~cpp
#include "daily/algorithm/RestrictedPermutationOperations.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto q=minimum_three_cycles({1,2,0});
    assert(q && q->size()==1);
    assert(shortest_swap_sequences({1,2,0})==3);
}
~~~

<a id="minimum-deranging-swaps"></a>

## 固定点をすべてなくす最小交換

相異なるラベルの置換について、どの位置にもその位置のラベルがない状態にする。

`minimum_deranging_swaps(p)`：任意交換の最短手順。

固定点が $f$ 個なら、1交換で高々2個しか消せない。2個ずつ組にして交換し、余った1個は処理済みの位置と交換すればよい。$f=1$ なら別の非固定点を使う。$N=1$ は不可能、空置換は0回。時間・空間 $O(N)$。

<a id="count-shortest-transposition-schedules"></a>

## 整列する最短の任意交換列を数える

与えられた置換を任意交換で整列するとき、最短長を達成する異なる位置対の列の数を求める。

`shortest_swap_sequences(p)`：順序を区別した数を 998244353 で割った余り。

最短手順では交換のたびに1サイクルを2つに割る。したがって元のサイクルをまたげない。長さ $k\ge2$ のサイクルに必要な $k-1$ 交換列は [Dénes の全サイクル公式](https://igor-kortchemski.perso.math.cnrs.fr/slides/Kortchemski_Flajolet-slides.pdf) より $k^{k-2}$ 通り。サイクルごとの列を多項係数で交ぜる。$d=\sum(k-1)$ として答えは $d!\prod_{k\ge2} k^{k-2}/(k-1)!$（積はサイクル別）。単点は寄与1。法より $N$ が小さいという共通入力条件により除算可能。時間・空間 $O(N)$（固定法）。

<a id="count-one-round-adjacent-matchings"></a>

## 添字の重ならない隣接対の一斉交換で二列を一致させる選択数

2列 P,Q に対し、互いに添字を共有しない隣接対を同時に交換して P を Q にする選択数を求める。

`one_round_adjacent_matchings(p,q,mod)`：正の32ビット法での個数。等しい値を交換しても別の選び方。

最後の位置を使わない場合は末尾の値が一致し、直前の長さの答えを使う。使う場合は最後の2要素が交差して一致する必要があり、2個短い場合を加算する。場合分けは排反で、長さ0には空の選択が1通り。時間 $O(N)$、追加空間 $O(1)$。

<a id="route-fixed-adjacent-comparators"></a>

## 指定順にだけ使える隣接辺で整列

時刻順に与えられる隣接辺について、各時刻に交換か見送りを選んで置換を整列する。

`route_adjacent_schedule(p,edges)`：可否と使った時刻番号。辺番号とは異なる。

各時刻で逆順なら交換する。正当性は任意の閾値で値を0/1に分けると分かる。各 prefix の1の個数が少ない状態を良いとする。辺 $i$ を昇順にそろえると、変わるのは1個の境界の個数だけで、その最小値は左右の境界値 $L,R$ に対して $\max(L,R-1)$。これは単調だから、貪欲の結果は任意の選択より常に悪くない。最良の整列状態に到達できるなら全閾値について貪欲も到達する。時間 $O(N+M)$、空間 $O(N+M)$（出力込み）。

<a id="sort-with-single-use-boundaries"></a>

## 各境界を高々1回だけ使う隣接整列

各隣接境界を一度まで使える置換に対し、整列できるかと交換順を求める。

`single_use_boundary_sort(p,require_all=false)`：全境界をちょうど一度ずつ使う場合も判定。

各非自明な境界（左右をまたいで出る要素がある境界）は必ず使う。同じ境界を繰り返さない交換列は、使った境界それぞれをまたいで要素を1個ずつ置き換えるので、使った境界はすべて非自明になる。また位置対を交換する際、その境界で元左側の要素と元右側の要素が初めて交差するから、恒等置換から逆向きに見て毎手が新しい逆転を作る。従って可能な場合、転倒数は非自明な境界数と等しい。小さい要素を順に左へ挿し込む最短整列も全非自明境界を使うため繰り返しはない。途中の2回目で打ち切れば計 $O(N)$ 時間・空間。

<a id="sort-optimal-arbitrary-triples"></a>

## 任意の3位置の回転で最短整列

相異なる3添字を順序付きで選び、その3要素だけを右回転して置換を整列する。

`minimum_three_cycles(p)`：可能なら最短の3点回転列。

奇置換は不可能。長さ奇数のサイクル数を $o$ とすると、1回で $o$ は高々2増える。実際に3点が同一サイクルなら3分割または1本のまま、2本にまたがれば2本のまま、3本を使えば1本に結合する。よって下界は $(N-o)/2$。各サイクルから2要素ずつ確定し、偶長サイクルから残る互換は2組ずつ合わせ2回の3点回転で解消する。これが下界達成。時間・空間 $O(N)$。

<a id="best-free-cut-adjacent-swaps"></a>

## 最初に切れ目を選べる隣接交換

最初に1回だけ無料で円環の切れ目を選び、その後は直線上の隣接交換で置換を整列する。

`choose_cut_for_adjacent_swaps(p)`：最小有料手数と左回転量。途中に再度切れ目を変える操作はない。

最初の転倒数を Fenwick 木で求める。先頭値 $x$ を末尾に回すと、$x$ より小さい $x$ 個に対する逆転が消え、大きい $N-1-x$ 個との逆転が増える。全切れ目を走査し最少を取る。空列も手数・回転量0。時間 $O(N\log N)$、空間 $O(N)$。

<a id="reorder-pairs-to-mirrored-rows"></a>

## 2列を同時に並べ替えて鏡像にする

2つの置換で同じ添字の要素を組のまま並べ替え、片方を逆順にすると他方と一致させる。

`mirrored_pair_order(a,b)`：可否と新しい並びの元添字列。

組 $(x,y)$ には反対側に $(y,x)$ が必要。値は各列で相異なるので相手は一意。自己対称組は中央にしか置けず、偶数長で0個、奇数長で1個が必要十分。相互の組を両端から置く。時間・空間 $O(N)$。

<a id="sort-by-distant-swaps"></a>

## 距離 D 以上の位置だけを交換して整列

添字差が D 以上の位置だけを交換できるとき、置換を整列する。

`distant_swap_sort(p,gap)`：可否と 5N 回以下の手順。最短保証なし。

位置が両端のいずれにも届かなければ孤立しており、初めから正しい必要がある。それ以外の2位置は、直接か端を経由して高々3辺でつながる（辺があれば両端同士も接続）。経路を往路と終辺を除く復路でなぞると、経路中間を元に戻し両端だけを交換できる。こうして任意交換による整列を模擬する。暗黙の $\Theta(N^2)$ 本の辺を生成せず時間・空間 $O(N)$。

<a id="reorder-and-orient-blocks"></a>

## ブロックの順序変更と反転による列一致の最小反転数

2つのブロック列に対し、元のブロック順は無料で自由、各ブロックを逆順にする費用1で目標と一致させる。

`reorder_and_reverse_blocks(a,b)`：可否、最小反転数、元ブロックの順序と向き。

ブロック長は混在可。まず完全に同じ向きで照合できる組をすべて取る。列 $s$ とその逆だけが相互の候補なので、各クラスで同方向マッチ数の上限を同時に達成する。残りは逆向きでしか使えない。空や回文ブロックの無意味な反転は不要。個数 $B$、全要素数 $L$ に対して辞書照合は $O((B+L)\log(B+2))$ 時間・$O(B+L)$ 空間。
