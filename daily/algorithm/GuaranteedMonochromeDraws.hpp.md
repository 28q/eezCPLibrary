---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedMonochromeDraws.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedMonochromeDraws.hpp
  bundledCode: "#line 2 \"daily/algorithm/GuaranteedMonochromeDraws.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedMonochromeDraws.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace guaranteed_monochrome_groups_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace guaranteed_monochrome_groups_detail\ninline std::optional<std::uint64_t>\n\
    guaranteed_monochrome_groups(std::span<const std::uint32_t> stock, std::uint32_t\
    \ h,\n                             std::uint64_t k) {\n    using namespace guaranteed_monochrome_groups_detail;\n\
    \n    check(stock.size());\n    if (!h)\n        throw std::invalid_argument(\"\
    zero group size\");\n    if (!k)\n        return 0;\n    U total = 0, base = 0,\
    \ full = 0;\n    std::vector<U> last;\n    for (U f : stock) {\n        U q =\
    \ f / h;\n        total += q;\n        base += std::min<U>(f, h - 1);\n      \
    \  if (q) {\n            full += q - 1;\n            last.push_back(f % h + 1);\n\
    \        }\n    }\n    if (total < k)\n        return std::nullopt;\n    U t =\
    \ k - 1, normal = std::min(t, full);\n    base += normal * h;\n    t -= normal;\n\
    \    std::sort(last.rbegin(), last.rend());\n    for (std::size_t i = 0; i < t;\
    \ ++i)\n        base += last[i];\n    return base + 1;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedMonochromeDraws.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedMonochromeDraws.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace guaranteed_monochrome_groups_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace guaranteed_monochrome_groups_detail\ninline std::optional<std::uint64_t>\n\
    guaranteed_monochrome_groups(std::span<const std::uint32_t> stock, std::uint32_t\
    \ h,\n                             std::uint64_t k) {\n    using namespace guaranteed_monochrome_groups_detail;\n\
    \n    check(stock.size());\n    if (!h)\n        throw std::invalid_argument(\"\
    zero group size\");\n    if (!k)\n        return 0;\n    U total = 0, base = 0,\
    \ full = 0;\n    std::vector<U> last;\n    for (U f : stock) {\n        U q =\
    \ f / h;\n        total += q;\n        base += std::min<U>(f, h - 1);\n      \
    \  if (q) {\n            full += q - 1;\n            last.push_back(f % h + 1);\n\
    \        }\n    }\n    if (total < k)\n        return std::nullopt;\n    U t =\
    \ k - 1, normal = std::min(t, full);\n    base += normal * h;\n    t -= normal;\n\
    \    std::sort(last.rbegin(), last.rend());\n    for (std::size_t i = 0; i < t;\
    \ ++i)\n        base += last[i];\n    return base + 1;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GuaranteedMonochromeDraws.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuaranteedMonochromeDraws.hpp
layout: document
title: "\u672A\u77E5\u306E\u9078\u629E\u9806\u3067\u540C\u30E9\u30D9\u30EB H \u500B\
  \u306E\u7D44\u3092 K \u7D44\u4FDD\u8A3C\u3059\u308B\u62BD\u51FA\u6570"
---

色別在庫がある。中を見ずに何個か引き、各色から同色 $H$ 個組をいくつでも作れる。 任意の引き方で合計 $K$ 組を保証する最少取得数を求める。

## API

名前空間は `eez::daily`。`guaranteed_monochrome_groups(stock,h,k)`。$H=0$ は `invalid_argument`。全在庫でも足りなければ `nullopt`。$K=0$ は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/GuaranteedMonochromeDraws.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(guaranteed_monochrome_groups(A{3,4},2,2)==5);
}
~~~

## 正当性と計算量

作れる組が $K-1$ 以下となる最悪の取得数を最大化し、1 を足す。各色からまず $H-1$ 個までを組数 0 で取れる。在庫 $f=qH+r$ ($q>0$) の色でさらに許容する各 1 組は、最初の $q-1$ 回の限界増分が $H$、最後の 1 回が $r+1$。各色で増分は非増加なので、最大のものから合計 $K-1$ 回採るのが最悪。

色数 $D$ として時間 $O(D\log D)$、追加空間 $O(D)$。
