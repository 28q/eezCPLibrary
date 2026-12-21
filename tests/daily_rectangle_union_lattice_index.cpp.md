---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/RectangleUnionLatticeIndex.hpp
    title: "\u9577\u65B9\u5F62\u306E\u548C\u96C6\u5408\u306E\u683C\u5B50\u70B9\u9806\
      \u4F4D\u3068\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ namespace eez::daily\n#line 2 \"tests/daily_rectangle_union_lattice_index.cpp\"\
    \n#include <cassert>\n#include <random>\nusing R=eez::daily::RectangleUnionLatticeIndex;\n\
    using I=R::I;\nusing U=R::U;\nvoid check(const std::vector<R::Rectangle>& rect)\
    \ {\n    const R index(rect);\n    std::vector<R::Point> points;\n    for (I x=-7;x<=7;++x)\
    \ for (I y=-7;y<=7;++y)\n        if (std::any_of(rect.begin(),rect.end(),[&](auto\
    \ b){\n                return b.xl<=x && x<b.xr && b.yl<=y && y<b.yr;\n      \
    \      })) points.emplace_back(x,y);\n    assert(index.size()==points.size());\n\
    \    for (U k=0;k<points.size();++k) {\n        auto q=index.kth(k);\n       \
    \ assert(q==points[k] && index.rank(q->first,q->second)==k);\n    }\n    assert(!index.kth(points.size()));\n\
    \    for (I x=-8;x<=8;++x) for (I y=-8;y<=8;++y) {\n        auto p=R::Point{x,y};\n\
    \        auto it=std::lower_bound(points.begin(),points.end(),p);\n        assert(index.contains(x,y)==(it!=points.end()\
    \ && *it==p));\n        assert(index.rank(x,y)==U(it-points.begin()));\n    }\n\
    }\nint main() {\n    std::mt19937 rng(9145);\n    for (int i=0;i<3850;++i) {\n\
    \        std::vector<R::Rectangle> r(rng()%18);\n        for (auto& b:r) {\n \
    \           I x=int(rng()%11)-5,y=int(rng()%11)-5;\n            b={x,x+int(rng()%4),y,y+int(rng()%4)};\n\
    \            if (&b!=r.data() && rng()%7==0) b=r.front();\n        }\n       \
    \ check(r);\n    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    const R::Rectangle wide[]={{lo,hi,0,1}};\n\
    \    const R row(wide);\n    assert(row.size()==max && row.kth(0)==R::Point(lo,0)\
    \ && row.kth(max-1)==R::Point(hi-1,0));\n    assert(row.rank(hi,lo)==max && row.contains(hi-1,0)\
    \ && !row.contains(hi,0));\n    const R::Rectangle tall[]={{-1,0,lo,hi}};\n  \
    \  const R column(tall);\n    assert(column.size()==max && column.kth(max-1)==R::Point(-1,hi-1)\
    \ && column.rank(-1,hi)==max);\n    const R::Rectangle overflow[]={{lo,hi,0,1},{0,1,10,11}};\n\
    \    try { R bad(overflow); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    std::vector<R::Rectangle> large(30000);\n    for (int i=0;i<30000;++i)\
    \ large[i]={2*i,2*i+1,i,i+2};\n    const R sparse(large);\n    assert(sparse.size()==60000\
    \ && sparse.kth(59998)==R::Point(59998,29999));\n    assert(sparse.rank(59997,0)==59998\
    \ && sparse.rank(59998,30000)==59999);\n}\n"
  code: "#include \"../daily/geometry/RectangleUnionLatticeIndex.hpp\"\n#include <cassert>\n\
    #include <random>\nusing R=eez::daily::RectangleUnionLatticeIndex;\nusing I=R::I;\n\
    using U=R::U;\nvoid check(const std::vector<R::Rectangle>& rect) {\n    const\
    \ R index(rect);\n    std::vector<R::Point> points;\n    for (I x=-7;x<=7;++x)\
    \ for (I y=-7;y<=7;++y)\n        if (std::any_of(rect.begin(),rect.end(),[&](auto\
    \ b){\n                return b.xl<=x && x<b.xr && b.yl<=y && y<b.yr;\n      \
    \      })) points.emplace_back(x,y);\n    assert(index.size()==points.size());\n\
    \    for (U k=0;k<points.size();++k) {\n        auto q=index.kth(k);\n       \
    \ assert(q==points[k] && index.rank(q->first,q->second)==k);\n    }\n    assert(!index.kth(points.size()));\n\
    \    for (I x=-8;x<=8;++x) for (I y=-8;y<=8;++y) {\n        auto p=R::Point{x,y};\n\
    \        auto it=std::lower_bound(points.begin(),points.end(),p);\n        assert(index.contains(x,y)==(it!=points.end()\
    \ && *it==p));\n        assert(index.rank(x,y)==U(it-points.begin()));\n    }\n\
    }\nint main() {\n    std::mt19937 rng(9145);\n    for (int i=0;i<3850;++i) {\n\
    \        std::vector<R::Rectangle> r(rng()%18);\n        for (auto& b:r) {\n \
    \           I x=int(rng()%11)-5,y=int(rng()%11)-5;\n            b={x,x+int(rng()%4),y,y+int(rng()%4)};\n\
    \            if (&b!=r.data() && rng()%7==0) b=r.front();\n        }\n       \
    \ check(r);\n    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    constexpr U max=std::numeric_limits<U>::max();\n    const R::Rectangle wide[]={{lo,hi,0,1}};\n\
    \    const R row(wide);\n    assert(row.size()==max && row.kth(0)==R::Point(lo,0)\
    \ && row.kth(max-1)==R::Point(hi-1,0));\n    assert(row.rank(hi,lo)==max && row.contains(hi-1,0)\
    \ && !row.contains(hi,0));\n    const R::Rectangle tall[]={{-1,0,lo,hi}};\n  \
    \  const R column(tall);\n    assert(column.size()==max && column.kth(max-1)==R::Point(-1,hi-1)\
    \ && column.rank(-1,hi)==max);\n    const R::Rectangle overflow[]={{lo,hi,0,1},{0,1,10,11}};\n\
    \    try { R bad(overflow); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    std::vector<R::Rectangle> large(30000);\n    for (int i=0;i<30000;++i)\
    \ large[i]={2*i,2*i+1,i,i+2};\n    const R sparse(large);\n    assert(sparse.size()==60000\
    \ && sparse.kth(59998)==R::Point(59998,29999));\n    assert(sparse.rank(59997,0)==59998\
    \ && sparse.rank(59998,30000)==59999);\n}\n"
  dependsOn:
  - daily/geometry/RectangleUnionLatticeIndex.hpp
  isVerificationFile: false
  path: tests/daily_rectangle_union_lattice_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rectangle_union_lattice_index.cpp
layout: document
redirect_from:
- /library/tests/daily_rectangle_union_lattice_index.cpp
- /library/tests/daily_rectangle_union_lattice_index.cpp.html
title: tests/daily_rectangle_union_lattice_index.cpp
---
