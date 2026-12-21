---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/SparseMaximumWeightRectangle.hpp
    title: "\u758E\u306A\u91CD\u307F\u4ED8\u304D\u70B9\u96C6\u5408\u306E\u6700\u5927\
      \u548C\u9577\u65B9\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/SparseMaximumWeightRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SparseMaximumWeightRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RectangleWeightPoint {\n\
    \    std::int64_t x,y,weight;\n};\nstruct SparseMaximumWeightRectangle {\n   \
    \ std::int64_t sum,xmin,ymin,xmax,ymax;\n};\nenum class RectangleEmptyPolicy {\
    \ require_point, allow_empty };\n\ninline std::optional<SparseMaximumWeightRectangle>\
    \ sparse_maximum_weight_rectangle(\n    std::span<const RectangleWeightPoint>\
    \ points,\n    RectangleEmptyPolicy policy=RectangleEmptyPolicy::require_point)\
    \ {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    if (points.empty())\
    \ return std::nullopt;\n    std::vector<I> xs,ys;\n    xs.reserve(points.size());\
    \ ys.reserve(points.size());\n    U pos=0,neg=0;\n    for (auto [x,y,w]:points)\
    \ {\n        xs.push_back(x); ys.push_back(y);\n        constexpr auto max=U(std::numeric_limits<I>::max());\n\
    \        if (w>=0) {\n            if (U(w)>max-pos) throw std::overflow_error(\"\
    rectangle positive weight sum\");\n            pos+=U(w);\n        } else {\n\
    \            const U abs=0-U(w);\n            if (abs>max+1-neg) throw std::overflow_error(\"\
    rectangle negative weight sum\");\n            neg+=abs;\n        }\n    }\n \
    \   auto compress=[](auto& a) {\n        std::sort(a.begin(),a.end());\n     \
    \   a.erase(std::unique(a.begin(),a.end()),a.end());\n    };\n    compress(xs);\
    \ compress(ys);\n    const bool transpose=xs.size()>ys.size();\n    if (transpose)\
    \ std::swap(xs,ys);\n    std::vector<std::vector<std::pair<std::size_t,I>>> columns(xs.size());\n\
    \    for (auto [x,y,w]:points) {\n        if (transpose) std::swap(x,y);\n   \
    \     auto i=std::lower_bound(xs.begin(),xs.end(),x)-xs.begin();\n        auto\
    \ j=std::lower_bound(ys.begin(),ys.end(),y)-ys.begin();\n        columns[i].emplace_back(j,w);\n\
    \    }\n    struct Segment { I sum=0; std::size_t lo=0,hi=0; };\n    struct Node\
    \ { bool used=false; Segment all,prefix,suffix,best; };\n    auto join=[](Segment\
    \ a,Segment b){return Segment{a.sum+b.sum,a.lo,b.hi};};\n    auto better=[](Segment\
    \ a,Segment b){return a.sum>=b.sum?a:b;};\n    auto combine=[&](Node a,Node b)\
    \ -> Node {\n        if (!a.used) return b;\n        if (!b.used) return a;\n\
    \        return {true,join(a.all,b.all),\n            better(a.prefix,join(a.all,b.prefix)),\n\
    \            better(b.suffix,join(a.suffix,b.all)),\n            better(better(a.best,b.best),join(a.suffix,b.prefix))};\n\
    \    };\n    std::vector<Node> tree;\n    std::size_t base=1;\n    while (base<ys.size())\
    \ {\n        if (base>tree.max_size()/2) throw std::length_error(\"rectangle index\
    \ too large\");\n        base*=2;\n    }\n    if (base>tree.max_size()/2) throw\
    \ std::length_error(\"rectangle index too large\");\n    tree.resize(2*base);\n\
    \    std::optional<SparseMaximumWeightRectangle> answer;\n    for (std::size_t\
    \ l=0;l<xs.size();++l) {\n        std::fill(tree.begin(),tree.end(),Node{});\n\
    \        for (std::size_t r=l;r<xs.size();++r) {\n            for (auto [j,w]:columns[r])\
    \ {\n                auto v=base+j;\n                const Segment s{tree[v].all.sum+w,j,j};\n\
    \                tree[v]={true,s,s,s,s};\n                for (v/=2;v;v/=2) tree[v]=combine(tree[2*v],tree[2*v+1]);\n\
    \            }\n            const auto [s,lo,hi]=tree[1].best;\n            if\
    \ (!answer || s>answer->sum) {\n                if (transpose) answer=SparseMaximumWeightRectangle{s,ys[lo],xs[l],ys[hi],xs[r]};\n\
    \                else answer=SparseMaximumWeightRectangle{s,xs[l],ys[lo],xs[r],ys[hi]};\n\
    \            }\n        }\n    }\n    if (policy==RectangleEmptyPolicy::allow_empty\
    \ && answer->sum<0) return std::nullopt;\n    return answer;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_sparse_maximum_weight_rectangle.cpp\"\n#include\
    \ <cassert>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    void check(std::span<const RectangleWeightPoint> p) {\n    auto a=sparse_maximum_weight_rectangle(p);\n\
    \    auto b=sparse_maximum_weight_rectangle(p,RectangleEmptyPolicy::allow_empty);\n\
    \    if (p.empty()) { assert(!a && !b); return; }\n    I best=std::numeric_limits<I>::min();\n\
    \    for (auto x:p) for (auto X:p) if (x.x<=X.x)\n        for (auto y:p) for (auto\
    \ Y:p) if (y.y<=Y.y) {\n            I sum=0;\n            bool hit=false;\n  \
    \          for (auto z:p) if (x.x<=z.x && z.x<=X.x && y.y<=z.y && z.y<=Y.y)\n\
    \                { sum+=z.weight; hit=true; }\n            if (hit) best=std::max(best,sum);\n\
    \        }\n    assert(a && a->sum==best);\n    assert(bool(b)==(best>=0));\n\
    \    if (b) assert(b->sum==best);\n    I sum=0;\n    bool hit=false;\n    for\
    \ (auto z:p) if (a->xmin<=z.x && z.x<=a->xmax && a->ymin<=z.y && z.y<=a->ymax)\n\
    \        { sum+=z.weight; hit=true; }\n    assert(hit && sum==best);\n}\nint main()\
    \ {\n    std::mt19937 gen(58002);\n    for (int t=0;t<3800;++t) {\n        std::vector<RectangleWeightPoint>\
    \ p(gen()%10);\n        for (auto& pt:p) pt={int(gen()%(t%2==0 ? 2:7))-2,int(gen()%(t%2==0\
    \ ? 7:2))-2,int(gen()%11)-5};\n        check(p);\n    }\n    auto lb=std::numeric_limits<I>::min(),ub=std::numeric_limits<I>::max();\n\
    \    RectangleWeightPoint wide[]={{lb,ub,lb},{ub,lb,ub},{0,ub,0}};\n    check(wide);\n\
    \    check(std::span(wide,1));\n    RectangleWeightPoint overflow[]={{0,0,lb},{1,1,-1}};\n\
    \    try { sparse_maximum_weight_rectangle(overflow); assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    overflow[0].weight=ub; overflow[1].weight=1;\n\
    \    try { sparse_maximum_weight_rectangle(overflow); assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    std::vector<RectangleWeightPoint> sparse(80000);\n\
    \    for (int i=0;i<80000;++i) sparse[i]={i,4*(i%4),i%4<2?1:-1};\n    auto a=sparse_maximum_weight_rectangle(sparse);\n\
    \    assert(a && a->sum==40000);\n}\n"
  code: "#include \"../daily/geometry/SparseMaximumWeightRectangle.hpp\"\n#include\
    \ <cassert>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    void check(std::span<const RectangleWeightPoint> p) {\n    auto a=sparse_maximum_weight_rectangle(p);\n\
    \    auto b=sparse_maximum_weight_rectangle(p,RectangleEmptyPolicy::allow_empty);\n\
    \    if (p.empty()) { assert(!a && !b); return; }\n    I best=std::numeric_limits<I>::min();\n\
    \    for (auto x:p) for (auto X:p) if (x.x<=X.x)\n        for (auto y:p) for (auto\
    \ Y:p) if (y.y<=Y.y) {\n            I sum=0;\n            bool hit=false;\n  \
    \          for (auto z:p) if (x.x<=z.x && z.x<=X.x && y.y<=z.y && z.y<=Y.y)\n\
    \                { sum+=z.weight; hit=true; }\n            if (hit) best=std::max(best,sum);\n\
    \        }\n    assert(a && a->sum==best);\n    assert(bool(b)==(best>=0));\n\
    \    if (b) assert(b->sum==best);\n    I sum=0;\n    bool hit=false;\n    for\
    \ (auto z:p) if (a->xmin<=z.x && z.x<=a->xmax && a->ymin<=z.y && z.y<=a->ymax)\n\
    \        { sum+=z.weight; hit=true; }\n    assert(hit && sum==best);\n}\nint main()\
    \ {\n    std::mt19937 gen(58002);\n    for (int t=0;t<3800;++t) {\n        std::vector<RectangleWeightPoint>\
    \ p(gen()%10);\n        for (auto& pt:p) pt={int(gen()%(t%2==0 ? 2:7))-2,int(gen()%(t%2==0\
    \ ? 7:2))-2,int(gen()%11)-5};\n        check(p);\n    }\n    auto lb=std::numeric_limits<I>::min(),ub=std::numeric_limits<I>::max();\n\
    \    RectangleWeightPoint wide[]={{lb,ub,lb},{ub,lb,ub},{0,ub,0}};\n    check(wide);\n\
    \    check(std::span(wide,1));\n    RectangleWeightPoint overflow[]={{0,0,lb},{1,1,-1}};\n\
    \    try { sparse_maximum_weight_rectangle(overflow); assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    overflow[0].weight=ub; overflow[1].weight=1;\n\
    \    try { sparse_maximum_weight_rectangle(overflow); assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    std::vector<RectangleWeightPoint> sparse(80000);\n\
    \    for (int i=0;i<80000;++i) sparse[i]={i,4*(i%4),i%4<2?1:-1};\n    auto a=sparse_maximum_weight_rectangle(sparse);\n\
    \    assert(a && a->sum==40000);\n}\n"
  dependsOn:
  - daily/geometry/SparseMaximumWeightRectangle.hpp
  isVerificationFile: false
  path: tests/daily_sparse_maximum_weight_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sparse_maximum_weight_rectangle.cpp
layout: document
redirect_from:
- /library/tests/daily_sparse_maximum_weight_rectangle.cpp
- /library/tests/daily_sparse_maximum_weight_rectangle.cpp.html
title: tests/daily_sparse_maximum_weight_rectangle.cpp
---
