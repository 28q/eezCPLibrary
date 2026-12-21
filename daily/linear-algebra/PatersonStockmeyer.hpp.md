---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_paterson_stockmeyer.cpp
    title: tests/daily_paterson_stockmeyer.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/PatersonStockmeyer.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PatersonStockmeyer.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/PatersonStockmeyer.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PatersonStockmeyer.hpp.html\n\
    #line 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned\
    \ k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\");\n   \
    \ if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n#line 4 \"daily/linear-algebra/PatersonStockmeyer.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #line 9 \"daily/linear-algebra/PatersonStockmeyer.hpp\"\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Value is an associative algebra\
    \ element. Multiplication is ordered: left * right.\ntemplate<class Value,class\
    \ Multiply>\nclass PatersonStockmeyer {\n    std::size_t max_terms_,block_;\n\
    \    Multiply multiply_;\n    std::vector<Value> baby_;\n    std::optional<Value>\
    \ giant_;\n\npublic:\n    PatersonStockmeyer(Value base,Value one,std::size_t\
    \ max_terms,Multiply multiply,\n                       std::size_t block=0):\n\
    \        max_terms_(max_terms),block_(block),multiply_(std::move(multiply)) {\n\
    \        if (!max_terms_||block_>max_terms_) throw std::invalid_argument(\"polynomial\
    \ evaluation block\");\n        if (!block_) {\n            block_=integer_kth_root(max_terms_,2);\n\
    \            if (block_*block_<max_terms_) ++block_;\n        }\n        baby_.reserve(block_);\n\
    \        baby_.push_back(std::move(one));\n        if (block_>1) {\n         \
    \   baby_.push_back(base);\n            for (std::size_t i=2;i<block_;++i) baby_.push_back(multiply_(std::as_const(baby_.back()),std::as_const(base)));\n\
    \        }\n        if (max_terms_>block_) {\n            if (block_==1) giant_.emplace(std::move(base));\n\
    \            else giant_.emplace(multiply_(std::as_const(baby_.back()),std::as_const(base)));\n\
    \        }\n    }\n\n    std::size_t block_size() const noexcept { return block_;\
    \ }\n    std::size_t capacity() const noexcept { return max_terms_; }\n\n    //\
    \ add_scaled(acc, coefficient, power) adds coefficient * power to acc.\n    //\
    \ Coefficients are low degree first and act on the LEFT; they need not commute\
    \ with base.\n    template<class Coefficient,class AddScaled>\n    Value evaluate(std::span<const\
    \ Coefficient> polynomial,Value zero,AddScaled&& add_scaled) {\n        if (polynomial.size()>max_terms_)\
    \ throw std::length_error(\"polynomial exceeds plan capacity\");\n        if (polynomial.empty())\
    \ return zero;\n        auto groups=1+(polynomial.size()-1)/block_;\n        const\
    \ auto largest=groups-1;\n        while (groups-->0) {\n            if (groups!=largest)\
    \ zero=multiply_(std::as_const(zero),std::as_const(*giant_));\n            const\
    \ auto offset=groups*block_;\n            const auto count=std::min(polynomial.size()-offset,block_);\n\
    \            for (std::size_t i=0;i<count;++i) add_scaled(zero,polynomial[offset+i],std::as_const(baby_[i]));\n\
    \        }\n        return zero;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PatersonStockmeyer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PatersonStockmeyer.hpp.html\n\
    #include \"../math/IntegerKthRoot.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Value is an associative algebra\
    \ element. Multiplication is ordered: left * right.\ntemplate<class Value,class\
    \ Multiply>\nclass PatersonStockmeyer {\n    std::size_t max_terms_,block_;\n\
    \    Multiply multiply_;\n    std::vector<Value> baby_;\n    std::optional<Value>\
    \ giant_;\n\npublic:\n    PatersonStockmeyer(Value base,Value one,std::size_t\
    \ max_terms,Multiply multiply,\n                       std::size_t block=0):\n\
    \        max_terms_(max_terms),block_(block),multiply_(std::move(multiply)) {\n\
    \        if (!max_terms_||block_>max_terms_) throw std::invalid_argument(\"polynomial\
    \ evaluation block\");\n        if (!block_) {\n            block_=integer_kth_root(max_terms_,2);\n\
    \            if (block_*block_<max_terms_) ++block_;\n        }\n        baby_.reserve(block_);\n\
    \        baby_.push_back(std::move(one));\n        if (block_>1) {\n         \
    \   baby_.push_back(base);\n            for (std::size_t i=2;i<block_;++i) baby_.push_back(multiply_(std::as_const(baby_.back()),std::as_const(base)));\n\
    \        }\n        if (max_terms_>block_) {\n            if (block_==1) giant_.emplace(std::move(base));\n\
    \            else giant_.emplace(multiply_(std::as_const(baby_.back()),std::as_const(base)));\n\
    \        }\n    }\n\n    std::size_t block_size() const noexcept { return block_;\
    \ }\n    std::size_t capacity() const noexcept { return max_terms_; }\n\n    //\
    \ add_scaled(acc, coefficient, power) adds coefficient * power to acc.\n    //\
    \ Coefficients are low degree first and act on the LEFT; they need not commute\
    \ with base.\n    template<class Coefficient,class AddScaled>\n    Value evaluate(std::span<const\
    \ Coefficient> polynomial,Value zero,AddScaled&& add_scaled) {\n        if (polynomial.size()>max_terms_)\
    \ throw std::length_error(\"polynomial exceeds plan capacity\");\n        if (polynomial.empty())\
    \ return zero;\n        auto groups=1+(polynomial.size()-1)/block_;\n        const\
    \ auto largest=groups-1;\n        while (groups-->0) {\n            if (groups!=largest)\
    \ zero=multiply_(std::as_const(zero),std::as_const(*giant_));\n            const\
    \ auto offset=groups*block_;\n            const auto count=std::min(polynomial.size()-offset,block_);\n\
    \            for (std::size_t i=0;i<count;++i) add_scaled(zero,polynomial[offset+i],std::as_const(baby_[i]));\n\
    \        }\n        return zero;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/IntegerKthRoot.hpp
  isVerificationFile: false
  path: daily/linear-algebra/PatersonStockmeyer.hpp
  requiredBy:
  - tests/daily_paterson_stockmeyer.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/PatersonStockmeyer.hpp
