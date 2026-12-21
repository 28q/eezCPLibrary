---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rectangle_union_lattice_index.cpp
    title: tests/daily_rectangle_union_lattice_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/RectangleUnionLatticeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleUnionLatticeIndex.hpp
  bundledCode: "#line 2 \"daily/geometry/RectangleUnionLatticeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleUnionLatticeIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass RectangleUnionLatticeIndex\
    \ {\npublic:\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    using\
    \ Point=std::pair<I,I>;\n    struct Rectangle { I xl,xr,yl,yr; };\nprivate:\n\
    \    using Z=std::size_t;\n    struct Node { Z left=0,right=0,cover=0; U length=0;\
    \ };\n    struct Slab { I xl,xr; Z root; U before,after; };\n    std::vector<I>\
    \ ys_;\n    std::vector<Node> tree_{Node{}};\n    std::vector<Slab> slabs_;\n\n\
    \    static U gap(I hi,I lo) { return U(hi)-U(lo); }\n    static I add(I lo,U\
    \ offset) {\n        if (lo>=0) return lo+I(offset);\n        const U magnitude=0-U(lo);\n\
    \        return offset>=magnitude?I(offset-magnitude):lo+I(offset);\n    }\n \
    \   Z change(Z v,Z l,Z r,Z a,Z b,bool start) {\n        if (b<=l || r<=a) return\
    \ v;\n        auto node=tree_[v];\n        if (a<=l && r<=b) {\n            if\
    \ (start) ++node.cover;\n            else --node.cover; // The corresponding start\
    \ has the same canonical range.\n        } else {\n            const auto m=l+(r-l)/2;\n\
    \            node.left=change(node.left,l,m,a,b,start);\n            node.right=change(node.right,m,r,a,b,start);\n\
    \        }\n        node.length=node.cover?gap(ys_[r],ys_[l]):tree_[node.left].length+tree_[node.right].length;\n\
    \        if (!node.cover && !node.left && !node.right) return 0;\n        tree_.push_back(node);\n\
    \        return tree_.size()-1;\n    }\n    U smaller_y(Z v,Z l,Z r,I y) const\
    \ {\n        if (!v || y<=ys_[l]) return 0;\n        const auto& node=tree_[v];\n\
    \        if (y>=ys_[r]) return node.length;\n        if (node.cover) return gap(y,ys_[l]);\n\
    \        const auto m=l+(r-l)/2;\n        return smaller_y(node.left,l,m,y)+smaller_y(node.right,m,r,y);\n\
    \    }\n    I kth_y(Z v,U k) const {\n        for (Z l=0,r=ys_.size()-1;;) {\n\
    \            const auto& node=tree_[v];\n            if (node.cover) return add(ys_[l],k);\n\
    \            const auto m=l+(r-l)/2;\n            const U before=tree_[node.left].length;\n\
    \            if (k<before) {v=node.left; r=m;}\n            else {k-=before; v=node.right;\
    \ l=m;}\n        }\n    }\n    const Slab* before_or_at(I x) const {\n       \
    \ const auto i=std::upper_bound(slabs_.begin(),slabs_.end(),x,\n            [](I\
    \ p,const Slab& s){return p<s.xl;});\n        return i==slabs_.begin()?nullptr:&*(i-1);\n\
    \    }\n\npublic:\n    explicit RectangleUnionLatticeIndex(std::span<const Rectangle>\
    \ rectangles) {\n        struct Event { I x,yl,yr; bool start; };\n        std::vector<Event>\
    \ events;\n        for (auto [xl,xr,yl,yr]:rectangles) {\n            if (xl>xr\
    \ || yl>yr) throw std::invalid_argument(\"inverted rectangle union bounds\");\n\
    \            if (xl==xr || yl==yr) continue;\n            ys_.push_back(yl); ys_.push_back(yr);\n\
    \            events.push_back({xl,yl,yr,true});\n            events.push_back({xr,yl,yr,false});\n\
    \        }\n        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        std::sort(events.begin(),events.end(),[](Event a,Event b){return a.x<b.x;});\n\
    \        Z root=0;\n        U sum=0;\n        for (Z i=0;i<events.size();) {\n\
    \            const I x=events[i].x;\n            do {\n                const auto\
    \ e=events[i++];\n                const auto a=std::lower_bound(ys_.begin(),ys_.end(),e.yl)-ys_.begin();\n\
    \                const auto b=std::lower_bound(ys_.begin(),ys_.end(),e.yr)-ys_.begin();\n\
    \                root=change(root,0,ys_.size()-1,a,b,e.start);\n            }\
    \ while (i<events.size() && events[i].x==x);\n            const auto len=tree_[root].length;\n\
    \            if (i<events.size() && len) {\n                const I xr=events[i].x;\n\
    \                const U w=gap(xr,x);\n                if (w>(std::numeric_limits<U>::max()-sum)/len)\n\
    \                    throw std::overflow_error(\"rectangle union count exceeds\
    \ uint64\");\n                slabs_.push_back({x,xr,root,sum,sum+w*len});\n \
    \               sum+=w*len;\n            }\n        }\n    }\n    U size() const\
    \ { return slabs_.empty()?0:slabs_.back().after; }\n\n    U rank(I x,I y) const\
    \ {\n        const auto s=before_or_at(x);\n        if (!s) return 0;\n      \
    \  if (s->xr<=x) return s->after;\n        return s->before+gap(x,s->xl)*tree_[s->root].length+smaller_y(s->root,0,ys_.size()-1,y);\n\
    \    }\n    bool contains(I x,I y) const {\n        const auto s=before_or_at(x);\n\
    \        if (!s || s->xr<=x || y<ys_.front() || y>=ys_.back()) return false;\n\
    \        Z v=s->root,l=0,r=ys_.size()-1;\n        while (v) {\n            const\
    \ auto& a=tree_[v];\n            if (a.cover) return true;\n            const\
    \ auto m=l+(r-l)/2;\n            if (y<ys_[m]) {v=a.left; r=m;}\n            else\
    \ {v=a.right; l=m;}\n        }\n        return false;\n    }\n    std::optional<Point>\
    \ kth(U k) const {\n        if (k>=size()) return std::nullopt;\n        const\
    \ auto& s=*std::partition_point(slabs_.begin(),slabs_.end(),\n            [k](const\
    \ Slab& slab){return slab.after<=k;});\n        const auto j=k-s.before,len=tree_[s.root].length;\n\
    \        return Point{add(s.xl,j/len),kth_y(s.root,j%len)};\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleUnionLatticeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/RectangleUnionLatticeIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass RectangleUnionLatticeIndex\
    \ {\npublic:\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    using\
    \ Point=std::pair<I,I>;\n    struct Rectangle { I xl,xr,yl,yr; };\nprivate:\n\
    \    using Z=std::size_t;\n    struct Node { Z left=0,right=0,cover=0; U length=0;\
    \ };\n    struct Slab { I xl,xr; Z root; U before,after; };\n    std::vector<I>\
    \ ys_;\n    std::vector<Node> tree_{Node{}};\n    std::vector<Slab> slabs_;\n\n\
    \    static U gap(I hi,I lo) { return U(hi)-U(lo); }\n    static I add(I lo,U\
    \ offset) {\n        if (lo>=0) return lo+I(offset);\n        const U magnitude=0-U(lo);\n\
    \        return offset>=magnitude?I(offset-magnitude):lo+I(offset);\n    }\n \
    \   Z change(Z v,Z l,Z r,Z a,Z b,bool start) {\n        if (b<=l || r<=a) return\
    \ v;\n        auto node=tree_[v];\n        if (a<=l && r<=b) {\n            if\
    \ (start) ++node.cover;\n            else --node.cover; // The corresponding start\
    \ has the same canonical range.\n        } else {\n            const auto m=l+(r-l)/2;\n\
    \            node.left=change(node.left,l,m,a,b,start);\n            node.right=change(node.right,m,r,a,b,start);\n\
    \        }\n        node.length=node.cover?gap(ys_[r],ys_[l]):tree_[node.left].length+tree_[node.right].length;\n\
    \        if (!node.cover && !node.left && !node.right) return 0;\n        tree_.push_back(node);\n\
    \        return tree_.size()-1;\n    }\n    U smaller_y(Z v,Z l,Z r,I y) const\
    \ {\n        if (!v || y<=ys_[l]) return 0;\n        const auto& node=tree_[v];\n\
    \        if (y>=ys_[r]) return node.length;\n        if (node.cover) return gap(y,ys_[l]);\n\
    \        const auto m=l+(r-l)/2;\n        return smaller_y(node.left,l,m,y)+smaller_y(node.right,m,r,y);\n\
    \    }\n    I kth_y(Z v,U k) const {\n        for (Z l=0,r=ys_.size()-1;;) {\n\
    \            const auto& node=tree_[v];\n            if (node.cover) return add(ys_[l],k);\n\
    \            const auto m=l+(r-l)/2;\n            const U before=tree_[node.left].length;\n\
    \            if (k<before) {v=node.left; r=m;}\n            else {k-=before; v=node.right;\
    \ l=m;}\n        }\n    }\n    const Slab* before_or_at(I x) const {\n       \
    \ const auto i=std::upper_bound(slabs_.begin(),slabs_.end(),x,\n            [](I\
    \ p,const Slab& s){return p<s.xl;});\n        return i==slabs_.begin()?nullptr:&*(i-1);\n\
    \    }\n\npublic:\n    explicit RectangleUnionLatticeIndex(std::span<const Rectangle>\
    \ rectangles) {\n        struct Event { I x,yl,yr; bool start; };\n        std::vector<Event>\
    \ events;\n        for (auto [xl,xr,yl,yr]:rectangles) {\n            if (xl>xr\
    \ || yl>yr) throw std::invalid_argument(\"inverted rectangle union bounds\");\n\
    \            if (xl==xr || yl==yr) continue;\n            ys_.push_back(yl); ys_.push_back(yr);\n\
    \            events.push_back({xl,yl,yr,true});\n            events.push_back({xr,yl,yr,false});\n\
    \        }\n        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        std::sort(events.begin(),events.end(),[](Event a,Event b){return a.x<b.x;});\n\
    \        Z root=0;\n        U sum=0;\n        for (Z i=0;i<events.size();) {\n\
    \            const I x=events[i].x;\n            do {\n                const auto\
    \ e=events[i++];\n                const auto a=std::lower_bound(ys_.begin(),ys_.end(),e.yl)-ys_.begin();\n\
    \                const auto b=std::lower_bound(ys_.begin(),ys_.end(),e.yr)-ys_.begin();\n\
    \                root=change(root,0,ys_.size()-1,a,b,e.start);\n            }\
    \ while (i<events.size() && events[i].x==x);\n            const auto len=tree_[root].length;\n\
    \            if (i<events.size() && len) {\n                const I xr=events[i].x;\n\
    \                const U w=gap(xr,x);\n                if (w>(std::numeric_limits<U>::max()-sum)/len)\n\
    \                    throw std::overflow_error(\"rectangle union count exceeds\
    \ uint64\");\n                slabs_.push_back({x,xr,root,sum,sum+w*len});\n \
    \               sum+=w*len;\n            }\n        }\n    }\n    U size() const\
    \ { return slabs_.empty()?0:slabs_.back().after; }\n\n    U rank(I x,I y) const\
    \ {\n        const auto s=before_or_at(x);\n        if (!s) return 0;\n      \
    \  if (s->xr<=x) return s->after;\n        return s->before+gap(x,s->xl)*tree_[s->root].length+smaller_y(s->root,0,ys_.size()-1,y);\n\
    \    }\n    bool contains(I x,I y) const {\n        const auto s=before_or_at(x);\n\
    \        if (!s || s->xr<=x || y<ys_.front() || y>=ys_.back()) return false;\n\
    \        Z v=s->root,l=0,r=ys_.size()-1;\n        while (v) {\n            const\
    \ auto& a=tree_[v];\n            if (a.cover) return true;\n            const\
    \ auto m=l+(r-l)/2;\n            if (y<ys_[m]) {v=a.left; r=m;}\n            else\
    \ {v=a.right; l=m;}\n        }\n        return false;\n    }\n    std::optional<Point>\
    \ kth(U k) const {\n        if (k>=size()) return std::nullopt;\n        const\
    \ auto& s=*std::partition_point(slabs_.begin(),slabs_.end(),\n            [k](const\
    \ Slab& slab){return slab.after<=k;});\n        const auto j=k-s.before,len=tree_[s.root].length;\n\
    \        return Point{add(s.xl,j/len),kth_y(s.root,j%len)};\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/RectangleUnionLatticeIndex.hpp
  requiredBy:
  - tests/daily_rectangle_union_lattice_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/RectangleUnionLatticeIndex.hpp
