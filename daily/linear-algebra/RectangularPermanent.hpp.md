---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rectangular_permanent.cpp
    title: tests/rectangular_permanent.cpp
  - icon: ':warning:'
    path: verify/custom/rectangular_permanent.cpp
    title: verify/custom/rectangular_permanent.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/RectangularPermanent.hpp\"\n// Rectangular\
    \ permanent and optionally every formal entry derivative, division-free.\n\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct RectangularPermanent {\n    T value;\n    std::vector<T> gradient;\
    \ // row-major, empty if not requested\n};\n\ntemplate<class T>\n[[nodiscard]]\
    \ RectangularPermanent<T> rectangular_permanent(\n        std::size_t rows,std::size_t\
    \ cols,std::span<const T> matrix,T zero,T one,\n        bool with_gradient=false,std::uint64_t\
    \ work_budget=std::uint64_t(1)<<26) {\n    using U=std::uint64_t;\n    using Size=std::size_t;\n\
    \    if (cols && rows>std::numeric_limits<Size>::max()/cols)\n        throw std::length_error(\"\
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
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once\n// Rectangular permanent and optionally every formal entry\
    \ derivative, division-free.\n\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\ntemplate<class T>\nstruct RectangularPermanent {\n \
    \   T value;\n    std::vector<T> gradient; // row-major, empty if not requested\n\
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
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/RectangularPermanent.hpp
  requiredBy:
  - tests/rectangular_permanent.cpp
  - verify/custom/rectangular_permanent.cpp
  timestamp: '2026-12-16 04:07:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/RectangularPermanent.hpp
layout: document
redirect_from:
- /library/daily/linear-algebra/RectangularPermanent.hpp
- /library/daily/linear-algebra/RectangularPermanent.hpp.html
title: daily/linear-algebra/RectangularPermanent.hpp
---
