---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06_samples.cpp
    title: tests/multiset_expansion_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/JointStockTwoRecipes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointStockTwoRecipes.hpp
  bundledCode: "#line 2 \"daily/algorithm/JointStockTwoRecipes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/JointStockTwoRecipes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint32_t,std::uint32_t>>\
    \ two_recipe_stock(std::span<const std::uint32_t> stock,std::span<const std::uint32_t>\
    \ a,std::span<const std::uint32_t> b){\n    using U=std::uint64_t;constexpr U\
    \ inf=std::numeric_limits<U>::max();\n    if(a.size()!=stock.size() || b.size()!=stock.size())throw\
    \ std::invalid_argument(\"recipe shape\");\n    auto limit=[&](auto v){U c=inf;for(std::size_t\
    \ i=0;i<v.size();++i)if(v[i])c=std::min<U>(c,stock[i]/v[i]);return c;};\n    auto\
    \ ca=limit(a),cb=limit(b);if(ca==inf || cb==inf)return std::nullopt;\n    bool\
    \ swap=cb<ca;if(swap){std::swap(a,b);std::swap(ca,cb);}\n    U bestx=0,besty=cb;\n\
    \    for(U x=1;x<=ca;++x){U y=cb;for(std::size_t i=0;i<b.size();++i)if(b[i])y=std::min<U>(y,(stock[i]-x*a[i])/b[i]);if(x+y>bestx+besty){bestx=x;besty=y;}}\n\
    \    if(swap)std::swap(bestx,besty);\n    return std::pair{std::uint32_t(bestx),std::uint32_t(besty)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointStockTwoRecipes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/JointStockTwoRecipes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint32_t,std::uint32_t>>\
    \ two_recipe_stock(std::span<const std::uint32_t> stock,std::span<const std::uint32_t>\
    \ a,std::span<const std::uint32_t> b){\n    using U=std::uint64_t;constexpr U\
    \ inf=std::numeric_limits<U>::max();\n    if(a.size()!=stock.size() || b.size()!=stock.size())throw\
    \ std::invalid_argument(\"recipe shape\");\n    auto limit=[&](auto v){U c=inf;for(std::size_t\
    \ i=0;i<v.size();++i)if(v[i])c=std::min<U>(c,stock[i]/v[i]);return c;};\n    auto\
    \ ca=limit(a),cb=limit(b);if(ca==inf || cb==inf)return std::nullopt;\n    bool\
    \ swap=cb<ca;if(swap){std::swap(a,b);std::swap(ca,cb);}\n    U bestx=0,besty=cb;\n\
    \    for(U x=1;x<=ca;++x){U y=cb;for(std::size_t i=0;i<b.size();++i)if(b[i])y=std::min<U>(y,(stock[i]-x*a[i])/b[i]);if(x+y>bestx+besty){bestx=x;besty=y;}}\n\
    \    if(swap)std::swap(bestx,besty);\n    return std::pair{std::uint32_t(bestx),std::uint32_t(besty)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/JointStockTwoRecipes.hpp
  requiredBy:
  - tests/multiset_expansion_06_samples.cpp
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/JointStockTwoRecipes.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u975E\u8CA0\u30D9\u30AF\u30C8\u30EB\u306E\u6700\u5927\
  \u500B\u6570\uFF08\u6210\u5206\u3054\u3068\u306E\u7DCF\u548C\u4E0A\u9650\uFF09"
---

各成分の上限ベクトルと、二種類の非負消費ベクトルが与えられる。各種類の選択数は非負整数。 選択した二種類のベクトル数を返す。

## API

`two_recipe_stock(stock,a,b)` の結果は `optional<(Aの皿数,Bの皿数)>`。材料不要の料理があれば上限がないので `nullopt`。全配列は同じ長さ、値は非負32ビット。各料理単独の可能数の小さい方が現実的な範囲の入力向け。

~~~cpp
#include "daily/algorithm/JointStockTwoRecipes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> s{9,9},a{4,1},b{1,4}; auto p=two_recipe_stock(s,a,b); assert(p && p->first+p->second==3);
}
~~~

## 正当性と計算量

単独で作れる皿数が少ない側を全列挙する。一方の皿数を固定すると残りの材料量は一意で、もう一方は各必要材料で在庫を割った整数商の最小まで作れる。各場合の最大が全体の最大。

材料数 $D$、単独可能皿数の小さい方を $C$ として時間 $O(D(C+1))$、追加空間 $O(1)$。
