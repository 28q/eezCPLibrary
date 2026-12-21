---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_complex_polynomial_roots.cpp
    title: tests/daily_complex_polynomial_roots.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/ComplexPolynomialRoots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/ComplexPolynomialRoots.hpp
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
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ComplexPolynomialRoots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/ComplexPolynomialRoots.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/ComplexPolynomialRoots.hpp
  requiredBy:
  - tests/daily_complex_polynomial_roots.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/ComplexPolynomialRoots.hpp
layout: document
title: "\u8907\u7D20\u4FC2\u6570\u591A\u9805\u5F0F\u306E\u5168\u6839\u306E\u6570\u5024\
  \u8FD1\u4F3C"
---

## 問題

有限の複素数係数を持つ 1 変数多項式に対して、
実根に限らずすべての複素根の数値近似を求める。
近似の終了理由と残差の目安も返す。

## API

- `complex_polynomial_roots(coefficients, options)`:
  係数は `std::span<const std::complex<long double>>` で、低次数から順に渡す。末尾のゼロ係数を除いた次数が $256$ を超えると `std::length_error`。
  非ゼロ定数の結果は空、零多項式と非有限の係数は std::invalid_argument。
- ComplexRootsOptions: max_iterations は反復回数の上限。tolerance は \\(0<\mathrm{tolerance}<1\\)。
- ComplexPolynomialRoots: roots、iterations、max_scaled_relative_residual、status を返す。
  `status` は `converged`、`iteration_limit`、`breakdown`。反復なしで求まる単項式・一次式も `converged`。反復上限に達した場合は、その時点の近似を返す。
  スケール変換が表現範囲を越えた場合は根の列を空で返す場合がある。

係数と根は complex<long double>。根の順序は保証しない。
先頭のゼロ係数に対応する厳密なゼロ根は別に取り出す。スケール変換に失敗して空の根列を返す場合、残差が $0$ でも精度を意味しない。
converged は根の分離や重複度の証明ではない。重根・近接根・桁の異なる根では
収束しない場合や、残差が小さくても位置誤差が大きい場合がある。
報告する残差は、スケール変換済みの多項式 \\(q\\) について
\\(|q(z)|/\sum_j |q_j||z|^j\\) の最大値。誤差の保証区間ではない。

## 計算量

入力係数数を $L$、末尾のゼロ係数を除いた次数を $N$、反復数を $I$ とすると、時間 $O(L+IN^2)$、追加領域 $O(N)$。入力検査は、すべての係数を走査する。
係数の大きさで変数を 2 の冪によりスケールし、各近似点に対して
Aberth–Ehrlich 法の他の点からの反発を含む Newton 補正を同時に行う。

## 使用例

~~~cpp
#include "daily/math/ComplexPolynomialRoots.hpp"
#include <cassert>
#include <complex>
int main() {
    using C=std::complex<long double>;
    const std::vector<C> p{1,0,1};
    const auto result=eez::daily::complex_polynomial_roots(p);
    assert(result.status==eez::daily::ComplexRootsStatus::converged);
    assert(result.roots.size()==2);
    for (const auto z:result.roots) assert(std::abs(z*z+C{1})<1e-8L);
}
~~~
