---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/ExactSubsetProduct.hpp
    title: "\u90E8\u5206\u96C6\u5408\u306E\u7A4D\u304C\u6307\u5B9A\u5024\u306B\u306A\
      \u308B\u500B\u6570"
  - icon: ':warning:'
    path: daily/math/BracketedRoot.hpp
    title: "\u7B26\u53F7\u5909\u5316\u533A\u9593\u304B\u3089\u5B9F\u6839\u3092\u6C42\
      \u3081\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/ExactSubsetProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/ExactSubsetProduct.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct ExactSubsetProduct {\n    std::uint64_t\
    \ count=0;\n    std::optional<std::vector<std::size_t>> indices;\n};\n\ninline\
    \ ExactSubsetProduct exact_subset_product(std::span<const std::uint64_t> values,\n\
    \                                               std::uint64_t target) {\n    using\
    \ U=std::uint64_t;\n    if (values.size()>=std::numeric_limits<U>::digits)\n \
    \       throw std::length_error(\"subset product count can exceed uint64_t\");\n\
    \    if (!target) {\n        std::size_t nonzero=0, first_zero=values.size();\n\
    \        for (std::size_t i=0;i<values.size();++i) {\n            if (values[i])\
    \ ++nonzero;\n            else if (first_zero==values.size()) first_zero=i;\n\
    \        }\n        if (first_zero==values.size()) return {};\n        return\
    \ {(U{1}<<values.size())-(U{1}<<nonzero),std::vector<std::size_t>{first_zero}};\n\
    \    }\n    struct State { U count; U previous; std::size_t picked; };\n    std::map<U,State>\
    \ states;\n    states.emplace(1,State{1,0,0});\n    for (std::size_t i=0;i<values.size();++i)\
    \ {\n        const auto v=values[i];\n        if (!v||target%v) continue;\n  \
    \      if (v==1) {\n            for (auto& [product,state]:states) state.count*=2;\n\
    \            continue;\n        }\n        // Every new product is larger, so\
    \ descending traversal cannot use i twice.\n        for (auto it=states.end();it!=states.begin();)\
    \ {\n            --it;\n            const auto p=it->first;\n            if (p>target/v)\
    \ continue;\n            const auto next=p*v;\n            if (target%next) continue;\n\
    \            states.try_emplace(next,State{0,p,i}).first->second.count+=it->second.count;\n\
    \        }\n    }\n    const auto hit=states.find(target);\n    if (hit==states.end())\
    \ return {};\n    ExactSubsetProduct out{hit->second.count,std::vector<std::size_t>{}};\n\
    \    for (auto p=target;p!=1;) {\n        const auto& state=states.find(p)->second;\n\
    \        out.indices->push_back(state.picked);\n        p=state.previous;\n  \
    \  }\n    // Reverse the witness so that indices are in input order.\n    std::reverse(out.indices->begin(),out.indices->end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/BracketedRoot.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/BracketedRoot.hpp.html\n#line\
    \ 4 \"daily/math/BracketedRoot.hpp\"\n#include <cmath>\n#line 6 \"daily/math/BracketedRoot.hpp\"\
    \n#include <numeric>\n#line 9 \"daily/math/BracketedRoot.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct BracketedRoot {\n    long double left,right,best,f_best;\n    std::size_t\
    \ evaluations;\n    bool converged;\n};\n\n// Bisection guarantees interval contraction;\
    \ a Ridder step may refine it further.\ntemplate<class Function>\nstd::optional<BracketedRoot>\
    \ bracketed_root(Function&& f,long double left,long double right,\n    long double\
    \ abs_tol=0,long double rel_tol=1e-12L,std::size_t max_iterations=128) {\n   \
    \ if (!std::isfinite(left)||!std::isfinite(right)||left>right||\n        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid root bracket or tolerance\");\n\
    \    std::size_t evaluations=0;\n    auto eval=[&](long double x) -> long double\
    \ {\n        const long double y=f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"\
    nonfinite root function value\");\n        ++evaluations;\n        return y;\n\
    \    };\n    auto a=left,b=right,fa=eval(a);\n    const auto exact=[&](long double\
    \ x) {\n        return BracketedRoot{x,x,x,0,evaluations,true};\n    };\n    if\
    \ (fa==0) return exact(a);\n    if (a==b) return std::nullopt;\n    auto fb=eval(b);\n\
    \    if (fb==0) return exact(b);\n    if (std::signbit(fa)==std::signbit(fb))\
    \ return std::nullopt;\n    const auto finish=[&](bool converged) {\n        const\
    \ bool choose_left=std::abs(fa)<=std::abs(fb);\n        return BracketedRoot{a,b,choose_left?a:b,choose_left?fa:fb,evaluations,converged};\n\
    \    };\n    const auto update=[&](long double x,long double fx){\n        if\
    \ (std::signbit(fx)==std::signbit(fa)) { a=x;fa=fx; }\n        else { b=x;fb=fx;\
    \ }\n    };\n    const auto done=[&](long double m) {\n        if (m==a||m==b)\
    \ return true;\n        const auto scale=std::max(std::abs(a),std::abs(b));\n\
    \        return std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;\n    };\n    for\
    \ (std::size_t k=0;k<max_iterations;++k) {\n        const auto m=std::midpoint(a,b);\n\
    \        if (done(m)) return finish(true);\n        const auto fm=eval(m);\n \
    \       if (fm==0) return exact(m);\n        const auto old_a=a,old_b=b,old_fa=fa,old_fb=fb;\n\
    \        update(m,fm);\n        const auto scale=std::max({std::abs(old_fa),std::abs(old_fb),std::abs(fm)});\n\
    \        const auto x=old_fa/scale,y=old_fb/scale,z=fm/scale;\n        const auto\
    \ d=std::sqrt(z*z-x*y);\n        if (!(d>0)) continue;\n        const auto fraction=std::abs(z/d);\n\
    \        const auto toward_right=std::signbit(old_fa)==std::signbit(fm);\n   \
    \     const auto r=std::lerp(m,toward_right?old_b:old_a,fraction);\n        if\
    \ (!(a<r&&r<b)) continue;\n        const auto fr=eval(r);\n        if (fr==0)\
    \ return exact(r);\n        update(r,fr);\n    }\n    return finish(done(std::midpoint(a,b)));\n\
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_subset_product_bracketed_root.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_subset_product_bracketed_root.cpp\"\
    \n#include <random>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing\
    \ R=long double;\n\nint main() {\n    std::mt19937 gen(978727);\n    for (int\
    \ z=0;z<3600;++z) {\n        const std::size_t n=gen()%15;\n        std::vector<U>\
    \ a(n);\n        for (auto& v:a) v=z%4?gen()%14:gen()%4+1;\n        U target=gen()%2000;\n\
    \        if (z%3==0) {\n            target=1;\n            for (const auto v:a)\
    \ if (gen()%3==0) target*=v;\n        }\n        if (z%9==0) target=z%2;\n   \
    \     U count=0;\n        for (U mask=0;mask<(U{1}<<n);++mask) {\n           \
    \ U v=1;\n            // Maximum oracle product is 13^14, which fits in uint64_t.\n\
    \            for (std::size_t i=0;i<n;++i) if ((mask>>i)&1) v*=a[i];\n       \
    \     if (v==target) ++count;\n        }\n        const auto got=exact_subset_product(a,target);\n\
    \        assert(got.count==count&&bool(got.indices)==(count!=0));\n        if\
    \ (got.indices) {\n            U v=1;\n            for (std::size_t j=0;j<got.indices->size();++j)\
    \ {\n                const auto k=(*got.indices)[j];\n                assert(k<n\
    \ && (!j||(*got.indices)[j-1]<k));\n                v*=a[k];\n            }\n\
    \            assert(v==target);\n        }\n    }\n    const U max=std::numeric_limits<U>::max();\n\
    \    const std::vector<U> huge{max,max,1,0,3,max/3,6};\n    assert(exact_subset_product(huge,max).count==6);\n\
    \    assert(exact_subset_product(std::vector<U>(63,1),1).count==(U{1}<<63));\n\
    \    assert(exact_subset_product(std::vector<U>(63,0),0).count==(U{1}<<63)-1);\n\
    \    try { (void)exact_subset_product(std::vector<U>(64,1),1); assert(false);\
    \ }\n    catch (const std::length_error&) {}\n\n    for (int z=0;z<2600;++z) {\n\
    \        const R root=(int(gen()%20001)-10000)/10000.L;\n        const R sign=z%2?1:-1;\n\
    \        const auto f=[&](R x){\n            const auto d=x-root;\n          \
    \  if (z%3==0) return sign*d*(0.007L+d*d);\n            if (z%3==1) return sign*d*std::exp(x);\n\
    \            return sign*d/(0.001L+d*d);\n        };\n        std::size_t calls=0;\n\
    \        const R left=root-(1+gen()%700)/100.L,right=root+(1+gen()%700)/100.L;\n\
    \        const auto got=bracketed_root([&](R x){assert(left<=x&&x<=right);++calls;return\
    \ f(x);},\n                                     left,right,1e-14L,1e-14L);\n \
    \       assert(got&&got->converged&&got->left<=root&&root<=got->right&&got->evaluations==calls);\n\
    \        assert(std::abs(got->best-root)<1e-12L&&f(got->best)==got->f_best);\n\
    \    }\n    const auto pi=std::acos(-1.L);\n    const auto sinus=bracketed_root([](R\
    \ x){return std::sin(x);},3,4,0,1e-16L);\n    assert(sinus&&sinus->converged&&std::abs(sinus->best-pi)<1e-15L);\n\
    \    const auto wide=std::numeric_limits<R>::max();\n    const auto linear=bracketed_root([](R\
    \ x){return x;},-wide,wide);\n    assert(linear&&linear->best==0&&linear->evaluations==3);\n\
    \    const auto exhausted=bracketed_root([](R x){return x*x-2;},0,2,0,0,1);\n\
    \    assert(exhausted&&!exhausted->converged&&exhausted->left<=std::sqrt(2.L)&&exhausted->right>=std::sqrt(2.L));\n\
    \    assert(!bracketed_root([](R x){return x*x+1;},-1,1));\n    const auto endpoint=bracketed_root([](R\
    \ x){return x-2;},2,2);\n    assert(endpoint&&endpoint->best==2&&endpoint->evaluations==1);\n\
    \    const R adjacent=std::nextafter(1.L,2.L);\n    const auto precision=bracketed_root([&](R\
    \ x){return x==1?-1.L:1.L;},1,adjacent,0,0);\n    assert(precision&&precision->converged&&precision->evaluations==2);\n\
    \    try { (void)bracketed_root([](R){return std::numeric_limits<R>::infinity();},0,1);\
    \ assert(false); }\n    catch (const std::domain_error&) {}\n    try { (void)bracketed_root([](R\
    \ x){return x;},1,0); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/dp/ExactSubsetProduct.hpp\"\n#include \"../daily/math/BracketedRoot.hpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n\nusing namespace\
    \ eez::daily;\nusing U=std::uint64_t;\nusing R=long double;\n\nint main() {\n\
    \    std::mt19937 gen(978727);\n    for (int z=0;z<3600;++z) {\n        const\
    \ std::size_t n=gen()%15;\n        std::vector<U> a(n);\n        for (auto& v:a)\
    \ v=z%4?gen()%14:gen()%4+1;\n        U target=gen()%2000;\n        if (z%3==0)\
    \ {\n            target=1;\n            for (const auto v:a) if (gen()%3==0) target*=v;\n\
    \        }\n        if (z%9==0) target=z%2;\n        U count=0;\n        for (U\
    \ mask=0;mask<(U{1}<<n);++mask) {\n            U v=1;\n            // Maximum\
    \ oracle product is 13^14, which fits in uint64_t.\n            for (std::size_t\
    \ i=0;i<n;++i) if ((mask>>i)&1) v*=a[i];\n            if (v==target) ++count;\n\
    \        }\n        const auto got=exact_subset_product(a,target);\n        assert(got.count==count&&bool(got.indices)==(count!=0));\n\
    \        if (got.indices) {\n            U v=1;\n            for (std::size_t\
    \ j=0;j<got.indices->size();++j) {\n                const auto k=(*got.indices)[j];\n\
    \                assert(k<n && (!j||(*got.indices)[j-1]<k));\n               \
    \ v*=a[k];\n            }\n            assert(v==target);\n        }\n    }\n\
    \    const U max=std::numeric_limits<U>::max();\n    const std::vector<U> huge{max,max,1,0,3,max/3,6};\n\
    \    assert(exact_subset_product(huge,max).count==6);\n    assert(exact_subset_product(std::vector<U>(63,1),1).count==(U{1}<<63));\n\
    \    assert(exact_subset_product(std::vector<U>(63,0),0).count==(U{1}<<63)-1);\n\
    \    try { (void)exact_subset_product(std::vector<U>(64,1),1); assert(false);\
    \ }\n    catch (const std::length_error&) {}\n\n    for (int z=0;z<2600;++z) {\n\
    \        const R root=(int(gen()%20001)-10000)/10000.L;\n        const R sign=z%2?1:-1;\n\
    \        const auto f=[&](R x){\n            const auto d=x-root;\n          \
    \  if (z%3==0) return sign*d*(0.007L+d*d);\n            if (z%3==1) return sign*d*std::exp(x);\n\
    \            return sign*d/(0.001L+d*d);\n        };\n        std::size_t calls=0;\n\
    \        const R left=root-(1+gen()%700)/100.L,right=root+(1+gen()%700)/100.L;\n\
    \        const auto got=bracketed_root([&](R x){assert(left<=x&&x<=right);++calls;return\
    \ f(x);},\n                                     left,right,1e-14L,1e-14L);\n \
    \       assert(got&&got->converged&&got->left<=root&&root<=got->right&&got->evaluations==calls);\n\
    \        assert(std::abs(got->best-root)<1e-12L&&f(got->best)==got->f_best);\n\
    \    }\n    const auto pi=std::acos(-1.L);\n    const auto sinus=bracketed_root([](R\
    \ x){return std::sin(x);},3,4,0,1e-16L);\n    assert(sinus&&sinus->converged&&std::abs(sinus->best-pi)<1e-15L);\n\
    \    const auto wide=std::numeric_limits<R>::max();\n    const auto linear=bracketed_root([](R\
    \ x){return x;},-wide,wide);\n    assert(linear&&linear->best==0&&linear->evaluations==3);\n\
    \    const auto exhausted=bracketed_root([](R x){return x*x-2;},0,2,0,0,1);\n\
    \    assert(exhausted&&!exhausted->converged&&exhausted->left<=std::sqrt(2.L)&&exhausted->right>=std::sqrt(2.L));\n\
    \    assert(!bracketed_root([](R x){return x*x+1;},-1,1));\n    const auto endpoint=bracketed_root([](R\
    \ x){return x-2;},2,2);\n    assert(endpoint&&endpoint->best==2&&endpoint->evaluations==1);\n\
    \    const R adjacent=std::nextafter(1.L,2.L);\n    const auto precision=bracketed_root([&](R\
    \ x){return x==1?-1.L:1.L;},1,adjacent,0,0);\n    assert(precision&&precision->converged&&precision->evaluations==2);\n\
    \    try { (void)bracketed_root([](R){return std::numeric_limits<R>::infinity();},0,1);\
    \ assert(false); }\n    catch (const std::domain_error&) {}\n    try { (void)bracketed_root([](R\
    \ x){return x;},1,0); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/dp/ExactSubsetProduct.hpp
  - daily/math/BracketedRoot.hpp
  isVerificationFile: false
  path: tests/daily_subset_product_bracketed_root.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_subset_product_bracketed_root.cpp
layout: document
redirect_from:
- /library/tests/daily_subset_product_bracketed_root.cpp
- /library/tests/daily_subset_product_bracketed_root.cpp.html
title: tests/daily_subset_product_bracketed_root.cpp
---
