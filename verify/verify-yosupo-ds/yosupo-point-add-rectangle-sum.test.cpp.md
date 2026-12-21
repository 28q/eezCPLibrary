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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_add_rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/point_add_rectangle_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_add_rectangle_sum\"\n\
    #line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp\"\
    \n\n#include <iostream>\n\nint main() {\n    using BIT=eez::daily::RegisteredFenwick2D<long\
    \ long>;\n    struct Operation { int type; long long a,b,c,d; };\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n\
    \    std::vector<BIT::Point> points;\n    std::vector<Operation> ops;\n    points.reserve(std::size_t(n)+q);\n\
    \    ops.reserve(std::size_t(n)+q);\n    for (int i=0;i<n;++i) {\n        long\
    \ long x,y,w;\n        std::cin>>x>>y>>w;\n        points.emplace_back(x,y);\n\
    \        ops.push_back({0,x,y,w,0});\n    }\n    for (int i=0;i<q;++i) {\n   \
    \     int type;\n        long long a,b,c,d=0;\n        std::cin>>type>>a>>b>>c;\n\
    \        if (type==0) points.emplace_back(a,b);\n        else std::cin>>d;\n \
    \       ops.push_back({type,a,b,c,d});\n    }\n    BIT bit(points);\n    for (auto\
    \ [type,a,b,c,d] : ops) {\n        if (type==0) bit.add(a,b,c);\n        else\
    \ std::cout<<bit.rectangle(a,c,b,d)<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_add_rectangle_sum\"\
    \n#include \"../../daily/data-structure/RegisteredFenwick2D.hpp\"\n\n#include\
    \ <iostream>\n\nint main() {\n    using BIT=eez::daily::RegisteredFenwick2D<long\
    \ long>;\n    struct Operation { int type; long long a,b,c,d; };\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n\
    \    std::vector<BIT::Point> points;\n    std::vector<Operation> ops;\n    points.reserve(std::size_t(n)+q);\n\
    \    ops.reserve(std::size_t(n)+q);\n    for (int i=0;i<n;++i) {\n        long\
    \ long x,y,w;\n        std::cin>>x>>y>>w;\n        points.emplace_back(x,y);\n\
    \        ops.push_back({0,x,y,w,0});\n    }\n    for (int i=0;i<q;++i) {\n   \
    \     int type;\n        long long a,b,c,d=0;\n        std::cin>>type>>a>>b>>c;\n\
    \        if (type==0) points.emplace_back(a,b);\n        else std::cin>>d;\n \
    \       ops.push_back({type,a,b,c,d});\n    }\n    BIT bit(points);\n    for (auto\
    \ [type,a,b,c,d] : ops) {\n        if (type==0) bit.add(a,b,c);\n        else\
    \ std::cout<<bit.rectangle(a,c,b,d)<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-point-add-rectangle-sum.test.cpp
---
