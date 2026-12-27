---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EditableEndpointQuorum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableEndpointQuorum.hpp
  bundledCode: "#line 2 \"daily/algorithm/EditableEndpointQuorum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableEndpointQuorum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <vector>\n\nnamespace eez::daily {\nstruct EditableQuorumPlan\
    \ {\n    std::uint64_t cost;\n    std::int32_t left, right;\n};\ninline std::optional<EditableQuorumPlan>\n\
    editable_endpoint_quorum(std::int32_t l, std::int32_t r, std::vector<std::int32_t>\
    \ a, std::size_t m) {\n    if (m > a.size())\n        return std::nullopt;\n \
    \   if (!m)\n        return EditableQuorumPlan{0, l, r};\n    std::sort(a.begin(),\
    \ a.end());\n    EditableQuorumPlan best{std::numeric_limits<std::uint64_t>::max(),\
    \ l, r};\n    for (std::size_t i = 0; i <= a.size() - m; ++i) {\n        auto\
    \ x = std::min(l, a[i]), y = std::max(r, a[i + m - 1]);\n        auto cost = static_cast<std::uint64_t>(std::int64_t(l)\
    \ - x + std::int64_t(y) - r);\n        if (cost < best.cost)\n            best\
    \ = {cost, x, y};\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableEndpointQuorum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableEndpointQuorum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <vector>\n\nnamespace eez::daily {\nstruct EditableQuorumPlan\
    \ {\n    std::uint64_t cost;\n    std::int32_t left, right;\n};\ninline std::optional<EditableQuorumPlan>\n\
    editable_endpoint_quorum(std::int32_t l, std::int32_t r, std::vector<std::int32_t>\
    \ a, std::size_t m) {\n    if (m > a.size())\n        return std::nullopt;\n \
    \   if (!m)\n        return EditableQuorumPlan{0, l, r};\n    std::sort(a.begin(),\
    \ a.end());\n    EditableQuorumPlan best{std::numeric_limits<std::uint64_t>::max(),\
    \ l, r};\n    for (std::size_t i = 0; i <= a.size() - m; ++i) {\n        auto\
    \ x = std::min(l, a[i]), y = std::max(r, a[i + m - 1]);\n        auto cost = static_cast<std::uint64_t>(std::int64_t(l)\
    \ - x + std::int64_t(y) - r);\n        if (cost < best.cost)\n            best\
    \ = {cost, x, y};\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EditableEndpointQuorum.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EditableEndpointQuorum.hpp
layout: document
title: "\u81EA\u7531\u306B\u52D5\u304B\u305B\u308B\u5DE6\u53F3\u7AEF\u306E\u9593\u306B\
  \u6307\u5B9A\u4EBA\u6570\u3092\u53CE\u3081\u308B\u6700\u5C11\u5358\u4F4D\u5909\u66F4\
  \u8CBB\u3092\u6C42\u3081\u308B"
---

二つの初期端点 $L,R$ と、参加者ごとの整数位置がある。どの参加者・端点も一回で左右に1動かせる。少なくとも $M$ 人の位置を最終の閉区間内に収めたい。 最少変更費と、参加者を動かさずにそれを達成する実現端点を返す。

## API

`editable_endpoint_quorum(left,right,positions,m)`。端点・位置は符号付き32ビット。$M>N$ は解なし。$M=0$ では区間を作る必要がなく、端点が逆でも変更費0。

~~~cpp
#include "daily/algorithm/EditableEndpointQuorum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=editable_endpoint_quorum(8,3,{4,5,7,25},2); assert(z && z->cost==6);
}
~~~

## 正当性と計算量

ある参加者を外から最終区間へ動かすかわりに端点を広げて元位置を含めても費用は増えない。選んだ元位置の最小・最大を $l,h$ とすると最適端点は $\min(L,l)$ と $\max(R,h)$。$M$ 人が入る区間は位置順の連続する $M$ 人を含むので、そのすべての窓を試せばよい。

時間 $O(N\log N)$、空間 $O(N)$。
