---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_14.cpp
    title: tests/sequence_transforms/range2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParityFairIntervalErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityFairIntervalErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParityFairIntervalErasure.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityFairIntervalErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityFairIntervalErasure.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct FairIntervalErasure\
    \ {\n  std::int64_t count;\n  int single_count;\n  std::optional<std::pair<int,\
    \ int>> shortest;\n};\ninline FairIntervalErasure parity_fair_interval_erasure(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  std::vector<L> pre(n + 1);\n  for\
    \ (int i = 0; i < n; ++i) {\n    pre[i + 1] = pre[i] + (i % 2 ? -L(a[i]) : L(a[i]));\n\
    \  }\n  std::array<std::map<L, std::pair<int, int>>, 2> seen;\n  seen[0][0] =\
    \ {1, 0};\n  FairIntervalErasure out{0, 0, std::nullopt};\n  for (int r = 1; r\
    \ <= n; ++r) {\n    L s = pre[n] - pre[r];\n    for (int p = 0; p < 2; ++p) {\n\
    \      L need = p == (r & 1) ? -s : s;\n      auto it = seen[p].find(need);\n\
    \      if (it == seen[p].end()) {\n        continue;\n      }\n      auto [cnt,\
    \ l] = it->second;\n      out.count += cnt;\n      if (l + 1 == r) {\n       \
    \ ++out.single_count;\n      }\n      if (!out.shortest || r - l < out.shortest->second\
    \ - out.shortest->first) {\n        out.shortest = std::pair(l, r);\n      }\n\
    \    }\n    auto &v = seen[r & 1][pre[r]];\n    ++v.first;\n    v.second = r;\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityFairIntervalErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParityFairIntervalErasure.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct FairIntervalErasure\
    \ {\n  std::int64_t count;\n  int single_count;\n  std::optional<std::pair<int,\
    \ int>> shortest;\n};\ninline FairIntervalErasure parity_fair_interval_erasure(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  std::vector<L> pre(n + 1);\n  for\
    \ (int i = 0; i < n; ++i) {\n    pre[i + 1] = pre[i] + (i % 2 ? -L(a[i]) : L(a[i]));\n\
    \  }\n  std::array<std::map<L, std::pair<int, int>>, 2> seen;\n  seen[0][0] =\
    \ {1, 0};\n  FairIntervalErasure out{0, 0, std::nullopt};\n  for (int r = 1; r\
    \ <= n; ++r) {\n    L s = pre[n] - pre[r];\n    for (int p = 0; p < 2; ++p) {\n\
    \      L need = p == (r & 1) ? -s : s;\n      auto it = seen[p].find(need);\n\
    \      if (it == seen[p].end()) {\n        continue;\n      }\n      auto [cnt,\
    \ l] = it->second;\n      out.count += cnt;\n      if (l + 1 == r) {\n       \
    \ ++out.single_count;\n      }\n      if (!out.shortest || r - l < out.shortest->second\
    \ - out.shortest->first) {\n        out.shortest = std::pair(l, r);\n      }\n\
    \    }\n    auto &v = seen[r & 1][pre[r]];\n    ++v.first;\n    v.second = r;\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParityFairIntervalErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParityFairIntervalErasure.hpp
layout: document
title: "\u533A\u9593\u3092\u6D88\u3057\u305F\u5F8C\u306E\u5076\u6570\u4F4D\u7F6E\u548C\
  \u3068\u5947\u6570\u4F4D\u7F6E\u548C\u304C\u7B49\u3057\u304F\u306A\u308B\u524A\u308A\
  \u65B9"
---

符号付き整数列から非空の連続区間を一つ削り、残りを詰め直す。偶数位置と奇数位置の和が等しくなる削除区間を数える。

## API

`eez::daily::parity_fair_interval_erasure(a)`

全削除区間の個数、一要素削除に限った個数、最短の削除区間の一例。 削除後が空でも両方の和は零で成立する。入力が空なら個数零・最短区間なし。端点は半開。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParityFairIntervalErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=parity_fair_interval_erasure({2,1,6,4}); assert(p.single_count==1 && p.shortest==std::make_optional(std::pair(1,2)));
}
~~~

## 成立する理由

交代符号の累積和を $S_i$ とする。$[l,r)$ を消すと右側の符号は長さの偶奇で変わるため、条件は $S_l+(-1)^{r-l}(S_N-S_r)=0$。右端を動かし、左端の偶奇別に必要な累積和の個数と最新位置を引く。

**関連問題：** [LC1664](https://leetcode.com/problems/ways-to-make-a-fair-array/)
