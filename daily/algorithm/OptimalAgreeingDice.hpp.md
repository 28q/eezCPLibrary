---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalAgreeingDice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalAgreeingDice.hpp
  bundledCode: "#line 2 \"daily/algorithm/OptimalAgreeingDice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalAgreeingDice.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 4 \"\
    daily/algorithm/OptimalAgreeingDice.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #line 7 \"daily/algorithm/OptimalAgreeingDice.hpp\"\n#include <limits>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#line 12 \"daily/algorithm/OptimalAgreeingDice.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\nstruct AgreeingDice{std::size_t\
    \ i,j;std::uint64_t numerator,denominator;};\ninline std::optional<AgreeingDice>\
    \ best_agreeing_dice(const std::vector<std::vector<std::int32_t>>& dice){\n  \
    \  using U=std::uint64_t;std::vector<std::map<std::int32_t,std::uint32_t>> freq(dice.size());\n\
    \    for(std::size_t i=0;i<dice.size();++i){if(dice[i].empty() || dice[i].size()>std::size_t(std::numeric_limits<std::int32_t>::max()))throw\
    \ std::invalid_argument(\"die face count\");for(auto x:dice[i])++freq[i][x];}\n\
    \    std::optional<AgreeingDice> best;\n    for(std::size_t i=0;i<dice.size();++i)for(std::size_t\
    \ j=i+1;j<dice.size();++j){\n        auto x=i,y=j;if(freq[x].size()>freq[y].size())std::swap(x,y);U\
    \ ways=0;\n        for(auto [label,n]:freq[x]){auto p=freq[y].find(label);if(p!=freq[y].end())ways+=U(n)*p->second;}\n\
    \        U total=U(dice[i].size())*dice[j].size();\n        if(!best || rational_compare(std::int64_t(ways),std::int64_t(total),std::int64_t(best->numerator),std::int64_t(best->denominator))>0){auto\
    \ g=std::gcd(ways,total);best=AgreeingDice{i,j,ways/g,total/g};}\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalAgreeingDice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalAgreeingDice.hpp.html\n\
    #include \"../math/RationalCompare.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AgreeingDice{std::size_t i,j;std::uint64_t numerator,denominator;};\n\
    inline std::optional<AgreeingDice> best_agreeing_dice(const std::vector<std::vector<std::int32_t>>&\
    \ dice){\n    using U=std::uint64_t;std::vector<std::map<std::int32_t,std::uint32_t>>\
    \ freq(dice.size());\n    for(std::size_t i=0;i<dice.size();++i){if(dice[i].empty()\
    \ || dice[i].size()>std::size_t(std::numeric_limits<std::int32_t>::max()))throw\
    \ std::invalid_argument(\"die face count\");for(auto x:dice[i])++freq[i][x];}\n\
    \    std::optional<AgreeingDice> best;\n    for(std::size_t i=0;i<dice.size();++i)for(std::size_t\
    \ j=i+1;j<dice.size();++j){\n        auto x=i,y=j;if(freq[x].size()>freq[y].size())std::swap(x,y);U\
    \ ways=0;\n        for(auto [label,n]:freq[x]){auto p=freq[y].find(label);if(p!=freq[y].end())ways+=U(n)*p->second;}\n\
    \        U total=U(dice[i].size())*dice[j].size();\n        if(!best || rational_compare(std::int64_t(ways),std::int64_t(total),std::int64_t(best->numerator),std::int64_t(best->denominator))>0){auto\
    \ g=std::gcd(ways,total);best=AgreeingDice{i,j,ways/g,total/g};}\n    }\n    return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/OptimalAgreeingDice.hpp
  requiredBy:
  - tests/multiset_expansion_06_samples.cpp
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OptimalAgreeingDice.hpp
layout: document
title: "\u4E8C\u3064\u306E\u30B5\u30A4\u30B3\u30ED\u3067\u540C\u3058\u76EE\u304C\u51FA\
  \u308B\u78BA\u7387\u3092\u6700\u5927\u306B\u3059\u308B"
---

各サイコロの全ての等確率な面にラベルがある。同じラベルが複数の面に現れてよい。二つの異なるサイコロを独立に一度ずつ振る。 一致確率が最大の二個と、その確率を既約分数で求める。

## API

`best_agreeing_dice(dice)` の `i,j` が元添字、`numerator,denominator` が確率。同率は添字対の辞書順最小。2個未満は `nullopt`。各サイコロに1～$2^{31}-1$ 面。ラベルは符号付き32ビット。

~~~cpp
#include "daily/algorithm/OptimalAgreeingDice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,1,2},{1,2},{3} }; auto p=best_agreeing_dice(a);
    assert(p && p->i==0 && p->j==1 && p->numerator==1 && p->denominator==2);
}
~~~

## 正当性と計算量

二つの袋で値 $x$ の頻度が $f_x,g_x$ なら一致する面の組は $\sum_x f_xg_x$。面数の積で割れば確率となる。この分数自体は64ビット内だが異なる袋対同士の交差積は超えうるので、既存の `rational_compare` で商と余りを比較し同じ商なら逆数で比較方向を反転する。これで浮動小数や大きな整数に頼らず同率も区別できる。

総面数 $F$、サイコロ数 $N$、最大異種ラベル数 $D$ として時間 $O((F+N^2D)\log(D+2)+N^2\log(F+2))$、空間 $O(F)$。
