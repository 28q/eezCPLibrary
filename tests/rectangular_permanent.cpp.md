---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/RectangularPermanent.hpp
    title: "\u9577\u65B9\u5F62\u884C\u5217\u306E\u30D1\u30FC\u30DE\u30CD\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/rectangular_permanent.cpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <random>\n#include <vector>\n#line 2 \"daily/linear-algebra/RectangularPermanent.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RectangularPermanent.hpp.html\n\
    // Rectangular permanent and optionally every formal entry derivative, division-free.\n\
    \n#include <bit>\n#include <cstddef>\n#line 9 \"daily/linear-algebra/RectangularPermanent.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#line 12 \"daily/linear-algebra/RectangularPermanent.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct RectangularPermanent {\n\
    \    T value;\n    std::vector<T> gradient; // row-major, empty if not requested\n\
    };\n\ntemplate<class T>\n[[nodiscard]] RectangularPermanent<T> rectangular_permanent(\n\
    \        std::size_t rows,std::size_t cols,std::span<const T> matrix,T zero,T\
    \ one,\n        bool with_gradient=false,std::uint64_t work_budget=std::uint64_t(1)<<26)\
    \ {\n    using U=std::uint64_t;\n    using Size=std::size_t;\n    if (cols &&\
    \ rows>std::numeric_limits<Size>::max()/cols)\n        throw std::length_error(\"\
    rectangular permanent shape overflow\");\n    const Size entries=rows*cols;\n\
    \    if (matrix.size()!=entries) throw std::invalid_argument(\"wrong rectangular\
    \ matrix size\");\n    if (rows==0) return {one,{}};\n    if (rows>cols) return\
    \ {zero,std::vector<T>(with_gradient?entries:0,zero)};\n    if (cols>=std::numeric_limits<U>::digits)\n\
    \        throw std::length_error(\"too many columns for rectangular permanent\"\
    );\n    const U masks=U(1)<<cols;\n    if (rows>work_budget/masks)\n        throw\
    \ std::length_error(\"rectangular permanent work budget exceeded\");\n\n    //\
    \ For |S|=j, use (-1)^(m-j) binom(n-j,m-j).\n    std::vector<T> weights(rows+1,zero),\
    \ pascal(cols+1,zero);\n    pascal[0]=one;\n    const Size omitted=cols-rows;\n\
    \    for (Size t=0;t<=cols;++t) {\n        if (t) for (Size k=t;k>0;--k) pascal[k]=pascal[k]+pascal[k-1];\n\
    \        if (t>=omitted) {\n            const Size j=cols-t;\n            weights[j]=(rows-j)%2\
    \ ? zero-pascal[omitted] : pascal[omitted];\n        }\n    }\n\n    RectangularPermanent<T>\
    \ answer{zero,std::vector<T>(with_gradient?entries:0,zero)};\n    std::vector<T>\
    \ totals(rows,zero), prefix(with_gradient?rows:0,zero),\n                   current(with_gradient?rows:0,zero),\
    \ pending(with_gradient?entries:0,zero);\n    for (U s=0;s<masks;++s) {\n    \
    \    if (s) {\n            for (U change=s^(s-1);change;change&=change-1) {\n\
    \                const Size j=std::countr_zero(change);\n                const\
    \ bool inserted=((s>>j)&1)!=0;\n                for (Size i=0;i<rows;++i) {\n\
    \                    const T& x=matrix[i*cols+j];\n                    totals[i]=inserted\
    \ ? totals[i]+x : totals[i]-x;\n                }\n            }\n        }\n\
    \        const Size used=std::popcount(s);\n        if (used<=rows) {\n      \
    \      T all=weights[used];\n            for (Size i=0;i<rows;++i) {\n       \
    \         if (with_gradient) prefix[i]=all;\n                all=all*totals[i];\n\
    \            }\n            answer.value=answer.value+all;\n            if (with_gradient)\
    \ {\n                T suffix=one;\n                for (Size i=rows;i--;) {\n\
    \                    current[i]=prefix[i]*suffix;\n                    suffix=totals[i]*suffix;\n\
    \                }\n            }\n        } else if (with_gradient) {\n     \
    \       for (auto& x:current) x=zero;\n        }\n\n        if (with_gradient)\
    \ {\n            // Each carry merges two adjacent groups of 2^j masks. The right\n\
    \            // group alone has bit j set, before merging the saved left group.\n\
    \            const Size carry=std::countr_one(s);\n            for (Size j=0;j<carry;++j)\n\
    \                for (Size i=0;i<rows;++i) {\n                    const Size k=i*cols+j;\n\
    \                    answer.gradient[k]=answer.gradient[k]+current[i];\n     \
    \               current[i]=pending[j*rows+i]+current[i];\n                }\n\
    \            if (carry<cols)\n                for (Size i=0;i<rows;++i) pending[carry*rows+i]=current[i];\n\
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 9\
    \ \"tests/rectangular_permanent.cpp\"\n\nusing eez::daily::rectangular_permanent;\n\
    struct Mod8 {\n    unsigned x;\n    explicit Mod8(unsigned v):x(v%8) {}\n    friend\
    \ Mod8 operator+(Mod8 a,Mod8 b){return Mod8(a.x+b.x);}\n    friend Mod8 operator-(Mod8\
    \ a,Mod8 b){return Mod8(a.x+8-b.x);}\n    friend Mod8 operator*(Mod8 a,Mod8 b){return\
    \ Mod8(a.x*b.x);}\n    bool operator==(const Mod8&)const=default;\n};\n\nint main()\
    \ {\n    std::mt19937 rng(4974U);\n    std::uint64_t grads=0, finite_differences=0;\n\
    \    for (int rep=0;rep<5200;++rep) {\n        const int m=rng()%6,n=rng()%8;\n\
    \        std::vector<Mod8> a(m*n,Mod8(0));\n        for (auto& x:a) x=Mod8(rng()%8);\n\
    \        if (rep%3==0 && m>=2) std::copy_n(a.begin(),n,a.begin()+n);\n       \
    \ const auto got=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1),true);\n  \
    \      const auto scalar=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1));\n\
    \        assert(got.value==scalar.value && scalar.gradient.empty());\n       \
    \ std::vector<Mod8> grad(m*n,Mod8(0));\n        std::vector<int> chosen(m);\n\
    \        Mod8 value(0);\n        const auto visit=[&](auto&& self,int row,unsigned\
    \ used)->void {\n            if (row==m) {\n                Mod8 all(1);\n   \
    \             for (int j:chosen) all=all*a[j];\n                value=value+all;\n\
    \                for (int j:chosen) {\n                    Mod8 partial(1);\n\
    \                    for (int k:chosen) if(j!=k) partial=partial*a[k];\n     \
    \               grad[j]=grad[j]+partial;\n                }\n                return;\n\
    \            }\n            for (int col=0;col<n;++col) if (!(used&(1U<<col)))\
    \ {\n                chosen[row]=row*n+col;\n                self(self,row+1,used|(1U<<col));\n\
    \            }\n        };\n        visit(visit,0,0U);\n        assert(got.value==value\
    \ && got.gradient==grad);\n        grads+=grad.size();\n        if (rep<300 &&\
    \ !a.empty()) {\n            const auto k=rng()%a.size();\n            a[k]=a[k]+Mod8(1);\n\
    \            const auto shifted=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1));\n\
    \            assert(shifted.value-value==got.gradient[k]);\n            ++finite_differences;\n\
    \        }\n    }\n    assert(rectangular_permanent<int>(0,1000,{},0,1,true,0).value==1);\n\
    \    assert(rectangular_permanent<int>(3,0,{},0,1,true,0).value==0);\n    try\
    \ { (void)rectangular_permanent<int>(1,1,{},0,1); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)rectangular_permanent<int>(std::numeric_limits<std::size_t>::max(),2,{},0,1);\
    \ assert(false); }\n    catch (const std::length_error&) {}\n    const std::vector<int>\
    \ mask(64);\n    try { (void)rectangular_permanent<int>(1,64,mask,0,1); assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    const std::vector<int> b(15,1);\n\
    \    try { (void)rectangular_permanent<int>(3,5,b,0,1,true,95); assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    assert(rectangular_permanent<int>(3,5,b,0,1,true,96).value==60);\n\
    \    std::cout<<\"5200 matrices, \"<<grads<<\" gradient entries, \"\n        \
    \     <<finite_differences<<\" finite differences\\n\";\n}\n"
  code: "#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n#include <vector>\n#include \"../daily/linear-algebra/RectangularPermanent.hpp\"\
    \n\nusing eez::daily::rectangular_permanent;\nstruct Mod8 {\n    unsigned x;\n\
    \    explicit Mod8(unsigned v):x(v%8) {}\n    friend Mod8 operator+(Mod8 a,Mod8\
    \ b){return Mod8(a.x+b.x);}\n    friend Mod8 operator-(Mod8 a,Mod8 b){return Mod8(a.x+8-b.x);}\n\
    \    friend Mod8 operator*(Mod8 a,Mod8 b){return Mod8(a.x*b.x);}\n    bool operator==(const\
    \ Mod8&)const=default;\n};\n\nint main() {\n    std::mt19937 rng(4974U);\n   \
    \ std::uint64_t grads=0, finite_differences=0;\n    for (int rep=0;rep<5200;++rep)\
    \ {\n        const int m=rng()%6,n=rng()%8;\n        std::vector<Mod8> a(m*n,Mod8(0));\n\
    \        for (auto& x:a) x=Mod8(rng()%8);\n        if (rep%3==0 && m>=2) std::copy_n(a.begin(),n,a.begin()+n);\n\
    \        const auto got=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1),true);\n\
    \        const auto scalar=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1));\n\
    \        assert(got.value==scalar.value && scalar.gradient.empty());\n       \
    \ std::vector<Mod8> grad(m*n,Mod8(0));\n        std::vector<int> chosen(m);\n\
    \        Mod8 value(0);\n        const auto visit=[&](auto&& self,int row,unsigned\
    \ used)->void {\n            if (row==m) {\n                Mod8 all(1);\n   \
    \             for (int j:chosen) all=all*a[j];\n                value=value+all;\n\
    \                for (int j:chosen) {\n                    Mod8 partial(1);\n\
    \                    for (int k:chosen) if(j!=k) partial=partial*a[k];\n     \
    \               grad[j]=grad[j]+partial;\n                }\n                return;\n\
    \            }\n            for (int col=0;col<n;++col) if (!(used&(1U<<col)))\
    \ {\n                chosen[row]=row*n+col;\n                self(self,row+1,used|(1U<<col));\n\
    \            }\n        };\n        visit(visit,0,0U);\n        assert(got.value==value\
    \ && got.gradient==grad);\n        grads+=grad.size();\n        if (rep<300 &&\
    \ !a.empty()) {\n            const auto k=rng()%a.size();\n            a[k]=a[k]+Mod8(1);\n\
    \            const auto shifted=rectangular_permanent<Mod8>(m,n,a,Mod8(0),Mod8(1));\n\
    \            assert(shifted.value-value==got.gradient[k]);\n            ++finite_differences;\n\
    \        }\n    }\n    assert(rectangular_permanent<int>(0,1000,{},0,1,true,0).value==1);\n\
    \    assert(rectangular_permanent<int>(3,0,{},0,1,true,0).value==0);\n    try\
    \ { (void)rectangular_permanent<int>(1,1,{},0,1); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)rectangular_permanent<int>(std::numeric_limits<std::size_t>::max(),2,{},0,1);\
    \ assert(false); }\n    catch (const std::length_error&) {}\n    const std::vector<int>\
    \ mask(64);\n    try { (void)rectangular_permanent<int>(1,64,mask,0,1); assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    const std::vector<int> b(15,1);\n\
    \    try { (void)rectangular_permanent<int>(3,5,b,0,1,true,95); assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    assert(rectangular_permanent<int>(3,5,b,0,1,true,96).value==60);\n\
    \    std::cout<<\"5200 matrices, \"<<grads<<\" gradient entries, \"\n        \
    \     <<finite_differences<<\" finite differences\\n\";\n}\n"
  dependsOn:
  - daily/linear-algebra/RectangularPermanent.hpp
  isVerificationFile: false
  path: tests/rectangular_permanent.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rectangular_permanent.cpp
layout: document
redirect_from:
- /library/tests/rectangular_permanent.cpp
- /library/tests/rectangular_permanent.cpp.html
title: tests/rectangular_permanent.cpp
---
