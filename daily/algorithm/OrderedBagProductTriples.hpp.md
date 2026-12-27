---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBagProductTriples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBagProductTriples.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedBagProductTriples.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBagProductTriples.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t ordered_bag_product_triples(std::span<const\
    \ std::uint32_t> a,std::uint32_t dense_limit=2000000){\n    using U=std::uint64_t;if(a.empty())return\
    \ 0;if(a.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    item count\");\n    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"dense value limit\");\n    std::vector<std::uint32_t> f(std::size_t(mx)+1);for(auto\
    \ x:a){if(x==0)throw std::invalid_argument(\"positive values\");++f[x];}\n   \
    \ U out=0;for(U u=1;u<=mx;++u)if(f[u])for(U v=1;v<=mx/u;++v){U prod=U(f[u])*f[v],z=f[u*v];if(z&&prod>(std::numeric_limits<U>::max()-out)/z)throw\
    \ std::overflow_error(\"triple count\");\n        out+=prod*z;}\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBagProductTriples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBagProductTriples.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t ordered_bag_product_triples(std::span<const\
    \ std::uint32_t> a,std::uint32_t dense_limit=2000000){\n    using U=std::uint64_t;if(a.empty())return\
    \ 0;if(a.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    item count\");\n    auto mx=*std::max_element(a.begin(),a.end());if(mx>dense_limit||U(mx)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"dense value limit\");\n    std::vector<std::uint32_t> f(std::size_t(mx)+1);for(auto\
    \ x:a){if(x==0)throw std::invalid_argument(\"positive values\");++f[x];}\n   \
    \ U out=0;for(U u=1;u<=mx;++u)if(f[u])for(U v=1;v<=mx/u;++v){U prod=U(f[u])*f[v],z=f[u*v];if(z&&prod>(std::numeric_limits<U>::max()-out)/z)throw\
    \ std::overflow_error(\"triple count\");\n        out+=prod*z;}\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedBagProductTriples.hpp
  requiredBy:
  - tests/multiset_expansion_09_samples.cpp
  - tests/multiset_expansion_09.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedBagProductTriples.hpp
layout: document
title: "\u4E8C\u3064\u306E\u54C1\u306E\u5024\u306E\u7A4D\u304C\u7B2C\u4E09\u306E\u54C1\
  \u306E\u5024\u306B\u7B49\u3057\u3044\u4E09\u3064\u7D44\u3092\u6570\u3048\u308B"
---

小さな正整数の袋があり、三つの添字を順序付きで選ぶ。同じ添字を何度使ってもよい。 積 $a_i a_j=a_k$ を満たす三つ組数を求める。

## API

`ordered_bag_product_triples(a,dense_limit=2000000)`。最大値が上限を超すと `length_error`。0は不正、空は0。数が64ビットを超すと `overflow_error`。

~~~cpp
#include "daily/algorithm/OrderedBagProductTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,2,4}; assert(ordered_bag_product_triples(a)==15);
}
~~~

## 正当性と計算量

値の出現回数を $f(x)$ とする。正の $u,v$ について添字の選び方は独立だから、寄与は $f(u)f(v)f(uv)$。積が最大値以下の組だけを掛け算で列挙し、因子の順序を保って足す。

最大値 $V$ に対し時間 $O(N+V\log(V+2))$、空間 $O(V)$。
