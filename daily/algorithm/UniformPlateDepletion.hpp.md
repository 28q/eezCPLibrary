---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_04_samples.cpp
    title: tests/multiset_expansion_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPlateDepletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformPlateDepletion.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformPlateDepletion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPlateDepletion.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline long double expected_plate_draws(std::span<const std::uint8_t> plates,std::size_t\
    \ max_nonempty=350){\n    std::array<std::size_t,4> count{};for(auto x:plates){if(x>3)throw\
    \ std::invalid_argument(\"at most three per plate\");++count[x];}\n    const auto\
    \ m=plates.size()-count[0];if(!m)return 0;\n    if(m>max_nonempty || m>=std::vector<long\
    \ double>().max_size() || m+1>std::vector<long double>().max_size()/(m+1))throw\
    \ std::length_error(\"plate states\");\n    const auto stride=m+1;std::vector<long\
    \ double> prev(stride*stride),cur(prev);\n    for(std::size_t c=0;c<=count[3];++c){\n\
    \        for(std::size_t b=0;b<=m-c;++b)for(std::size_t a=0;a<=m-b-c;++a){\n \
    \           const auto t=b*stride+a;auto num=static_cast<long double>(plates.size());\n\
    \            if(a)num+=a*cur[t-1];\n            if(b)num+=b*cur[t-stride+1];\n\
    \            if(c)num+=c*prev[t+stride];\n            cur[t]=a+b+c?num/(a+b+c):0;\n\
    \        }\n        prev.swap(cur);\n    }\n    return prev[count[2]*stride+count[1]];\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformPlateDepletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPlateDepletion.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline long double expected_plate_draws(std::span<const std::uint8_t> plates,std::size_t\
    \ max_nonempty=350){\n    std::array<std::size_t,4> count{};for(auto x:plates){if(x>3)throw\
    \ std::invalid_argument(\"at most three per plate\");++count[x];}\n    const auto\
    \ m=plates.size()-count[0];if(!m)return 0;\n    if(m>max_nonempty || m>=std::vector<long\
    \ double>().max_size() || m+1>std::vector<long double>().max_size()/(m+1))throw\
    \ std::length_error(\"plate states\");\n    const auto stride=m+1;std::vector<long\
    \ double> prev(stride*stride),cur(prev);\n    for(std::size_t c=0;c<=count[3];++c){\n\
    \        for(std::size_t b=0;b<=m-c;++b)for(std::size_t a=0;a<=m-b-c;++a){\n \
    \           const auto t=b*stride+a;auto num=static_cast<long double>(plates.size());\n\
    \            if(a)num+=a*cur[t-1];\n            if(b)num+=b*cur[t-stride+1];\n\
    \            if(c)num+=c*prev[t+stride];\n            cur[t]=a+b+c?num/(a+b+c):0;\n\
    \        }\n        prev.swap(cur);\n    }\n    return prev[count[2]*stride+count[1]];\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformPlateDepletion.hpp
  requiredBy:
  - tests/multiset_expansion_04_samples.cpp
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformPlateDepletion.hpp
layout: document
title: "\u7A7A\u76BF\u3082\u542B\u3081\u305F\u4E00\u69D8\u62BD\u9078\u3067\u5168\u76BF\
  \u3092\u7A7A\u306B\u3059\u308B\u671F\u5F85\u56DE\u6570\u3092\u6C42\u3081\u308B"
---

各皿に 0～3 個の寿司がある。毎回、空皿を含め全皿から一様に選び、中身があれば 1 個食べる。 全て空になるまでに選ぶ回数の期待値を求める。

## API

`expected_plate_draws(plates,max_nonempty=350)` は `long double` の近似値。全皿が空のとき 0。初期非空数の上限超過は `length_error`、4 個以上は不正。

~~~cpp
#include "daily/algorithm/UniformPlateDepletion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint8_t> a{1,1,1}; auto e=expected_plate_draws(a); assert(e>5.499999L && e<5.500001L);
}
~~~

## 正当性と計算量

1～3 個載った皿の枚数を $(a,b,c)$ とすれば、その中のどの皿も交換可能。空皿を選ぶ自己ループの項を左辺に移すと $(a+b+c)E=N+aE(a-1,b,c)+bE(a+1,b-1,c)+cE(a,b+1,c-1)$。$c,b,a$ の順に昇順で埋められ、$c$ の層は二枚で足りる。

全皿数 $N$・初期非空数 $M$ に対し時間 $O(N+M^3)$、空間 $O(M^2)$。
