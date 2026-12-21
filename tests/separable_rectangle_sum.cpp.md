---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SeparableRectangleSum.hpp
    title: "\u5206\u96E2\u91CD\u307F\u4ED8\u304D\u306E\u9759\u7684\u306A\u9577\u65B9\
      \u5F62\u52A0\u7B97\u30FB\u9577\u65B9\u5F62\u7DCF\u548C (SeparableRectangleSum)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/SeparableRectangleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Coord>\nstruct HalfOpenRectangle { Coord left,bottom,right,top; };\ntemplate<class\
    \ Coord,class T>\nstruct WeightedRectangle { HalfOpenRectangle<Coord> box; T weight;\
    \ };\n\n// Sum over the intersection of every update and each query, measured\
    \ by\n// (F(right)-F(left)) * (G(top)-G(bottom)). T is a commutative ring.\ntemplate<class\
    \ Coord,class T,class F,class G>\nstd::vector<T> separable_rectangle_sum(\n  \
    \  std::span<const WeightedRectangle<Coord,T>> updates,\n    std::span<const HalfOpenRectangle<Coord>>\
    \ queries,\n    F x_prefix,G y_prefix,T zero=T{}) {\n    enum Kind { query_left,query_right,add_left,add_right\
    \ };\n    struct Event { Coord x; std::size_t index; Kind kind; };\n    using\
    \ Moments=std::array<T,4>;\n    std::vector<Event> events;\n    std::vector<Coord>\
    \ ys;\n    auto nonempty=[](const HalfOpenRectangle<Coord>& b) {\n        if(b.right<b.left\
    \ || b.top<b.bottom)\n            throw std::invalid_argument(\"inverted rectangle\"\
    );\n        return b.left<b.right && b.bottom<b.top;\n    };\n    for(std::size_t\
    \ i=0;i<updates.size();++i) {\n        const auto& b=updates[i].box;\n       \
    \ if(!nonempty(b)) continue;\n        events.push_back({b.left,i,add_left});\n\
    \        events.push_back({b.right,i,add_right});\n        ys.push_back(b.bottom);\
    \ ys.push_back(b.top);\n    }\n    for(std::size_t i=0;i<queries.size();++i) {\n\
    \        const auto& b=queries[i];\n        if(!nonempty(b)) continue;\n     \
    \   events.push_back({b.left,i,query_left});\n        events.push_back({b.right,i,query_right});\n\
    \    }\n    std::sort(events.begin(),events.end(),[](const Event& a,const Event&\
    \ b) {\n        if(a.x<b.x) return true;\n        if(b.x<a.x) return false;\n\
    \        return a.kind<b.kind; // query uses only updates at strictly smaller\
    \ x\n    });\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end(),[](const\
    \ Coord& a,const Coord& b) {\n        return !(a<b) && !(b<a);\n    }),ys.end());\n\
    \    Moments empty{zero,zero,zero,zero};\n    std::vector<Moments> bit(ys.size()+1,empty);\n\
    \    std::vector<T> answer(queries.size(),zero);\n    auto rank=[&](const Coord&\
    \ y) {\n        return std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \    };\n    auto add=[&](const Coord& y,const T& x,const T& w) {\n        const\
    \ T z=y_prefix(y), wx=w*x, wz=w*z;\n        const Moments m{w,wx,wz,wx*z};\n \
    \       for(auto i=rank(y)+1;i<bit.size();i+=i&-i)\n            for(int j=0;j<4;++j)\
    \ bit[i][j]=bit[i][j]+m[j];\n    };\n    auto corner=[&](const Coord& y,const\
    \ T& x) {\n        auto m=empty;\n        for(auto i=rank(y);i;i-=i&-i)\n    \
    \        for(int j=0;j<4;++j) m[j]=m[j]+bit[i][j];\n        const T z=y_prefix(y);\n\
    \        return (x*m[0]-m[1])*z-x*m[2]+m[3];\n    };\n    for(const auto& e:events)\
    \ {\n        const T x=x_prefix(e.x);\n        if(e.kind==query_left || e.kind==query_right)\
    \ {\n            const auto& b=queries[e.index];\n            const T delta=corner(b.top,x)-corner(b.bottom,x);\n\
    \            auto& a=answer[e.index];\n            a=e.kind==query_left ? a-delta\
    \ : a+delta;\n        } else {\n            const auto& item=updates[e.index];\n\
    \            const T w=e.kind==add_left ? item.weight : zero-item.weight;\n  \
    \          add(item.box.bottom,x,w);\n            add(item.box.top,x,zero-w);\n\
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 2\
    \ \"tests/separable_rectangle_sum.cpp\"\n\n#include <cassert>\n#include <climits>\n\
    #include <random>\n\nusing C=long long;\nusing T=long long;\nusing Box=eez::daily::HalfOpenRectangle<C>;\n\
    using Update=eez::daily::WeightedRectangle<C,T>;\nusing eez::daily::separable_rectangle_sum;\n\
    \nstruct Key { int x; friend bool operator<(Key a,Key b) {return a.x<b.x;} };\n\
    int main() {\n    {\n        const std::vector<eez::daily::WeightedRectangle<Key,T>>\
    \ add{\n            {{{-4},{0},{5},{8}},3}\n        };\n        const std::vector<eez::daily::HalfOpenRectangle<Key>>\
    \ q{\n            {{-1},{3},{4},{9}}, {{5},{0},{8},{8}}, {{0},{8},{5},{9}}\n \
    \       };\n        auto projection=[](Key x){return T(x.x);};\n        auto ans=separable_rectangle_sum<Key,T>(add,q,projection,projection);\n\
    \        assert((ans==std::vector<T>{75,0,0}));\n    }\n    std::mt19937 rng(319924);\n\
    \    for(int t=0;t<1450;++t) {\n        auto x_prefix=[&](C x){return t%2 ? x*x*3-x\
    \ : x;};\n        auto y_prefix=[&](C x){return t%3 ? x*x+4*x-7 : x;};\n     \
    \   auto box=[&] {\n            C a=int(rng()%15)-7,b=int(rng()%15)-7,c=int(rng()%15)-7,d=int(rng()%15)-7;\n\
    \            return Box{std::min(a,b),std::min(c,d),std::max(a,b),std::max(c,d)};\n\
    \        };\n        std::vector<Update> add;\n        std::vector<Box> asks;\n\
    \        for(unsigned n=rng()%35; n--;) add.push_back({box(),int(rng()%61)-30});\n\
    \        for(unsigned n=rng()%55; n--;) asks.push_back(box());\n        auto got=separable_rectangle_sum<C,T>(add,asks,x_prefix,y_prefix);\n\
    \        assert(got.size()==asks.size());\n        for(std::size_t i=0;i<asks.size();++i)\
    \ {\n            auto [l,d,r,u]=asks[i];\n            T expect=0;\n          \
    \  for(C x=l;x<r;++x) for(C y=d;y<u;++y) {\n                T value=0;\n     \
    \           for(const auto& q:add)\n                    if(q.box.left<=x && x<q.box.right\
    \ && q.box.bottom<=y && y<q.box.top)\n                        value+=q.weight;\n\
    \                expect+=value*(x_prefix(x+1)-x_prefix(x))*(y_prefix(y+1)-y_prefix(y));\n\
    \            }\n            assert(got[i]==expect);\n        }\n    }\n    const\
    \ std::vector<Update> extremes{\n        {{LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX},-7},\n\
    \        {{LLONG_MIN,0,0,LLONG_MAX},19},\n        {{LLONG_MAX,LLONG_MIN,LLONG_MAX,LLONG_MAX},101},\n\
    \        {{13,LLONG_MIN,LLONG_MAX,8},23}\n    };\n    const std::vector<Box> asks{\n\
    \        {LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX},\n        {LLONG_MIN,LLONG_MIN,0,0},{LLONG_MIN,8,13,LLONG_MAX},\n\
    \        {0,LLONG_MIN,LLONG_MAX,LLONG_MAX},{LLONG_MAX,LLONG_MAX,LLONG_MAX,LLONG_MAX}\n\
    \    };\n    auto F=[](C x){return x%99-31;};\n    auto G=[](C x){return (x%17)*(x%17);};\n\
    \    auto got=separable_rectangle_sum<C,T>(extremes,asks,F,G);\n    for(std::size_t\
    \ i=0;i<asks.size();++i) {\n        const auto b=asks[i];\n        T expect=0;\n\
    \        for(auto [a,w]:extremes) {\n            auto l=std::max(a.left,b.left),\
    \ d=std::max(a.bottom,b.bottom);\n            auto r=std::min(a.right,b.right),\
    \ u=std::min(a.top,b.top);\n            if(l<r && d<u) expect+=w*(F(r)-F(l))*(G(u)-G(d));\n\
    \        }\n        assert(got[i]==expect);\n    }\n    auto ident=[](C x){return\
    \ x;};\n    bool rejected=false;\n    try {\n        const std::vector<Box> bad{{5,0,3,1}};\n\
    \        separable_rectangle_sum<C,T>({},bad,ident,ident);\n    } catch(const\
    \ std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n    rejected=false;\n\
    \    try {\n        const std::vector<Update> bad{{{0,3,0,2},1}};\n        separable_rectangle_sum<C,T>(bad,{},ident,ident);\n\
    \    } catch(const std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n\
    }\n"
  code: "#include \"../daily/data-structure/SeparableRectangleSum.hpp\"\n\n#include\
    \ <cassert>\n#include <climits>\n#include <random>\n\nusing C=long long;\nusing\
    \ T=long long;\nusing Box=eez::daily::HalfOpenRectangle<C>;\nusing Update=eez::daily::WeightedRectangle<C,T>;\n\
    using eez::daily::separable_rectangle_sum;\n\nstruct Key { int x; friend bool\
    \ operator<(Key a,Key b) {return a.x<b.x;} };\nint main() {\n    {\n        const\
    \ std::vector<eez::daily::WeightedRectangle<Key,T>> add{\n            {{{-4},{0},{5},{8}},3}\n\
    \        };\n        const std::vector<eez::daily::HalfOpenRectangle<Key>> q{\n\
    \            {{-1},{3},{4},{9}}, {{5},{0},{8},{8}}, {{0},{8},{5},{9}}\n      \
    \  };\n        auto projection=[](Key x){return T(x.x);};\n        auto ans=separable_rectangle_sum<Key,T>(add,q,projection,projection);\n\
    \        assert((ans==std::vector<T>{75,0,0}));\n    }\n    std::mt19937 rng(319924);\n\
    \    for(int t=0;t<1450;++t) {\n        auto x_prefix=[&](C x){return t%2 ? x*x*3-x\
    \ : x;};\n        auto y_prefix=[&](C x){return t%3 ? x*x+4*x-7 : x;};\n     \
    \   auto box=[&] {\n            C a=int(rng()%15)-7,b=int(rng()%15)-7,c=int(rng()%15)-7,d=int(rng()%15)-7;\n\
    \            return Box{std::min(a,b),std::min(c,d),std::max(a,b),std::max(c,d)};\n\
    \        };\n        std::vector<Update> add;\n        std::vector<Box> asks;\n\
    \        for(unsigned n=rng()%35; n--;) add.push_back({box(),int(rng()%61)-30});\n\
    \        for(unsigned n=rng()%55; n--;) asks.push_back(box());\n        auto got=separable_rectangle_sum<C,T>(add,asks,x_prefix,y_prefix);\n\
    \        assert(got.size()==asks.size());\n        for(std::size_t i=0;i<asks.size();++i)\
    \ {\n            auto [l,d,r,u]=asks[i];\n            T expect=0;\n          \
    \  for(C x=l;x<r;++x) for(C y=d;y<u;++y) {\n                T value=0;\n     \
    \           for(const auto& q:add)\n                    if(q.box.left<=x && x<q.box.right\
    \ && q.box.bottom<=y && y<q.box.top)\n                        value+=q.weight;\n\
    \                expect+=value*(x_prefix(x+1)-x_prefix(x))*(y_prefix(y+1)-y_prefix(y));\n\
    \            }\n            assert(got[i]==expect);\n        }\n    }\n    const\
    \ std::vector<Update> extremes{\n        {{LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX},-7},\n\
    \        {{LLONG_MIN,0,0,LLONG_MAX},19},\n        {{LLONG_MAX,LLONG_MIN,LLONG_MAX,LLONG_MAX},101},\n\
    \        {{13,LLONG_MIN,LLONG_MAX,8},23}\n    };\n    const std::vector<Box> asks{\n\
    \        {LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX},\n        {LLONG_MIN,LLONG_MIN,0,0},{LLONG_MIN,8,13,LLONG_MAX},\n\
    \        {0,LLONG_MIN,LLONG_MAX,LLONG_MAX},{LLONG_MAX,LLONG_MAX,LLONG_MAX,LLONG_MAX}\n\
    \    };\n    auto F=[](C x){return x%99-31;};\n    auto G=[](C x){return (x%17)*(x%17);};\n\
    \    auto got=separable_rectangle_sum<C,T>(extremes,asks,F,G);\n    for(std::size_t\
    \ i=0;i<asks.size();++i) {\n        const auto b=asks[i];\n        T expect=0;\n\
    \        for(auto [a,w]:extremes) {\n            auto l=std::max(a.left,b.left),\
    \ d=std::max(a.bottom,b.bottom);\n            auto r=std::min(a.right,b.right),\
    \ u=std::min(a.top,b.top);\n            if(l<r && d<u) expect+=w*(F(r)-F(l))*(G(u)-G(d));\n\
    \        }\n        assert(got[i]==expect);\n    }\n    auto ident=[](C x){return\
    \ x;};\n    bool rejected=false;\n    try {\n        const std::vector<Box> bad{{5,0,3,1}};\n\
    \        separable_rectangle_sum<C,T>({},bad,ident,ident);\n    } catch(const\
    \ std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n    rejected=false;\n\
    \    try {\n        const std::vector<Update> bad{{{0,3,0,2},1}};\n        separable_rectangle_sum<C,T>(bad,{},ident,ident);\n\
    \    } catch(const std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n\
    }\n"
  dependsOn:
  - daily/data-structure/SeparableRectangleSum.hpp
  isVerificationFile: false
  path: tests/separable_rectangle_sum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/separable_rectangle_sum.cpp
layout: document
redirect_from:
- /library/tests/separable_rectangle_sum.cpp
- /library/tests/separable_rectangle_sum.cpp.html
title: tests/separable_rectangle_sum.cpp
---
