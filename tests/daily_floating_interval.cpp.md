---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/FloatingInterval.hpp
    title: "\u5916\u5074\u4E38\u3081\u533A\u9593\u6F14\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/FloatingInterval.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FloatingInterval.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Closed\
    \ enclosure of finite reals; either endpoint may be unbounded.\ntemplate<std::floating_point\
    \ F=double>\nclass FloatingInterval {\n    static_assert(std::numeric_limits<F>::is_iec559);\n\
    \    static constexpr F inf=std::numeric_limits<F>::infinity();\n    F lo_,hi_;\n\
    \n    static F down(F x) { return std::nextafter(x,-inf); }\n    static F up(F\
    \ x) { return std::nextafter(x,inf); }\n    static F extended_product(F x,F y)\
    \ { return x==0||y==0?F{0}:x*y; }\n\npublic:\n    explicit FloatingInterval(F\
    \ point):FloatingInterval(point,point) {}\n\n    FloatingInterval(F lo,F hi):lo_(lo),hi_(hi)\
    \ {\n        if (!(lo<=hi)||lo==inf||hi==-inf) throw std::invalid_argument(\"\
    invalid floating interval\");\n    }\n\n    static FloatingInterval entire() {\
    \ return {-inf,inf}; }\n    F lower() const noexcept { return lo_; }\n    F upper()\
    \ const noexcept { return hi_; }\n    bool contains(F x) const noexcept { return\
    \ std::isfinite(x)&&lo_<=x&&x<=hi_; }\n\n    friend FloatingInterval hull(FloatingInterval\
    \ a,FloatingInterval b) {\n        return {std::min(a.lo_,b.lo_),std::max(a.hi_,b.hi_)};\n\
    \    }\n    friend std::optional<FloatingInterval> intersection(FloatingInterval\
    \ a,FloatingInterval b) {\n        const F lo=std::max(a.lo_,b.lo_),hi=std::min(a.hi_,b.hi_);\n\
    \        if (lo>hi) return std::nullopt;\n        return FloatingInterval(lo,hi);\n\
    \    }\n\n    FloatingInterval operator-() const { return {-hi_,-lo_}; }\n\n \
    \   friend FloatingInterval operator+(FloatingInterval a,FloatingInterval b) {\n\
    \        return {down(a.lo_+b.lo_),up(a.hi_+b.hi_)};\n    }\n    friend FloatingInterval\
    \ operator-(FloatingInterval a,FloatingInterval b) {\n        return {down(a.lo_-b.hi_),up(a.hi_-b.lo_)};\n\
    \    }\n    friend FloatingInterval operator*(FloatingInterval a,FloatingInterval\
    \ b) {\n        if ((a.lo_==0&&a.hi_==0)||(b.lo_==0&&b.hi_==0)) return FloatingInterval(F{0});\n\
    \        const auto [lo,hi]=std::minmax({extended_product(a.lo_,b.lo_),extended_product(a.lo_,b.hi_),\n\
    \                                        extended_product(a.hi_,b.lo_),extended_product(a.hi_,b.hi_)});\n\
    \        const bool nonnegative=(a.lo_>=0&&b.lo_>=0)||(a.hi_<=0&&b.hi_<=0);\n\
    \        const bool nonpositive=(a.lo_>=0&&b.hi_<=0)||(a.hi_<=0&&b.lo_>=0);\n\
    \        return {nonnegative?std::max(F{0},down(lo)):down(lo),\n             \
    \   nonpositive?std::min(F{0},up(hi)):up(hi)};\n    }\n\n    FloatingInterval\
    \ reciprocal() const {\n        if (contains(F{0})) throw std::domain_error(\"\
    interval reciprocal includes zero\");\n        return {hi_==inf?F{0}:down(F{1}/hi_),lo_==-inf?F{0}:up(F{1}/lo_)};\n\
    \    }\n    friend FloatingInterval operator/(FloatingInterval a,FloatingInterval\
    \ b) {\n        return a*b.reciprocal();\n    }\n\n    FloatingInterval square()\
    \ const {\n        const F a=std::abs(lo_),b=std::abs(hi_);\n        const F near=std::min(a,b),far=std::max(a,b);\n\
    \        if (far==0) return FloatingInterval(F{0});\n        return {contains(F{0})?F{0}:std::max(F{0},down(near*near)),up(far*far)};\n\
    \    }\n\n    FloatingInterval square_root() const {\n        if (lo_<0) throw\
    \ std::domain_error(\"interval square root includes negative values\");\n    \
    \    if (hi_==0) return FloatingInterval(F{0});\n        return {lo_==0?F{0}:std::max(F{0},down(std::sqrt(lo_))),up(std::sqrt(hi_))};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_floating_interval.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <cstdint>\n#include <random>\n\
    #include <utility>\n\nusing F=eez::daily::FloatingInterval<float>;\nusing D=eez::daily::FloatingInterval<double>;\n\
    using L=long double;\n\ntemplate<class Interval>\nstatic bool encloses(Interval\
    \ x,L y) {\n    return static_cast<L>(x.lower())<=y&&y<=static_cast<L>(x.upper());\n\
    }\n\nint main() {\n    std::mt19937 rng(20260958);\n    auto draw=[&]{\n     \
    \   for (;;) {\n            const auto x=std::bit_cast<float>(static_cast<std::uint32_t>(rng()));\n\
    \            if (std::isfinite(x)) return x;\n        }\n    };\n    for (int\
    \ z=0;z<18000;++z) {\n        float a=draw(),b=draw(),c=draw(),d=draw();\n   \
    \     if (a>b) std::swap(a,b);\n        if (c>d) std::swap(c,d);\n        const\
    \ F x(a,b),y(c,d);\n        const auto sum=x+y,difference=x-y,product=x*y,neg=-x,square=x.square();\n\
    \        const L samples_x[]{a,(static_cast<L>(a)+b)/2,b};\n        const L samples_y[]{c,(static_cast<L>(c)+d)/2,d};\n\
    \        for (const L u:samples_x) {\n            assert(encloses(neg,-u)&&encloses(square,u*u));\n\
    \            for (const L v:samples_y)\n                assert(encloses(sum,u+v)&&encloses(difference,u-v)&&encloses(product,u*v));\n\
    \        }\n        if (c>0||d<0) {\n            const auto q=x/y;\n         \
    \   for (const L u:samples_x)\n                for (const L v:samples_y) assert(encloses(q,u/v));\n\
    \        }\n        if (a>=0) {\n            const auto root=x.square_root();\n\
    \            for (const L u:samples_x) assert(encloses(root,std::sqrt(u)));\n\
    \        }\n        const auto united=hull(x,y);\n        assert(united.lower()==std::min(a,c)&&united.upper()==std::max(b,d));\n\
    \        const auto common=intersection(x,y);\n        assert(bool(common)==(std::max(a,c)<=std::min(b,d)));\n\
    \        if (common) assert(common->lower()==std::max(a,c)&&common->upper()==std::min(b,d));\n\
    \    }\n    const auto inf=std::numeric_limits<double>::infinity(),max=std::numeric_limits<double>::max();\n\
    \    const auto tiny=std::numeric_limits<double>::denorm_min();\n    const auto\
    \ over=D(max)*D(2);\n    assert(over.lower()==max&&over.upper()==inf);\n    const\
    \ auto under=D(tiny)*D(0.25);\n    assert(under.lower()==0&&under.upper()==tiny);\n\
    \    const auto entire=D::entire();\n    assert(entire.lower()==-inf&&entire.upper()==inf);\n\
    \    const auto zero=entire*D(0);\n    assert(zero.lower()==0&&zero.upper()==0);\n\
    \    const auto positive=D(1,inf).reciprocal(),negative=D(-inf,-1).reciprocal();\n\
    \    assert(positive.lower()==0&&positive.contains(1)&&!positive.contains(-1));\n\
    \    assert(negative.upper()==0&&negative.contains(-1)&&!negative.contains(1));\n\
    \    assert((D(1e16)+D(1)-D(1e16)).contains(1));\n    assert(D(-1,2).square().lower()==0);\n\
    \    assert(D(0,inf).square_root().upper()==inf);\n    try { (void)(D(1)/D(-1,2));assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n    try { (void)D(-1,2).square_root();assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n    try { (void)D(inf);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/math/FloatingInterval.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <random>\n#include <utility>\n\nusing\
    \ F=eez::daily::FloatingInterval<float>;\nusing D=eez::daily::FloatingInterval<double>;\n\
    using L=long double;\n\ntemplate<class Interval>\nstatic bool encloses(Interval\
    \ x,L y) {\n    return static_cast<L>(x.lower())<=y&&y<=static_cast<L>(x.upper());\n\
    }\n\nint main() {\n    std::mt19937 rng(20260958);\n    auto draw=[&]{\n     \
    \   for (;;) {\n            const auto x=std::bit_cast<float>(static_cast<std::uint32_t>(rng()));\n\
    \            if (std::isfinite(x)) return x;\n        }\n    };\n    for (int\
    \ z=0;z<18000;++z) {\n        float a=draw(),b=draw(),c=draw(),d=draw();\n   \
    \     if (a>b) std::swap(a,b);\n        if (c>d) std::swap(c,d);\n        const\
    \ F x(a,b),y(c,d);\n        const auto sum=x+y,difference=x-y,product=x*y,neg=-x,square=x.square();\n\
    \        const L samples_x[]{a,(static_cast<L>(a)+b)/2,b};\n        const L samples_y[]{c,(static_cast<L>(c)+d)/2,d};\n\
    \        for (const L u:samples_x) {\n            assert(encloses(neg,-u)&&encloses(square,u*u));\n\
    \            for (const L v:samples_y)\n                assert(encloses(sum,u+v)&&encloses(difference,u-v)&&encloses(product,u*v));\n\
    \        }\n        if (c>0||d<0) {\n            const auto q=x/y;\n         \
    \   for (const L u:samples_x)\n                for (const L v:samples_y) assert(encloses(q,u/v));\n\
    \        }\n        if (a>=0) {\n            const auto root=x.square_root();\n\
    \            for (const L u:samples_x) assert(encloses(root,std::sqrt(u)));\n\
    \        }\n        const auto united=hull(x,y);\n        assert(united.lower()==std::min(a,c)&&united.upper()==std::max(b,d));\n\
    \        const auto common=intersection(x,y);\n        assert(bool(common)==(std::max(a,c)<=std::min(b,d)));\n\
    \        if (common) assert(common->lower()==std::max(a,c)&&common->upper()==std::min(b,d));\n\
    \    }\n    const auto inf=std::numeric_limits<double>::infinity(),max=std::numeric_limits<double>::max();\n\
    \    const auto tiny=std::numeric_limits<double>::denorm_min();\n    const auto\
    \ over=D(max)*D(2);\n    assert(over.lower()==max&&over.upper()==inf);\n    const\
    \ auto under=D(tiny)*D(0.25);\n    assert(under.lower()==0&&under.upper()==tiny);\n\
    \    const auto entire=D::entire();\n    assert(entire.lower()==-inf&&entire.upper()==inf);\n\
    \    const auto zero=entire*D(0);\n    assert(zero.lower()==0&&zero.upper()==0);\n\
    \    const auto positive=D(1,inf).reciprocal(),negative=D(-inf,-1).reciprocal();\n\
    \    assert(positive.lower()==0&&positive.contains(1)&&!positive.contains(-1));\n\
    \    assert(negative.upper()==0&&negative.contains(-1)&&!negative.contains(1));\n\
    \    assert((D(1e16)+D(1)-D(1e16)).contains(1));\n    assert(D(-1,2).square().lower()==0);\n\
    \    assert(D(0,inf).square_root().upper()==inf);\n    try { (void)(D(1)/D(-1,2));assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n    try { (void)D(-1,2).square_root();assert(false);\
    \ }\n    catch (const std::domain_error&) {}\n    try { (void)D(inf);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/math/FloatingInterval.hpp
  isVerificationFile: false
  path: tests/daily_floating_interval.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_floating_interval.cpp
layout: document
redirect_from:
- /library/tests/daily_floating_interval.cpp
- /library/tests/daily_floating_interval.cpp.html
title: tests/daily_floating_interval.cpp
---
