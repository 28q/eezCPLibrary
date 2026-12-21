---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/SymmetricJacobiEigen.hpp
    title: "\u5BFE\u79F0\u5B9F\u884C\u5217\u306E Jacobi \u56FA\u6709\u5024\u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/SymmetricJacobiEigen.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricJacobiEigen.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class SymmetricEigenStatus { converged,sweep_limit,overflow };\nstruct\
    \ SymmetricJacobiEigen {\n    std::vector<long double> eigenvalues;\n    std::vector<std::vector<long\
    \ double>> eigenvectors; // eigenvectors[j][i]\n    long double max_scaled_off_diagonal=0;\n\
    \    std::size_t sweeps=0;\n    SymmetricEigenStatus status=SymmetricEigenStatus::sweep_limit;\n\
    };\n\n// Real symmetric dense eigendecomposition by orthogonal Jacobi rotations.\n\
    inline SymmetricJacobiEigen symmetric_jacobi_eigen(std::vector<std::vector<long\
    \ double>> a,\n        long double tolerance=1e-14L,std::size_t max_sweeps=80)\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    const auto n=a.size();\n\
    \    if (!(tolerance>0&&tolerance<1)) throw std::invalid_argument(\"invalid Jacobi\
    \ eigen tolerance\");\n    R scale=0;\n    for (const auto& row:a) {\n       \
    \ if (row.size()!=n) throw std::invalid_argument(\"Jacobi eigen needs square matrix\"\
    );\n        for (const R x:row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite Jacobi eigen input\");\n            scale=std::max(scale,std::abs(x));\n\
    \        }\n    }\n    for (std::size_t i=0;i<n;++i)\n        for (std::size_t\
    \ j=i+1;j<n;++j)\n            if (a[i][j]!=a[j][i]) throw std::invalid_argument(\"\
    Jacobi eigen requires symmetry\");\n    if (scale)\n        for (auto& row:a)\
    \ for (auto& x:row) x/=scale;\n    std::vector<V> v(n,V(n));\n    for (std::size_t\
    \ i=0;i<n;++i) v[i][i]=1;\n    SymmetricJacobiEigen out;\n    const auto off=[&]{\n\
    \        R peak=0;\n        for (std::size_t i=0;i<n;++i)\n            for (std::size_t\
    \ j=i+1;j<n;++j) peak=std::max(peak,std::abs(a[i][j]));\n        return peak;\n\
    \    };\n    out.max_scaled_off_diagonal=off();\n    while (out.sweeps<max_sweeps&&out.max_scaled_off_diagonal>tolerance)\
    \ {\n        for (std::size_t p=0;p<n;++p) for (std::size_t q=p+1;q<n;++q) {\n\
    \            const R cross=a[p][q];\n            if (std::abs(cross)<=tolerance)\
    \ continue;\n            const R delta=(a[q][q]-a[p][p])/2;\n            const\
    \ R t=cross/(delta+std::copysign(std::hypot(delta,cross),delta));\n          \
    \  const R c=1/std::sqrt(1+t*t),s=c*t;\n            a[p][p]-=t*cross;\n      \
    \      a[q][q]+=t*cross;\n            a[p][q]=a[q][p]=0;\n            for (std::size_t\
    \ k=0;k<n;++k) {\n                if (k!=p&&k!=q) {\n                    const\
    \ R x=a[k][p],y=a[k][q];\n                    a[k][p]=a[p][k]=c*x-s*y;\n     \
    \               a[k][q]=a[q][k]=s*x+c*y;\n                }\n                const\
    \ R x=v[p][k],y=v[q][k];\n                v[p][k]=c*x-s*y;\n                v[q][k]=s*x+c*y;\n\
    \            }\n        }\n        ++out.sweeps;\n        out.max_scaled_off_diagonal=off();\n\
    \    }\n    if (out.max_scaled_off_diagonal<=tolerance) out.status=SymmetricEigenStatus::converged;\n\
    \    std::vector<std::size_t> order(n);\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto x,auto y){return a[x][x]<a[y][y];});\n\
    \    out.eigenvalues.reserve(n);\n    out.eigenvectors.reserve(n);\n    for (const\
    \ auto j:order) {\n        const R eigenvalue=a[j][j]*scale;\n        if (!std::isfinite(eigenvalue))\
    \ {\n            out.status=SymmetricEigenStatus::overflow;\n            out.eigenvalues.clear();\n\
    \            out.eigenvectors.clear();\n            return out;\n        }\n \
    \       out.eigenvalues.push_back(eigenvalue);\n        out.eigenvectors.push_back(std::move(v[j]));\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_symmetric_jacobi_eigen.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <numbers>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing R=long double;\nusing V=std::vector<R>;\n\
    using Mat=std::vector<V>;\n\nstatic void verify_basis(const Mat& original,const\
    \ SymmetricJacobiEigen& got,R tol) {\n    const auto n=original.size();\n    assert(got.eigenvectors.size()==n&&got.eigenvalues.size()==n);\n\
    \    for (std::size_t i=0;i<n;++i) {\n        if (i) assert(got.eigenvalues[i-1]<=got.eigenvalues[i]);\n\
    \        for (std::size_t j=0;j<n;++j) {\n            R dot=0,av=0;\n        \
    \    for (std::size_t k=0;k<n;++k) {\n                dot+=got.eigenvectors[i][k]*got.eigenvectors[j][k];\n\
    \                av+=original[j][k]*got.eigenvectors[i][k];\n            }\n \
    \           assert(std::abs(dot-(i==j?1:0))<tol);\n            assert(std::abs(av-got.eigenvalues[i]*got.eigenvectors[i][j])<tol);\n\
    \        }\n    }\n}\n\nint main() {\n    std::mt19937 rng(816453);\n    for (int\
    \ z=0;z<1000;++z) {\n        const std::size_t n=1+rng()%18;\n        Mat q(n,V(n)),a(n,V(n));\n\
    \        V lambda(n);\n        for (std::size_t i=0;i<n;++i) {\n            q[i][i]=1;\n\
    \            lambda[i]=(int(rng()%81)-40)/8.L;\n        }\n        for (unsigned\
    \ t=0;t<5*n;++t) {\n            const auto i=rng()%n,j=rng()%n;\n            if\
    \ (i==j) continue;\n            const R theta=(int(rng()%300)-150)/77.L;\n   \
    \         const R c=std::cos(theta),s=std::sin(theta);\n            for (std::size_t\
    \ k=0;k<n;++k) {\n                const R x=q[i][k],y=q[j][k];\n             \
    \   q[i][k]=c*x-s*y;\n                q[j][k]=s*x+c*y;\n            }\n      \
    \  }\n        for (std::size_t i=0;i<n;++i) for (std::size_t j=i;j<n;++j) {\n\
    \            R x=0;\n            for (std::size_t k=0;k<n;++k) x+=lambda[k]*q[k][i]*q[k][j];\n\
    \            a[i][j]=a[j][i]=x;\n        }\n        auto out=symmetric_jacobi_eigen(a);\n\
    \        assert(out.status==SymmetricEigenStatus::converged&&out.max_scaled_off_diagonal<=1e-14L);\n\
    \        std::sort(lambda.begin(),lambda.end());\n        for (std::size_t i=0;i<n;++i)\
    \ assert(std::abs(out.eigenvalues[i]-lambda[i])<1e-10L);\n        verify_basis(a,out,1e-10L);\n\
    \    }\n    constexpr unsigned n=73;\n    Mat toeplitz(n,V(n));\n    for (unsigned\
    \ i=1;i<n;++i) toeplitz[i-1][i]=toeplitz[i][i-1]=1;\n    const auto tri=symmetric_jacobi_eigen(toeplitz);\n\
    \    assert(tri.status==SymmetricEigenStatus::converged);\n    for (unsigned i=0;i<n;++i)\
    \ {\n        const auto want=-2*std::cos(std::numbers::pi_v<R>*(i+1)/(n+1));\n\
    \        assert(std::abs(tri.eigenvalues[i]-want)<1e-10L);\n    }\n    verify_basis(toeplitz,tri,1e-10L);\n\
    \    const auto range=std::numeric_limits<R>::max();\n    const auto wide=symmetric_jacobi_eigen(Mat{\
    \ {0,range/2},{range/2,0} });\n    assert(wide.status==SymmetricEigenStatus::converged&&wide.eigenvalues[0]==-range/2&&wide.eigenvalues[1]==range/2);\n\
    \    const auto overflow=symmetric_jacobi_eigen(Mat{ {range,range},{range,range}\
    \ });\n    assert(overflow.status==SymmetricEigenStatus::overflow&&overflow.eigenvectors.empty());\n\
    \    const auto zero=symmetric_jacobi_eigen(Mat(6,V(6)));\n    assert(zero.status==SymmetricEigenStatus::converged&&zero.sweeps==0&&zero.eigenvalues==V(6));\n\
    \    assert(symmetric_jacobi_eigen({}).status==SymmetricEigenStatus::converged);\n\
    \    const auto limited=symmetric_jacobi_eigen(Mat{ {1,2},{2,3} },1e-16L,0);\n\
    \    assert(limited.status==SymmetricEigenStatus::sweep_limit&&limited.sweeps==0);\n\
    \    try { (void)symmetric_jacobi_eigen(Mat{ {1,2},{1,0} });assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)symmetric_jacobi_eigen(Mat{\
    \ {1,2} });assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/linear-algebra/SymmetricJacobiEigen.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <numbers>\n#include <random>\n\nusing namespace eez::daily;\n\
    using R=long double;\nusing V=std::vector<R>;\nusing Mat=std::vector<V>;\n\nstatic\
    \ void verify_basis(const Mat& original,const SymmetricJacobiEigen& got,R tol)\
    \ {\n    const auto n=original.size();\n    assert(got.eigenvectors.size()==n&&got.eigenvalues.size()==n);\n\
    \    for (std::size_t i=0;i<n;++i) {\n        if (i) assert(got.eigenvalues[i-1]<=got.eigenvalues[i]);\n\
    \        for (std::size_t j=0;j<n;++j) {\n            R dot=0,av=0;\n        \
    \    for (std::size_t k=0;k<n;++k) {\n                dot+=got.eigenvectors[i][k]*got.eigenvectors[j][k];\n\
    \                av+=original[j][k]*got.eigenvectors[i][k];\n            }\n \
    \           assert(std::abs(dot-(i==j?1:0))<tol);\n            assert(std::abs(av-got.eigenvalues[i]*got.eigenvectors[i][j])<tol);\n\
    \        }\n    }\n}\n\nint main() {\n    std::mt19937 rng(816453);\n    for (int\
    \ z=0;z<1000;++z) {\n        const std::size_t n=1+rng()%18;\n        Mat q(n,V(n)),a(n,V(n));\n\
    \        V lambda(n);\n        for (std::size_t i=0;i<n;++i) {\n            q[i][i]=1;\n\
    \            lambda[i]=(int(rng()%81)-40)/8.L;\n        }\n        for (unsigned\
    \ t=0;t<5*n;++t) {\n            const auto i=rng()%n,j=rng()%n;\n            if\
    \ (i==j) continue;\n            const R theta=(int(rng()%300)-150)/77.L;\n   \
    \         const R c=std::cos(theta),s=std::sin(theta);\n            for (std::size_t\
    \ k=0;k<n;++k) {\n                const R x=q[i][k],y=q[j][k];\n             \
    \   q[i][k]=c*x-s*y;\n                q[j][k]=s*x+c*y;\n            }\n      \
    \  }\n        for (std::size_t i=0;i<n;++i) for (std::size_t j=i;j<n;++j) {\n\
    \            R x=0;\n            for (std::size_t k=0;k<n;++k) x+=lambda[k]*q[k][i]*q[k][j];\n\
    \            a[i][j]=a[j][i]=x;\n        }\n        auto out=symmetric_jacobi_eigen(a);\n\
    \        assert(out.status==SymmetricEigenStatus::converged&&out.max_scaled_off_diagonal<=1e-14L);\n\
    \        std::sort(lambda.begin(),lambda.end());\n        for (std::size_t i=0;i<n;++i)\
    \ assert(std::abs(out.eigenvalues[i]-lambda[i])<1e-10L);\n        verify_basis(a,out,1e-10L);\n\
    \    }\n    constexpr unsigned n=73;\n    Mat toeplitz(n,V(n));\n    for (unsigned\
    \ i=1;i<n;++i) toeplitz[i-1][i]=toeplitz[i][i-1]=1;\n    const auto tri=symmetric_jacobi_eigen(toeplitz);\n\
    \    assert(tri.status==SymmetricEigenStatus::converged);\n    for (unsigned i=0;i<n;++i)\
    \ {\n        const auto want=-2*std::cos(std::numbers::pi_v<R>*(i+1)/(n+1));\n\
    \        assert(std::abs(tri.eigenvalues[i]-want)<1e-10L);\n    }\n    verify_basis(toeplitz,tri,1e-10L);\n\
    \    const auto range=std::numeric_limits<R>::max();\n    const auto wide=symmetric_jacobi_eigen(Mat{\
    \ {0,range/2},{range/2,0} });\n    assert(wide.status==SymmetricEigenStatus::converged&&wide.eigenvalues[0]==-range/2&&wide.eigenvalues[1]==range/2);\n\
    \    const auto overflow=symmetric_jacobi_eigen(Mat{ {range,range},{range,range}\
    \ });\n    assert(overflow.status==SymmetricEigenStatus::overflow&&overflow.eigenvectors.empty());\n\
    \    const auto zero=symmetric_jacobi_eigen(Mat(6,V(6)));\n    assert(zero.status==SymmetricEigenStatus::converged&&zero.sweeps==0&&zero.eigenvalues==V(6));\n\
    \    assert(symmetric_jacobi_eigen({}).status==SymmetricEigenStatus::converged);\n\
    \    const auto limited=symmetric_jacobi_eigen(Mat{ {1,2},{2,3} },1e-16L,0);\n\
    \    assert(limited.status==SymmetricEigenStatus::sweep_limit&&limited.sweeps==0);\n\
    \    try { (void)symmetric_jacobi_eigen(Mat{ {1,2},{1,0} });assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)symmetric_jacobi_eigen(Mat{\
    \ {1,2} });assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/linear-algebra/SymmetricJacobiEigen.hpp
  isVerificationFile: false
  path: tests/daily_symmetric_jacobi_eigen.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_symmetric_jacobi_eigen.cpp
layout: document
redirect_from:
- /library/tests/daily_symmetric_jacobi_eigen.cpp
- /library/tests/daily_symmetric_jacobi_eigen.cpp.html
title: tests/daily_symmetric_jacobi_eigen.cpp
---
