---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_spectrum.cpp
    title: tests/daily_sparse_and_spectrum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SymmetricTridiagonalSpectrum {\n    std::vector<long\
    \ double> diag_,off_;\n    long double scale_=0;\n\n    std::size_t count_scaled(long\
    \ double x) const {\n        constexpr auto tiny=4*std::numeric_limits<long double>::min();\n\
    \        std::size_t count=0;\n        long double pivot=1;\n        for(std::size_t\
    \ i=0;i<diag_.size();++i) {\n            auto d=diag_[i]-x;\n            if(i)\
    \ d-=(off_[i-1]/pivot)*off_[i-1];\n            if(std::abs(d)<tiny) d=d>0?tiny:-tiny;\n\
    \            count+=d<0;\n            pivot=d;\n        }\n        return count;\n\
    \    }\n\npublic:\n    SymmetricTridiagonalSpectrum(std::vector<long double> diagonal,std::vector<long\
    \ double> off_diagonal)\n        : diag_(std::move(diagonal)),off_(std::move(off_diagonal))\
    \ {\n        if(off_.size()!=(diag_.empty()?0:diag_.size()-1))\n            throw\
    \ std::invalid_argument(\"tridiagonal spectrum shape mismatch\");\n        for(auto\
    \ v:diag_) {\n            if(!std::isfinite(v)) throw std::invalid_argument(\"\
    nonfinite tridiagonal diagonal\");\n            scale_=std::max(scale_,std::abs(v));\n\
    \        }\n        for(auto v:off_) {\n            if(!std::isfinite(v)) throw\
    \ std::invalid_argument(\"nonfinite tridiagonal off-diagonal\");\n           \
    \ scale_=std::max(scale_,std::abs(v));\n        }\n        if(scale_) {\n    \
    \        for(auto& v:diag_) v/=scale_;\n            for(auto& v:off_) v/=scale_;\n\
    \        }\n    }\n\n    std::size_t size() const { return diag_.size(); }\n\n\
    \    std::size_t count_at_most(long double x) const {\n        if(std::isnan(x))\
    \ throw std::invalid_argument(\"NaN eigenvalue threshold\");\n        if(!scale_)\
    \ return x>=0?size():0;\n        const auto t=x/scale_;\n        if(t<=-4) return\
    \ 0;\n        if(t>=4) return size();\n        return count_scaled(t);\n    }\n\
    \n    long double eigenvalue(std::size_t k,\n        long double tolerance=64*std::numeric_limits<long\
    \ double>::epsilon()) const {\n        if(k>=size()) throw std::out_of_range(\"\
    eigenvalue index\");\n        if(!(tolerance>0 && tolerance<1)) throw std::invalid_argument(\"\
    invalid eigenvalue tolerance\");\n        if(!scale_) return 0;\n        long\
    \ double l=-4,r=4;\n        while(r-l>tolerance) {\n            const auto mid=std::midpoint(l,r);\n\
    \            if(mid==l || mid==r) break;\n            if(count_scaled(mid)>k)\
    \ r=mid;\n            else l=mid;\n        }\n        const auto x=std::midpoint(l,r)*scale_;\n\
    \        if(!std::isfinite(x)) throw std::overflow_error(\"tridiagonal eigenvalue\
    \ overflows\");\n        return x;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass SymmetricTridiagonalSpectrum {\n    std::vector<long\
    \ double> diag_,off_;\n    long double scale_=0;\n\n    std::size_t count_scaled(long\
    \ double x) const {\n        constexpr auto tiny=4*std::numeric_limits<long double>::min();\n\
    \        std::size_t count=0;\n        long double pivot=1;\n        for(std::size_t\
    \ i=0;i<diag_.size();++i) {\n            auto d=diag_[i]-x;\n            if(i)\
    \ d-=(off_[i-1]/pivot)*off_[i-1];\n            if(std::abs(d)<tiny) d=d>0?tiny:-tiny;\n\
    \            count+=d<0;\n            pivot=d;\n        }\n        return count;\n\
    \    }\n\npublic:\n    SymmetricTridiagonalSpectrum(std::vector<long double> diagonal,std::vector<long\
    \ double> off_diagonal)\n        : diag_(std::move(diagonal)),off_(std::move(off_diagonal))\
    \ {\n        if(off_.size()!=(diag_.empty()?0:diag_.size()-1))\n            throw\
    \ std::invalid_argument(\"tridiagonal spectrum shape mismatch\");\n        for(auto\
    \ v:diag_) {\n            if(!std::isfinite(v)) throw std::invalid_argument(\"\
    nonfinite tridiagonal diagonal\");\n            scale_=std::max(scale_,std::abs(v));\n\
    \        }\n        for(auto v:off_) {\n            if(!std::isfinite(v)) throw\
    \ std::invalid_argument(\"nonfinite tridiagonal off-diagonal\");\n           \
    \ scale_=std::max(scale_,std::abs(v));\n        }\n        if(scale_) {\n    \
    \        for(auto& v:diag_) v/=scale_;\n            for(auto& v:off_) v/=scale_;\n\
    \        }\n    }\n\n    std::size_t size() const { return diag_.size(); }\n\n\
    \    std::size_t count_at_most(long double x) const {\n        if(std::isnan(x))\
    \ throw std::invalid_argument(\"NaN eigenvalue threshold\");\n        if(!scale_)\
    \ return x>=0?size():0;\n        const auto t=x/scale_;\n        if(t<=-4) return\
    \ 0;\n        if(t>=4) return size();\n        return count_scaled(t);\n    }\n\
    \n    long double eigenvalue(std::size_t k,\n        long double tolerance=64*std::numeric_limits<long\
    \ double>::epsilon()) const {\n        if(k>=size()) throw std::out_of_range(\"\
    eigenvalue index\");\n        if(!(tolerance>0 && tolerance<1)) throw std::invalid_argument(\"\
    invalid eigenvalue tolerance\");\n        if(!scale_) return 0;\n        long\
    \ double l=-4,r=4;\n        while(r-l>tolerance) {\n            const auto mid=std::midpoint(l,r);\n\
    \            if(mid==l || mid==r) break;\n            if(count_scaled(mid)>k)\
    \ r=mid;\n            else l=mid;\n        }\n        const auto x=std::midpoint(l,r)*scale_;\n\
    \        if(!std::isfinite(x)) throw std::overflow_error(\"tridiagonal eigenvalue\
    \ overflows\");\n        return x;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
  requiredBy:
  - tests/daily_sparse_and_spectrum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
layout: document
title: "\u5B9F\u5BFE\u79F0\u4E09\u91CD\u5BFE\u89D2\u884C\u5217\u306E\u56FA\u6709\u5024"
---

## 問題

実対称三重対角行列が与えられる。値以下の固有値の個数、または昇順で $$k$$ 番目の固有値を求める。

## API

`SymmetricTridiagonalSpectrum(diagonal,off_diagonal), count_at_most(x), eigenvalue(k[,tolerance])`

対角列と、上側か下側のどちらか一方の隣接列を `std::vector<long double>` で渡す。隣接列の長さは $$\max(N-1,0)$$。固有値は重複も数え、番号は0始まり。`size()` は行列の次数。
行列要素は有限で、形状不一致・非有限の要素は `std::invalid_argument`。照会の閾値では NaN のみ拒否し、正負の無限大はそれぞれ全数・0。空行列では個数0、どの固有値添字も範囲外。
固有値照会の $$\varepsilon$$ は最大入力絶対値で正規化した座標での二分停止幅。$$0<\varepsilon<1$$ で、既定は機械イプシロンの64倍。添字の範囲外は `std::out_of_range`、許容値違反は `std::invalid_argument`、再スケールが非有限なら `std::overflow_error`。丸めで固有値の直近では個数がずれ得る。厳密な誤差保証や固有ベクトルは返さない。

## 計算量

構築・領域・個数判定 $$O(N)$$、固有値照会 $$O(N\log(1/\varepsilon+2))$$。

## 使用例

~~~cpp
#include "daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::SymmetricTridiagonalSpectrum a({2,2},{1});
    assert(std::abs(a.eigenvalue(0)-1)<1e-12L && a.count_at_most(2)==1);
}
~~~
