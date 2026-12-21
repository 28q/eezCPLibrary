---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_banded_and_counting.cpp
    title: tests/daily_banded_and_counting.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/BandedLinearSystem.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BandedLinearSystem.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/BandedLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BandedLinearSystem.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Row i stores the clipped columns\
    \ [max(0,i-lower), min(n,i+upper+1)).\ntemplate<class F>\nclass BandedLinearSystem\
    \ {\n    struct Step {\n        std::size_t pivot = 0;\n        F inverse = F{0};\n\
    \        std::vector<F> factors;\n    };\n    std::vector<Step> steps_;\n    std::vector<std::map<std::size_t,F>>\
    \ u_;\n    F det_{1};\npublic:\n    BandedLinearSystem(const std::vector<std::vector<F>>&\
    \ rows, std::size_t lower, std::size_t upper)\n        : steps_(rows.size()),\
    \ u_(rows.size()) {\n        const auto n = rows.size();\n        const F zero{0};\n\
    \        for (std::size_t i=0; i<n; ++i) {\n            const auto begin = i -\
    \ std::min(i,lower), end = i + 1 + std::min(n-i-1,upper);\n            if (rows[i].size()\
    \ != end-begin) throw std::invalid_argument(\"incorrect band row length\");\n\
    \            for (std::size_t j=begin; j<end; ++j)\n                if (!(rows[i][j-begin]==zero))\
    \ u_[i].emplace_hint(u_[i].end(),j,rows[i][j-begin]);\n        }\n        for\
    \ (std::size_t i=0; i<n; ++i) {\n            const auto end = i+1+std::min(n-i-1,lower);\n\
    \            auto p=i;\n            while(p<end && !u_[p].contains(i)) ++p;\n\
    \            if(p==end) { det_=zero; return; }\n            if(p!=i) {\n     \
    \           u_[i].swap(u_[p]);\n                det_=zero-det_;\n            }\n\
    \            auto& step=steps_[i];\n            const auto pivot=u_[i].find(i);\n\
    \            det_=det_*pivot->second;\n            step.pivot=p;\n           \
    \ step.inverse=F{1}/pivot->second;\n            step.factors.assign(end-i-1,zero);\n\
    \            for(auto j=i+1;j<end;++j) {\n                const auto a=u_[j].find(i);\n\
    \                if(a==u_[j].end()) continue;\n                const auto c=a->second*step.inverse;\n\
    \                step.factors[j-i-1]=c;\n                u_[j].erase(a);\n   \
    \             for(auto t=std::next(pivot);t!=u_[i].end();++t) {\n            \
    \        const auto b=u_[j].lower_bound(t->first);\n                    const\
    \ bool exists=b!=u_[j].end() && b->first==t->first;\n                    const\
    \ auto v=(exists?b->second:zero)-c*t->second;\n                    if(exists)\
    \ {\n                        if(v==zero) u_[j].erase(b);\n                   \
    \     else b->second=v;\n                    } else if(!(v==zero)) u_[j].emplace_hint(b,t->first,v);\n\
    \                }\n            }\n        }\n    }\n\n    const F& determinant()\
    \ const { return det_; }\n\n    std::optional<std::vector<F>> solve(std::span<const\
    \ F> rhs) const {\n        const auto n=u_.size();\n        if(rhs.size()!=n)\
    \ throw std::invalid_argument(\"incorrect band RHS length\");\n        if(det_==F{0})\
    \ return std::nullopt;\n        std::vector<F> b(rhs.begin(),rhs.end());\n   \
    \     for(std::size_t i=0;i<n;++i) {\n            const auto& step=steps_[i];\n\
    \            std::swap(b[i],b[step.pivot]);\n            for(std::size_t j=0;j<step.factors.size();++j)\n\
    \                b[i+j+1]=b[i+j+1]-step.factors[j]*b[i];\n        }\n        for(auto\
    \ i=n;i-- >0;) {\n            for(auto t=std::next(u_[i].begin());t!=u_[i].end();++t)\n\
    \                b[i]=b[i]-t->second*b[t->first];\n            b[i]=b[i]*steps_[i].inverse;\n\
    \        }\n        return b;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BandedLinearSystem.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/BandedLinearSystem.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Row i stores the clipped columns\
    \ [max(0,i-lower), min(n,i+upper+1)).\ntemplate<class F>\nclass BandedLinearSystem\
    \ {\n    struct Step {\n        std::size_t pivot = 0;\n        F inverse = F{0};\n\
    \        std::vector<F> factors;\n    };\n    std::vector<Step> steps_;\n    std::vector<std::map<std::size_t,F>>\
    \ u_;\n    F det_{1};\npublic:\n    BandedLinearSystem(const std::vector<std::vector<F>>&\
    \ rows, std::size_t lower, std::size_t upper)\n        : steps_(rows.size()),\
    \ u_(rows.size()) {\n        const auto n = rows.size();\n        const F zero{0};\n\
    \        for (std::size_t i=0; i<n; ++i) {\n            const auto begin = i -\
    \ std::min(i,lower), end = i + 1 + std::min(n-i-1,upper);\n            if (rows[i].size()\
    \ != end-begin) throw std::invalid_argument(\"incorrect band row length\");\n\
    \            for (std::size_t j=begin; j<end; ++j)\n                if (!(rows[i][j-begin]==zero))\
    \ u_[i].emplace_hint(u_[i].end(),j,rows[i][j-begin]);\n        }\n        for\
    \ (std::size_t i=0; i<n; ++i) {\n            const auto end = i+1+std::min(n-i-1,lower);\n\
    \            auto p=i;\n            while(p<end && !u_[p].contains(i)) ++p;\n\
    \            if(p==end) { det_=zero; return; }\n            if(p!=i) {\n     \
    \           u_[i].swap(u_[p]);\n                det_=zero-det_;\n            }\n\
    \            auto& step=steps_[i];\n            const auto pivot=u_[i].find(i);\n\
    \            det_=det_*pivot->second;\n            step.pivot=p;\n           \
    \ step.inverse=F{1}/pivot->second;\n            step.factors.assign(end-i-1,zero);\n\
    \            for(auto j=i+1;j<end;++j) {\n                const auto a=u_[j].find(i);\n\
    \                if(a==u_[j].end()) continue;\n                const auto c=a->second*step.inverse;\n\
    \                step.factors[j-i-1]=c;\n                u_[j].erase(a);\n   \
    \             for(auto t=std::next(pivot);t!=u_[i].end();++t) {\n            \
    \        const auto b=u_[j].lower_bound(t->first);\n                    const\
    \ bool exists=b!=u_[j].end() && b->first==t->first;\n                    const\
    \ auto v=(exists?b->second:zero)-c*t->second;\n                    if(exists)\
    \ {\n                        if(v==zero) u_[j].erase(b);\n                   \
    \     else b->second=v;\n                    } else if(!(v==zero)) u_[j].emplace_hint(b,t->first,v);\n\
    \                }\n            }\n        }\n    }\n\n    const F& determinant()\
    \ const { return det_; }\n\n    std::optional<std::vector<F>> solve(std::span<const\
    \ F> rhs) const {\n        const auto n=u_.size();\n        if(rhs.size()!=n)\
    \ throw std::invalid_argument(\"incorrect band RHS length\");\n        if(det_==F{0})\
    \ return std::nullopt;\n        std::vector<F> b(rhs.begin(),rhs.end());\n   \
    \     for(std::size_t i=0;i<n;++i) {\n            const auto& step=steps_[i];\n\
    \            std::swap(b[i],b[step.pivot]);\n            for(std::size_t j=0;j<step.factors.size();++j)\n\
    \                b[i+j+1]=b[i+j+1]-step.factors[j]*b[i];\n        }\n        for(auto\
    \ i=n;i-- >0;) {\n            for(auto t=std::next(u_[i].begin());t!=u_[i].end();++t)\n\
    \                b[i]=b[i]-t->second*b[t->first];\n            b[i]=b[i]*steps_[i].inverse;\n\
    \        }\n        return b;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/BandedLinearSystem.hpp
  requiredBy:
  - tests/daily_banded_and_counting.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/BandedLinearSystem.hpp
layout: document
title: "\u5E2F\u884C\u5217\u306E\u884C\u5217\u5F0F\u3068\u9023\u7ACB\u4E00\u6B21\u65B9\
  \u7A0B\u5F0F"
---

## 問題

上下の帯幅が小さい正方行列 \(A\) と、右辺 \(b\) が与えられる。行列式と、\(Ax=b\) の一意解を求める。

## API

`BandedLinearSystem<F>(rows,lower,upper), determinant(), solve(rhs)`

体の厳密な演算を想定する。
行列の次数 \(n\) は外側ベクトルの長さ。行 \(i\) は列 \([\max(0,i-L),\min(n,i+U+1))\) の値を昇順に並べる。帯の内側の零も省略しない。
`solve(rhs)` は分解を再利用して、正則行列の解を返す。右辺は長さ \(n\)。行・右辺の長さが不正なら `std::invalid_argument`、長さが正しく行列が特異なら右辺に関係なく `std::nullopt`。
空行列の行列式は1で、空の右辺には空の解を返す。下帯幅を \(L\)、上帯幅を \(U\)、\(W=L+U+1\) とする。

## 計算量

\(n>0\) で前処理 \(O(n(L+1)W\log(W+1))\)、領域および右辺ごとの時間 \(O(nW)\)。\(W+1\) は対角行列（\(W=1\)）の処理も含めるため。空行列は定数時間。

## 使用例

~~~cpp
#include "daily/linear-algebra/BandedLinearSystem.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::BandedLinearSystem<F> s({ {0,1}, {1,0} },1,1);
    const std::vector<F> rhs{3,7};
    assert(s.determinant()==F(100) && (*s.solve(rhs))[0]==F(7));
}
~~~
