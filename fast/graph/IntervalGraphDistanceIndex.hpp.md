---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IntervalGraphColoring.hpp
    title: "\u533A\u9593\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5F69\u8272 (IntervalGraphColoring)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/interval_graph_distance_index.cpp
    title: benchmarks/interval_graph_distance_index.cpp
  - icon: ':warning:'
    path: tests/interval_graph_distance_index.cpp
    title: tests/interval_graph_distance_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/IntervalGraphDistanceIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/IntervalGraphDistanceIndex.hpp
  bundledCode: "#line 2 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/IntervalGraphDistanceIndex.hpp.html\n\
    #line 2 \"daily/graph/IntervalGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ColorInterval { std::int64_t left,right; };\nenum class\
    \ IntervalOverlap { HalfOpen, Closed };\nstruct IntervalGraphColoring {\n    std::size_t\
    \ color_count;\n    std::vector<std::size_t> color,clique;\n    std::optional<std::int64_t>\
    \ overlap_point;\n};\n\n// Half-open empty intervals are isolated graph vertices.\n\
    inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval>\
    \ intervals,\n    IntervalOverlap mode=IntervalOverlap::HalfOpen) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    using Room=std::pair<I,Id>;\n\
    \    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument(\"reversed\
    \ color interval\");\n    const bool closed=mode==IntervalOverlap::Closed;\n \
    \   std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n        const auto\
    \ [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];\n        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};\n\
    \    });\n    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;\n\
    \    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;\n   \
    \ IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};\n\
    \    for(Id i:order) {\n        const auto [l,r]=intervals[i];\n        if(!closed\
    \ && l==r) continue;\n        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l))\
    \ {\n            available.push(occupied.top().second);occupied.pop();\n     \
    \   }\n        Id c;\n        if(available.empty()) {\n            c=ans.color_count++;ans.overlap_point=l;\n\
    \        } else { c=available.top();available.pop(); }\n        ans.color[i]=c;\n\
    \        occupied.emplace(r,c);\n    }\n    if(ans.overlap_point) {\n        const\
    \ I t=*ans.overlap_point;\n        ans.clique.reserve(ans.color_count);\n    \
    \    for(Id i=0;i<intervals.size();++i) {\n            auto [l,r]=intervals[i];\n\
    \            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);\n        }\n\
    \    } else if(!intervals.empty()) {\n        ans.color_count=1;\n        ans.clique.push_back(0);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n#line 5 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\
    \n#include <limits>\n#line 11 \"fast/graph/IntervalGraphDistanceIndex.hpp\"\n\n\
    namespace eez::fast {\n\n// Exact hop distances in the (implicit, undirected)\
    \ intersection graph.\n// Uses inclusion-maximal intervals and an ordered forest\
    \ of farthest jumps.\nclass IntervalGraphDistanceIndex {\n    using Interval=eez::daily::ColorInterval;\n\
    \    using Overlap=eez::daily::IntervalOverlap;\n    struct NeighborRange { int\
    \ lo=-1, hi=-1; };\n    struct Label { int id=0, jump=0, root=0, depth=0, tin=0;\
    \ };\n    std::vector<Interval> s_;\n    std::vector<NeighborRange> range_;\n\
    \    std::vector<Label> h_;\n    bool closed_;\n\n    bool meets(std::int64_t\
    \ l,std::int64_t r) const noexcept { return closed_?l<=r:l<r; }\n    void check(int\
    \ i) const {\n        if (i<0 || static_cast<std::size_t>(i)>=s_.size()) throw\
    \ std::out_of_range(\"interval graph vertex\");\n    }\n    // Precondition: i\
    \ is to the left of j, and these nonempty intervals are disjoint.\n    int via_maximal(int\
    \ i,int j) const {\n        int a=range_[i].hi,b=range_[j].lo;\n        if(h_[a].root!=h_[b].root)\
    \ return -1;\n        return a>=b?2:2+(h_[a].depth-h_[b].depth)+(h_[a].tin<h_[b].tin);\n\
    \    }\npublic:\n    explicit IntervalGraphDistanceIndex(std::span<const Interval>\
    \ s,Overlap mode=Overlap::HalfOpen)\n        :closed_(mode==Overlap::Closed) {\n\
    \        if(s.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many intervals\");\n        const int\
    \ n=static_cast<int>(s.size());\n        s_.assign(s.begin(),s.end()); range_.resize(n);\n\
    \        std::vector<int> order;\n        for(int i=0;i<n;++i) {\n           \
    \ if(s[i].right<s[i].left) throw std::invalid_argument(\"reversed interval\");\n\
    \            if(meets(s[i].left,s[i].right)) order.push_back(i);\n        }\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){\n            if(s[i].left!=s[j].left)\
    \ return s[i].left<s[j].left;\n            if(s[i].right!=s[j].right) return s[i].right>s[j].right;\n\
    \            return i<j;\n        });\n        std::vector<std::int64_t> left,right;\n\
    \        for(int i:order) if(right.empty() || right.back()<s[i].right) {\n   \
    \         h_.push_back(Label{i});left.push_back(s[i].left);right.push_back(s[i].right);\n\
    \        }\n        const int m=static_cast<int>(h_.size());\n        int lo=0;\n\
    \        for(int i:order) {\n            while(!meets(s[i].left,right[lo])) ++lo;\n\
    \            auto end=closed_?std::upper_bound(left.begin(),left.end(),s[i].right)\n\
    \                            :std::lower_bound(left.begin(),left.end(),s[i].right);\n\
    \            range_[i]={lo,static_cast<int>(end-left.begin())-1};\n        }\n\
    \        // Head insertion with increasing child ID gives descending child lists;\n\
    \        // pushing those lists onto a LIFO stack visits children in ascending\
    \ order.\n        std::vector<int> head(m,-1),next(m,-1),stack;\n        for(int\
    \ i=0;i<m;++i) {\n            int p=h_[i].jump=range_[h_[i].id].hi;\n        \
    \    if(p!=i) { next[i]=head[p]; head[p]=i; }\n        }\n        int timer=0;\n\
    \        for(int i=0;i<m;++i) if(h_[i].jump==i) {\n            h_[i].root=i; stack.push_back(i);\n\
    \            while(!stack.empty()) {\n                int u=stack.back();stack.pop_back();h_[u].tin=timer++;\n\
    \                for(int v=head[u];v!=-1;v=next[v]) {\n                    h_[v].root=i;h_[v].depth=h_[u].depth+1;stack.push_back(v);\n\
    \                }\n            }\n        }\n    }\n    // 0 for the same vertex,\
    \ -1 for vertices in different components.\n    int distance(int i,int j) const\
    \ {\n        check(i);check(j);\n        if(i==j) return 0;\n        if(range_[i].hi<0\
    \ || range_[j].hi<0) return -1;\n        if(s_[i].left>s_[j].left) std::swap(i,j);\n\
    \        return meets(s_[j].left,s_[i].right)?1:via_maximal(i,j);\n    }\n   \
    \ // Original input indices, in traversal order. Empty iff unreachable.\n    std::vector<int>\
    \ shortest_path(int i,int j) const {\n        const int d=distance(i,j);\n   \
    \     if(d<0) return {};\n        if(d==0) return {i};\n        if(d==1) return\
    \ {i,j};\n        const bool rev=s_[i].left>s_[j].left;\n        if(rev) std::swap(i,j);\n\
    \        int a=range_[i].hi,b=range_[j].lo;\n        std::vector<int> result;result.reserve(static_cast<std::size_t>(d)+1);\n\
    \        result.push_back(i);\n        while(a<b) { result.push_back(h_[a].id);a=h_[a].jump;\
    \ }\n        result.push_back(h_[b].id);result.push_back(j);\n        if(rev)\
    \ std::reverse(result.begin(),result.end());\n        return result;\n    }\n\
    };\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/IntervalGraphDistanceIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/IntervalGraphDistanceIndex.hpp.html\n\
    #include \"../../daily/graph/IntervalGraphColoring.hpp\"\n#include <algorithm>\n\
    #include <limits>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Exact hop\
    \ distances in the (implicit, undirected) intersection graph.\n// Uses inclusion-maximal\
    \ intervals and an ordered forest of farthest jumps.\nclass IntervalGraphDistanceIndex\
    \ {\n    using Interval=eez::daily::ColorInterval;\n    using Overlap=eez::daily::IntervalOverlap;\n\
    \    struct NeighborRange { int lo=-1, hi=-1; };\n    struct Label { int id=0,\
    \ jump=0, root=0, depth=0, tin=0; };\n    std::vector<Interval> s_;\n    std::vector<NeighborRange>\
    \ range_;\n    std::vector<Label> h_;\n    bool closed_;\n\n    bool meets(std::int64_t\
    \ l,std::int64_t r) const noexcept { return closed_?l<=r:l<r; }\n    void check(int\
    \ i) const {\n        if (i<0 || static_cast<std::size_t>(i)>=s_.size()) throw\
    \ std::out_of_range(\"interval graph vertex\");\n    }\n    // Precondition: i\
    \ is to the left of j, and these nonempty intervals are disjoint.\n    int via_maximal(int\
    \ i,int j) const {\n        int a=range_[i].hi,b=range_[j].lo;\n        if(h_[a].root!=h_[b].root)\
    \ return -1;\n        return a>=b?2:2+(h_[a].depth-h_[b].depth)+(h_[a].tin<h_[b].tin);\n\
    \    }\npublic:\n    explicit IntervalGraphDistanceIndex(std::span<const Interval>\
    \ s,Overlap mode=Overlap::HalfOpen)\n        :closed_(mode==Overlap::Closed) {\n\
    \        if(s.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many intervals\");\n        const int\
    \ n=static_cast<int>(s.size());\n        s_.assign(s.begin(),s.end()); range_.resize(n);\n\
    \        std::vector<int> order;\n        for(int i=0;i<n;++i) {\n           \
    \ if(s[i].right<s[i].left) throw std::invalid_argument(\"reversed interval\");\n\
    \            if(meets(s[i].left,s[i].right)) order.push_back(i);\n        }\n\
    \        std::sort(order.begin(),order.end(),[&](int i,int j){\n            if(s[i].left!=s[j].left)\
    \ return s[i].left<s[j].left;\n            if(s[i].right!=s[j].right) return s[i].right>s[j].right;\n\
    \            return i<j;\n        });\n        std::vector<std::int64_t> left,right;\n\
    \        for(int i:order) if(right.empty() || right.back()<s[i].right) {\n   \
    \         h_.push_back(Label{i});left.push_back(s[i].left);right.push_back(s[i].right);\n\
    \        }\n        const int m=static_cast<int>(h_.size());\n        int lo=0;\n\
    \        for(int i:order) {\n            while(!meets(s[i].left,right[lo])) ++lo;\n\
    \            auto end=closed_?std::upper_bound(left.begin(),left.end(),s[i].right)\n\
    \                            :std::lower_bound(left.begin(),left.end(),s[i].right);\n\
    \            range_[i]={lo,static_cast<int>(end-left.begin())-1};\n        }\n\
    \        // Head insertion with increasing child ID gives descending child lists;\n\
    \        // pushing those lists onto a LIFO stack visits children in ascending\
    \ order.\n        std::vector<int> head(m,-1),next(m,-1),stack;\n        for(int\
    \ i=0;i<m;++i) {\n            int p=h_[i].jump=range_[h_[i].id].hi;\n        \
    \    if(p!=i) { next[i]=head[p]; head[p]=i; }\n        }\n        int timer=0;\n\
    \        for(int i=0;i<m;++i) if(h_[i].jump==i) {\n            h_[i].root=i; stack.push_back(i);\n\
    \            while(!stack.empty()) {\n                int u=stack.back();stack.pop_back();h_[u].tin=timer++;\n\
    \                for(int v=head[u];v!=-1;v=next[v]) {\n                    h_[v].root=i;h_[v].depth=h_[u].depth+1;stack.push_back(v);\n\
    \                }\n            }\n        }\n    }\n    // 0 for the same vertex,\
    \ -1 for vertices in different components.\n    int distance(int i,int j) const\
    \ {\n        check(i);check(j);\n        if(i==j) return 0;\n        if(range_[i].hi<0\
    \ || range_[j].hi<0) return -1;\n        if(s_[i].left>s_[j].left) std::swap(i,j);\n\
    \        return meets(s_[j].left,s_[i].right)?1:via_maximal(i,j);\n    }\n   \
    \ // Original input indices, in traversal order. Empty iff unreachable.\n    std::vector<int>\
    \ shortest_path(int i,int j) const {\n        const int d=distance(i,j);\n   \
    \     if(d<0) return {};\n        if(d==0) return {i};\n        if(d==1) return\
    \ {i,j};\n        const bool rev=s_[i].left>s_[j].left;\n        if(rev) std::swap(i,j);\n\
    \        int a=range_[i].hi,b=range_[j].lo;\n        std::vector<int> result;result.reserve(static_cast<std::size_t>(d)+1);\n\
    \        result.push_back(i);\n        while(a<b) { result.push_back(h_[a].id);a=h_[a].jump;\
    \ }\n        result.push_back(h_[b].id);result.push_back(j);\n        if(rev)\
    \ std::reverse(result.begin(),result.end());\n        return result;\n    }\n\
    };\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/graph/IntervalGraphColoring.hpp
  isVerificationFile: false
  path: fast/graph/IntervalGraphDistanceIndex.hpp
  requiredBy:
  - tests/interval_graph_distance_index.cpp
  - benchmarks/interval_graph_distance_index.cpp
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/IntervalGraphDistanceIndex.hpp
layout: document
title: "\u533A\u9593\u30B0\u30E9\u30D5\u306E\u6700\u77ED\u8DDD\u96E2\u3068\u7D4C\u8DEF\
  \u5FA9\u5143"
