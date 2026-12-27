---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionMap.hpp
    title: "\u751F\u6210\u5143\u306E\u50CF\u3092\u6307\u5B9A\u3059\u308B\u62E1\u5927\
      \u4F53\u306E\u5199\u50CF\u30FB\u57FA\u5E95\u5909\u63DB"
  - icon: ':warning:'
    path: tests/daily_certificates_and_digits.cpp
    title: tests/daily_certificates_and_digits.cpp
  - icon: ':warning:'
    path: tests/field_extensions_interop.cpp
    title: tests/field_extensions_interop.cpp
  - icon: ':warning:'
    path: tests/polynomial_extension_map.cpp
    title: tests/polynomial_extension_map.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-linear-consistency.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-linear-consistency.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LinearConsistencyPlan.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class F>\nstruct LinearConsistencyResult\
    \ {\n    bool consistent;\n    std::vector<F> particular,contradiction;\n};\n\n\
    // Exact field. Reuses the same row operations for many right-hand sides.\ntemplate<class\
    \ F>\nclass LinearConsistencyPlan {\n    using I=std::size_t;\n    using Row=std::vector<F>;\n\
    \    I cols_;\n    std::vector<Row> rref_, transform_;\n    std::vector<I> pivots_;\n\
    \n    static F invert(F x) {\n        if constexpr(requires { x.inv(); }) return\
    \ x.inv();\n        else return F{1}/x;\n    }\n\npublic:\n    LinearConsistencyPlan(I\
    \ cols,std::vector<Row> a)\n        : cols_(cols),rref_(std::move(a)),transform_(rref_.size(),Row(rref_.size(),F{0}))\
    \ {\n        const auto m=rref_.size();\n        for(I i=0;i<m;++i) {\n      \
    \      if(rref_[i].size()!=cols_) throw std::invalid_argument(\"ragged linear\
    \ consistency matrix\");\n            transform_[i][i]=F{1};\n        }\n    \
    \    for(I j=0;j<cols_ && pivots_.size()<m;++j) {\n            const auto r=pivots_.size();\n\
    \            auto p=r;\n            while(p<m && rref_[p][j]==F{0}) ++p;\n   \
    \         if(p==m) continue;\n            rref_[r].swap(rref_[p]);transform_[r].swap(transform_[p]);\n\
    \            const auto inv=invert(rref_[r][j]);\n            for(I q=j;q<cols_;++q)\
    \ rref_[r][q]=rref_[r][q]*inv;\n            for(auto& x:transform_[r]) x=x*inv;\n\
    \            for(I i=0;i<m;++i) if(i!=r && !(rref_[i][j]==F{0})) {\n         \
    \       const auto x=rref_[i][j];\n                for(I q=j;q<cols_;++q) rref_[i][q]=rref_[i][q]-x*rref_[r][q];\n\
    \                for(I q=0;q<m;++q) transform_[i][q]=transform_[i][q]-x*transform_[r][q];\n\
    \            }\n            pivots_.push_back(j);\n        }\n    }\n\n    I rank()\
    \ const { return pivots_.size(); }\n\n    // Inconsistent: y^T*A=0 and y^T*b=1,\
    \ where y=contradiction.\n    LinearConsistencyResult<F> solve(std::span<const\
    \ F> b) const {\n        const auto m=rref_.size(),r=rank();\n        if(b.size()!=m)\
    \ throw std::invalid_argument(\"linear consistency right-hand side size\");\n\
    \        Row x(cols_,F{0});\n        for(I i=0;i<m;++i) {\n            F z{0};\n\
    \            for(I j=0;j<m;++j) z=z+transform_[i][j]*b[j];\n            if(i<r)\
    \ x[pivots_[i]]=z;\n            else if(!(z==F{0})) {\n                auto y=transform_[i];\n\
    \                const auto f=invert(z);\n                for(auto& t:y) t=t*f;\n\
    \                return {false,{},std::move(y)};\n            }\n        }\n \
    \       return {true,std::move(x),{}};\n    }\n\n    std::vector<Row> right_kernel()\
    \ const {\n        std::vector<Row> basis;\n        for(I i=0,p=0;i<cols_;++i)\n\
    \            if(p<rank() && pivots_[p]==i) ++p;\n            else {\n        \
    \        auto& v=basis.emplace_back(cols_,F{0});\n                v[i]=F{1};\n\
    \                for(I j=0;j<rank();++j) v[pivots_[j]]=F{0}-rref_[j][i];\n   \
    \         }\n        return basis;\n    }\n\n    std::vector<Row> left_kernel()\
    \ const {\n        return {transform_.begin()+rank(),transform_.end()};\n    }\n\
    };\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LinearConsistencyPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class F>\nstruct LinearConsistencyResult\
    \ {\n    bool consistent;\n    std::vector<F> particular,contradiction;\n};\n\n\
    // Exact field. Reuses the same row operations for many right-hand sides.\ntemplate<class\
    \ F>\nclass LinearConsistencyPlan {\n    using I=std::size_t;\n    using Row=std::vector<F>;\n\
    \    I cols_;\n    std::vector<Row> rref_, transform_;\n    std::vector<I> pivots_;\n\
    \n    static F invert(F x) {\n        if constexpr(requires { x.inv(); }) return\
    \ x.inv();\n        else return F{1}/x;\n    }\n\npublic:\n    LinearConsistencyPlan(I\
    \ cols,std::vector<Row> a)\n        : cols_(cols),rref_(std::move(a)),transform_(rref_.size(),Row(rref_.size(),F{0}))\
    \ {\n        const auto m=rref_.size();\n        for(I i=0;i<m;++i) {\n      \
    \      if(rref_[i].size()!=cols_) throw std::invalid_argument(\"ragged linear\
    \ consistency matrix\");\n            transform_[i][i]=F{1};\n        }\n    \
    \    for(I j=0;j<cols_ && pivots_.size()<m;++j) {\n            const auto r=pivots_.size();\n\
    \            auto p=r;\n            while(p<m && rref_[p][j]==F{0}) ++p;\n   \
    \         if(p==m) continue;\n            rref_[r].swap(rref_[p]);transform_[r].swap(transform_[p]);\n\
    \            const auto inv=invert(rref_[r][j]);\n            for(I q=j;q<cols_;++q)\
    \ rref_[r][q]=rref_[r][q]*inv;\n            for(auto& x:transform_[r]) x=x*inv;\n\
    \            for(I i=0;i<m;++i) if(i!=r && !(rref_[i][j]==F{0})) {\n         \
    \       const auto x=rref_[i][j];\n                for(I q=j;q<cols_;++q) rref_[i][q]=rref_[i][q]-x*rref_[r][q];\n\
    \                for(I q=0;q<m;++q) transform_[i][q]=transform_[i][q]-x*transform_[r][q];\n\
    \            }\n            pivots_.push_back(j);\n        }\n    }\n\n    I rank()\
    \ const { return pivots_.size(); }\n\n    // Inconsistent: y^T*A=0 and y^T*b=1,\
    \ where y=contradiction.\n    LinearConsistencyResult<F> solve(std::span<const\
    \ F> b) const {\n        const auto m=rref_.size(),r=rank();\n        if(b.size()!=m)\
    \ throw std::invalid_argument(\"linear consistency right-hand side size\");\n\
    \        Row x(cols_,F{0});\n        for(I i=0;i<m;++i) {\n            F z{0};\n\
    \            for(I j=0;j<m;++j) z=z+transform_[i][j]*b[j];\n            if(i<r)\
    \ x[pivots_[i]]=z;\n            else if(!(z==F{0})) {\n                auto y=transform_[i];\n\
    \                const auto f=invert(z);\n                for(auto& t:y) t=t*f;\n\
    \                return {false,{},std::move(y)};\n            }\n        }\n \
    \       return {true,std::move(x),{}};\n    }\n\n    std::vector<Row> right_kernel()\
    \ const {\n        std::vector<Row> basis;\n        for(I i=0,p=0;i<cols_;++i)\n\
    \            if(p<rank() && pivots_[p]==i) ++p;\n            else {\n        \
    \        auto& v=basis.emplace_back(cols_,F{0});\n                v[i]=F{1};\n\
    \                for(I j=0;j<rank();++j) v[pivots_[j]]=F{0}-rref_[j][i];\n   \
    \         }\n        return basis;\n    }\n\n    std::vector<Row> left_kernel()\
    \ const {\n        return {transform_.begin()+rank(),transform_.end()};\n    }\n\
    };\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/LinearConsistencyPlan.hpp
  requiredBy:
  - daily/math/PolynomialExtensionMap.hpp
  - daily/math/FieldExtension.hpp
  - tests/field_extensions_interop.cpp
  - tests/polynomial_extension_map.cpp
  - tests/daily_certificates_and_digits.cpp
  - tests/unified_field_extension.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-linear-consistency.test.cpp
documentation_of: daily/linear-algebra/LinearConsistencyPlan.hpp
layout: document
title: "\u53F3\u8FBA\u3092\u53D6\u308A\u66FF\u3048\u308B\u9023\u7ACB\u4E00\u6B21\u65B9\
  \u7A0B\u5F0F\u3068\u77DB\u76FE\u8A3C\u660E"
---

## 問題

体上の同じ係数行列 $$A$$ と複数の右辺 $$b$$ が与えられる。各 $$Ax=b$$ の一解、または矛盾を証明する線形結合を求める。

## API

`LinearConsistencyPlan<F>(cols,A), solve(b), rank(), left_kernel(), right_kernel()`

行列サイズは $$m\times n$$、ランク $$r$$。列数は明示し、行列は厳密な体上で扱う。
`solve` は `consistent` と、成立時の `particular` を返す。矛盾時の `contradiction` は $$y^\top A=0,\ y^\top b=1$$ を満たす。
左右の核基底を取り出せる。入力を何度も消去する必要はないが、左変換を保存するため通常の一回限りの消去より領域を使う。

## 計算量

構築 $$O((r+1)m(m+n)+n)$$、照会 $$O(m^2+n)$$、領域 $$O(m(m+n))$$。基底出力の領域は別。

## 使用例

~~~cpp
#include "daily/linear-algebra/LinearConsistencyPlan.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::LinearConsistencyPlan<F> p(1,{ {1},{1} });
    const auto r=p.solve(std::vector<F>{2,3});
    assert(!r.consistent && r.contradiction[0]+r.contradiction[1]==F(0));
}
~~~
