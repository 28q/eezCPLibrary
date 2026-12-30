---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingSpellBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalvingSpellBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/HalvingSpellBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingSpellBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_bounded_spells(std::uint32_t\
    \ hp, std::uint32_t c,\n                                                     \
    \      std::uint32_t d, std::uint32_t halves,\n                              \
    \                             std::uint32_t strikes) {\n\n    std::uint64_t h\
    \ = hp;\n    std::optional<std::uint64_t> ans;\n    for (std::uint64_t t = 0;;\
    \ ++t) {\n        if (!h || (d && (h + d - 1) / d <= strikes)) {\n           \
    \ std::uint64_t moves = t + (h ? (h + d - 1) / d : 0);\n            if (!ans ||\
    \ moves < *ans)\n                ans = moves;\n        }\n        std::uint64_t\
    \ next = h / 2 + c;\n        if (t == halves || next >= h)\n            break;\n\
    \        h = next;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalvingSpellBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingSpellBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_bounded_spells(std::uint32_t\
    \ hp, std::uint32_t c,\n                                                     \
    \      std::uint32_t d, std::uint32_t halves,\n                              \
    \                             std::uint32_t strikes) {\n\n    std::uint64_t h\
    \ = hp;\n    std::optional<std::uint64_t> ans;\n    for (std::uint64_t t = 0;;\
    \ ++t) {\n        if (!h || (d && (h + d - 1) / d <= strikes)) {\n           \
    \ std::uint64_t moves = t + (h ? (h + d - 1) / d : 0);\n            if (!ans ||\
    \ moves < *ans)\n                ans = moves;\n        }\n        std::uint64_t\
    \ next = h / 2 + c;\n        if (t == halves || next >= h)\n            break;\n\
    \        h = next;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HalvingSpellBudget.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HalvingSpellBudget.hpp
layout: document
title: "\u56DE\u6570\u5236\u9650\u4ED8\u304D\u534A\u6E1B\u5909\u63DB\u3068\u5B9A\u91CF\
  \u6E1B\u7B97\u306B\u3088\u308B\u6700\u5C11\u64CD\u4F5C\u6570"
---

HP を $\lfloor h/2\rfloor+c$ に変える術と、$d$ 減らす術にそれぞれ回数上限がある。HP は 0 で停止する。 HP を 0 にできる最少術数、または不可能を求める。

## API

名前空間は `eez::daily`。`minimum_bounded_spells(hp,offset,damage,halves,strikes)`。入力はすべて非負。ダメージ 0 も扱う。 引数はすべて `uint32_t`。

~~~cpp
#include "daily/algorithm/HalvingSpellBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimum_bounded_spells(100,10,10,3,4)==6);
}
~~~

## 正当性と計算量

一定ダメージを半減術より後に移すと最終 HP は増えない。すなわち減算してから半減するより、半減後に全ダメージを与える方が効率的。半減を $t$ 回先行させ、残 HP を打撃の切り上げ回数で倒せるか調べる。半減が HP を減らさなくなれば、それ以降を使う意味はない。

初期 HP $H$ に対して時間 $O(\log H)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