---

## 問題

$N$ 個の区間が与えられる。重なる 2 区間の間を 1 回で移動できるとき、指定した 2 区間間の**最少移動回数**を求める。区間の包含・重複を許し、辺を列挙しない。同じ入力に対して何度も問い合わせる場合に使う。

## API

- `eez::fast::IntervalGraphDistanceIndex g(intervals[, mode])`：`eez::daily::ColorInterval{left,right}` の列から構築する。端点は符号付き 64 bit。
- `IntervalOverlap::HalfOpen`（既定）は $[l,r)$。端だけ接する 2 区間はつながらず、空区間は孤立する。`IntervalOverlap::Closed` は $[l,r]$。端で接すれば移動でき、$[l,l]$ は 1 点を持つ。
- `distance(i,j)`：0 始まりの入力番号を渡す。同じ頂点なら 0、到達不能なら −1。
- `shortest_path(i,j)`：最短経路を入力番号の列で返す。両端を含み、到達不能なら空。同長の経路はどれでもよい。
- $l>r$ は `invalid_argument`、無効な番号は `out_of_range`。頂点数は `INT_MAX` 以下。

~~~cpp
#include "fast/graph/IntervalGraphDistanceIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const ColorInterval s[]{ {0,2}, {2,4}, {4,6}, {5,5}, {9,10} };
    const eez::fast::IntervalGraphDistanceIndex closed(s,IntervalOverlap::Closed);
    assert(closed.distance(0,3)==3);             // [0,2]→[2,4]→[4,6]→[5,5]
    assert(closed.shortest_path(3,0)==std::vector<int>({3,2,1,0}));
    assert(closed.distance(0,4)==-1);
    const eez::fast::IntervalGraphDistanceIndex half_open(s);
    assert(half_open.distance(0,1)==-1);         // 端点 2 で接するだけ
}
~~~

