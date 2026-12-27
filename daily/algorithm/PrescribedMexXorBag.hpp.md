---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMexXorBag.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMexXorBag.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrescribedMexXorBag.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMexXorBag.hpp.html\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrescribedMexXorBag\
    \ {\n    std::uint32_t prefix_size;\n    std::vector<std::uint64_t> extra;\n \
    \   std::uint64_t size() const { return std::uint64_t(prefix_size) + extra.size();\
    \ }\n};\ninline PrescribedMexXorBag prescribed_mex_xor_bag(std::uint32_t a, std::uint32_t\
    \ b) {\n    std::uint32_t p = 0;\n    if (a) {\n        auto v = a - 1;\n    \
    \    switch (v % 4) {\n        case 0:\n            p = v;\n            break;\n\
    \        case 1:\n            p = 1;\n            break;\n        case 2:\n  \
    \          p = v + 1;\n            break;\n        default:\n            break;\n\
    \        }\n    }\n    auto d = p ^ b;\n    if (!d)\n        return {a, {}};\n\
    \    if (d != a)\n        return {a, {d}};\n    std::uint64_t tag = std::uint64_t{1}\
    \ << 32;\n    return {a, {tag, tag ^ d}};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMexXorBag.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMexXorBag.hpp.html\n\
    #include <cstdint>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrescribedMexXorBag\
    \ {\n    std::uint32_t prefix_size;\n    std::vector<std::uint64_t> extra;\n \
    \   std::uint64_t size() const { return std::uint64_t(prefix_size) + extra.size();\
    \ }\n};\ninline PrescribedMexXorBag prescribed_mex_xor_bag(std::uint32_t a, std::uint32_t\
    \ b) {\n    std::uint32_t p = 0;\n    if (a) {\n        auto v = a - 1;\n    \
    \    switch (v % 4) {\n        case 0:\n            p = v;\n            break;\n\
    \        case 1:\n            p = 1;\n            break;\n        case 2:\n  \
    \          p = v + 1;\n            break;\n        default:\n            break;\n\
    \        }\n    }\n    auto d = p ^ b;\n    if (!d)\n        return {a, {}};\n\
    \    if (d != a)\n        return {a, {d}};\n    std::uint64_t tag = std::uint64_t{1}\
    \ << 32;\n    return {a, {tag, tag ^ d}};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrescribedMexXorBag.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrescribedMexXorBag.hpp
layout: document
title: "MEX\u3068\u5168\u8981\u7D20\u306EXOR\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\
  \u6700\u77ED\u306E\u975E\u8CA0\u6574\u6570\u888B\u3092\u69CB\u6210\u3059\u308B"
---

二つの非負整数 $A,B$ に対し、最小未出現値が $A$、全体の排他的論理和が $B$ になる多重集合を選ぶ。 最小件数の解を、必須の連続範囲と高々二つの追加値で表して返す。

## API

`prescribed_mex_xor_bag(a,b)`。32ビット非負。返却の `prefix_size` は0以上その値未満を各一回、`extra` は追加値。

~~~cpp
#include "daily/algorithm/PrescribedMexXorBag.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=prescribed_mex_xor_bag(1,1); assert(z.size()==3 && (z.extra[0]^z.extra[1])==1);
}
~~~

## 正当性と計算量

MEX条件により $0,\ldots,A-1$ は必須。これらのXORを閉形式で求め、残る差が0なら完成、禁止値 $A$ と異なればその値を一つ足す。一致すると一追加では不可能だが、入力より大きい新たなビットを立てた二値に分けて達成できる。

時間・空間ともに $O(1)$。
