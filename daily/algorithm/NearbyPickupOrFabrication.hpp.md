---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_60.cpp
    title: tests/sequence_transforms/range2_60.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearbyPickupOrFabrication.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearbyPickupOrFabrication.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NearbyPickupOrFabrication.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearbyPickupOrFabrication.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearbyPickupOrFabrication.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct PickupOrFabrication {\n  std::int64_t\
    \ moves = 0;\n  int center = -1, originals = 0;\n};\ninline std::optional<PickupOrFabrication>\
    \ nearby_pickup_or_fabrication(const std::vector<int> &a,\n                  \
    \                                                     int k, int changes) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0 ||\
    \ changes < 0) {\n    throw std::invalid_argument(\"negative allowance\");\n \
    \ }\n  int n = int(a.size());\n  std::vector<int> cnt(n + 1);\n  std::vector<std::int64_t>\
    \ sum(n + 1);\n  for (int i = 0; i < n; ++i) {\n    if (a[i] != 0 && a[i] != 1)\
    \ {\n      throw std::invalid_argument(\"not binary\");\n    }\n    cnt[i + 1]\
    \ = cnt[i] + a[i];\n    sum[i + 1] = sum[i] + std::int64_t(i) * a[i];\n  }\n \
    \ if (!k) {\n    return PickupOrFabrication{};\n  }\n  if (!n || std::int64_t(cnt[n])\
    \ + (n > 1 ? changes : 0) < k) {\n    return std::nullopt;\n  }\n  std::optional<PickupOrFabrication>\
    \ best;\n  for (int i = 0; i < n; ++i) {\n    auto range = [&](int d) { return\
    \ std::pair{std::max(0, i - d), std::min(n, i + d + 1)}; };\n    auto [l1, r1]\
    \ = range(1);\n    int t = std::max(k - (n > 1 ? changes : 0), std::min(k, cnt[r1]\
    \ - cnt[l1]));\n    int lo = 0, hi = n;\n    while (lo < hi) {\n      int m =\
    \ (lo + hi) / 2;\n      auto [l, r] = range(m);\n      if (cnt[r] - cnt[l] >=\
    \ t) {\n        hi = m;\n      } else {\n        lo = m + 1;\n      }\n    }\n\
    \    auto [l, r] = range(lo);\n    std::int64_t cost = std::int64_t(i) * (cnt[i]\
    \ - cnt[l]) - (sum[i] - sum[l]) + sum[r] - sum[i] -\n                        std::int64_t(i)\
    \ * (cnt[r] - cnt[i]) -\n                        std::int64_t(cnt[r] - cnt[l]\
    \ - t) * lo + 2LL * (k - t);\n    if (!best || cost < best->moves) {\n      best\
    \ = PickupOrFabrication{cost, i, t};\n    }\n  }\n  return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearbyPickupOrFabrication.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearbyPickupOrFabrication.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u30680\u21921\u306E\u56DE\u6570\u5236\u7D04\u4ED8\
  \u304D\u306E K \u500B\u306E1\u306E\u53D6\u5F97\u6700\u5C0F\u8CBB\u7528"
---

二値列の中心位置を一つ選ぶ。隣接交換または中心以外の0→1置換を許し、中心の1を取得する。置換回数の上限付きで計 K 個の1を取得する最少回数を求める。

## API

`eez::daily::nearby_pickup_or_fabrication(a,k,changes)`

moves、中心 center、既存から取る個数 originals。達成不可は nullopt。 初期中心の1は無料で回収。0個要求は0手。長さ1以下では新規配置で回収できない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NearbyPickupOrFabrication.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nearby_pickup_or_fabrication({0,0,0},2,2)->moves==4);
}
~~~

## 成立する理由

既存の1を取る費用は距離、新設を隣から入れる費用は2。新設回数の制約から必要な個数と、距離が2未満の既存個数の大きい方を採る。中心固定の最近傍の費用和は個数・座標和の累積値から求まる。

**関連問題：** [LC3086](https://leetcode.com/problems/minimum-moves-to-pick-k-ones/)
