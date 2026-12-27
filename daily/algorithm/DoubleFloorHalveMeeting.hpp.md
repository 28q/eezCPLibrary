---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleFloorHalveMeeting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleFloorHalveMeeting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DoubleFloorHalveMeeting.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleFloorHalveMeeting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleFloorHalveMeeting.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <bit>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DoubleHalveMeetingPlan\
    \ {\n  int target = 1;\n  std::int64_t operations = 0;\n  std::vector<std::pair<int,\
    \ int>> halve_double;\n};\ninline DoubleHalveMeetingPlan double_floor_halve_meeting(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  DoubleHalveMeetingPlan\
    \ out;\n  if (a.empty()) {\n    return out;\n  }\n  for (int v : a) {\n    if\
    \ (v <= 0) {\n      throw std::invalid_argument(\"positive entries required\"\
    );\n    }\n  }\n  auto bits = [](unsigned x) { return static_cast<int>(std::bit_width(x));\
    \ };\n  unsigned common = static_cast<unsigned>(a[0]);\n  for (unsigned v : a)\
    \ {\n    int x = bits(common), y = bits(v);\n    if (x > y) {\n      common >>=\
    \ (x - y);\n    }\n    if (y > x) {\n      v >>= (y - x);\n    }\n    while (common\
    \ != v) {\n      common >>= 1;\n      v >>= 1;\n    }\n  }\n  out.operations =\
    \ std::numeric_limits<std::int64_t>::max();\n  int core_best = 1, t_best = 0;\n\
    \  auto trailing = [&](unsigned v, unsigned core) {\n    int k = bits(v) - bits(core);\n\
    \    unsigned rem = v & ((1U << k) - 1);\n    return std::pair<int, int>{k, k\
    \ - bits(rem)};\n  };\n  for (unsigned core = common; core; core >>= 1) {\n  \
    \  if (core & 1U) {\n      std::array<int, std::numeric_limits<unsigned>::digits\
    \ + 1> hist{};\n      std::int64_t fixed = 0;\n      for (unsigned v : a) {\n\
    \        auto [k, z] = trailing(v, core);\n        fixed += k - z;\n        ++hist[z];\n\
    \      }\n      int median = 0, count = 0;\n      for (;; ++median) {\n      \
    \  count += hist[median];\n        if (count >= (int)(a.size() + 1) / 2) {\n \
    \         break;\n        }\n      }\n      std::int64_t steps = fixed;\n    \
    \  for (int z = 0; z < (int)hist.size(); ++z) {\n        steps += static_cast<std::int64_t>(hist[z])\
    \ * (z < median ? median - z : z - median);\n      }\n      int goal = static_cast<int>(core\
    \ << median);\n      if (steps < out.operations || (steps == out.operations &&\
    \ goal < out.target)) {\n        out.operations = steps;\n        out.target =\
    \ goal;\n        core_best = static_cast<int>(core);\n        t_best = median;\n\
    \      }\n    }\n  }\n  for (unsigned v : a) {\n    auto [k, z] = trailing(v,\
    \ static_cast<unsigned>(core_best));\n    int keep = std::min(z, t_best);\n  \
    \  out.halve_double.emplace_back(k - keep, t_best - keep);\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoubleFloorHalveMeeting.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoubleFloorHalveMeeting.hpp
layout: document
title: "\u500D\u5316\u3068\u5207\u6368\u3066\u534A\u6E1B\u3067\u6B63\u6574\u6570\u3092\
  \u540C\u3058\u5024\u306B\u3059\u308B\u6700\u5C11\u624B\u6570"
---

各正整数を個別に二倍、または二で割って切り捨てられる。全要素を同じ正の値にする最少総手数と、その実行方法を求める。

## API

`eez::daily::double_floor_halve_meeting(a)`

共通値・最少手数・各点で先に行う半減数と後で行う倍化数。 値は正の int。空入力での共通値は便宜上一。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NB+B^2)$ 時間、結果を除いて $O(B)$ 空間。$B$ は最大値のビット長。

## 使用例

~~~cpp
#include "daily/algorithm/DoubleFloorHalveMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=double_floor_halve_meeting({8,4,2}); assert(p.target==4 && p.operations==2);
}
~~~

## 成立する理由

二倍してから半減する連続二手は打ち消せる。共通の最終値は入力全部の共通ビット接頭辞に含まれる奇数接頭部と、続く零列で表せる。奇数接頭部を固定すると、各点の寄与は元の零列長との差の絶対値と定数であり、最良の零列長は中央値。

**関連問題：** [CF558C](https://codeforces.com/contest/558/problem/C)
