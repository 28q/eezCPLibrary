---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/BoundedILP2.hpp
    title: "\u6709\u754C 2 \u5909\u6570\u6574\u6570\u7DDA\u5F62\u8A08\u753B (BoundedILP2)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/BoundedILP2.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/BoundedILP2.hpp.html\n\
    #include <algorithm>\n#include <boost/multiprecision/cpp_int.hpp>\n#include <cstddef>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::ilp2 {\nusing Integer = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,\n\
    \                                               boost::multiprecision::et_off>;\n\
    struct Box { long long xl, xr, yl, yr; };       // Inclusive.\nstruct Constraint\
    \ { long long a, b, c; };        // a*x + b*y <= c.\nstruct Solution { long long\
    \ x, y; Integer value; };\n\nnamespace detail {\nusing Z = Integer;\n\ninline\
    \ Z floor_div(const Z& x, const Z& d) {\n    Z q = x / d; // d > 0\n    if (x\
    \ < 0 && q*d != x) --q;\n    return q;\n}\ninline Z ceil_div(const Z& x, const\
    \ Z& d) { return -floor_div(-x, d); }\n\n// Restrict [l, r] by a*t <= c.\ninline\
    \ bool clip(const Z& a, const Z& c, Z& l, Z& r) {\n    if (a > 0) r = std::min(r,\
    \ floor_div(c, a));\n    else if (a < 0) l = std::max(l, ceil_div(-c, -a));\n\
    \    else if (c < 0) return false;\n    return l <= r;\n}\n\n// Rational affine\
    \ function (m*t+c)/d, d > 0.\nstruct Line {\n    Z m, c, d;\n    Z eval(const\
    \ Z& t) const { return floor_div(m*t+c, d); }\n\n    Z sum(const Z& l, const Z&\
    \ r) const {\n        // Sum floors over [l,r] by Euclidean descent. First normalize\
    \ signs.\n        Z a=m, b=m*l+c, mod=d, n=r-l+1;\n        Z q=floor_div(a,mod),\
    \ w=floor_div(b,mod);\n        Z z=(n-1)*n/2*q + n*w;\n        a -= q*mod;\n \
    \       b -= w*mod;\n        for (;;) {\n            Z y=a*n+b;\n            if\
    \ (y < mod) return z;\n            n=y/mod;\n            b=y%mod;\n          \
    \  std::swap(a,mod);\n            if (a >= mod) { z += (n-1)*n/2*(a/mod); a %=\
    \ mod; }\n            if (b >= mod) { z += n*(b/mod); b %= mod; }\n        }\n\
    \    }\n};\n\nstruct Piece { Z start; Line line; };\n\n// Lower envelope on integer\
    \ abscissae. Each new line has a smaller slope.\ninline std::vector<Piece> envelope(std::vector<Line>\
    \ lines, const Z& l, const Z& r) {\n    std::sort(lines.begin(), lines.end(),\
    \ [](const Line& x, const Line& y) {\n        Z diff=x.m*y.d-y.m*x.d;\n      \
    \  if (diff != 0) return diff > 0;\n        return x.c*y.d < y.c*x.d;\n    });\n\
    \    std::vector<Piece> hull;\n    hull.reserve(lines.size());\n    for (auto&\
    \ x : lines) {\n        Z start=l;\n        while (!hull.empty()) {\n        \
    \    const auto& y=hull.back().line;\n            Z den=y.m*x.d-x.m*y.d;\n   \
    \         if (den == 0) { start=r+1; break; }\n            start=ceil_div(x.c*y.d-y.c*x.d,\
    \ den);\n            if (start > hull.back().start) break;\n            hull.pop_back();\n\
    \        }\n        if (hull.empty()) start=l;\n        if (start <= r) hull.push_back({std::move(start),\
    \ std::move(x)});\n    }\n    return hull;\n}\n\n// For coprime (p,q), return\
    \ u,v such that p*u+q*v=1.\ninline std::pair<Z,Z> bezout(Z p, Z q) {\n    bool\
    \ pneg=p<0, qneg=q<0;\n    if (pneg) p=-p;\n    if (qneg) q=-q;\n    Z a=1, b=0,\
    \ c=0, d=1;\n    while (q != 0) {\n        Z k=p/q;\n        Z u=p-k*q; p=q; q=u;\n\
    \        u=a-k*c; a=c; c=u;\n        u=b-k*d; b=d; d=u;\n    }\n    return {pneg\
    \ ? -a : a, qneg ? -b : b};\n}\n\n// Find the first integer column with some integer\
    \ s in [-V(t), U(t)].\ninline std::optional<Z> first(const Line& U, const Line&\
    \ V, Z l, Z r) {\n    Z slope=U.m*V.d+V.m*U.d, constant=U.c*V.d+V.c*U.d;\n   \
    \ if (!clip(-slope,constant,l,r)) return std::nullopt;\n    if (slope == 0 &&\
    \ constant == 0) {\n        // Equality on the entire piece: solve m*t == -c (mod\
    \ d).\n        Z g=boost::multiprecision::gcd(U.m,U.d);\n        if (U.c%g !=\
    \ 0) return std::nullopt;\n        Z period=U.d/g;\n        Z inverse=bezout(U.m/g,period).first;\n\
    \        Z offset=(-(U.c/g)*inverse-l)%period;\n        if (offset < 0) offset+=period;\n\
    \        if (l+offset > r) return std::nullopt;\n        return l+offset;\n  \
    \  }\n    if (U.eval(l)+V.eval(l) >= 0) return l;\n    // Clipping before summing\
    \ ensures each column count is nonnegative.\n    auto prefix=[&](const Z& k) {\
    \ return U.sum(l,k)+V.sum(l,k)+k-l+1; };\n    if (l == r || prefix(r) == 0) return\
    \ std::nullopt;\n    Z lo=l, hi=r;\n    while (hi-lo > 1) {\n        Z mid=lo+(hi-lo)/2;\n\
    \        if (prefix(mid) > 0) hi=mid;\n        else lo=mid;\n    }\n    return\
    \ hi;\n}\n} // namespace detail\n\n// Minimize (px*x+py*y, x, y) lexicographically\
    \ over the integer points.\ninline std::optional<Solution> minimize(Box box, const\
    \ std::vector<Constraint>& constraints,\n                                    \
    \    long long px, long long py) {\n    using namespace detail;\n    if (box.xl\
    \ > box.xr || box.yl > box.yr) return std::nullopt;\n    Z p=px, q=py;\n    if\
    \ (p == 0 && q == 0) p=1; // Lexicographic tie-break.\n    Z g=boost::multiprecision::gcd(p,q);\n\
    \    p/=g;\n    q/=g;\n    auto [u,v]=bezout(p,q);\n    // Unimodular transform:\
    \ t=p*x+q*y, s=-v*x+u*y.\n    // Inverse: x=u*t-q*s, y=v*t+p*s.\n    Z L=p*(p<0\
    \ ? box.xr : box.xl) + q*(q<0 ? box.yr : box.yl);\n    Z R=p*(p<0 ? box.xl : box.xr)\
    \ + q*(q<0 ? box.yl : box.yr);\n    std::vector<Line> plus, minus;\n    auto insert=[&](Z\
    \ a, Z b, Z c) {\n        Z A=a*u+b*v, B=b*p-a*q;\n        if (B == 0) return\
    \ clip(A,c,L,R);\n        if (B > 0) plus.push_back({-A,c,B});\n        else minus.push_back({-A,c,-B});\n\
    \        return true;\n    };\n    if (!insert(1,0,box.xr) || !insert(-1,0,-Z(box.xl))\
    \ ||\n        !insert(0,1,box.yr) || !insert(0,-1,-Z(box.yl))) return std::nullopt;\n\
    \    for (auto [a,b,c] : constraints) if (!insert(a,b,c)) return std::nullopt;\n\
    \    auto hi=envelope(std::move(plus),L,R), neg=envelope(std::move(minus),L,R);\n\
    \    std::size_t i=0, j=0;\n    while (i < hi.size() && j < neg.size()) {\n  \
    \      Z l=std::max(hi[i].start,neg[j].start);\n        Z a=i+1 < hi.size() ?\
    \ hi[i+1].start : R+1;\n        Z b=j+1 < neg.size() ? neg[j+1].start : R+1;\n\
    \        const Line& U=hi[i].line;\n        const Line& V=neg[j].line;\n     \
    \   if (a <= b) ++i;\n        if (a >= b) ++j;\n        auto t=first(U,V,l,std::min(a,b)-1);\n\
    \        if (!t) continue;\n        // At fixed t, one endpoint minimizes x, breaking\
    \ any ties by y.\n        Z s=(q<0 || (q==0 && p>0)) ? -V.eval(*t) : U.eval(*t);\n\
    \        Z x=u*(*t)-q*s, y=v*(*t)+p*s;\n        if (x<box.xl || x>box.xr || y<box.yl\
    \ || y>box.yr)\n            throw std::logic_error(\"BoundedILP2: invalid witness\"\
    );\n        for (auto h : constraints) if (h.a*x+h.b*y > h.c)\n            throw\
    \ std::logic_error(\"BoundedILP2: invalid witness\");\n        return Solution{static_cast<long\
    \ long>(x), static_cast<long long>(y), x*px+y*py};\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::fast::ilp2\n#line 2 \"tests/bounded_ilp2.cpp\"\n#include\
    \ <cassert>\n#include <climits>\n#include <numeric>\n#include <random>\n\nusing\
    \ namespace eez::fast::ilp2;\nusing I = long long;\nusing Answer = std::optional<Solution>;\n\
    \nvoid equal(const Answer& a,const Answer& b) {\n    assert(bool(a)==bool(b));\n\
    \    if (a) assert(a->x==b->x && a->y==b->y && a->value==b->value);\n}\n\n// Explicit\
    \ integer enumeration in lexicographic order, including near LLONG_MIN/MAX.\n\
    Answer brute(Box d,const std::vector<Constraint>& h,I p,I q) {\n    if (d.xl>d.xr\
    \ || d.yl>d.yr) return std::nullopt;\n    Answer best;\n    for (I x=d.xl;;++x)\
    \ {\n        for (I y=d.yl;;++y) {\n            bool ok=true;\n            for\
    \ (auto t:h) if (Integer(t.a)*x+Integer(t.b)*y>t.c) { ok=false; break; }\n   \
    \         if (ok) {\n                Integer val=Integer(p)*x+Integer(q)*y;\n\
    \                if (!best || val<best->value) best=Solution{x,y,val};\n     \
    \       }\n            if (y==d.yr) break;\n        }\n        if (x==d.xr) break;\n\
    \    }\n    return best;\n}\n\nint main() {\n    std::mt19937_64 rng(347823791);\n\
    \    auto range=[&](I l,I r) { return std::uniform_int_distribution<I>(l,r)(rng);\
    \ };\n    std::vector<I> special={LLONG_MIN,LLONG_MAX,-1,0,1,2,123456789012345678LL,-9876543210123456LL};\n\
    \    auto val=[&] {return special[rng()%special.size()];};\n    for (int rep=0;rep<2600;++rep)\
    \ {\n        int n=range(0,18);\n        bool ext=rep%4==1;\n        Box box{-11,13,-12,12};\n\
    \        if (ext) {\n            box.xl=rng()%2 ? LLONG_MIN : LLONG_MAX-9;\n \
    \           box.yl=rng()%2 ? LLONG_MIN : LLONG_MAX-9;\n            box.xr=box.xl+9;\n\
    \            box.yr=box.yl+9;\n        }\n        if (rep%50==2) box.xr=box.xl;\n\
    \        if (rep%50==3) box.yr=box.yl;\n        if (rep%50==4) box.xr=-20;\n \
    \       std::vector<Constraint> h;\n        for (int i=0;i<n;++i) {\n        \
    \    if (ext) h.push_back({val(),val(),val()});\n            else h.push_back({range(-8,8),range(-8,8),range(-15,69)});\n\
    \        }\n        I p=rep%2 ? val() : range(-20,20);\n        I q=rep%2 ? val()\
    \ : range(-20,20);\n        equal(minimize(box,h,p,q),brute(box,h,p,q));\n   \
    \ }\n    constexpr I M=8000000000000000000LL;\n    const Box large{-M,M,-M,M};\n\
    \    for (int rep=0;rep<900;++rep) {\n        // a*x+b*y=0 has exactly the points\
    \ (k*b,-k*a) for coprime a,b.\n        I a=range(1,1000000000), b=range(1,1000000000);\n\
    \        I g=std::gcd(a,b);\n        a/=g; b/=g;\n        I p=val(), q=val();\n\
    \        if (rep%7==0) { p=a; q=b; }\n        I k=std::min(M/a,M/b);\n       \
    \ if (Integer(p)*b-Integer(q)*a>=0) k=-k;\n        equal(minimize(large,{{a,b,0},{-a,-b,0}},p,q),\n\
    \              Solution{k*b,-k*a,Integer(p)*b*k-Integer(q)*a*k});\n        assert(!minimize(large,{{2*a,2*b,1},{-2*a,-2*b,-1}},p,q));\n\
    \    }\n    for (I p:special) for (I q:special) {\n        I x=p<0 ? LLONG_MAX\
    \ : LLONG_MIN;\n        I y=q<0 ? LLONG_MAX : LLONG_MIN;\n        equal(minimize({LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX},{},p,q),\n\
    \              Solution{x,y,Integer(p)*x+Integer(q)*y});\n    }\n    // The value\
    \ may exceed signed 128-bit range at an extreme corner.\n    equal(minimize({LLONG_MIN,LLONG_MIN,LLONG_MIN,LLONG_MIN},{},LLONG_MIN,LLONG_MIN),\n\
    \          Solution{LLONG_MIN,LLONG_MIN,Integer(1)<<127});\n    // Width strictly\
    \ between 0 and 1: first feasible x can be far from the first real column.\n \
    \   // 1 <= 3*y - x <= 2 excludes exactly x divisible by 3.\n    equal(minimize({0,M,0,M},{{1,-3,-1},{-1,3,2}},1,0),Solution{1,1,1});\n\
    \    equal(minimize({0,M,0,M},{{1,-1000000007,-1},{-1,1000000007,2}},1,0),\n \
    \         Solution{1000000005,1,1000000005});\n    assert(!minimize(large,{{0,0,-1}},0,0));\n\
    \    equal(minimize(large,{{0,0,0}},0,0),Solution{-M,-M,0});\n}\n"
  code: "#include \"../fast/optimization/BoundedILP2.hpp\"\n#include <cassert>\n#include\
    \ <climits>\n#include <numeric>\n#include <random>\n\nusing namespace eez::fast::ilp2;\n\
    using I = long long;\nusing Answer = std::optional<Solution>;\n\nvoid equal(const\
    \ Answer& a,const Answer& b) {\n    assert(bool(a)==bool(b));\n    if (a) assert(a->x==b->x\
    \ && a->y==b->y && a->value==b->value);\n}\n\n// Explicit integer enumeration\
    \ in lexicographic order, including near LLONG_MIN/MAX.\nAnswer brute(Box d,const\
    \ std::vector<Constraint>& h,I p,I q) {\n    if (d.xl>d.xr || d.yl>d.yr) return\
    \ std::nullopt;\n    Answer best;\n    for (I x=d.xl;;++x) {\n        for (I y=d.yl;;++y)\
    \ {\n            bool ok=true;\n            for (auto t:h) if (Integer(t.a)*x+Integer(t.b)*y>t.c)\
    \ { ok=false; break; }\n            if (ok) {\n                Integer val=Integer(p)*x+Integer(q)*y;\n\
    \                if (!best || val<best->value) best=Solution{x,y,val};\n     \
    \       }\n            if (y==d.yr) break;\n        }\n        if (x==d.xr) break;\n\
    \    }\n    return best;\n}\n\nint main() {\n    std::mt19937_64 rng(347823791);\n\
    \    auto range=[&](I l,I r) { return std::uniform_int_distribution<I>(l,r)(rng);\
    \ };\n    std::vector<I> special={LLONG_MIN,LLONG_MAX,-1,0,1,2,123456789012345678LL,-9876543210123456LL};\n\
    \    auto val=[&] {return special[rng()%special.size()];};\n    for (int rep=0;rep<2600;++rep)\
    \ {\n        int n=range(0,18);\n        bool ext=rep%4==1;\n        Box box{-11,13,-12,12};\n\
    \        if (ext) {\n            box.xl=rng()%2 ? LLONG_MIN : LLONG_MAX-9;\n \
    \           box.yl=rng()%2 ? LLONG_MIN : LLONG_MAX-9;\n            box.xr=box.xl+9;\n\
    \            box.yr=box.yl+9;\n        }\n        if (rep%50==2) box.xr=box.xl;\n\
    \        if (rep%50==3) box.yr=box.yl;\n        if (rep%50==4) box.xr=-20;\n \
    \       std::vector<Constraint> h;\n        for (int i=0;i<n;++i) {\n        \
    \    if (ext) h.push_back({val(),val(),val()});\n            else h.push_back({range(-8,8),range(-8,8),range(-15,69)});\n\
    \        }\n        I p=rep%2 ? val() : range(-20,20);\n        I q=rep%2 ? val()\
    \ : range(-20,20);\n        equal(minimize(box,h,p,q),brute(box,h,p,q));\n   \
    \ }\n    constexpr I M=8000000000000000000LL;\n    const Box large{-M,M,-M,M};\n\
    \    for (int rep=0;rep<900;++rep) {\n        // a*x+b*y=0 has exactly the points\
    \ (k*b,-k*a) for coprime a,b.\n        I a=range(1,1000000000), b=range(1,1000000000);\n\
    \        I g=std::gcd(a,b);\n        a/=g; b/=g;\n        I p=val(), q=val();\n\
    \        if (rep%7==0) { p=a; q=b; }\n        I k=std::min(M/a,M/b);\n       \
    \ if (Integer(p)*b-Integer(q)*a>=0) k=-k;\n        equal(minimize(large,{{a,b,0},{-a,-b,0}},p,q),\n\
    \              Solution{k*b,-k*a,Integer(p)*b*k-Integer(q)*a*k});\n        assert(!minimize(large,{{2*a,2*b,1},{-2*a,-2*b,-1}},p,q));\n\
    \    }\n    for (I p:special) for (I q:special) {\n        I x=p<0 ? LLONG_MAX\
    \ : LLONG_MIN;\n        I y=q<0 ? LLONG_MAX : LLONG_MIN;\n        equal(minimize({LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX},{},p,q),\n\
    \              Solution{x,y,Integer(p)*x+Integer(q)*y});\n    }\n    // The value\
    \ may exceed signed 128-bit range at an extreme corner.\n    equal(minimize({LLONG_MIN,LLONG_MIN,LLONG_MIN,LLONG_MIN},{},LLONG_MIN,LLONG_MIN),\n\
    \          Solution{LLONG_MIN,LLONG_MIN,Integer(1)<<127});\n    // Width strictly\
    \ between 0 and 1: first feasible x can be far from the first real column.\n \
    \   // 1 <= 3*y - x <= 2 excludes exactly x divisible by 3.\n    equal(minimize({0,M,0,M},{{1,-3,-1},{-1,3,2}},1,0),Solution{1,1,1});\n\
    \    equal(minimize({0,M,0,M},{{1,-1000000007,-1},{-1,1000000007,2}},1,0),\n \
    \         Solution{1000000005,1,1000000005});\n    assert(!minimize(large,{{0,0,-1}},0,0));\n\
    \    equal(minimize(large,{{0,0,0}},0,0),Solution{-M,-M,0});\n}\n"
  dependsOn:
  - fast/optimization/BoundedILP2.hpp
  isVerificationFile: false
  path: tests/bounded_ilp2.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_ilp2.cpp
layout: document
redirect_from:
- /library/tests/bounded_ilp2.cpp
- /library/tests/bounded_ilp2.cpp.html
title: tests/bounded_ilp2.cpp
---
