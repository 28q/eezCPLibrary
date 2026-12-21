---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/OnlineWeightedCovariance.hpp
    title: "\u30AA\u30F3\u30E9\u30A4\u30F3\u91CD\u307F\u4ED8\u304D\u5171\u5206\u6563"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/OnlineWeightedCovariance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/OnlineWeightedCovariance.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <optional>\n#include <utility>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nclass OnlineWeightedCovariance\
    \ {\n    using R=long double;\n\npublic:\n    struct Moments { R variance_x,variance_y,covariance;\
    \ };\n\nprivate:\n    R weight_=0,x_=0,y_=0,bias_=0;\n    Moments m_{0,0,0};\n\
    \n    static R scaled_difference(R a,R b,R scale) {\n        const R d=a-b;\n\
    \        return std::isfinite(d)?d*scale:a*scale-b*scale;\n    }\n    static bool\
    \ finite(Moments m) {\n        return std::isfinite(m.variance_x)&&std::isfinite(m.variance_y)&&std::isfinite(m.covariance);\n\
    \    }\n\npublic:\n    R total_weight() const noexcept { return weight_; }\n\n\
    \    std::optional<std::pair<R,R>> mean() const {\n        if (!weight_) return\
    \ std::nullopt;\n        return std::pair{x_,y_};\n    }\n\n    std::optional<Moments>\
    \ population() const {\n        if (!weight_) return std::nullopt;\n        return\
    \ m_;\n    }\n\n    // Reliability-weight estimate: divide central sums by W-sum(w_i^2)/W.\n\
    \    std::optional<Moments> reliability_unbiased() const {\n        if (!(bias_>0))\
    \ return std::nullopt;\n        const Moments out{m_.variance_x/bias_,m_.variance_y/bias_,m_.covariance/bias_};\n\
    \        if (!finite(out)) throw std::overflow_error(\"unbiased covariance overflow\"\
    );\n        return out;\n    }\n\n    std::optional<R> correlation() const {\n\
    \        if (!(m_.variance_x>0&&m_.variance_y>0)) return std::nullopt;\n     \
    \   return std::clamp((m_.covariance/std::sqrt(m_.variance_x))/std::sqrt(m_.variance_y),-1.L,1.L);\n\
    \    }\n\n    void add(R x,R y,R weight=1) {\n        if (!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(weight)||!(weight>=0))\n\
    \            throw std::invalid_argument(\"invalid weighted observation\");\n\
    \        OnlineWeightedCovariance point;\n        point.weight_=weight;\n    \
    \    point.x_=x;\n        point.y_=y;\n        merge(point);\n    }\n\n    void\
    \ merge(const OnlineWeightedCovariance& other) {\n        if (!other.weight_)\
    \ return;\n        if (!weight_) { *this=other; return; }\n        const R total=weight_+other.weight_;\n\
    \        if (!std::isfinite(total)) throw std::overflow_error(\"covariance weight\
    \ sum overflow\");\n        const R a=weight_/total,b=other.weight_/total;\n \
    \       const R scale=std::sqrt(a)*std::sqrt(b);\n        const R dx=scaled_difference(other.x_,x_,scale),dy=scaled_difference(other.y_,y_,scale);\n\
    \        const Moments m{a*m_.variance_x+b*other.m_.variance_x+dx*dx,\n      \
    \                  a*m_.variance_y+b*other.m_.variance_y+dy*dy,\n            \
    \            a*m_.covariance+b*other.m_.covariance+dx*dy};\n        if (!finite(m))\
    \ throw std::overflow_error(\"covariance moments overflow\");\n        // Interpolate\
    \ from the heavier sample to preserve small interpolation parameters.\n      \
    \  const R x=a>=b?std::lerp(x_,other.x_,b):std::lerp(other.x_,x_,a);\n       \
    \ const R y=a>=b?std::lerp(y_,other.y_,b):std::lerp(other.y_,y_,a);\n        const\
    \ R bias=a*a*bias_+b*b*other.bias_+2*(a*b);\n        weight_=total;\n        x_=x;\n\
    \        y_=y;\n        bias_=bias;\n        m_=m;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_online_weighted_covariance.cpp\"\n#include\
    \ <array>\n#include <cassert>\n#include <limits>\n#include <random>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\nusing R=long double;\n\nstatic bool\
    \ close(R a,R b,R rel=5e-12L) {\n    return std::abs(a-b)<=rel*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\n\nint main() {\n    std::mt19937 rng(758861);\n    for (int z=0;z<3300;++z)\
    \ {\n        const unsigned n=2+rng()%100;\n        std::vector<std::array<R,3>>\
    \ observations;\n        OnlineWeightedCovariance direct,left,right,batches[5];\n\
    \        R w=0,w2=0,mx=0,my=0;\n        const R tx=z%3==0?1e10L:0,ty=z%5==0?-1e10L:0;\n\
    \        for (unsigned i=0;i<n;++i) {\n            const R x=(int(rng()%2001)-1000)/4.L;\n\
    \            const R y=(int(rng()%1401)-700)/4.L+x/2;\n            const R weight=(1+rng()%48)/4.L;\n\
    \            observations.push_back({x,y,weight});\n            direct.add(tx+x,ty+y,weight);\n\
    \            (i%2?left:right).add(tx+x,ty+y,weight);\n            batches[i%5].add(tx+x,ty+y,weight);\n\
    \            w+=weight;\n            w2+=weight*weight;\n            mx+=weight*x;\n\
    \            my+=weight*y;\n        }\n        mx/=w;\n        my/=w;\n      \
    \  R sx=0,sy=0,c=0;\n        for (const auto& [x,y,ww]:observations) {\n     \
    \       sx+=ww*(x-mx)*(x-mx);\n            sy+=ww*(y-my)*(y-my);\n           \
    \ c+=ww*(x-mx)*(y-my);\n        }\n        left.merge(right);\n        batches[4].merge(batches[0]);\n\
    \        batches[1].merge(batches[2]);\n        batches[1].merge(batches[3]);\n\
    \        batches[1].merge(batches[4]);\n        const auto tol=(tx||ty)?2e-7L:5e-12L;\n\
    \        for (const auto* result:{&direct,&left,&batches[1]}) {\n            assert(result->total_weight()==w);\n\
    \            assert(result->mean()&&close(result->mean()->first-tx,mx,tol)&&close(result->mean()->second-ty,my,tol));\n\
    \            const auto m=result->population(),u=result->reliability_unbiased();\n\
    \            assert(m&&u);\n            assert(close(m->variance_x,sx/w,tol)&&close(m->variance_y,sy/w,tol)&&close(m->covariance,c/w,tol));\n\
    \            const R den=w-w2/w;\n            assert(close(u->variance_x,sx/den,tol)&&close(u->variance_y,sy/den,tol)&&close(u->covariance,c/den,tol));\n\
    \            assert(result->correlation()&&close(*result->correlation(),c/std::sqrt(sx*sy),tol));\n\
    \        }\n    }\n    OnlineWeightedCovariance empty,one;\n    empty.add(12,34,0);\n\
    \    assert(!empty.mean()&&!empty.population()&&!empty.correlation()&&!empty.reliability_unbiased());\n\
    \    one.add(7,19,2);\n    assert(one.mean()->first==7&&one.population()->variance_x==0&&!one.reliability_unbiased());\n\
    \    one.merge(one);\n    assert(one.total_weight()==4&&one.reliability_unbiased()->variance_x==0&&!one.correlation());\n\
    \    OnlineWeightedCovariance tiny;\n    tiny.add(0,0,1);\n    tiny.add(3,4,1e-23L);\
    \ // W - sum(w_i^2)/W computed naively would round to zero.\n    assert(close(tiny.reliability_unbiased()->variance_x,4.5L));\n\
    \    assert(close(tiny.reliability_unbiased()->covariance,6));\n    const auto\
    \ max=std::numeric_limits<R>::max();\n    OnlineWeightedCovariance large;\n  \
    \  large.add(4,7,max);\n    try { large.merge(large);assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    assert(large.total_weight()==max&&large.mean()->first==4&&large.population()->variance_x==0);\n\
    \    OnlineWeightedCovariance excessive;\n    excessive.add(0,0);\n    try { excessive.add(max,max);assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    assert(excessive.total_weight()==1&&excessive.mean()->first==0);\n\
    \    try { empty.add(0,0,-1);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/math/OnlineWeightedCovariance.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <limits>\n#include <random>\n#include <vector>\n\n\
    using namespace eez::daily;\nusing R=long double;\n\nstatic bool close(R a,R b,R\
    \ rel=5e-12L) {\n    return std::abs(a-b)<=rel*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\n\nint main() {\n    std::mt19937 rng(758861);\n    for (int z=0;z<3300;++z)\
    \ {\n        const unsigned n=2+rng()%100;\n        std::vector<std::array<R,3>>\
    \ observations;\n        OnlineWeightedCovariance direct,left,right,batches[5];\n\
    \        R w=0,w2=0,mx=0,my=0;\n        const R tx=z%3==0?1e10L:0,ty=z%5==0?-1e10L:0;\n\
    \        for (unsigned i=0;i<n;++i) {\n            const R x=(int(rng()%2001)-1000)/4.L;\n\
    \            const R y=(int(rng()%1401)-700)/4.L+x/2;\n            const R weight=(1+rng()%48)/4.L;\n\
    \            observations.push_back({x,y,weight});\n            direct.add(tx+x,ty+y,weight);\n\
    \            (i%2?left:right).add(tx+x,ty+y,weight);\n            batches[i%5].add(tx+x,ty+y,weight);\n\
    \            w+=weight;\n            w2+=weight*weight;\n            mx+=weight*x;\n\
    \            my+=weight*y;\n        }\n        mx/=w;\n        my/=w;\n      \
    \  R sx=0,sy=0,c=0;\n        for (const auto& [x,y,ww]:observations) {\n     \
    \       sx+=ww*(x-mx)*(x-mx);\n            sy+=ww*(y-my)*(y-my);\n           \
    \ c+=ww*(x-mx)*(y-my);\n        }\n        left.merge(right);\n        batches[4].merge(batches[0]);\n\
    \        batches[1].merge(batches[2]);\n        batches[1].merge(batches[3]);\n\
    \        batches[1].merge(batches[4]);\n        const auto tol=(tx||ty)?2e-7L:5e-12L;\n\
    \        for (const auto* result:{&direct,&left,&batches[1]}) {\n            assert(result->total_weight()==w);\n\
    \            assert(result->mean()&&close(result->mean()->first-tx,mx,tol)&&close(result->mean()->second-ty,my,tol));\n\
    \            const auto m=result->population(),u=result->reliability_unbiased();\n\
    \            assert(m&&u);\n            assert(close(m->variance_x,sx/w,tol)&&close(m->variance_y,sy/w,tol)&&close(m->covariance,c/w,tol));\n\
    \            const R den=w-w2/w;\n            assert(close(u->variance_x,sx/den,tol)&&close(u->variance_y,sy/den,tol)&&close(u->covariance,c/den,tol));\n\
    \            assert(result->correlation()&&close(*result->correlation(),c/std::sqrt(sx*sy),tol));\n\
    \        }\n    }\n    OnlineWeightedCovariance empty,one;\n    empty.add(12,34,0);\n\
    \    assert(!empty.mean()&&!empty.population()&&!empty.correlation()&&!empty.reliability_unbiased());\n\
    \    one.add(7,19,2);\n    assert(one.mean()->first==7&&one.population()->variance_x==0&&!one.reliability_unbiased());\n\
    \    one.merge(one);\n    assert(one.total_weight()==4&&one.reliability_unbiased()->variance_x==0&&!one.correlation());\n\
    \    OnlineWeightedCovariance tiny;\n    tiny.add(0,0,1);\n    tiny.add(3,4,1e-23L);\
    \ // W - sum(w_i^2)/W computed naively would round to zero.\n    assert(close(tiny.reliability_unbiased()->variance_x,4.5L));\n\
    \    assert(close(tiny.reliability_unbiased()->covariance,6));\n    const auto\
    \ max=std::numeric_limits<R>::max();\n    OnlineWeightedCovariance large;\n  \
    \  large.add(4,7,max);\n    try { large.merge(large);assert(false); }\n    catch\
    \ (const std::overflow_error&) {}\n    assert(large.total_weight()==max&&large.mean()->first==4&&large.population()->variance_x==0);\n\
    \    OnlineWeightedCovariance excessive;\n    excessive.add(0,0);\n    try { excessive.add(max,max);assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    assert(excessive.total_weight()==1&&excessive.mean()->first==0);\n\
    \    try { empty.add(0,0,-1);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/math/OnlineWeightedCovariance.hpp
  isVerificationFile: false
  path: tests/daily_online_weighted_covariance.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_weighted_covariance.cpp
layout: document
redirect_from:
- /library/tests/daily_online_weighted_covariance.cpp
- /library/tests/daily_online_weighted_covariance.cpp.html
title: tests/daily_online_weighted_covariance.cpp
---