## 計算量

| 操作 | 時間 | 追加空間 |
|---|---|---|
| 構築 | $O(N\log N)$ | $O(N)$ |
| 距離 | $O(1)$ | $O(1)$ |
| 経路復元 | 経路上の頂点数に比例（到達不能なら $O(1)$） | 出力のみ |

## 仕組み

**極大区間に絞る。** 空でない区間を左端の昇順、同じ左端なら右端の降順で並べる。右端の最大値を更新したものだけを残すと、互いに包含しない区間が残り、左右の端点がどちらも狭義単調増加する。最短経路の内部の区間を、それを含む極大区間で置き換えても、前後との交わりは消えない。

交わらない区間 $x,y$ を左から右に結ぶとする。最初の一手には $x$ と交わる最も右の極大区間 $a$、最後の一手の直前には $y$ と交わる最も左の極大区間 $b$ を使えばよい。より右から出発するほど同じ移動回数で進める右端は左には戻らず、より左の到着目標に届くのに必要な手数は増えないからである。$a\ge b$ なら共通の極大区間を 1 つ挟んで距離 2。$a<b$ なら極大区間間の距離に 2 を加える（別成分なら到達不能）。

**極大区間間の距離を定数時間にする。** 各極大区間 $i$ と交わる最も右の極大区間を $p(i)$ とする。これは単調非減少で、連結成分の右端以外では $p(i)>i$。$p(i)$ を親にした木では、右への 1 手で到達できる最遠位置が親になる。したがって $a<b$ の距離は、親を何回たどると初めて位置 $b$ 以上になるかに等しい。

