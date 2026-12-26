---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactFixedSizeMixture.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactFixedSizeMixture.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactFixedSizeMixture.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactFixedSizeMixture.hpp.html\n\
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
    daily/algorithm/ExactFixedSizeMixture.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #line 7 \"daily/algorithm/ExactFixedSizeMixture.hpp\"\n#include <limits>\n#include\
    \ <numeric>\n#include <span>\n#line 11 \"daily/algorithm/ExactFixedSizeMixture.hpp\"\
    \n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ExactMixture{std::uint64_t\
    \ numerator,denominator;std::vector<std::size_t> indices;};\ninline ExactMixture\
    \ best_fixed_size_mixture(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ items,std::size_t k){\n    using I=std::int64_t;constexpr I limit=std::numeric_limits<I>::max()/100;if(!k||k>items.size())throw\
    \ std::invalid_argument(\"mixture count\");\n    I total=0;for(auto [w,p]:items){if(!w||p>100)throw\
    \ std::invalid_argument(\"weight or percent\");if(w>limit-total)throw std::overflow_error(\"\
    mixture total mass\");total+=w;}\n    std::vector<std::size_t> ids(items.size());std::iota(ids.begin(),ids.end(),std::size_t{0});I\
    \ num=0,den=1;\n    for(;;){\n        auto score=[&](auto i,auto j){auto [wi,pi]=items[i];auto\
    \ [wj,pj]=items[j];I dw=I(wi)-wj,dv=I(wi)*pi-I(wj)*pj;\n            int sign=dw==0?(dv>0)-(dv<0):rational_compare(dv,dw,num,den)*(dw>0?1:-1);\n\
    \            return sign==0?i<j:sign>0;};\n        std::sort(ids.begin(),ids.end(),score);I\
    \ a=0,b=0;for(std::size_t h=0;h<k;++h){auto [w,p]=items[ids[h]];a+=I(w)*p;b+=w;}\n\
    \        auto g=std::gcd(a,b);a/=g;b/=g;\n        if(a==num && b==den){ids.resize(k);return\
    \ {std::uint64_t(a),std::uint64_t(b),std::move(ids)};}\n        num=a;den=b;\n\
    \    }\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactFixedSizeMixture.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactFixedSizeMixture.hpp.html\n\
    #include \"../math/RationalCompare.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct ExactMixture{std::uint64_t numerator,denominator;std::vector<std::size_t>\
    \ indices;};\ninline ExactMixture best_fixed_size_mixture(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ items,std::size_t k){\n    using I=std::int64_t;constexpr I limit=std::numeric_limits<I>::max()/100;if(!k||k>items.size())throw\
    \ std::invalid_argument(\"mixture count\");\n    I total=0;for(auto [w,p]:items){if(!w||p>100)throw\
    \ std::invalid_argument(\"weight or percent\");if(w>limit-total)throw std::overflow_error(\"\
    mixture total mass\");total+=w;}\n    std::vector<std::size_t> ids(items.size());std::iota(ids.begin(),ids.end(),std::size_t{0});I\
    \ num=0,den=1;\n    for(;;){\n        auto score=[&](auto i,auto j){auto [wi,pi]=items[i];auto\
    \ [wj,pj]=items[j];I dw=I(wi)-wj,dv=I(wi)*pi-I(wj)*pj;\n            int sign=dw==0?(dv>0)-(dv<0):rational_compare(dv,dw,num,den)*(dw>0?1:-1);\n\
    \            return sign==0?i<j:sign>0;};\n        std::sort(ids.begin(),ids.end(),score);I\
    \ a=0,b=0;for(std::size_t h=0;h<k;++h){auto [w,p]=items[ids[h]];a+=I(w)*p;b+=w;}\n\
    \        auto g=std::gcd(a,b);a/=g;b/=g;\n        if(a==num && b==den){ids.resize(k);return\
    \ {std::uint64_t(a),std::uint64_t(b),std::move(ids)};}\n        num=a;den=b;\n\
    \    }\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  isVerificationFile: false
  path: daily/algorithm/ExactFixedSizeMixture.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactFixedSizeMixture.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u306E\u98DF\u5869\u6C34\u3092\u6DF7\u305C\u3001\u6FC3\
  \u5EA6\u304C\u6700\u5927\u306B\u306A\u308B\u9078\u629E\u3092\u53B3\u5BC6\u306B\u6C42\
  \u3081\u308B"
---

容器ごとに正の重量と 0～100 の整数パーセント濃度がある。ちょうど $K$ 個を選んで全量を混ぜる。 質量加重濃度を最大にする容器と、その百分率を既約分数で返す。

## API

`best_fixed_size_mixture(items,k)` に `(重量,濃度)` を渡す。$1\le K\le N$。重量総和は $\lfloor(2^{63}-1)/100\rfloor$ 以内。結果の `numerator/denominator` は「百分率」の値で、`indices` が証人。

~~~cpp
#include "daily/algorithm/ExactFixedSizeMixture.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,100},{100,40},{1,30} };
    auto p=best_fixed_size_mixture(a,2); assert(p.numerator==65 && p.denominator==1);
}
~~~

## 正当性と計算量

濃度 $r$ を固定すると、より濃い混合が作れるのは $w_i(p_i-r)$ の上位 $K$ 項の和が正のときに限る。その上位集合の実際の濃度を次の $r$ にすれば、改善がある限り厳密に増加する。和が 0 なら現在値が最適。順位比較は既存の符号付き有理数比較に帰着し、近似誤差は入らない。2品の大小は $r$ の一次式の符号であり、各対につき高々1箇所で入れ替わるため、固定の同率処理の下で遭遇する上位集合は有限。

反復回数 $R$ に対し時間 $O(RN\log(N+2)\log(W+2))$、空間 $O(N)$。$W$ は総重量。順位交差点は $O(N^2)$ 個なので $R=O(N^2+1)$。
