---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_42.cpp
    title: tests/sequence_transforms/range2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TouchingSiteReaches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TouchingSiteReaches.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TouchingSiteReaches.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TouchingSiteReaches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TouchingSiteReaches.hpp.html\n\
    #pragma once\n#include <array>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct TouchingSiteCounts {\n  std::int64_t total;\n  std::vector<int>\
    \ ending;\n};\ninline TouchingSiteCounts touching_site_reaches(const std::vector<std::array<int,\
    \ 3>> &sites) {\n  using I = std::int64_t;\n  if (sites.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many sites\");\n  }\n  TouchingSiteCounts\
    \ z{0, {}};\n  std::map<I, int> f;\n  int prev = std::numeric_limits<int>::min();\n\
    \  for (auto [x, l, r] : sites) {\n    if (l < 0 || r < 0 || x < prev) {\n   \
    \   throw std::invalid_argument(\"invalid sorted reaches\");\n    }\n    prev\
    \ = x;\n    auto it = f.find(I(x) - l);\n    int count = it == f.end() ? 0 : it->second;\n\
    \    z.total += count;\n    z.ending.push_back(count);\n    ++f[I(x) + r];\n \
    \ }\n  return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TouchingSiteReaches.hpp
  requiredBy:
  - tests/sequence_transforms/range2_42.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TouchingSiteReaches.hpp
layout: document
title: "\u7570\u306A\u308B\u4E8C\u70B9\u304B\u3089\u306E\u5230\u9054\u7AEF\u304C\u4E00\
  \u81F4\u3059\u308B\u4F4D\u7F6E\u5BFE\u3092\u6570\u3048\u308B"
---

昇順の座標ごとに左向き・右向きの到達距離がある。左側の点の右端と右側の点の左端が一致する組の個数を求める。

## API

`eez::daily::touching_site_reaches(sites)`

右側の添字別の組数と全体の和を返す。 要素は {座標,左距離,右距離}。座標は非減少で距離は非負 int。同座標でも添字の順を使う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TouchingSiteReaches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=touching_site_reaches({ {0,0,1},{3,2,1},{5,1,0} }); assert(q.total==2);
}
~~~

## 成立する理由

一方の座標に右距離を足したものと、他方の座標から左距離を引いたものが同じかを調べればよい。通過済みの右端の頻度だけを保持し、同じ添字を組に含めない。

**関連問題：** [ABC166E](https://atcoder.jp/contests/abc166/tasks/abc166_e)
