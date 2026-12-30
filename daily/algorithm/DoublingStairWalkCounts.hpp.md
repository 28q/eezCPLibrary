---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingStairWalkCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingStairWalkCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DoublingStairWalkCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingStairWalkCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingStairWalkCounts.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t doubling_stair_walk_counts(std::uint32_t\
    \ k) {\n  using U = std::uint64_t;\n  std::array<U, 34> row{};\n  row[0] = 1;\n\
    \  U total = 0;\n  for (int j = 0; j <= 32; ++j) {\n    for (int t = j + 1; t\
    \ >= 1; --t) {\n      row[t] += row[t - 1];\n    }\n    U pos = U(1) << j;\n \
    \   if (pos >= k && pos - k <= U(j + 1)) {\n      total += row[pos - k];\n   \
    \ }\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DoublingStairWalkCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DoublingStairWalkCounts.hpp
layout: document
title: "\u4E0A\u5411\u304D\u79FB\u52D5 2^j \u3068\u9023\u7D9A\u4E0D\u53EF\u306E \u2212\
  1 \u79FB\u52D5\u306B\u3088\u308B\u76EE\u6A19\u5EA7\u6A19\u3078\u306E\u624B\u9806\
  \u6570"
---

位置1から始める。上向き移動幅は順に1,2,4,…、下向き移動幅は1で連続不可とする。負の座標は許さない。整数 K に止まる手順を数える。

## API

`eez::daily::doubling_stair_walk_counts(k)`

途中で同じ段に着いても止まらず続行してよい。0 手で終了する経路を含む。 入力は uint32_t、出力は uint64_t。

**計算量：** $O(B^2)$ 時間、$O(B)$ 空間（$B=32$ ビット）。

## 使用例

~~~cpp
#include "daily/algorithm/DoublingStairWalkCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(doubling_stair_walk_counts(1)==4);
}
~~~

## 成立する理由

上りを $j$ 回行うと下りなしで $2^j$ 段。下りの位置は上りの間と両端の $j+1$ 個から相異なる $2^j-K$ 個を選べばよい。この配置は必ず非負段を保つ。$j\ge33$ は到達しない。

**関連問題：** [LC3154](https://leetcode.com/problems/find-number-of-ways-to-reach-the-k-th-stair/)
