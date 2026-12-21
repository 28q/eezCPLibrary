---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_periodic_and_radial.cpp
    title: tests/daily_periodic_and_radial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricInertia.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricInertia.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/SymmetricInertia.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricInertia.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class F>\nstruct SymmetricInertia {\n   \
    \ std::size_t positive=0,negative=0,zero=0;\n    // An empty vector means there\
    \ is no direction of this kind.\n    std::vector<F> positive_direction,negative_direction,kernel_direction;\n\
    };\n\n// Exact congruence reduction over an ordered field.\ntemplate<class F>\n\
    SymmetricInertia<F> symmetric_inertia(std::vector<std::vector<F>> a) {\n    const\
    \ auto n=a.size();\n    for(const auto& row:a) if(row.size()!=n) throw std::invalid_argument(\"\
    inertia matrix must be square\");\n    for(std::size_t i=0;i<n;++i) for(auto j=i+1;j<n;++j)\n\
    \        if(!(a[i][j]==a[j][i])) throw std::invalid_argument(\"inertia matrix\
    \ must be symmetric\");\n    const F zero{0};\n    std::vector<std::vector<F>>\
    \ basis(n,std::vector<F>(n,zero));\n    for(std::size_t i=0;i<n;++i) basis[i][i]=F{1};\n\
    \    SymmetricInertia<F> result;\n    std::size_t k=0;\n    for(;k<n;++k) {\n\
    \        auto p=k;\n        while(p<n && a[p][p]==zero) ++p;\n        if(p==n)\
    \ {\n            auto q=n;\n            for(auto i=k;i<n && q==n;++i) for(auto\
    \ j=i+1;j<n;++j)\n                if(!(a[i][j]==zero)) { p=i;q=j;break; }\n  \
    \          if(q==n) break;\n            for(auto& row:a) row[p]=row[p]+row[q];\n\
    \            for(std::size_t j=0;j<n;++j) {\n                a[p][j]=a[p][j]+a[q][j];\n\
    \                basis[p][j]=basis[p][j]+basis[q][j];\n            }\n       \
    \ }\n        if(p!=k) {\n            a[k].swap(a[p]);\n            for(auto& row:a)\
    \ std::swap(row[k],row[p]);\n            basis[k].swap(basis[p]);\n        }\n\
    \        const auto pivot=a[k][k];\n        if(pivot<zero) {\n            ++result.negative;\n\
    \            if(result.negative_direction.empty()) result.negative_direction=basis[k];\n\
    \        } else {\n            ++result.positive;\n            if(result.positive_direction.empty())\
    \ result.positive_direction=basis[k];\n        }\n        for(auto i=k+1;i<n;++i)\
    \ {\n            const auto ratio=a[k][i]/pivot;\n            for(auto j=i;j<n;++j)\
    \ {\n                a[i][j]=a[i][j]-ratio*a[k][j];\n                a[j][i]=a[i][j];\n\
    \            }\n            for(std::size_t j=0;j<n;++j) basis[i][j]=basis[i][j]-ratio*basis[k][j];\n\
    \        }\n        for(auto j=k+1;j<n;++j) a[k][j]=a[j][k]=zero;\n    }\n   \
    \ result.zero=n-k;\n    if(k<n) result.kernel_direction=std::move(basis[k]);\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricInertia.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricInertia.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class F>\nstruct SymmetricInertia {\n   \
    \ std::size_t positive=0,negative=0,zero=0;\n    // An empty vector means there\
    \ is no direction of this kind.\n    std::vector<F> positive_direction,negative_direction,kernel_direction;\n\
    };\n\n// Exact congruence reduction over an ordered field.\ntemplate<class F>\n\
    SymmetricInertia<F> symmetric_inertia(std::vector<std::vector<F>> a) {\n    const\
    \ auto n=a.size();\n    for(const auto& row:a) if(row.size()!=n) throw std::invalid_argument(\"\
    inertia matrix must be square\");\n    for(std::size_t i=0;i<n;++i) for(auto j=i+1;j<n;++j)\n\
    \        if(!(a[i][j]==a[j][i])) throw std::invalid_argument(\"inertia matrix\
    \ must be symmetric\");\n    const F zero{0};\n    std::vector<std::vector<F>>\
    \ basis(n,std::vector<F>(n,zero));\n    for(std::size_t i=0;i<n;++i) basis[i][i]=F{1};\n\
    \    SymmetricInertia<F> result;\n    std::size_t k=0;\n    for(;k<n;++k) {\n\
    \        auto p=k;\n        while(p<n && a[p][p]==zero) ++p;\n        if(p==n)\
    \ {\n            auto q=n;\n            for(auto i=k;i<n && q==n;++i) for(auto\
    \ j=i+1;j<n;++j)\n                if(!(a[i][j]==zero)) { p=i;q=j;break; }\n  \
    \          if(q==n) break;\n            for(auto& row:a) row[p]=row[p]+row[q];\n\
    \            for(std::size_t j=0;j<n;++j) {\n                a[p][j]=a[p][j]+a[q][j];\n\
    \                basis[p][j]=basis[p][j]+basis[q][j];\n            }\n       \
    \ }\n        if(p!=k) {\n            a[k].swap(a[p]);\n            for(auto& row:a)\
    \ std::swap(row[k],row[p]);\n            basis[k].swap(basis[p]);\n        }\n\
    \        const auto pivot=a[k][k];\n        if(pivot<zero) {\n            ++result.negative;\n\
    \            if(result.negative_direction.empty()) result.negative_direction=basis[k];\n\
    \        } else {\n            ++result.positive;\n            if(result.positive_direction.empty())\
    \ result.positive_direction=basis[k];\n        }\n        for(auto i=k+1;i<n;++i)\
    \ {\n            const auto ratio=a[k][i]/pivot;\n            for(auto j=i;j<n;++j)\
    \ {\n                a[i][j]=a[i][j]-ratio*a[k][j];\n                a[j][i]=a[i][j];\n\
    \            }\n            for(std::size_t j=0;j<n;++j) basis[i][j]=basis[i][j]-ratio*basis[k][j];\n\
    \        }\n        for(auto j=k+1;j<n;++j) a[k][j]=a[j][k]=zero;\n    }\n   \
    \ result.zero=n-k;\n    if(k<n) result.kernel_direction=std::move(basis[k]);\n\
    \    return result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/SymmetricInertia.hpp
  requiredBy:
  - tests/daily_periodic_and_radial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/SymmetricInertia.hpp
layout: document
title: "\u5BFE\u79F0\u884C\u5217\u306E\u6163\u6027\u3068\u4E8C\u6B21\u5F62\u5F0F\u306E\
  \u5411\u304D"
---

## 問題

順序体上の対称行列 \(A\) が与えられる。合同対角化したときの正・負・零の項数を求め、各種類が存在する場合はそれを示すベクトルを一つ返す。

## API

`symmetric_inertia(A)`

入力は `std::vector<std::vector<F>>` で値渡し。正方でない行列・厳密に対称でない行列は `std::invalid_argument`。空なら3種類とも0。型は厳密な順序体を想定し、通常の整数除算や剰余環では代用できない。自動的な数値許容値は設けない。浮動小数点でのほぼ零の判定には向かない。
`positive`、`negative`、`zero` は正・負・零の項数。`positive_direction` と `negative_direction` は二次形式の符号を証明する向き。
`kernel_direction` は零空間の非零ベクトルを返す。方向はすべて元の座標系で、符号の証明は \(v^TAv\) の正負、核の証明は \(Av=0\)。該当する向きは一例だけで、なければ空列。基底全体・固有値・固有ベクトルは求めない。

## 計算量

時間 \(O(n^3)\)、領域 \(O(n^2)\)。

## 使用例

~~~cpp
#include "daily/linear-algebra/SymmetricInertia.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto r=eez::daily::symmetric_inertia<long double>({ {0,1},{1,0} });
    assert(r.positive==1 && r.negative==1 && r.zero==0);
}
~~~
