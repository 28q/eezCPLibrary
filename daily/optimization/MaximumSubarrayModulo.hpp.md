---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cyclic_and_interval_dp.cpp
    title: tests/daily_cyclic_and_interval_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSubarrayModulo.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumSubarrayModulo.hpp
  bundledCode: "#line 2 \"daily/optimization/MaximumSubarrayModulo.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSubarrayModulo.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n\nnamespace eez::daily\
    \ {\n\nstruct MaximumModuloSubarray {\n    std::uint64_t residue;\n    std::size_t\
    \ left,right;\n};\n\ninline std::optional<MaximumModuloSubarray> maximum_subarray_modulo(\n\
    \    std::span<const std::int64_t> a,std::uint64_t modulus) {\n    using U=std::uint64_t;\n\
    \    if(!modulus)throw std::invalid_argument(\"zero subarray modulus\");\n   \
    \ std::map<U,std::size_t> prefix{{0,0}};\n    U p=0;\n    std::optional<MaximumModuloSubarray>\
    \ best;\n    for(std::size_t i=0;i<a.size();++i){\n        const auto value=a[i];\n\
    \        U x=value<0?(U{0}-U(value))%modulus:U(value)%modulus;\n        if(value<0\
    \ && x)x=modulus-x;\n        p=x>=modulus-p?x-(modulus-p):x+p;\n        const\
    \ auto offer=[&](U residue,std::size_t l){\n            MaximumModuloSubarray\
    \ c{residue,l,i+1};\n            if(!best || residue>best->residue ||\n      \
    \          (residue==best->residue && std::tie(c.left,c.right)<std::tie(best->left,best->right)))\n\
    \                best=c;\n        };\n        offer(p,0);\n        const auto\
    \ it=prefix.upper_bound(p);\n        if(it!=prefix.end())offer(modulus-(it->first-p),it->second);\n\
    \        prefix.try_emplace(p,i+1);\n    }\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaximumSubarrayModulo.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/MaximumSubarrayModulo.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n\nnamespace eez::daily\
    \ {\n\nstruct MaximumModuloSubarray {\n    std::uint64_t residue;\n    std::size_t\
    \ left,right;\n};\n\ninline std::optional<MaximumModuloSubarray> maximum_subarray_modulo(\n\
    \    std::span<const std::int64_t> a,std::uint64_t modulus) {\n    using U=std::uint64_t;\n\
    \    if(!modulus)throw std::invalid_argument(\"zero subarray modulus\");\n   \
    \ std::map<U,std::size_t> prefix{{0,0}};\n    U p=0;\n    std::optional<MaximumModuloSubarray>\
    \ best;\n    for(std::size_t i=0;i<a.size();++i){\n        const auto value=a[i];\n\
    \        U x=value<0?(U{0}-U(value))%modulus:U(value)%modulus;\n        if(value<0\
    \ && x)x=modulus-x;\n        p=x>=modulus-p?x-(modulus-p):x+p;\n        const\
    \ auto offer=[&](U residue,std::size_t l){\n            MaximumModuloSubarray\
    \ c{residue,l,i+1};\n            if(!best || residue>best->residue ||\n      \
    \          (residue==best->residue && std::tie(c.left,c.right)<std::tie(best->left,best->right)))\n\
    \                best=c;\n        };\n        offer(p,0);\n        const auto\
    \ it=prefix.upper_bound(p);\n        if(it!=prefix.end())offer(modulus-(it->first-p),it->second);\n\
    \        prefix.try_emplace(p,i+1);\n    }\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/MaximumSubarrayModulo.hpp
  requiredBy:
  - tests/daily_cyclic_and_interval_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/MaximumSubarrayModulo.hpp
layout: document
title: "\u90E8\u5206\u914D\u5217\u548C\u306E\u5270\u4F59\u306E\u6700\u5927\u5024"
---

符号付き整数列と正の法に対して、非空部分配列の和を割った非負剰余の最大値と対応する区間を求める。

## API

- `eez::daily::maximum_subarray_modulo(a,modulus)`：`residue` が $[0,\mathrm{modulus})$ の最大剰余、`left,right` が0始まり半開区間の両端。正の法に対し、空列なら `nullopt`。
- 最大剰余が同じときは $(l,r)$ が辞書順最小の区間。法1の非空入力では剰余0と区間 $[0,1)$ を返す。

## 制約（適用条件）

- 要素は `INT64_MIN` を含む `int64_t` 全域。法は `UINT64_MAX` までの正の `uint64_t` で、法0は空列でも `invalid_argument`。接頭辞和は作らず、剰余だけを安全に更新する。
- 接頭辞剰余の順序付き集合で、現在値を超える最小の既出剰余を探す。列長 $N$ に対し時間 $O(N\log N)$（$N\ge2$、$N\le1$ は定数時間）、空間 $O(N)$。

検索例：部分配列和のmod最大化、負数ありの区間最適化、maximum subarray sum modulo.

## 使用例

~~~cpp
#include "daily/optimization/MaximumSubarrayModulo.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::int64_t a[]{-1, 2, -1};
    const auto best = maximum_subarray_modulo(a, 7);
    assert(best && best->residue == 6 && best->left == 0 && best->right == 1);
}
~~~
