---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/DenseMatrixExponential.hpp
    title: "\u5BC6\u5B9F\u884C\u5217\u306E\u6307\u6570\u95A2\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/DenseMatrixExponential.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrixExponential.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class MatrixExponentialStatus { success,scaling_limit,arithmetic_failure\
    \ };\n\nstruct DenseMatrixExponential {\n    std::vector<std::vector<long double>>\
    \ value;\n    std::size_t required_squarings=0;\n    MatrixExponentialStatus status=MatrixExponentialStatus::arithmetic_failure;\n\
    };\n\n// Scaling and squaring with the [8/8] Pad\xE9 approximant on ||scaled A||_inf\
    \ <= 1/2.\ninline DenseMatrixExponential dense_matrix_exponential(\n        std::vector<std::vector<long\
    \ double>> a,std::size_t max_squarings=64) {\n    using R=long double;\n    using\
    \ V=std::vector<R>;\n    using Mat=std::vector<V>;\n    const auto n=a.size();\n\
    \    R peak=0;\n    for (const auto& row:a) {\n        if (row.size()!=n) throw\
    \ std::invalid_argument(\"matrix exponential needs square matrix\");\n       \
    \ for (const auto x:row) {\n            if (!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite matrix exponential input\");\n            peak=std::max(peak,std::abs(x));\n\
    \        }\n    }\n    Mat even(n,V(n));\n    for (std::size_t i=0;i<n;++i) even[i][i]=1;\n\
    \    if (!peak) return {std::move(even),0,MatrixExponentialStatus::success};\n\
    \n    R relative_norm=0;\n    for (const auto& row:a) {\n        R sum=0;\n  \
    \      for (const auto x:row) sum+=std::abs(x)/peak;\n        relative_norm=std::max(relative_norm,sum);\n\
    \    }\n    int e1=0,e2=0;\n    const R peak_fraction=std::frexp(peak,&e1);\n\
    \    const R norm_fraction=std::frexp(relative_norm*peak_fraction,&e2);\n    const\
    \ int steps=std::max(0,e1+e2+(norm_fraction>0.5L?1:0));\n    DenseMatrixExponential\
    \ result;\n    result.required_squarings=static_cast<std::size_t>(steps);\n  \
    \  if (result.required_squarings>max_squarings) {\n        result.status=MatrixExponentialStatus::scaling_limit;\n\
    \        return result;\n    }\n    for (auto& row:a) for (auto& x:row) x=std::scalbn(x,-steps);\n\
    \n    const auto multiply=[&](const Mat& x,const Mat& y) {\n        Mat out(n,V(n));\n\
    \        for (std::size_t i=0;i<n;++i)\n            for (std::size_t k=0;k<n;++k)\n\
    \                for (std::size_t j=0;j<n;++j) out[i][j]+=x[i][k]*y[k][j];\n \
    \       return out;\n    };\n    const auto finite=[](const Mat& x) {\n      \
    \  for (const auto& row:x)\n            for (const auto v:row) if (!std::isfinite(v))\
    \ return false;\n        return true;\n    };\n    const auto add_scaled=[&](Mat&\
    \ dst,const Mat& src,R scalar) {\n        for (std::size_t i=0;i<n;++i)\n    \
    \        for (std::size_t j=0;j<n;++j) dst[i][j]+=src[i][j]*scalar;\n    };\n\
    \    constexpr unsigned degree=8;\n    std::array<R,degree+1> coeff{1};\n    for\
    \ (unsigned k=1;k<=degree;++k)\n        coeff[k]=coeff[k-1]*(degree-k+1)/(k*(2*degree-k+1));\n\
    \    Mat odd_factor(n,V(n));\n    for (std::size_t i=0;i<n;++i) odd_factor[i][i]=coeff[1];\n\
    \    const auto a2=multiply(a,a);\n    Mat power=a2;\n    for (unsigned k=2;k<=degree;k+=2)\
    \ {\n        add_scaled(even,power,coeff[k]);\n        if (k<degree) {\n     \
    \       add_scaled(odd_factor,power,coeff[k+1]);\n            power=multiply(power,a2);\n\
    \        }\n    }\n    const auto odd=multiply(a,odd_factor);\n    Mat rhs=even;\n\
    \    add_scaled(rhs,odd,1);\n    add_scaled(even,odd,-1);\n\n    // Solve (E-O)X=E+O\
    \ with one pivoted elimination shared by all RHS columns.\n    for (std::size_t\
    \ k=0;k<n;++k) {\n        auto pivot=k;\n        for (std::size_t i=k+1;i<n;++i)\n\
    \            if (std::abs(even[i][k])>std::abs(even[pivot][k])) pivot=i;\n   \
    \     if (even[pivot][k]==0||!std::isfinite(even[pivot][k])) return result;\n\
    \        if (pivot!=k) { even[pivot].swap(even[k]);rhs[pivot].swap(rhs[k]); }\n\
    \        for (std::size_t i=k+1;i<n;++i) {\n            const R factor=even[i][k]/even[k][k];\n\
    \            for (std::size_t j=k+1;j<n;++j) even[i][j]=std::fma(-factor,even[k][j],even[i][j]);\n\
    \            for (std::size_t j=0;j<n;++j) rhs[i][j]=std::fma(-factor,rhs[k][j],rhs[i][j]);\n\
    \        }\n    }\n    for (std::size_t i=n;i-->0;)\n        for (std::size_t\
    \ j=0;j<n;++j) {\n            R v=rhs[i][j];\n            for (std::size_t k=i+1;k<n;++k)\
    \ v=std::fma(-even[i][k],rhs[k][j],v);\n            rhs[i][j]=v/even[i][i];\n\
    \        }\n    if (!finite(rhs)) return result;\n    for (int k=0;k<steps;++k)\
    \ {\n        rhs=multiply(rhs,rhs);\n        if (!finite(rhs)) return result;\n\
    \    }\n    result.value=std::move(rhs);\n    result.status=MatrixExponentialStatus::success;\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_dense_matrix_exponential.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n\nusing namespace\
    \ eez::daily;\nusing R=long double;\nusing V=std::vector<R>;\nusing Mat=std::vector<V>;\n\
    \nstatic bool close(R a,R b,R tol=5e-12L) {\n    return std::abs(a-b)<=tol*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\nstatic void compare(const Mat& got,const Mat& ref,R tol=5e-12L) {\n    assert(got.size()==ref.size());\n\
    \    for (std::size_t i=0;i<got.size();++i)\n        for (std::size_t j=0;j<got.size();++j)\
    \ assert(close(got[i][j],ref[i][j],tol));\n}\n\nint main() {\n    std::mt19937\
    \ rng(891461);\n    for (int z=0;z<3300;++z) {\n        const R a=(int(rng()%281)-140)/7.L,b=(int(rng()%281)-140)/7.L;\n\
    \        const R c=(int(rng()%281)-140)/7.L,d=(int(rng()%281)-140)/7.L;\n    \
    \    const R t=(a+d)/2,q=(a-d)/2,e=q*q+b*c;\n        R f=1,g=1;\n        if (e>0)\
    \ { const R s=std::sqrt(e);f=std::cosh(s);g=std::sinh(s)/s; }\n        if (e<0)\
    \ { const R s=std::sqrt(-e);f=std::cos(s);g=std::sin(s)/s; }\n        const R\
    \ scale=std::exp(t);\n        const auto got=dense_matrix_exponential(Mat{ {a,b},{c,d}\
    \ });\n        assert(got.status==MatrixExponentialStatus::success);\n       \
    \ compare(got.value,Mat{ {scale*(f+g*q),scale*g*b},{scale*g*c,scale*(f-g*q)} });\n\
    \    }\n    for (int z=0;z<400;++z) {\n        const std::size_t n=1+rng()%10;\n\
    \        Mat q(n,V(n)),a(n,V(n)),ref(n,V(n));\n        V eigen(n);\n        for\
    \ (std::size_t i=0;i<n;++i) { q[i][i]=1;eigen[i]=(int(rng()%300)-150)/25.L; }\n\
    \        for (unsigned k=0;k<4*n;++k) {\n            const auto i=rng()%n,j=rng()%n;\n\
    \            if (i==j) continue;\n            const R theta=rng()/10000.L,c=std::cos(theta),s=std::sin(theta);\n\
    \            for (std::size_t h=0;h<n;++h) {\n                const R x=q[i][h],y=q[j][h];\n\
    \                q[i][h]=c*x-s*y;\n                q[j][h]=s*x+c*y;\n        \
    \    }\n        }\n        for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<n;++j)\n\
    \            for (std::size_t k=0;k<n;++k) {\n                a[i][j]+=q[k][i]*q[k][j]*eigen[k];\n\
    \                ref[i][j]+=q[k][i]*q[k][j]*std::exp(eigen[k]);\n            }\n\
    \        const auto got=dense_matrix_exponential(a);\n        assert(got.status==MatrixExponentialStatus::success);\n\
    \        compare(got.value,ref);\n    }\n    Mat nil(30,V(30)),expect(30,V(30));\n\
    \    for (std::size_t i=0;i<nil.size();++i) {\n        if (i+1<nil.size()) nil[i][i+1]=2;\n\
    \        R term=1;expect[i][i]=1;\n        for (std::size_t j=i+1;j<nil.size();++j)\
    \ { term*=2.L/(j-i);expect[i][j]=term; }\n    }\n    compare(dense_matrix_exponential(nil).value,expect);\n\
    \    for (const R x:{0.001L,1.L,13.L,100000.L,1000000.L}) {\n        const auto\
    \ got=dense_matrix_exponential(Mat{ {0,-x},{x,0} });\n        assert(got.status==MatrixExponentialStatus::success);\n\
    \        compare(got.value,Mat{ {std::cos(x),-std::sin(x)},{std::sin(x),std::cos(x)}\
    \ },5e-9L);\n    }\n    const auto capped=dense_matrix_exponential(Mat{ {100}\
    \ },0);\n    assert(capped.status==MatrixExponentialStatus::scaling_limit&&capped.required_squarings>0&&capped.value.empty());\n\
    \    const R huge=2*std::log(std::numeric_limits<R>::max());\n    assert(dense_matrix_exponential(Mat{\
    \ {huge} }).status==MatrixExponentialStatus::arithmetic_failure);\n    assert(dense_matrix_exponential(Mat{\
    \ {-huge} }).value[0][0]==0);\n    const auto zero=dense_matrix_exponential(Mat(4,V(4)));\n\
    \    assert(zero.status==MatrixExponentialStatus::success&&zero.required_squarings==0&&zero.value[3][3]==1);\n\
    \    assert(dense_matrix_exponential({}).status==MatrixExponentialStatus::success);\n\
    \    try { (void)dense_matrix_exponential(Mat{ {1,2} });assert(false); }\n   \
    \ catch (const std::invalid_argument&) {}\n    try { (void)dense_matrix_exponential(Mat{\
    \ {std::numeric_limits<R>::infinity()} });assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/linear-algebra/DenseMatrixExponential.hpp\"\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using R=long double;\nusing V=std::vector<R>;\nusing Mat=std::vector<V>;\n\nstatic\
    \ bool close(R a,R b,R tol=5e-12L) {\n    return std::abs(a-b)<=tol*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\nstatic void compare(const Mat& got,const Mat& ref,R tol=5e-12L) {\n    assert(got.size()==ref.size());\n\
    \    for (std::size_t i=0;i<got.size();++i)\n        for (std::size_t j=0;j<got.size();++j)\
    \ assert(close(got[i][j],ref[i][j],tol));\n}\n\nint main() {\n    std::mt19937\
    \ rng(891461);\n    for (int z=0;z<3300;++z) {\n        const R a=(int(rng()%281)-140)/7.L,b=(int(rng()%281)-140)/7.L;\n\
    \        const R c=(int(rng()%281)-140)/7.L,d=(int(rng()%281)-140)/7.L;\n    \
    \    const R t=(a+d)/2,q=(a-d)/2,e=q*q+b*c;\n        R f=1,g=1;\n        if (e>0)\
    \ { const R s=std::sqrt(e);f=std::cosh(s);g=std::sinh(s)/s; }\n        if (e<0)\
    \ { const R s=std::sqrt(-e);f=std::cos(s);g=std::sin(s)/s; }\n        const R\
    \ scale=std::exp(t);\n        const auto got=dense_matrix_exponential(Mat{ {a,b},{c,d}\
    \ });\n        assert(got.status==MatrixExponentialStatus::success);\n       \
    \ compare(got.value,Mat{ {scale*(f+g*q),scale*g*b},{scale*g*c,scale*(f-g*q)} });\n\
    \    }\n    for (int z=0;z<400;++z) {\n        const std::size_t n=1+rng()%10;\n\
    \        Mat q(n,V(n)),a(n,V(n)),ref(n,V(n));\n        V eigen(n);\n        for\
    \ (std::size_t i=0;i<n;++i) { q[i][i]=1;eigen[i]=(int(rng()%300)-150)/25.L; }\n\
    \        for (unsigned k=0;k<4*n;++k) {\n            const auto i=rng()%n,j=rng()%n;\n\
    \            if (i==j) continue;\n            const R theta=rng()/10000.L,c=std::cos(theta),s=std::sin(theta);\n\
    \            for (std::size_t h=0;h<n;++h) {\n                const R x=q[i][h],y=q[j][h];\n\
    \                q[i][h]=c*x-s*y;\n                q[j][h]=s*x+c*y;\n        \
    \    }\n        }\n        for (std::size_t i=0;i<n;++i) for (std::size_t j=0;j<n;++j)\n\
    \            for (std::size_t k=0;k<n;++k) {\n                a[i][j]+=q[k][i]*q[k][j]*eigen[k];\n\
    \                ref[i][j]+=q[k][i]*q[k][j]*std::exp(eigen[k]);\n            }\n\
    \        const auto got=dense_matrix_exponential(a);\n        assert(got.status==MatrixExponentialStatus::success);\n\
    \        compare(got.value,ref);\n    }\n    Mat nil(30,V(30)),expect(30,V(30));\n\
    \    for (std::size_t i=0;i<nil.size();++i) {\n        if (i+1<nil.size()) nil[i][i+1]=2;\n\
    \        R term=1;expect[i][i]=1;\n        for (std::size_t j=i+1;j<nil.size();++j)\
    \ { term*=2.L/(j-i);expect[i][j]=term; }\n    }\n    compare(dense_matrix_exponential(nil).value,expect);\n\
    \    for (const R x:{0.001L,1.L,13.L,100000.L,1000000.L}) {\n        const auto\
    \ got=dense_matrix_exponential(Mat{ {0,-x},{x,0} });\n        assert(got.status==MatrixExponentialStatus::success);\n\
    \        compare(got.value,Mat{ {std::cos(x),-std::sin(x)},{std::sin(x),std::cos(x)}\
    \ },5e-9L);\n    }\n    const auto capped=dense_matrix_exponential(Mat{ {100}\
    \ },0);\n    assert(capped.status==MatrixExponentialStatus::scaling_limit&&capped.required_squarings>0&&capped.value.empty());\n\
    \    const R huge=2*std::log(std::numeric_limits<R>::max());\n    assert(dense_matrix_exponential(Mat{\
    \ {huge} }).status==MatrixExponentialStatus::arithmetic_failure);\n    assert(dense_matrix_exponential(Mat{\
    \ {-huge} }).value[0][0]==0);\n    const auto zero=dense_matrix_exponential(Mat(4,V(4)));\n\
    \    assert(zero.status==MatrixExponentialStatus::success&&zero.required_squarings==0&&zero.value[3][3]==1);\n\
    \    assert(dense_matrix_exponential({}).status==MatrixExponentialStatus::success);\n\
    \    try { (void)dense_matrix_exponential(Mat{ {1,2} });assert(false); }\n   \
    \ catch (const std::invalid_argument&) {}\n    try { (void)dense_matrix_exponential(Mat{\
    \ {std::numeric_limits<R>::infinity()} });assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/linear-algebra/DenseMatrixExponential.hpp
  isVerificationFile: false
  path: tests/daily_dense_matrix_exponential.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dense_matrix_exponential.cpp
layout: document
redirect_from:
- /library/tests/daily_dense_matrix_exponential.cpp
- /library/tests/daily_dense_matrix_exponential.cpp.html
title: tests/daily_dense_matrix_exponential.cpp
---
