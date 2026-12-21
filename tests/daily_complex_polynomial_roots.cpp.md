---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/ComplexPolynomialRoots.hpp
    title: "\u8907\u7D20\u4FC2\u6570\u591A\u9805\u5F0F\u306E\u5168\u6839\u306E\u6570\
      \u5024\u8FD1\u4F3C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/ComplexPolynomialRoots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ComplexPolynomialRoots.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <complex>\n#include <cstddef>\n\
    #include <limits>\n#include <numbers>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class ComplexRootsStatus {\
    \ converged,iteration_limit,breakdown };\nstruct ComplexRootsOptions {\n    std::size_t\
    \ max_iterations=240;\n    long double tolerance=1e-12L;\n};\nstruct ComplexPolynomialRoots\
    \ {\n    std::vector<std::complex<long double>> roots;\n    long double max_scaled_relative_residual=0;\n\
    \    std::size_t iterations=0;\n    ComplexRootsStatus status=ComplexRootsStatus::breakdown;\n\
    };\n\n// Aberth-Ehrlich approximation of all roots, with one global power-of-two\
    \ scaling.\ninline ComplexPolynomialRoots complex_polynomial_roots(\n        std::span<const\
    \ std::complex<long double>> coefficients,ComplexRootsOptions options={}) {\n\
    \    using R=long double;\n    using C=std::complex<R>;\n    if (!(options.tolerance>0&&options.tolerance<1))\n\
    \        throw std::invalid_argument(\"invalid complex root tolerance\");\n  \
    \  const auto finite=[](C z){return std::isfinite(z.real())&&std::isfinite(z.imag());};\n\
    \    for (const auto z:coefficients)\n        if (!finite(z)) throw std::invalid_argument(\"\
    nonfinite polynomial coefficient\");\n    auto end=coefficients.size();\n    while\
    \ (end&&coefficients[end-1]==C{}) --end;\n    if (!end) throw std::invalid_argument(\"\
    zero polynomial has no finite root list\");\n    if (end>257) throw std::length_error(\"\
    complex root degree exceeds 256\");\n    std::size_t zeros=0;\n    while (coefficients[zeros]==C{})\
    \ ++zeros;\n    const auto a=coefficients.subspan(zeros,end-zeros);\n    const\
    \ auto n=a.size()-1;\n    ComplexPolynomialRoots result;\n    if (!n) {\n    \
    \    result.roots.resize(zeros);\n        result.status=ComplexRootsStatus::converged;\n\
    \        return result;\n    }\n\n    const auto component_scale=[](C z){return\
    \ std::max(std::abs(z.real()),std::abs(z.imag()));};\n    const auto log_abs=[&](C\
    \ z) {\n        const auto s=component_scale(z);\n        return std::log2(s)+std::log2(std::abs(z/s));\n\
    \    };\n    const auto direction=[&](C z) {\n        const auto w=z/component_scale(z);\n\
    \        return w/std::abs(w);\n    };\n    const R leading_log=log_abs(a.back());\n\
    \    const C leading_dir=direction(a.back());\n    R e=-std::numeric_limits<R>::infinity();\n\
    \    for (std::size_t i=0;i<n;++i) if (a[i]!=C{})\n        e=std::max(e,(log_abs(a[i])-leading_log)/static_cast<R>(n-i));\n\
    \    const int scale_exponent=static_cast<int>(std::ceil(e));\n    std::vector<C>\
    \ q(n+1);\n    q.back()=1;\n    for (std::size_t i=0;i<n;++i) if (a[i]!=C{}) {\n\
    \        const R amplitude=std::exp2(log_abs(a[i])-leading_log-static_cast<R>(scale_exponent)*(n-i));\n\
    \        q[i]=amplitude*(direction(a[i])*std::conj(leading_dir));\n        if\
    \ (q[i]==C{}||!finite(q[i])) return result;\n    }\n\n    const auto evaluate=[&](C\
    \ z,C& p,C& derivative) {\n        const R abs_z=std::abs(z);\n        R reference=1;\n\
    \        p=1;derivative=0;\n        for (std::size_t i=n;i-->0;) {\n         \
    \   derivative=derivative*z+p;\n            p=p*z+q[i];\n            reference=reference*abs_z+std::abs(q[i]);\n\
    \        }\n        return std::abs(p)/reference;\n    };\n    std::vector<C>\
    \ roots(n),next(n);\n    const auto finish=[&](ComplexRootsStatus status) {\n\
    \        result.status=status;\n        result.roots.assign(zeros,C{});\n    \
    \    for (const auto z:roots) {\n            C p,d;\n            const R residual=evaluate(z,p,d);\n\
    \            result.max_scaled_relative_residual=std::isfinite(residual)\n   \
    \             ?std::max(result.max_scaled_relative_residual,residual):std::numeric_limits<R>::infinity();\n\
    \            const C x(std::scalbn(z.real(),scale_exponent),std::scalbn(z.imag(),scale_exponent));\n\
    \            if (!finite(x)||(x==C{}&&z!=C{})) {\n                result.roots.clear();\n\
    \                result.status=ComplexRootsStatus::breakdown;\n              \
    \  return result;\n            }\n            result.roots.push_back(x);\n   \
    \     }\n        return result;\n    };\n    if (n==1) { roots[0]=-q[0];return\
    \ finish(ComplexRootsStatus::converged); }\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        const R angle=2*std::numbers::pi_v<R>*(static_cast<R>(i)+0.375L)/n;\n\
    \        roots[i]=std::polar(1.75L,angle);\n    }\n    for (std::size_t step=0;step<options.max_iterations;++step)\
    \ {\n        bool converged=true;\n        ++result.iterations;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            const C z=roots[i];\n            C p,derivative;\n\
    \            const R residual=evaluate(z,p,derivative);\n            if (!std::isfinite(residual))\
    \ return finish(ComplexRootsStatus::breakdown);\n            if (p==C{}) {\n \
    \               for (std::size_t j=0;j<n;++j)\n                    if (j!=i&&z==roots[j])\
    \ return finish(ComplexRootsStatus::breakdown);\n                next[i]=z;\n\
    \                continue;\n            }\n            C repulsion{};\n      \
    \      for (std::size_t j=0;j<n;++j) if (i!=j) {\n                const C diff=z-roots[j];\n\
    \                if (diff==C{}) return finish(ComplexRootsStatus::breakdown);\n\
    \                repulsion+=R{1}/diff;\n            }\n            const C denominator=derivative-p*repulsion;\n\
    \            if (denominator==C{}||!finite(denominator)) return finish(ComplexRootsStatus::breakdown);\n\
    \            C delta=p/denominator;\n            if (!finite(delta)) return finish(ComplexRootsStatus::breakdown);\n\
    \            const R size=std::abs(delta);\n            if (size>options.tolerance*(1+std::abs(z))||residual>options.tolerance)\
    \ converged=false;\n            if (size>2) {\n                // Scale first\
    \ by a finite component if the complex norm overflowed.\n                delta/=component_scale(delta);\n\
    \                delta*=R{2}/std::abs(delta);\n            }\n            for\
    \ (int k=0;k<16&&std::abs(z-delta)>4;++k) delta/=R{2};\n            next[i]=z-delta;\n\
    \            if (!finite(next[i])||std::abs(next[i])>4) return finish(ComplexRootsStatus::breakdown);\n\
    \        }\n        if (converged) return finish(ComplexRootsStatus::converged);\n\
    \        roots.swap(next);\n    }\n    return finish(ComplexRootsStatus::iteration_limit);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_complex_polynomial_roots.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ R=long double;\nusing C=std::complex<R>;\nusing V=std::vector<C>;\n\nstatic\
    \ V from_roots(const V& roots) {\n    V p{1};\n    for (const C r:roots) {\n \
    \       V q(p.size()+1);\n        for (std::size_t i=0;i<p.size();++i) {q[i]-=r*p[i];q[i+1]+=p[i];}\n\
    \        p.swap(q);\n    }\n    return p;\n}\n\nstatic void compare(const V& want,const\
    \ V& p,R tol=5e-9L) {\n    const auto result=complex_polynomial_roots(p);\n  \
    \  assert(result.status==ComplexRootsStatus::converged&&result.roots.size()==want.size());\n\
    \    assert(result.max_scaled_relative_residual<1e-10L);\n    std::vector<bool>\
    \ found(want.size());\n    for (const auto z:result.roots) {\n        std::size_t\
    \ best=want.size();\n        R e=std::numeric_limits<R>::infinity();\n       \
    \ for (std::size_t j=0;j<want.size();++j) if (!found[j]) {\n            const\
    \ R d=std::abs(z-want[j]);\n            if (d<e) { e=d;best=j; }\n        }\n\
    \        assert(best<want.size()&&e<tol*std::max(1.L,std::abs(want[best])));\n\
    \        found[best]=true;\n    }\n}\n\nint main() {\n    std::mt19937 rng(814498);\n\
    \    for (int z=0;z<1200;++z) {\n        const unsigned d=1+rng()%18;\n      \
    \  V want,nonzero;\n        const auto phase=(rng()%1000)/1000.L;\n        for\
    \ (unsigned i=0;i<d;++i) {\n            const auto theta=2*std::numbers::pi_v<R>*(i+phase+0.15L*(rng()%100)/100.L)/d;\n\
    \            nonzero.push_back(std::polar(0.7L+(rng()%100)/130.L,theta));\n  \
    \      }\n        want=nonzero;\n        if (z%4==0) want.resize(want.size()+2);\n\
    \        auto p=from_roots(want);\n        const C scalar(1.3L,(static_cast<int>(rng()%13)-6)/3.L);\n\
    \        for (auto& x:p) x*=scalar;\n        if (z%7==0) p.resize(p.size()+2);\n\
    \        compare(want,p);\n    }\n    for (const int exponent:{-240,240}) {\n\
    \        const R scale=std::ldexp(1.L,exponent);\n        const V want{C{scale,scale},C{-scale,2*scale},C{2*scale,-scale}};\n\
    \        const auto p=from_roots(want);\n        compare(want,p);\n        if\
    \ (exponent<0) {\n            const auto got=complex_polynomial_roots(p).roots;\n\
    \            for (const auto x:got) {\n                R error=1e9L;\n       \
    \         for (const auto y:want) error=std::min(error,std::abs((x-y)/scale));\n\
    \                assert(error<1e-9L);\n            }\n        }\n    }\n    V\
    \ unit(65);\n    unit.front()=-1;\n    unit.back()=1;\n    const auto r=complex_polynomial_roots(unit);\n\
    \    assert(r.status==ComplexRootsStatus::converged&&r.roots.size()==64);\n  \
    \  for (const auto z:r.roots) assert(std::abs(std::pow(z,64)-C{1})<1e-8L);\n \
    \   const auto repeated=complex_polynomial_roots(from_roots(V(5,C{1})));\n   \
    \ if (!repeated.roots.empty()) {\n        assert(repeated.roots.size()==5);\n\
    \        for (const auto x:repeated.roots) assert(std::abs(x-C{1})<0.01L);\n \
    \   }\n    const auto badly_scaled=complex_polynomial_roots(\n        V{std::numeric_limits<R>::min(),std::numeric_limits<R>::max(),std::numeric_limits<R>::min()});\n\
    \    assert(badly_scaled.status==ComplexRootsStatus::breakdown&&badly_scaled.roots.empty());\n\
    \    const auto constant=complex_polynomial_roots(V{3,0});\n    assert(constant.status==ComplexRootsStatus::converged&&constant.roots.empty());\n\
    \    const auto limited=complex_polynomial_roots(V{-2,0,1},{0,1e-12L});\n    assert(limited.status==ComplexRootsStatus::iteration_limit&&limited.iterations==0);\n\
    \    try { (void)complex_polynomial_roots(V{0,0});assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)complex_polynomial_roots(V(258,1));assert(false);\
    \ }\n    catch (const std::length_error&) {}\n}\n"
  code: "#include \"../daily/math/ComplexPolynomialRoots.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing R=long double;\nusing\
    \ C=std::complex<R>;\nusing V=std::vector<C>;\n\nstatic V from_roots(const V&\
    \ roots) {\n    V p{1};\n    for (const C r:roots) {\n        V q(p.size()+1);\n\
    \        for (std::size_t i=0;i<p.size();++i) {q[i]-=r*p[i];q[i+1]+=p[i];}\n \
    \       p.swap(q);\n    }\n    return p;\n}\n\nstatic void compare(const V& want,const\
    \ V& p,R tol=5e-9L) {\n    const auto result=complex_polynomial_roots(p);\n  \
    \  assert(result.status==ComplexRootsStatus::converged&&result.roots.size()==want.size());\n\
    \    assert(result.max_scaled_relative_residual<1e-10L);\n    std::vector<bool>\
    \ found(want.size());\n    for (const auto z:result.roots) {\n        std::size_t\
    \ best=want.size();\n        R e=std::numeric_limits<R>::infinity();\n       \
    \ for (std::size_t j=0;j<want.size();++j) if (!found[j]) {\n            const\
    \ R d=std::abs(z-want[j]);\n            if (d<e) { e=d;best=j; }\n        }\n\
    \        assert(best<want.size()&&e<tol*std::max(1.L,std::abs(want[best])));\n\
    \        found[best]=true;\n    }\n}\n\nint main() {\n    std::mt19937 rng(814498);\n\
    \    for (int z=0;z<1200;++z) {\n        const unsigned d=1+rng()%18;\n      \
    \  V want,nonzero;\n        const auto phase=(rng()%1000)/1000.L;\n        for\
    \ (unsigned i=0;i<d;++i) {\n            const auto theta=2*std::numbers::pi_v<R>*(i+phase+0.15L*(rng()%100)/100.L)/d;\n\
    \            nonzero.push_back(std::polar(0.7L+(rng()%100)/130.L,theta));\n  \
    \      }\n        want=nonzero;\n        if (z%4==0) want.resize(want.size()+2);\n\
    \        auto p=from_roots(want);\n        const C scalar(1.3L,(static_cast<int>(rng()%13)-6)/3.L);\n\
    \        for (auto& x:p) x*=scalar;\n        if (z%7==0) p.resize(p.size()+2);\n\
    \        compare(want,p);\n    }\n    for (const int exponent:{-240,240}) {\n\
    \        const R scale=std::ldexp(1.L,exponent);\n        const V want{C{scale,scale},C{-scale,2*scale},C{2*scale,-scale}};\n\
    \        const auto p=from_roots(want);\n        compare(want,p);\n        if\
    \ (exponent<0) {\n            const auto got=complex_polynomial_roots(p).roots;\n\
    \            for (const auto x:got) {\n                R error=1e9L;\n       \
    \         for (const auto y:want) error=std::min(error,std::abs((x-y)/scale));\n\
    \                assert(error<1e-9L);\n            }\n        }\n    }\n    V\
    \ unit(65);\n    unit.front()=-1;\n    unit.back()=1;\n    const auto r=complex_polynomial_roots(unit);\n\
    \    assert(r.status==ComplexRootsStatus::converged&&r.roots.size()==64);\n  \
    \  for (const auto z:r.roots) assert(std::abs(std::pow(z,64)-C{1})<1e-8L);\n \
    \   const auto repeated=complex_polynomial_roots(from_roots(V(5,C{1})));\n   \
    \ if (!repeated.roots.empty()) {\n        assert(repeated.roots.size()==5);\n\
    \        for (const auto x:repeated.roots) assert(std::abs(x-C{1})<0.01L);\n \
    \   }\n    const auto badly_scaled=complex_polynomial_roots(\n        V{std::numeric_limits<R>::min(),std::numeric_limits<R>::max(),std::numeric_limits<R>::min()});\n\
    \    assert(badly_scaled.status==ComplexRootsStatus::breakdown&&badly_scaled.roots.empty());\n\
    \    const auto constant=complex_polynomial_roots(V{3,0});\n    assert(constant.status==ComplexRootsStatus::converged&&constant.roots.empty());\n\
    \    const auto limited=complex_polynomial_roots(V{-2,0,1},{0,1e-12L});\n    assert(limited.status==ComplexRootsStatus::iteration_limit&&limited.iterations==0);\n\
    \    try { (void)complex_polynomial_roots(V{0,0});assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)complex_polynomial_roots(V(258,1));assert(false);\
    \ }\n    catch (const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/math/ComplexPolynomialRoots.hpp
  isVerificationFile: false
  path: tests/daily_complex_polynomial_roots.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_complex_polynomial_roots.cpp
layout: document
redirect_from:
- /library/tests/daily_complex_polynomial_roots.cpp
- /library/tests/daily_complex_polynomial_roots.cpp.html
title: tests/daily_complex_polynomial_roots.cpp
---
