---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_01.cpp
    title: tests/sequence_operations_multiset_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SameLevelCarryTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLevelCarryTransform.hpp
  bundledCode: "#line 2 \"daily/algorithm/SameLevelCarryTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLevelCarryTransform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace same_level_carry_moves_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace same_level_carry_moves_detail\n\ninline std::optional<std::uint64_t>\
    \ same_level_carry_moves(std::span<const std::uint32_t> p, std::span<const std::uint32_t>\
    \ q, std::uint32_t k) {\n    using namespace same_level_carry_moves_detail;\n\
    \    check(p.size()); check(q.size()); if(k<2) return std::nullopt;\n    U carry=0,moves=0;\n\
    \    for(std::size_t i=0;i<std::max(p.size(),q.size());++i) {\n        U x=carry+(i<p.size()?p[i]:0),y=i<q.size()?q[i]:0;\n\
    \        if(x<y || (x-y)%k) return std::nullopt;\n        carry=(x-y)/k; moves+=carry;\n\
    \    }\n    if(carry) return std::nullopt;\n    return moves;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLevelCarryTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameLevelCarryTransform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace same_level_carry_moves_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace same_level_carry_moves_detail\n\ninline std::optional<std::uint64_t>\
    \ same_level_carry_moves(std::span<const std::uint32_t> p, std::span<const std::uint32_t>\
    \ q, std::uint32_t k) {\n    using namespace same_level_carry_moves_detail;\n\
    \    check(p.size()); check(q.size()); if(k<2) return std::nullopt;\n    U carry=0,moves=0;\n\
    \    for(std::size_t i=0;i<std::max(p.size(),q.size());++i) {\n        U x=carry+(i<p.size()?p[i]:0),y=i<q.size()?q[i]:0;\n\
    \        if(x<y || (x-y)%k) return std::nullopt;\n        carry=(x-y)/k; moves+=carry;\n\
    \    }\n    if(carry) return std::nullopt;\n    return moves;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SameLevelCarryTransform.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SameLevelCarryTransform.hpp
layout: document
title: "K \u500B\u306E\u540C\u5024\u8981\u7D20\u3092\u6B21\u306E\u5024\u3078\u7E70\
  \u308A\u4E0A\u3052\u308B\u591A\u91CD\u96C6\u5408\u5909\u63DB"
---

各レベルの個数 $P_i,Q_i$ と $K\ge2$ に対し、同レベルの品 $K$ 個を 1 段上の品 1 個にできる。 ちょうど目標になる合成回数または不可能を求める。

## API

名前空間は `eez::daily`。`same_level_carry_moves(p,q,k)`。表示範囲外の個数は 0 とみなし、末尾の 0 詰めは不要。$k<2$ は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SameLevelCarryTransform.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(same_level_carry_moves(A{4},A{0,0,1},2)==3);
}
~~~

## 正当性と計算量

レベルを下から確定する。各段の供給は元の品と下からの繰り上がりで、目標未満なら不可能、余った品はすべて $K$ 個ずつ合成する以外にない。余り 0 と最上位外への繰り上がり 0 が必要十分。繰り上がり回数の合計が唯一可能な手数である。

入力段数の最大を $D$ として時間 $O(D)$、追加空間 $O(1)$。
