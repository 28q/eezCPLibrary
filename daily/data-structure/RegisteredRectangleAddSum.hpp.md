---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SeparableRectangleSum.hpp
    title: "\u5206\u96E2\u91CD\u307F\u4ED8\u304D\u306E\u9759\u7684\u306A\u9577\u65B9\
      \u5F62\u52A0\u7B97\u30FB\u9577\u65B9\u5F62\u7DCF\u548C (SeparableRectangleSum)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rank_inversion_rectangle.cpp
    title: tests/daily_rank_inversion_rectangle.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredRectangleAddSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RegisteredRectangleAddSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredRectangleAddSum.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/SeparableRectangleSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html\n\
    \n#line 5 \"daily/data-structure/SeparableRectangleSum.hpp\"\n#include <array>\n\
    #line 8 \"daily/data-structure/SeparableRectangleSum.hpp\"\n#include <stdexcept>\n\
    #line 10 \"daily/data-structure/SeparableRectangleSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Coord>\nstruct HalfOpenRectangle { Coord left,bottom,right,top;\
    \ };\ntemplate<class Coord,class T>\nstruct WeightedRectangle { HalfOpenRectangle<Coord>\
    \ box; T weight; };\n\n// Sum over the intersection of every update and each query,\
    \ measured by\n// (F(right)-F(left)) * (G(top)-G(bottom)). T is a commutative\
    \ ring.\ntemplate<class Coord,class T,class F,class G>\nstd::vector<T> separable_rectangle_sum(\n\
    \    std::span<const WeightedRectangle<Coord,T>> updates,\n    std::span<const\
    \ HalfOpenRectangle<Coord>> queries,\n    F x_prefix,G y_prefix,T zero=T{}) {\n\
    \    enum Kind { query_left,query_right,add_left,add_right };\n    struct Event\
    \ { Coord x; std::size_t index; Kind kind; };\n    using Moments=std::array<T,4>;\n\
    \    std::vector<Event> events;\n    std::vector<Coord> ys;\n    auto nonempty=[](const\
    \ HalfOpenRectangle<Coord>& b) {\n        if(b.right<b.left || b.top<b.bottom)\n\
    \            throw std::invalid_argument(\"inverted rectangle\");\n        return\
    \ b.left<b.right && b.bottom<b.top;\n    };\n    for(std::size_t i=0;i<updates.size();++i)\
    \ {\n        const auto& b=updates[i].box;\n        if(!nonempty(b)) continue;\n\
    \        events.push_back({b.left,i,add_left});\n        events.push_back({b.right,i,add_right});\n\
    \        ys.push_back(b.bottom); ys.push_back(b.top);\n    }\n    for(std::size_t\
    \ i=0;i<queries.size();++i) {\n        const auto& b=queries[i];\n        if(!nonempty(b))\
    \ continue;\n        events.push_back({b.left,i,query_left});\n        events.push_back({b.right,i,query_right});\n\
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
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 7\
    \ \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n#include <optional>\n\
    #line 9 \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n#include <tuple>\n\
    #line 11 \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Ring weights; updates apply to integer lattice points of a half-open\
    \ rectangle.\ntemplate<class T>\nclass RegisteredRectangleAddSum {\n    using\
    \ C=long long;\n    struct Moment {\n        T w{},wx{},wy{},wxy{};\n        friend\
    \ Moment operator+(const Moment& a,const Moment& b) {\n            return {a.w+b.w,a.wx+b.wx,a.wy+b.wy,a.wxy+b.wxy};\n\
    \        }\n    };\n    using Tree=RegisteredFenwick2D<Moment>;\n\npublic:\n \
    \   using Rectangle=HalfOpenRectangle<C>;\n\nprivate:\n    using Point=typename\
    \ Tree::Point;\n    std::vector<Rectangle> allowed_;\n    std::optional<Tree>\
    \ table_;\n    static auto order(const Rectangle& a) { return std::tie(a.left,a.bottom,a.right,a.top);\
    \ }\n    static bool nonempty(const Rectangle& a) {\n        if(a.right<a.left\
    \ || a.top<a.bottom)throw std::invalid_argument(\"RegisteredRectangleAddSum inverted\
    \ rectangle\");\n        return a.left<a.right && a.bottom<a.top;\n    }\n   \
    \ void corner(C x,C y,const T& w) {\n        const T X(x),Y(y),wx=w*X;\n     \
    \   table_->add(x,y,{w,wx,w*Y,wx*Y});\n    }\n\npublic:\n    explicit RegisteredRectangleAddSum(const\
    \ std::vector<Rectangle>& allowed) {\n        for(const auto& r:allowed)if(nonempty(r))allowed_.push_back(r);\n\
    \        std::sort(allowed_.begin(),allowed_.end(),[](const auto& a,const auto&\
    \ b){return order(a)<order(b);});\n        allowed_.erase(std::unique(allowed_.begin(),allowed_.end(),[](const\
    \ auto& a,const auto& b){\n            return order(a)==order(b);\n        }),allowed_.end());\n\
    \        std::vector<Point> points;\n        if(allowed_.size()>points.max_size()/4)throw\
    \ std::length_error(\"RegisteredRectangleAddSum size\");\n        points.reserve(allowed_.size()*4);\n\
    \        for(const auto& r:allowed_){\n            points.emplace_back(r.left,r.bottom);points.emplace_back(r.left,r.top);\n\
    \            points.emplace_back(r.right,r.bottom);points.emplace_back(r.right,r.top);\n\
    \        }\n        table_.emplace(points);\n    }\n    bool add(const Rectangle&\
    \ r,const T& value) {\n        if(!nonempty(r))return true;\n        if(!std::binary_search(allowed_.begin(),allowed_.end(),r,[](const\
    \ auto& a,const auto& b){\n            return order(a)<order(b);\n        }))return\
    \ false;\n        const T minus=T{}-value;\n        corner(r.left,r.bottom,value);corner(r.left,r.top,minus);\n\
    \        corner(r.right,r.bottom,minus);corner(r.right,r.top,value);\n       \
    \ return true;\n    }\n    // Weighted sum over all integer lattice points x<a\
    \ and y<b.\n    T prefix(C a,C b) const {\n        const auto m=table_->prefix(a,b);\n\
    \        const T x(a),y(b);\n        return (m.w*x-m.wx)*y-m.wy*x+m.wxy;\n   \
    \ }\n    T sum(const Rectangle& r) const {\n        if(!nonempty(r))return T{};\n\
    \        return (prefix(r.right,r.top)-prefix(r.left,r.top))\n             - (prefix(r.right,r.bottom)-prefix(r.left,r.bottom));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RegisteredRectangleAddSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredRectangleAddSum.hpp.html\n\
    #include \"RegisteredFenwick2D.hpp\"\n#include \"SeparableRectangleSum.hpp\"\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <stdexcept>\n\
    #include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\n// Ring weights;\
    \ updates apply to integer lattice points of a half-open rectangle.\ntemplate<class\
    \ T>\nclass RegisteredRectangleAddSum {\n    using C=long long;\n    struct Moment\
    \ {\n        T w{},wx{},wy{},wxy{};\n        friend Moment operator+(const Moment&\
    \ a,const Moment& b) {\n            return {a.w+b.w,a.wx+b.wx,a.wy+b.wy,a.wxy+b.wxy};\n\
    \        }\n    };\n    using Tree=RegisteredFenwick2D<Moment>;\n\npublic:\n \
    \   using Rectangle=HalfOpenRectangle<C>;\n\nprivate:\n    using Point=typename\
    \ Tree::Point;\n    std::vector<Rectangle> allowed_;\n    std::optional<Tree>\
    \ table_;\n    static auto order(const Rectangle& a) { return std::tie(a.left,a.bottom,a.right,a.top);\
    \ }\n    static bool nonempty(const Rectangle& a) {\n        if(a.right<a.left\
    \ || a.top<a.bottom)throw std::invalid_argument(\"RegisteredRectangleAddSum inverted\
    \ rectangle\");\n        return a.left<a.right && a.bottom<a.top;\n    }\n   \
    \ void corner(C x,C y,const T& w) {\n        const T X(x),Y(y),wx=w*X;\n     \
    \   table_->add(x,y,{w,wx,w*Y,wx*Y});\n    }\n\npublic:\n    explicit RegisteredRectangleAddSum(const\
    \ std::vector<Rectangle>& allowed) {\n        for(const auto& r:allowed)if(nonempty(r))allowed_.push_back(r);\n\
    \        std::sort(allowed_.begin(),allowed_.end(),[](const auto& a,const auto&\
    \ b){return order(a)<order(b);});\n        allowed_.erase(std::unique(allowed_.begin(),allowed_.end(),[](const\
    \ auto& a,const auto& b){\n            return order(a)==order(b);\n        }),allowed_.end());\n\
    \        std::vector<Point> points;\n        if(allowed_.size()>points.max_size()/4)throw\
    \ std::length_error(\"RegisteredRectangleAddSum size\");\n        points.reserve(allowed_.size()*4);\n\
    \        for(const auto& r:allowed_){\n            points.emplace_back(r.left,r.bottom);points.emplace_back(r.left,r.top);\n\
    \            points.emplace_back(r.right,r.bottom);points.emplace_back(r.right,r.top);\n\
    \        }\n        table_.emplace(points);\n    }\n    bool add(const Rectangle&\
    \ r,const T& value) {\n        if(!nonempty(r))return true;\n        if(!std::binary_search(allowed_.begin(),allowed_.end(),r,[](const\
    \ auto& a,const auto& b){\n            return order(a)<order(b);\n        }))return\
    \ false;\n        const T minus=T{}-value;\n        corner(r.left,r.bottom,value);corner(r.left,r.top,minus);\n\
    \        corner(r.right,r.bottom,minus);corner(r.right,r.top,value);\n       \
    \ return true;\n    }\n    // Weighted sum over all integer lattice points x<a\
    \ and y<b.\n    T prefix(C a,C b) const {\n        const auto m=table_->prefix(a,b);\n\
    \        const T x(a),y(b);\n        return (m.w*x-m.wx)*y-m.wy*x+m.wxy;\n   \
    \ }\n    T sum(const Rectangle& r) const {\n        if(!nonempty(r))return T{};\n\
    \        return (prefix(r.right,r.top)-prefix(r.left,r.top))\n             - (prefix(r.right,r.bottom)-prefix(r.left,r.bottom));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  - daily/data-structure/SeparableRectangleSum.hpp
  isVerificationFile: false
  path: daily/data-structure/RegisteredRectangleAddSum.hpp
  requiredBy:
  - tests/daily_rank_inversion_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
documentation_of: daily/data-structure/RegisteredRectangleAddSum.hpp
layout: document
title: "\u767B\u9332\u6E08\u307F\u9577\u65B9\u5F62\u306E\u52A0\u7B97\u3068\u683C\u5B50\
  \u70B9\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u7DCF\u548C"
---

更新に使う長方形の集合が与えられる。更新はその長方形内の全格子点への加算で、照会は任意の長方形内の格子点の値の総和を求める。

## API

- `RegisteredRectangleAddSum<T>(rectangles)`：更新に使う半開長方形を前登録。初期値は全て $0$。
- `add(rect,value)`：登録長方形の各格子点に値を加算。空でない長方形は 4 境界がすべて一致する登録が必要。未登録なら変更なしで `false`。
- `sum(rect)`：照会領域の総和。`prefix(x,y)`：横座標が $x$ 未満、縦座標が $y$ 未満の全格子点の総和。照会境界の登録は不要。
- `Rectangle{left,bottom,right,top}`：$[left,right)\times[bottom,top)$。等しい境界がある空領域の更新は、未登録でも何もせず `true`。空領域の和は `T{}`。
  左右または上下が逆転している領域は空とはみなさず、登録・更新・照会のいずれも `std::invalid_argument`。

座標型は `long long`。$T$ は座標から変換できる可換環で、座標と重みの積や符号反転も含む全中間値がその型で表せること。剰余型も使える。
疎な既存点だけでなく、範囲内の全格子点に加算される。
更新・照会の並べ替えは不要。更新には四つの境界が登録済みの長方形と一致するものだけを使う。

## 計算量

入力の登録件数を $P$（重複・空領域を含む）、異なる非空長方形を $R$ 件、その四隅の異なる座標対を $K$ 個とする。
前計算 $O(P\log P)$、領域 $O(P+K\log K)$（$K\le1$ なら $O(P)$、空入力は定数）。$P\le1$ の前計算は定数時間。
有効な長方形への加算は登録の検索 $O(\log(R+2))$ と四隅への更新 $O(\log^2(K+2))$。照会は $O(\log^2(K+2))$、空領域の加算・長方形和は定数時間。