layout: document
title: "Paterson\u2013Stockmeyer \u6CD5\u306B\u3088\u308B\u591A\u9805\u5F0F\u8A55\u4FA1"
---

## 問題

行列など、積を一回求めるコストが高い代数の元 \\(X\\) に対して、
多項式 \\(\sum_i a_iX^i\\) を評価する。同じ \\(X\\) に対する複数の多項式で前計算を共用する。

## API

- `PatersonStockmeyer(base, one, max_terms, multiply, block=0)`:
  代数の元 X、乗法単位元、係数列長の上限、順序を保つ積を渡す。
  block=0 なら上限の平方根を切り上げた値を用いる。
  上限がゼロ、またはブロック幅が上限を超える場合は std::invalid_argument。
- `evaluate<Coef>(coefficients,zero,add_scaled)`:
  低次数から順に並べた係数列と加法単位元を受け取る。
  add_scaled(acc,c,power) は acc に左からの積 c*power を加える。
  係数が空なら zero、上限を超えれば std::length_error。
- block_size() と capacity() は選んだブロック幅と係数数上限。

積の結合律・加法への分配律、および左からの作用について
\\((aX^i)X^j=aX^{i+j}\\) を仮定する。係数と X の可換性は不要。
係数との積も高価な場合、その分の積が削減されるわけではない。

## 計算量

ブロック幅 \\(B\\) で、前計算は高々 \\(B\\) 回の代数内の積、保存は \\(O(B)\\) 個の代数の元。
係数数 \\(N>0\\) の照会一回で、代数内の積は正確に \\(\lfloor(N-1)/B\rfloor\\) 回、
add_scaled は \\(N\\) 回。評価の追加領域は定数個の代数の元。

\\(1,X,\dots,X^{B-1}\\) を前計算し、ブロック内は安い係数との積で評価する。
ブロック同士は \\(X^B\\) を右から掛ける Horner 法でまとめる。

## 使用例

~~~cpp
#include "daily/linear-algebra/PatersonStockmeyer.hpp"
#include <cassert>
int main() {
    const std::vector<long long> p{1,2,3};
    eez::daily::PatersonStockmeyer plan(4LL,1LL,3,[](auto x,auto y){return x*y;});
    const auto value=plan.evaluate<long long>(p,0,[](auto& v,auto c,auto x){v+=c*x;});
    assert(value==57);
}
~~~