親の位置が単調なので、右の頂点ほど深さは大きくならない。木の子を区間順に DFS し、深さ $d_i$ と先行順番号 $t_i$ を記録する。同じ木で $a<b$ のとき、同じ深さにある頂点の位置順は先行順と一致する（親の位置が単調で、兄弟も位置順）。$a$ を $b$ と同じ深さまで持ち上げた先が $b$ より左なら、もう 1 手が要る。これは $t_a<t_b$ と等しいので距離は $d_a-d_b+[t_a<t_b]$ になる。経路が必要なら、次の最遠位置が $b$ 以上になるまで親をたどり、最後に $b$ を選ぶ。

関連研究：[Gavoille–Paul, Optimal Distance Labeling for Interval Graphs and Related Graph Families](https://doi.org/10.1137/050635006)。本実装は端点列を受け取る索引で、任意のグラフが区間グラフかの認識や、論文の最適ビット数のラベルは提供しない。

## 実測例

同じ極大区間へのジャンプを二分累乗法で求める比較実装と照合した。GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。入力生成を除き、構築と距離問い合わせの合計時間。

| 入力（12 万区間、60 万組） | 二分累乗法 | 本実装 |
|---|---:|---:|
| 一様な連鎖（全区間が極大） | 509 ms | 67.5 ms |
| 長さが不均一な連鎖 | 327 ms | 47.7 ms |
| 包含を含む連鎖 | 235 ms | 47.3 ms |
| 成分が分かれた疎な区間群 | 54.2 ms | 44.0 ms |
| 閉区間が端で接する密な群 | 111 ms | 35.4 ms |

64 区間・問い合わせ 4 組では本実装の方が遅かった（約 4 µs 対 11 µs）。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/interval_graph_distance_index.cpp)。
