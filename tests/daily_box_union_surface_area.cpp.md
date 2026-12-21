---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/BoxUnionSurfaceArea.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u8868\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/geometry/BoxUnionVolume.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u4F53\u7A4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/BoxUnionSurfaceArea.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionSurfaceArea.hpp.html\n\
    #line 2 \"daily/geometry/BoxUnionVolume.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionVolume.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};\n\
    \ninline std::uint64_t box_union_volume(std::span<const AxisAlignedBox3> boxes){\n\
    \    using I=std::int64_t;\n    using U=std::uint64_t;\n    struct Event{I x;bool\
    \ enter;std::size_t box;};\n    std::vector<I> z;\n    std::vector<Event> ex,ey;\n\
    \    for(std::size_t i=0;i<boxes.size();++i){\n        auto b=boxes[i];\n    \
    \    if(b.xl>b.xr||b.yl>b.yr||b.zl>b.zr)throw std::invalid_argument(\"reversed\
    \ box bounds\");\n        if(b.xl==b.xr||b.yl==b.yr||b.zl==b.zr)continue;\n  \
    \      ex.push_back({b.xl,true,i});ex.push_back({b.xr,false,i});\n        ey.push_back({b.yl,true,i});ey.push_back({b.yr,false,i});\n\
    \        z.push_back(b.zl);z.push_back(b.zr);\n    }\n    if(ex.empty())return\
    \ 0;\n    const auto order=[](Event a,Event b){return std::tie(a.x,a.enter,a.box)<std::tie(b.x,b.enter,b.box);};\n\
    \    std::sort(ex.begin(),ex.end(),order);std::sort(ey.begin(),ey.end(),order);\n\
    \    std::sort(z.begin(),z.end());z.erase(std::unique(z.begin(),z.end()),z.end());\n\
    \    const auto n=z.size()-1;\n    if(n>std::vector<U>{}.max_size()/4)throw std::length_error(\"\
    box coordinates too large\");\n    struct Run{std::size_t l,r;};\n    std::vector<Run>\
    \ zs(boxes.size());\n    for(std::size_t i=0;i<boxes.size();++i){\n        zs[i]={static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zl)-z.begin()),\n\
    \               static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zr)-z.begin())};\n\
    \    }\n    std::vector<std::size_t> covers(4*n);\n    std::vector<U> width(4*n);\n\
    \    const auto mark=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,\n\
    \                        std::size_t ql,std::size_t qr,bool enter)->void{\n  \
    \      if(qr<=l||r<=ql)return;\n        if(ql<=l&&r<=qr){if(enter)++covers[v];else\
    \ --covers[v];}\n        else{\n            auto m=l+(r-l)/2;\n            self(self,2*v,l,m,ql,qr,enter);self(self,2*v+1,m,r,ql,qr,enter);\n\
    \        }\n        if(covers[v])width[v]=U(z[r])-U(z[l]);\n        else width[v]=r-l==1?0:width[2*v]+width[2*v+1];\n\
    \    };\n    const auto add_product=[](U& sum,U a,U b){\n        if(a&&b>(std::numeric_limits<U>::max()-sum)/a)\n\
    \            throw std::overflow_error(\"box union volume\");\n        sum+=a*b;\n\
    \    };\n    std::vector<bool> active(boxes.size());\n    const auto section=[&]{\n\
    \        std::fill(covers.begin(),covers.end(),0);\n        std::fill(width.begin(),width.end(),0);\n\
    \        U area=0;\n        I prev=ey.front().x;\n        for(auto e:ey)if(active[e.box]){\n\
    \            add_product(area,width[1],U(e.x)-U(prev));\n            auto [l,r]=zs[e.box];\n\
    \            mark(mark,1,0,n,l,r,e.enter);\n            prev=e.x;\n        }\n\
    \        return area;\n    };\n    U volume=0;\n    for(std::size_t i=0;i<ex.size();){\n\
    \        auto x=ex[i].x;\n        do{auto e=ex[i++];active[e.box]=e.enter;}while(i<ex.size()&&ex[i].x==x);\n\
    \        if(i<ex.size())add_product(volume,section(),U(ex[i].x)-U(x));\n    }\n\
    \    return volume;\n}\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/BoxUnionSurfaceArea.hpp\"\
    \n#include <array>\n#line 12 \"daily/geometry/BoxUnionSurfaceArea.hpp\"\n\nnamespace\
    \ eez::daily {\n\ninline std::uint64_t box_union_surface_area(std::span<const\
    \ AxisAlignedBox3> input) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Z=std::size_t;\n    struct Box { std::array<I,3> lo,hi; };\n    std::vector<Box>\
    \ boxes;\n    for (auto [xl,xr,yl,yr,zl,zr]:input) {\n        if (xl>xr || yl>yr\
    \ || zl>zr) throw std::invalid_argument(\"inverted surface box bounds\");\n  \
    \      if (xl<xr && yl<yr && zl<zr) boxes.push_back({{xl,yl,zl},{xr,yr,zr}});\n\
    \    }\n    if (boxes.empty()) return 0;\n    const auto n=boxes.size();\n   \
    \ auto sort_unique=[](auto& v) {\n        std::sort(v.begin(),v.end());\n    \
    \    v.erase(std::unique(v.begin(),v.end()),v.end());\n    };\n    struct Event\
    \ { I y; Z box; bool enter; };\n    struct Node { std::array<Z,2> cover{}; std::array<U,2>\
    \ len{}; U both=0; };\n    U answer=0;\n    for (Z x=0;x<3;++x) {\n        const\
    \ auto y=(x+1)%3,z=(x+2)%3;\n        std::vector<I> planes,zs;\n        std::vector<Event>\
    \ edges;\n        for (Z i=0;i<n;++i) {\n            const auto b=boxes[i];\n\
    \            planes.push_back(b.lo[x]); planes.push_back(b.hi[x]);\n         \
    \   zs.push_back(b.lo[z]); zs.push_back(b.hi[z]);\n            edges.push_back({b.lo[y],i,true});\
    \ edges.push_back({b.hi[y],i,false});\n        }\n        sort_unique(planes);\
    \ sort_unique(zs);\n        std::sort(edges.begin(),edges.end(),[](Event a,Event\
    \ b){return a.y<b.y;});\n        std::vector<std::array<Z,2>> ends(n);\n     \
    \   for (Z i=0;i<n;++i)\n            ends[i]={Z(std::lower_bound(zs.begin(),zs.end(),boxes[i].lo[z])-zs.begin()),\n\
    \                     Z(std::lower_bound(zs.begin(),zs.end(),boxes[i].hi[z])-zs.begin())};\n\
    \        std::vector<Node> tree;\n        const auto intervals=zs.size()-1;\n\
    \        if (intervals>tree.max_size()/4) throw std::length_error(\"surface coverage\
    \ tree too large\");\n        tree.resize(4*intervals);\n        std::vector<unsigned\
    \ char> flags(n);\n        auto update=[&](auto&& self,Z v,Z l,Z r,Z a,Z b,unsigned\
    \ mask,bool enter)->void {\n            if (r<=a || b<=l) return;\n          \
    \  auto& q=tree[v];\n            const bool leaf=r-l==1;\n            if (a<=l\
    \ && r<=b) {\n                for (unsigned k=0;k<2;++k) if ((mask>>k)&1U) {\n\
    \                    if (enter) ++q.cover[k]; else --q.cover[k];\n           \
    \     }\n            } else {\n                const auto m=l+(r-l)/2;\n     \
    \           self(self,2*v,l,m,a,b,mask,enter);\n                self(self,2*v+1,m,r,a,b,mask,enter);\n\
    \            }\n            const auto width=U(zs[r])-U(zs[l]);\n            for\
    \ (unsigned k=0;k<2;++k)\n                q.len[k]=q.cover[k]?width:leaf?0:tree[2*v].len[k]+tree[2*v+1].len[k];\n\
    \            if (q.cover[0]) q.both=q.len[1];\n            else if (q.cover[1])\
    \ q.both=q.len[0];\n            else q.both=leaf?0:tree[2*v].both+tree[2*v+1].both;\n\
    \        };\n        for (const auto p:planes) {\n            for (Z i=0;i<n;++i)\
    \ {\n                const auto b=boxes[i];\n                flags[i]=unsigned(b.lo[x]<p\
    \ && p<=b.hi[x])+2*unsigned(b.lo[x]<=p && p<b.hi[x]);\n            }\n       \
    \     // Every event inserted in this pass is removed, so the tree starts and\
    \ ends empty.\n            I prev=edges.front().y;\n            for (const auto\
    \ e:edges) if (auto mask=flags[e.box]) {\n                const auto& q=tree[1];\n\
    \                const U diff=(q.len[0]-q.both)+(q.len[1]-q.both);\n         \
    \       const U height=U(e.y)-U(prev);\n                if (diff && height>(std::numeric_limits<U>::max()-answer)/diff)\n\
    \                    throw std::overflow_error(\"box union surface area exceeds\
    \ uint64\");\n                answer+=height*diff;\n                const auto\
    \ [a,b]=ends[e.box];\n                update(update,1,0,intervals,a,b,mask,e.enter);\n\
    \                prev=e.y;\n            }\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_box_union_surface_area.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <set>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\nU brute(std::span<const AxisAlignedBox3>\
    \ boxes) {\n    std::set<std::array<I,3>> cells;\n    for (auto [xl,xr,yl,yr,zl,zr]:boxes)\n\
    \        for (I x=xl;x<xr;++x) for (I y=yl;y<yr;++y) for (I z=zl;z<zr;++z) cells.insert({x,y,z});\n\
    \    U area=0;\n    for (auto p:cells) for (int axis=0;axis<3;++axis) for (I d:{-1,1})\
    \ {\n        auto q=p; q[axis]+=d;\n        area+=!cells.contains(q);\n    }\n\
    \    return area;\n}\nint main() {\n    const AxisAlignedBox3 shell[]={\n    \
    \    {0,1,0,3,0,3},{2,3,0,3,0,3},{1,2,0,1,0,3},{1,2,2,3,0,3},{1,2,1,2,0,1},{1,2,1,2,2,3}};\n\
    \    assert(box_union_surface_area(shell)==60);\n    std::mt19937 rng(22931);\n\
    \    for (int i=0;i<3650;++i) {\n        std::vector<AxisAlignedBox3> boxes(rng()%17);\n\
    \        for (auto& b:boxes) {\n            I x=int(rng()%8)-4,y=int(rng()%8)-4,z=int(rng()%8)-4;\n\
    \            b={x,x+int(rng()%4),y,y+int(rng()%4),z,z+int(rng()%4)};\n       \
    \     if (&b!=boxes.data() && rng()%5==0) b=boxes.front();\n        }\n      \
    \  assert(box_union_surface_area(boxes)==brute(boxes));\n    }\n    constexpr\
    \ I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max(),w=(I{1}<<62)-1;\n\
    \    const AxisAlignedBox3 giant[]={{lo,lo+w,hi-1,hi,lo,lo+1}};\n    assert(box_union_surface_area(giant)==std::numeric_limits<U>::max()-1);\n\
    \    const AxisAlignedBox3 overflow[]={{lo,lo+w+1,hi-1,hi,lo,lo+1}};\n    try\
    \ { box_union_surface_area(overflow); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    const AxisAlignedBox3 invalid[]={{1,0,0,0,0,0}};\n    try { box_union_surface_area(invalid);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    std::vector<AxisAlignedBox3>\
    \ stacked;\n    for (int i=0;i<650;++i) stacked.push_back({0,1,0,1,i,i+1});\n\
    \    assert(box_union_surface_area(stacked)==2602);\n}\n"
  code: "#include \"../daily/geometry/BoxUnionSurfaceArea.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nU brute(std::span<const AxisAlignedBox3> boxes) {\n  \
    \  std::set<std::array<I,3>> cells;\n    for (auto [xl,xr,yl,yr,zl,zr]:boxes)\n\
    \        for (I x=xl;x<xr;++x) for (I y=yl;y<yr;++y) for (I z=zl;z<zr;++z) cells.insert({x,y,z});\n\
    \    U area=0;\n    for (auto p:cells) for (int axis=0;axis<3;++axis) for (I d:{-1,1})\
    \ {\n        auto q=p; q[axis]+=d;\n        area+=!cells.contains(q);\n    }\n\
    \    return area;\n}\nint main() {\n    const AxisAlignedBox3 shell[]={\n    \
    \    {0,1,0,3,0,3},{2,3,0,3,0,3},{1,2,0,1,0,3},{1,2,2,3,0,3},{1,2,1,2,0,1},{1,2,1,2,2,3}};\n\
    \    assert(box_union_surface_area(shell)==60);\n    std::mt19937 rng(22931);\n\
    \    for (int i=0;i<3650;++i) {\n        std::vector<AxisAlignedBox3> boxes(rng()%17);\n\
    \        for (auto& b:boxes) {\n            I x=int(rng()%8)-4,y=int(rng()%8)-4,z=int(rng()%8)-4;\n\
    \            b={x,x+int(rng()%4),y,y+int(rng()%4),z,z+int(rng()%4)};\n       \
    \     if (&b!=boxes.data() && rng()%5==0) b=boxes.front();\n        }\n      \
    \  assert(box_union_surface_area(boxes)==brute(boxes));\n    }\n    constexpr\
    \ I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max(),w=(I{1}<<62)-1;\n\
    \    const AxisAlignedBox3 giant[]={{lo,lo+w,hi-1,hi,lo,lo+1}};\n    assert(box_union_surface_area(giant)==std::numeric_limits<U>::max()-1);\n\
    \    const AxisAlignedBox3 overflow[]={{lo,lo+w+1,hi-1,hi,lo,lo+1}};\n    try\
    \ { box_union_surface_area(overflow); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    const AxisAlignedBox3 invalid[]={{1,0,0,0,0,0}};\n    try { box_union_surface_area(invalid);\
    \ assert(false); } catch (const std::invalid_argument&) {}\n    std::vector<AxisAlignedBox3>\
    \ stacked;\n    for (int i=0;i<650;++i) stacked.push_back({0,1,0,1,i,i+1});\n\
    \    assert(box_union_surface_area(stacked)==2602);\n}\n"
  dependsOn:
  - daily/geometry/BoxUnionSurfaceArea.hpp
  - daily/geometry/BoxUnionVolume.hpp
  isVerificationFile: false
  path: tests/daily_box_union_surface_area.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_box_union_surface_area.cpp
layout: document
redirect_from:
- /library/tests/daily_box_union_surface_area.cpp
- /library/tests/daily_box_union_surface_area.cpp.html
title: tests/daily_box_union_surface_area.cpp
---
