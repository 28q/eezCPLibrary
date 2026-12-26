---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_09.cpp
    title: tests/sequence_transforms/range2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/XorMembershipFlipIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/XorMembershipFlipIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/XorMembershipFlipIndex.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/XorMembershipFlipIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/XorMembershipFlipIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass XorMembershipFlipIndex {\n  std::vector<std::uint32_t> pref_;\n  std::array<std::uint32_t,\
    \ 2> totals_{};\n\npublic:\n  XorMembershipFlipIndex(const std::vector<std::uint32_t>\
    \ &a, const std::vector<bool> &bits) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.size() != bits.size()) {\n      throw std::invalid_argument(\"different lengths\"\
    );\n    }\n    pref_.resize(a.size() + 1);\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n      pref_[i + 1] = pref_[i] ^ a[i];\n      totals_[bits[i]] ^= a[i];\n\
    \    }\n  }\n  void flip(int l, int r) {\n    if (l < 0 || l > r || static_cast<std::size_t>(r)\
    \ >= pref_.size()) {\n      throw std::out_of_range(\"invalid interval\");\n \
    \   }\n    auto v = pref_[l] ^ pref_[r];\n    totals_[0] ^= v;\n    totals_[1]\
    \ ^= v;\n  }\n  std::uint32_t value(bool group) const { return totals_[group];\
    \ }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/XorMembershipFlipIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/XorMembershipFlipIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass XorMembershipFlipIndex {\n  std::vector<std::uint32_t> pref_;\n  std::array<std::uint32_t,\
    \ 2> totals_{};\n\npublic:\n  XorMembershipFlipIndex(const std::vector<std::uint32_t>\
    \ &a, const std::vector<bool> &bits) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.size() != bits.size()) {\n      throw std::invalid_argument(\"different lengths\"\
    );\n    }\n    pref_.resize(a.size() + 1);\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n      pref_[i + 1] = pref_[i] ^ a[i];\n      totals_[bits[i]] ^= a[i];\n\
    \    }\n  }\n  void flip(int l, int r) {\n    if (l < 0 || l > r || static_cast<std::size_t>(r)\
    \ >= pref_.size()) {\n      throw std::out_of_range(\"invalid interval\");\n \
    \   }\n    auto v = pref_[l] ^ pref_[r];\n    totals_[0] ^= v;\n    totals_[1]\
    \ ^= v;\n  }\n  std::uint32_t value(bool group) const { return totals_[group];\
    \ }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/XorMembershipFlipIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/XorMembershipFlipIndex.hpp
layout: document
title: "\u533A\u9593\u53CD\u8EE2\u3059\u308B\u6240\u5C5E\u30DE\u30B9\u30AF\u3054\u3068\
  \u306B\u5404\u7D44\u306EXOR\u3092\u7B54\u3048\u308B"
---

値が固定の列で各点が二組の片方に属する。半開区間内の全点の所属を逆転し、各組の値の XOR を随時答える。

## API

`eez::daily::XorMembershipFlipIndex(a, group); flip(l,r); value(group)`

区間反転と各組の XOR の定数時間問い合わせ。 値は `uint32_t`。所属長の違いは `invalid_argument`、添字範囲違反は `out_of_range`。空の組の XOR は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、更新・問い合わせともに $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/XorMembershipFlipIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    XorMembershipFlipIndex p({1,2,4},{false,false,true}); p.flip(1,3); assert(p.value(false)==5 && p.value(true)==2);
}
~~~

## 成立する理由

反転区間にある値は必ず片方の組から離れ他方に入る。元の所属と関係なく、各組の XOR に区間全体の XOR を掛け合わせれば更新できる。値列は不変なので区間 XOR 自体が接頭 XOR 二回の参照で得られる。

**関連問題：** [CF1872E](https://codeforces.com/problemset/problem/1872/E)
