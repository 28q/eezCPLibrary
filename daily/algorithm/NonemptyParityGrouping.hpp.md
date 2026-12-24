---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyParityGrouping.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptyParityGrouping.hpp
  bundledCode: "#line 2 \"daily/algorithm/NonemptyParityGrouping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyParityGrouping.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace prescribed_parity_groups_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace prescribed_parity_groups_detail\n\
    inline bool prescribed_parity_groups(std::span<const std::uint32_t> a, std::uint32_t\
    \ odd_groups,\n                                     std::uint32_t even_groups)\
    \ {\n    using namespace prescribed_parity_groups_detail;\n\n    check(a.size());\n\
    \    if (!odd_groups && !even_groups)\n        return a.empty();\n    U odds =\
    \ 0;\n    for (auto x : a)\n        odds += x % 2;\n    if (odds < odd_groups\
    \ || (odds - odd_groups) % 2)\n        return false;\n    return even_groups <=\
    \ a.size() - odds + (odds - odd_groups) / 2;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptyParityGrouping.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptyParityGrouping.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace prescribed_parity_groups_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace prescribed_parity_groups_detail\n\
    inline bool prescribed_parity_groups(std::span<const std::uint32_t> a, std::uint32_t\
    \ odd_groups,\n                                     std::uint32_t even_groups)\
    \ {\n    using namespace prescribed_parity_groups_detail;\n\n    check(a.size());\n\
    \    if (!odd_groups && !even_groups)\n        return a.empty();\n    U odds =\
    \ 0;\n    for (auto x : a)\n        odds += x % 2;\n    if (odds < odd_groups\
    \ || (odds - odd_groups) % 2)\n        return false;\n    return even_groups <=\
    \ a.size() - odds + (odds - odd_groups) / 2;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonemptyParityGrouping.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonemptyParityGrouping.hpp
layout: document
title: "\u975E\u7A7A\u30B0\u30EB\u30FC\u30D7\u306E\u548C\u306E\u5076\u5947\u3092\u6307\
  \u5B9A\u3057\u3066\u5206\u3051\u308B"
---

整数の多重集合をすべて使い、非空グループを奇数和 $O$ 個、偶数和 $E$ 個に分ける。 可能かを判定する。

## API

名前空間は `eez::daily`。`prescribed_parity_groups(values,odd_groups,even_groups)`。グループ数が 0 のときは入力が空の場合だけ成功。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/NonemptyParityGrouping.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(prescribed_parity_groups(A{1,3,2,4},0,3));
}
~~~

## 正当性と計算量

奇数和グループには奇数を 1 個ずつ置く。残余の奇数は偶数個でなければならず、2 個を対にして偶数和の種にできる。偶数和グループの種は偶数 1 個または奇数 2 個から作るので必要な個数が用意できればよい。余った偶数と奇数対は既存の任意のグループに吸収できる。

要素数 $N$ として時間 $O(N)$、追加空間 $O(1)$。