layout: document
title: "\u9577\u65B9\u5F62\u306E\u548C\u96C6\u5408\u306E\u683C\u5B50\u70B9\u9806\u4F4D\
  \u3068\u9078\u629E"
---

## 問題

整数座標の軸平行長方形の列に対して、和集合上の格子点を $(x,y)$ の辞書順に並べ、個数・順位・指定順位の格子点を求める。

## API

- `RectangleUnionLatticeIndex(rectangles)`：`Rectangle{xl,xr,yl,yr}` は半開長方形 $[x_l,x_r)\times[y_l,y_r)$。幅または高さ0の長方形は無視する。ただし逆転を先に検査し、いずれかの軸で逆転すれば `std::invalid_argument`。重複領域の点は1回だけ数える。
- `size()`：和集合の格子点数。`contains(x,y)`：所属判定。
- `rank(x,y)`：指定点より辞書順で前にある格子点の個数。指定点は和集合外でもよい。順位はその点自体を含まない個数。
- `kth(k)`：0始まり第 $k$ 位の $(x,y)$。範囲外なら `nullopt`。
- 端点と照会座標は符号付き64ビット全域。ただし、上限を含まないので座標が `INT64_MAX` の点はどの長方形にも含まれない。和集合の格子点数が `UINT64_MAX` を超える場合は `std::overflow_error`。

~~~cpp
#include "daily/geometry/RectangleUnionLatticeIndex.hpp"
#include <cassert>
int main() {
    using R=eez::daily::RectangleUnionLatticeIndex;
    const R::Rectangle rectangles[] = { {0,2,0,2}, {1,3,1,2} };
    const R r(rectangles);
    assert(r.size()==5 && r.rank(1,1)==3 && r.kth(4)==R::Point(2,1));
}
~~~

## 計算量

長方形数 $N\ge2$ で構築時間・領域 $O(N\log N)$。順位・順位選択・所属判定は $O(\log N)$、個数照会は $O(1)$。空の和集合ではどの照会も定数時間。

$x$ 方向の掃引で断面ごとの $y$ 座標の和集合を永続区間木に保持する。隣り合うイベント座標間では断面が変わらないので、区間ごとの断面と累積点数を保持して順位を探す。
