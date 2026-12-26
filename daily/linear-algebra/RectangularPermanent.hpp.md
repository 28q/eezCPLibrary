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
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/RectangularPermanent.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RectangularPermanent.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/RectangularPermanent.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RectangularPermanent.hpp.html\n\
    // Rectangular permanent and optionally every formal entry derivative, division-free.\n\
    \n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct RectangularPermanent {\n    T value;\n    std::vector<T>\
    \ gradient; // row-major, empty if not requested\n};\n\ntemplate<class T>\n[[nodiscard]]\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RectangularPermanent.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/RectangularPermanent.hpp.html\n\
    // Rectangular permanent and optionally every formal entry derivative, division-free.\n\
    \n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct RectangularPermanent {\n    T value;\n    std::vector<T>\
    \ gradient; // row-major, empty if not requested\n};\n\ntemplate<class T>\n[[nodiscard]]\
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
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/RectangularPermanent.hpp
  requiredBy:
  - verify/custom/rectangular_permanent.cpp
  - tests/rectangular_permanent.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/RectangularPermanent.hpp
layout: document
title: "\u9577\u65B9\u5F62\u884C\u5217\u306E\u30D1\u30FC\u30DE\u30CD\u30F3\u30C8"
---

`daily/linear-algebra/RectangularPermanent.hpp` は、各行から相異なる列を
1本ずつ選ぶ全方法について、選んだ成分の積を足し合わせます。
正方行列なら通常のパーマネントです。全成分に関する形式偏微分も、同時に計算できます。

## API

- `rectangular_permanent<T>(rows,cols,matrix,zero,one,with_gradient,work_budget)`：
  `matrix` は行優先の `span<const T>`。T は可換環で、割り算は不要です。
  `with_gradient` の既定は false、`work_budget` の既定は 2^26。
- 結果の `value` はパーマネント、`gradient` は全偏微分を行優先で
  並べたものです。偏微分を要求しなければ空です。
- 行数が0なら値は `one`。行数が列数より多ければ値と偏微分は全て `zero`。
  それ以外では列数63以下で、`rows * 2^cols <= work_budget` が必要です。
  上限超過は `length_error`、形と成分数の不一致は `invalid_argument`。

列の部分集合ごとの行和の積を、二項係数付きの包除原理で合計します。
偏微分は行の前方・後方積と、マスクの繰り上がりを使った集約で求めます。
時間は O(rows·2^cols+cols²) 回の環演算。追加領域は偏微分ありで
$O(\mathrm{rows}\cdot\mathrm{cols})$（非空の入力）、なしで $O(\mathrm{rows}+\mathrm{cols})$。2^cols 個の配列は作りません。

```cpp
#include <cassert>
#include "daily/linear-algebra/RectangularPermanent.hpp"

int main() {
    const int a[] = {1,2,3, 4,5,6};
    const auto r = eez::daily::rectangular_permanent<int>(2,3,a,0,1,true);
    assert(r.value == 58);        // (1+2+3)*(4+5+6) - (4+10+18)
    assert(r.gradient[0] == 11); // 二行目のうち、最初の列以外の和
}
```
