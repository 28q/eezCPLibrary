---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/registered_fenwick2d.cpp\"\
    \n\n#include <cassert>\n#include <climits>\n#include <map>\n#include <random>\n\
    \nstruct Sum {\n    long long x=0,y=0; // no compound assignment/conversion from\
    \ integer needed\n    friend Sum operator+(Sum a,Sum b) { return {a.x+b.x,a.y+b.y};\
    \ }\n    friend Sum operator-(Sum a,Sum b) { return {a.x-b.x,a.y-b.y}; }\n   \
    \ friend bool operator==(Sum,Sum)=default;\n};\nusing BIT=eez::daily::RegisteredFenwick2D<Sum>;\n\
    \nint main() {\n    std::mt19937 rng(680168);\n    auto coord=[&]() -> long long\
    \ {\n        unsigned x=rng()%37;\n        if (x==0) return LLONG_MIN;\n     \
    \   if (x==1) return LLONG_MAX;\n        return int(x)-19;\n    };\n    for (int\
    \ t=0;t<350;++t) {\n        std::vector<BIT::Point> pts;\n        std::map<BIT::Point,Sum>\
    \ ref;\n        int n=rng()%100;\n        for(int i=0;i<n;++i) {\n           \
    \ BIT::Point p{coord(),coord()};\n            pts.push_back(p);\n            ref[p]=Sum{};\n\
    \        }\n        BIT b(pts);\n        for(int i=0;i<220;++i) {\n          \
    \  BIT::Point p{coord(),coord()};\n            if(i%2 && !pts.empty()) p=pts[rng()%pts.size()];\n\
    \            Sum v{int(rng()%100)-50,int(rng()%200)-100};\n            auto it=ref.find(p);\n\
    \            assert(b.add(p.first,p.second,v)==(it!=ref.end()));\n           \
    \ if(it!=ref.end()) it->second=it->second+v;\n            long long l=coord(),r=coord(),d=coord(),u=coord();\n\
    \            if(i%3 && r<l) std::swap(l,r);\n            if(i%3 && u<d) std::swap(d,u);\n\
    \            Sum rect{},prefix{};\n            for(auto [pt,w]:ref) {\n      \
    \          auto [x,y]=pt;\n                if(l<=x && x<r && d<=y && y<u) rect=rect+w;\n\
    \                if(x<r && y<u) prefix=prefix+w;\n            }\n            assert(b.rectangle(l,r,d,u)==rect);\n\
    \            assert(b.prefix(r,u)==prefix);\n        }\n    }\n\n    const std::vector<BIT::Point>\
    \ extremes{{LLONG_MIN,LLONG_MIN},{LLONG_MAX,0},{0,LLONG_MAX}};\n    BIT edge(extremes);\n\
    \    for(auto [x,y]:extremes) assert(edge.add(x,y,{1,2}));\n    assert((edge.prefix(LLONG_MAX,LLONG_MAX)==Sum{1,2}));\n\
    \    assert(edge.rectangle(0,0,LLONG_MIN,LLONG_MAX)==Sum{});\n    const std::vector<BIT::Point>\
    \ diagonal{{0,0},{1,1}};\n    BIT strict(diagonal);\n    assert(!strict.add(0,1,{100,0})\
    \ && !strict.add(1,0,{100,0}));\n    assert(strict.prefix(2,2)==Sum{});\n}\n"
  code: "#include \"../daily/data-structure/RegisteredFenwick2D.hpp\"\n\n#include\
    \ <cassert>\n#include <climits>\n#include <map>\n#include <random>\n\nstruct Sum\
    \ {\n    long long x=0,y=0; // no compound assignment/conversion from integer\
    \ needed\n    friend Sum operator+(Sum a,Sum b) { return {a.x+b.x,a.y+b.y}; }\n\
    \    friend Sum operator-(Sum a,Sum b) { return {a.x-b.x,a.y-b.y}; }\n    friend\
    \ bool operator==(Sum,Sum)=default;\n};\nusing BIT=eez::daily::RegisteredFenwick2D<Sum>;\n\
    \nint main() {\n    std::mt19937 rng(680168);\n    auto coord=[&]() -> long long\
    \ {\n        unsigned x=rng()%37;\n        if (x==0) return LLONG_MIN;\n     \
    \   if (x==1) return LLONG_MAX;\n        return int(x)-19;\n    };\n    for (int\
    \ t=0;t<350;++t) {\n        std::vector<BIT::Point> pts;\n        std::map<BIT::Point,Sum>\
    \ ref;\n        int n=rng()%100;\n        for(int i=0;i<n;++i) {\n           \
    \ BIT::Point p{coord(),coord()};\n            pts.push_back(p);\n            ref[p]=Sum{};\n\
    \        }\n        BIT b(pts);\n        for(int i=0;i<220;++i) {\n          \
    \  BIT::Point p{coord(),coord()};\n            if(i%2 && !pts.empty()) p=pts[rng()%pts.size()];\n\
    \            Sum v{int(rng()%100)-50,int(rng()%200)-100};\n            auto it=ref.find(p);\n\
    \            assert(b.add(p.first,p.second,v)==(it!=ref.end()));\n           \
    \ if(it!=ref.end()) it->second=it->second+v;\n            long long l=coord(),r=coord(),d=coord(),u=coord();\n\
    \            if(i%3 && r<l) std::swap(l,r);\n            if(i%3 && u<d) std::swap(d,u);\n\
    \            Sum rect{},prefix{};\n            for(auto [pt,w]:ref) {\n      \
    \          auto [x,y]=pt;\n                if(l<=x && x<r && d<=y && y<u) rect=rect+w;\n\
    \                if(x<r && y<u) prefix=prefix+w;\n            }\n            assert(b.rectangle(l,r,d,u)==rect);\n\
    \            assert(b.prefix(r,u)==prefix);\n        }\n    }\n\n    const std::vector<BIT::Point>\
    \ extremes{{LLONG_MIN,LLONG_MIN},{LLONG_MAX,0},{0,LLONG_MAX}};\n    BIT edge(extremes);\n\
    \    for(auto [x,y]:extremes) assert(edge.add(x,y,{1,2}));\n    assert((edge.prefix(LLONG_MAX,LLONG_MAX)==Sum{1,2}));\n\
    \    assert(edge.rectangle(0,0,LLONG_MIN,LLONG_MAX)==Sum{});\n    const std::vector<BIT::Point>\
    \ diagonal{{0,0},{1,1}};\n    BIT strict(diagonal);\n    assert(!strict.add(0,1,{100,0})\
    \ && !strict.add(1,0,{100,0}));\n    assert(strict.prefix(2,2)==Sum{});\n}\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: tests/registered_fenwick2d.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/registered_fenwick2d.cpp
layout: document
redirect_from:
- /library/tests/registered_fenwick2d.cpp
- /library/tests/registered_fenwick2d.cpp.html
title: tests/registered_fenwick2d.cpp
---
