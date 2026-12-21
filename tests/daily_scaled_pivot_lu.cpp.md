---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/ScaledPivotLU.hpp
    title: "\u884C\u30B9\u30B1\u30FC\u30EB\u4ED8\u304D\u90E8\u5206\u30D4\u30DC\u30C3\
      \u30C8 LU \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/ScaledPivotLU.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/ScaledPivotLU.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ScaledLUStatus { ready,small_pivot,nonfinite_factor };\n\nclass ScaledPivotLU\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    std::vector<V>\
    \ lu_;\n    V scales_;\n    std::vector<std::size_t> permutation_;\n    int permutation_sign_=1;\n\
    \    ScaledLUStatus status_=ScaledLUStatus::ready;\n\n    static bool finite(std::span<const\
    \ R> x) {\n        return std::all_of(x.begin(),x.end(),[](R v){return std::isfinite(v);});\n\
    \    }\n    void validate_rhs(std::span<const R> rhs) const {\n        if (rhs.size()!=size()||!finite(rhs))\
    \ throw std::invalid_argument(\"invalid scaled LU RHS\");\n    }\n\npublic:\n\
    \    struct LogDeterminant { int sign; R log_abs; };\n\n    // Factor P*D^(-1)*A\
    \ = L*U, where D contains original row max norms.\n    explicit ScaledPivotLU(std::vector<V>\
    \ matrix,R pivot_tolerance=64*std::numeric_limits<R>::epsilon()):\n        lu_(std::move(matrix)),scales_(size()),permutation_(size())\
    \ {\n        if (!(pivot_tolerance>=0&&pivot_tolerance<1)) throw std::invalid_argument(\"\
    invalid scaled LU tolerance\");\n        std::iota(permutation_.begin(),permutation_.end(),std::size_t{0});\n\
    \        for (std::size_t i=0;i<size();++i) {\n            auto& row=lu_[i];\n\
    \            if (row.size()!=size()||!finite(row)) throw std::invalid_argument(\"\
    invalid scaled LU matrix\");\n            for (const auto x:row) scales_[i]=std::max(scales_[i],std::abs(x));\n\
    \            if (scales_[i]==0) status_=ScaledLUStatus::small_pivot;\n       \
    \     else for (auto& x:row) x/=scales_[i];\n        }\n        if (!usable())\
    \ return;\n        for (std::size_t k=0;k<size();++k) {\n            std::size_t\
    \ p=k;\n            for (std::size_t i=k+1;i<size();++i)\n                if (std::abs(lu_[i][k])>std::abs(lu_[p][k]))\
    \ p=i;\n            if (std::abs(lu_[p][k])<=pivot_tolerance) {\n            \
    \    status_=ScaledLUStatus::small_pivot;\n                return;\n         \
    \   }\n            if (p!=k) {\n                lu_[p].swap(lu_[k]);\n       \
    \         std::swap(permutation_[p],permutation_[k]);\n                permutation_sign_=-permutation_sign_;\n\
    \            }\n            for (std::size_t i=k+1;i<size();++i) {\n         \
    \       const auto q=lu_[i][k]/lu_[k][k];\n                lu_[i][k]=q;\n    \
    \            for (std::size_t j=k+1;j<size();++j)\n                    lu_[i][j]=std::fma(-q,lu_[k][j],lu_[i][j]);\n\
    \                if (!finite(lu_[i])) { status_=ScaledLUStatus::nonfinite_factor;return;\
    \ }\n            }\n        }\n    }\n\n    std::size_t size() const noexcept\
    \ { return lu_.size(); }\n    ScaledLUStatus status() const noexcept { return\
    \ status_; }\n    bool usable() const noexcept { return status_==ScaledLUStatus::ready;\
    \ }\n\n    std::optional<LogDeterminant> determinant_log() const {\n        if\
    \ (!usable()) return std::nullopt;\n        int sign=permutation_sign_;\n    \
    \    R sum=0,carry=0;\n        for (std::size_t i=0;i<size();++i) {\n        \
    \    const auto p=lu_[i][i];\n            if (p<0) sign=-sign;\n            const\
    \ R add=std::log(scales_[permutation_[i]])+std::log(std::abs(p))-carry;\n    \
    \        const R next=sum+add;\n            carry=(next-sum)-add;\n          \
    \  sum=next;\n        }\n        return LogDeterminant{sign,sum};\n    }\n\n \
    \   std::optional<V> solve(std::span<const R> rhs) const {\n        validate_rhs(rhs);\n\
    \        if (!usable()) return std::nullopt;\n        V x(size());\n        for\
    \ (std::size_t i=0;i<size();++i) {\n            const auto original=permutation_[i];\n\
    \            R y=rhs[original]/scales_[original];\n            for (std::size_t\
    \ j=0;j<i;++j) y=std::fma(-lu_[i][j],x[j],y);\n            x[i]=y;\n        }\n\
    \        for (std::size_t i=size();i-->0;) {\n            for (std::size_t j=i+1;j<size();++j)\
    \ x[i]=std::fma(-lu_[i][j],x[j],x[i]);\n            x[i]/=lu_[i][i];\n       \
    \ }\n        if (!finite(x)) throw std::overflow_error(\"scaled LU solve overflow\"\
    );\n        return x;\n    }\n\n    std::optional<V> solve_transposed(std::span<const\
    \ R> rhs) const {\n        validate_rhs(rhs);\n        if (!usable()) return std::nullopt;\n\
    \        V y(size()),x(size());\n        for (std::size_t i=0;i<size();++i) {\n\
    \            R z=rhs[i];\n            for (std::size_t j=0;j<i;++j) z=std::fma(-lu_[j][i],y[j],z);\n\
    \            y[i]=z/lu_[i][i];\n        }\n        for (std::size_t i=size();i-->0;)\
    \ {\n            for (std::size_t j=i+1;j<size();++j) y[i]=std::fma(-lu_[j][i],y[j],y[i]);\n\
    \            const auto original=permutation_[i];\n            x[original]=y[i]/scales_[original];\n\
    \        }\n        if (!finite(x)) throw std::overflow_error(\"scaled LU transpose\
    \ solve overflow\");\n        return x;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_scaled_pivot_lu.cpp\"\n#include <cassert>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing R=long double;\nusing V=std::vector<R>;\n\
    using M=std::vector<V>;\n\nstatic R independent_det(const M& a) {\n    if (a.empty())\
    \ return 1;\n    R det=0;\n    for (std::size_t j=0;j<a.size();++j) {\n      \
    \  M minor(a.begin()+1,a.end());\n        for (auto& row:minor) row.erase(row.begin()+j);\n\
    \        det+=(j%2?-1:1)*a[0][j]*independent_det(minor);\n    }\n    return det;\n\
    }\n\nint main() {\n    std::mt19937 rng(52591);\n    for (int trial=0;trial<1700;++trial)\
    \ {\n        const std::size_t n=1+rng()%18;\n        M a(n,V(n));\n        for\
    \ (std::size_t i=0;i<n;++i) {\n            R row=0;\n            for (std::size_t\
    \ j=0;j<n;++j) if (i!=j) {\n                a[i][j]=(int(rng()%11)-5)/4.L;\n \
    \               row+=std::abs(a[i][j]);\n            }\n            a[i][i]=row+2;\n\
    \        }\n        std::shuffle(a.begin(),a.end(),rng);\n        for (auto& row:a)\
    \ {\n            const auto slope=std::ldexp((rng()%2)?1.L:-1.L,int(rng()%31)-15);\n\
    \            for (auto& x:row) x*=slope;\n        }\n        const ScaledPivotLU\
    \ lu(a);\n        assert(lu.usable()&&lu.size()==n);\n        if (n<=6) {\n  \
    \          const auto d=independent_det(a);\n            const auto got=lu.determinant_log();\n\
    \            assert(got&&got->sign==(d<0?-1:1)&&std::abs(got->log_abs-std::log(std::abs(d)))<1e-11L);\n\
    \        }\n        for (int j=0;j<3;++j) {\n            V target(n),b(n),c(n);\n\
    \            for (auto& x:target) x=R(int(rng()%200)-100)/16;\n            for\
    \ (std::size_t i=0;i<n;++i)\n                for (std::size_t k=0;k<n;++k) {\n\
    \                    b[i]+=a[i][k]*target[k];\n                    c[i]+=a[k][i]*target[k];\n\
    \                }\n            const auto x=lu.solve(b),y=lu.solve_transposed(c);\n\
    \            assert(x&&y);\n            for (std::size_t i=0;i<n;++i) {\n    \
    \            assert(std::abs((*x)[i]-target[i])<1e-9L);\n                assert(std::abs((*y)[i]-target[i])<1e-9L);\n\
    \            }\n        }\n    }\n    const R max=std::numeric_limits<R>::max(),min=std::numeric_limits<R>::min();\n\
    \    const ScaledPivotLU wide(M{ {-max/2,0},{0,min} });\n    assert(wide.usable()&&wide.determinant_log()->sign==-1);\n\
    \    assert(wide.solve(V{-max/4,2*min})==V({0.5L,2.L}));\n    assert(wide.solve_transposed(V{max/4,min})==V({-0.5L,1.L}));\n\
    \    const ScaledPivotLU huge(M{ {max,0},{0,max} });\n    assert(huge.determinant_log()->log_abs>std::log(max));\n\
    \    const ScaledPivotLU singular(M{ {1,2},{2,4} });\n    assert(singular.status()==ScaledLUStatus::small_pivot&&!singular.determinant_log()&&!singular.solve(V{3,6}));\n\
    \    const auto e=std::numeric_limits<R>::epsilon();\n    const M tiny_pivot{\
    \ {1,1},{1,1+16*e} };\n    assert(!ScaledPivotLU(tiny_pivot).usable()&&ScaledPivotLU(tiny_pivot,0).usable());\n\
    \    assert(ScaledPivotLU(M{}).solve(V{})==V{}&&ScaledPivotLU(M{}).determinant_log()->sign==1);\n\
    \    try { (void)wide.solve(V{1});assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    try { (void)wide.solve(V{0,max});assert(false); }\n    catch (const\
    \ std::overflow_error&) {}\n    try { (void)ScaledPivotLU(M{ {0.0L},{0.0L,1.0L}\
    \ });assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/linear-algebra/ScaledPivotLU.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing R=long double;\nusing\
    \ V=std::vector<R>;\nusing M=std::vector<V>;\n\nstatic R independent_det(const\
    \ M& a) {\n    if (a.empty()) return 1;\n    R det=0;\n    for (std::size_t j=0;j<a.size();++j)\
    \ {\n        M minor(a.begin()+1,a.end());\n        for (auto& row:minor) row.erase(row.begin()+j);\n\
    \        det+=(j%2?-1:1)*a[0][j]*independent_det(minor);\n    }\n    return det;\n\
    }\n\nint main() {\n    std::mt19937 rng(52591);\n    for (int trial=0;trial<1700;++trial)\
    \ {\n        const std::size_t n=1+rng()%18;\n        M a(n,V(n));\n        for\
    \ (std::size_t i=0;i<n;++i) {\n            R row=0;\n            for (std::size_t\
    \ j=0;j<n;++j) if (i!=j) {\n                a[i][j]=(int(rng()%11)-5)/4.L;\n \
    \               row+=std::abs(a[i][j]);\n            }\n            a[i][i]=row+2;\n\
    \        }\n        std::shuffle(a.begin(),a.end(),rng);\n        for (auto& row:a)\
    \ {\n            const auto slope=std::ldexp((rng()%2)?1.L:-1.L,int(rng()%31)-15);\n\
    \            for (auto& x:row) x*=slope;\n        }\n        const ScaledPivotLU\
    \ lu(a);\n        assert(lu.usable()&&lu.size()==n);\n        if (n<=6) {\n  \
    \          const auto d=independent_det(a);\n            const auto got=lu.determinant_log();\n\
    \            assert(got&&got->sign==(d<0?-1:1)&&std::abs(got->log_abs-std::log(std::abs(d)))<1e-11L);\n\
    \        }\n        for (int j=0;j<3;++j) {\n            V target(n),b(n),c(n);\n\
    \            for (auto& x:target) x=R(int(rng()%200)-100)/16;\n            for\
    \ (std::size_t i=0;i<n;++i)\n                for (std::size_t k=0;k<n;++k) {\n\
    \                    b[i]+=a[i][k]*target[k];\n                    c[i]+=a[k][i]*target[k];\n\
    \                }\n            const auto x=lu.solve(b),y=lu.solve_transposed(c);\n\
    \            assert(x&&y);\n            for (std::size_t i=0;i<n;++i) {\n    \
    \            assert(std::abs((*x)[i]-target[i])<1e-9L);\n                assert(std::abs((*y)[i]-target[i])<1e-9L);\n\
    \            }\n        }\n    }\n    const R max=std::numeric_limits<R>::max(),min=std::numeric_limits<R>::min();\n\
    \    const ScaledPivotLU wide(M{ {-max/2,0},{0,min} });\n    assert(wide.usable()&&wide.determinant_log()->sign==-1);\n\
    \    assert(wide.solve(V{-max/4,2*min})==V({0.5L,2.L}));\n    assert(wide.solve_transposed(V{max/4,min})==V({-0.5L,1.L}));\n\
    \    const ScaledPivotLU huge(M{ {max,0},{0,max} });\n    assert(huge.determinant_log()->log_abs>std::log(max));\n\
    \    const ScaledPivotLU singular(M{ {1,2},{2,4} });\n    assert(singular.status()==ScaledLUStatus::small_pivot&&!singular.determinant_log()&&!singular.solve(V{3,6}));\n\
    \    const auto e=std::numeric_limits<R>::epsilon();\n    const M tiny_pivot{\
    \ {1,1},{1,1+16*e} };\n    assert(!ScaledPivotLU(tiny_pivot).usable()&&ScaledPivotLU(tiny_pivot,0).usable());\n\
    \    assert(ScaledPivotLU(M{}).solve(V{})==V{}&&ScaledPivotLU(M{}).determinant_log()->sign==1);\n\
    \    try { (void)wide.solve(V{1});assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    try { (void)wide.solve(V{0,max});assert(false); }\n    catch (const\
    \ std::overflow_error&) {}\n    try { (void)ScaledPivotLU(M{ {0.0L},{0.0L,1.0L}\
    \ });assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/linear-algebra/ScaledPivotLU.hpp
  isVerificationFile: false
  path: tests/daily_scaled_pivot_lu.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_scaled_pivot_lu.cpp
layout: document
redirect_from:
- /library/tests/daily_scaled_pivot_lu.cpp
- /library/tests/daily_scaled_pivot_lu.cpp.html
title: tests/daily_scaled_pivot_lu.cpp
---
