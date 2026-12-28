---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearlyEqualNeighborTransfers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearlyEqualNeighborTransfers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NearlyEqualNeighborTransfers.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearlyEqualNeighborTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NearlyEqualNeighborTransfers.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct NearlyEqualTransferPlan {\n  std::int64_t moves;\n  std::vector<int>\
    \ target;\n  std::vector<std::int64_t> flow_right;\n};\ninline NearlyEqualTransferPlan\
    \ nearly_equal_neighbor_transfers(const std::vector<int> &a) {\n  using I = std::int64_t;\n\
    \  if (a.empty()) {\n    return {0, {}, {}};\n  }\n  if (a.size() > 30000) {\n\
    \    throw std::length_error(\"exact DP supports at most 30000 positions\");\n\
    \  }\n  int n = int(a.size());\n  I sum = std::accumulate(a.begin(), a.end(),\
    \ I(0)), base = sum / n;\n  int r = int(sum % n);\n  if (r < 0) {\n    --base;\n\
    \    r += n;\n  }\n  constexpr I inf = std::numeric_limits<I>::max() / 2;\n  std::vector<I>\
    \ dp(r + 1, inf);\n  dp[0] = 0;\n  std::vector<std::vector<bool>> use(n, std::vector<bool>(r\
    \ + 1));\n  I prefix = 0;\n  for (int i = 0; i < n; ++i) {\n    prefix += I(a[i])\
    \ - base;\n    for (int j = std::min(i + 1, r); j >= 0; --j) {\n      if (j &&\
    \ dp[j - 1] < dp[j]) {\n        dp[j] = dp[j - 1];\n        use[i][j] = true;\n\
    \      }\n      dp[j] += prefix > j ? prefix - j : j - prefix;\n    }\n  }\n \
    \ NearlyEqualTransferPlan out{dp[r], std::vector<int>(n, int(base)), std::vector<I>(n\
    \ - 1)};\n  for (int i = n - 1, j = r; i >= 0; --i) {\n    if (use[i][j]) {\n\
    \      ++out.target[i];\n      --j;\n    }\n  }\n  I f = 0;\n  for (int i = 0;\
    \ i + 1 < n; ++i) {\n    f += I(a[i]) - out.target[i];\n    out.flow_right[i]\
    \ = f;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearlyEqualNeighborTransfers.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearlyEqualNeighborTransfers.hpp
layout: document
title: "\u96A3\u63A5\u79FB\u9001\u3067\u5168\u9805\u306E\u5DEE\u30921\u4EE5\u4E0B\u306B\
  \u3059\u308B\u6700\u5C11\u56DE\u6570\u3092\u6C42\u3081\u308B"
---

符号付き整数列に対して、隣接する二項の間で1単位を移す。最終的な最大値と最小値の差を高々1にする最少回数を求める。

## API

`eez::daily::nearly_equal_neighbor_transfers(a)`

moves、実現する target、各境界を右向きに通る符号付き正味流量 flow_right。 $N\le30000$。各操作を1回と数え、負の値も許す。

**計算量：** 平均の床を引いた余りを $R$ として $O(N(R+1))$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/NearlyEqualNeighborTransfers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=nearly_equal_neighbor_transfers({0,0,5}); assert(q.moves==4 && q.target.back()==2);
}
~~~

## 成立する理由

終値は平均の床と天井だけで、高い位置は R 個。i 項中の高い位置数を j としてDPし、各境界で元と目標の接頭和の差の絶対値を課す。この差の正味流量を各境界に通すことで下界を達成できる。

**関連問題：** [ABC307G](https://atcoder.jp/contests/abc307/tasks/abc307_g)
