---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredRectangleAddSum.hpp
    title: "\u767B\u9332\u6E08\u307F\u9577\u65B9\u5F62\u306E\u52A0\u7B97\u3068\u683C\
      \u5B50\u70B9\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u7DCF\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SeparableRectangleSum.hpp
    title: "\u5206\u96E2\u91CD\u307F\u4ED8\u304D\u306E\u9759\u7684\u306A\u9577\u65B9\
      \u5F62\u52A0\u7B97\u30FB\u9577\u65B9\u5F62\u7DCF\u548C (SeparableRectangleSum)"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum\"\
    \n#line 2 \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredRectangleAddSum.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2 \"\
    daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    using T=eez::daily::ModInt<998244353>;\n    using R=eez::daily::RegisteredRectangleAddSum<T>;\n\
    \    std::size_t n,q;\n    if(!(std::cin>>n>>q))return 0;\n    std::vector<R::Rectangle>\
    \ a(n);std::vector<T> weights(n);\n    for(std::size_t i=0;i<n;++i){auto& [l,d,r,u]=a[i];std::cin>>l>>d>>r>>u>>weights[i];}\n\
    \    R grid(a);\n    for(std::size_t i=0;i<n;++i)grid.add(a[i],weights[i]);\n\
    \    while(q--){R::Rectangle r;std::cin>>r.left>>r.bottom>>r.right>>r.top;std::cout<<grid.sum(r)<<'\\\
    n';}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum\"\
    \n#include \"../../daily/data-structure/RegisteredRectangleAddSum.hpp\"\n#include\
    \ \"../../daily/math/ModInt.hpp\"\n#include <iostream>\n#include <vector>\nint\
    \ main(){\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    using T=eez::daily::ModInt<998244353>;\n    using R=eez::daily::RegisteredRectangleAddSum<T>;\n\
    \    std::size_t n,q;\n    if(!(std::cin>>n>>q))return 0;\n    std::vector<R::Rectangle>\
    \ a(n);std::vector<T> weights(n);\n    for(std::size_t i=0;i<n;++i){auto& [l,d,r,u]=a[i];std::cin>>l>>d>>r>>u>>weights[i];}\n\
    \    R grid(a);\n    for(std::size_t i=0;i<n;++i)grid.add(a[i],weights[i]);\n\
    \    while(q--){R::Rectangle r;std::cin>>r.left>>r.bottom>>r.right>>r.top;std::cout<<grid.sum(r)<<'\\\
    n';}\n}\n"
  dependsOn:
  - daily/data-structure/RegisteredRectangleAddSum.hpp
  - daily/data-structure/RegisteredFenwick2D.hpp
  - daily/data-structure/SeparableRectangleSum.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-registered-rectangle-add-sum.test.cpp
---
