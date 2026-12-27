---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_27.cpp
    title: tests/sequence_transforms/range2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointGapOverwriteMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointGapOverwriteMaximum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EndpointGapOverwriteMaximum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointGapOverwriteMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointGapOverwriteMaximum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct EndpointGapOverwrite {\n  std::int64_t\
    \ score = 0;\n  std::vector<std::pair<int, int>> operations;\n};\ninline EndpointGapOverwrite\
    \ endpoint_gap_overwrite_maximum(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative\
    \ value\");\n    }\n  }\n  int n = (int)a.size();\n  EndpointGapOverwrite best{std::accumulate(a.begin(),\
    \ a.end(), I(0)), {}};\n  if (n < 2) {\n    return best;\n  }\n  auto run = [&](std::vector<std::pair<int,\
    \ int>> ops) {\n    auto v = a;\n    for (auto [l, r] : ops) {\n      int x =\
    \ v[l] < v[r - 1] ? v[r - 1] - v[l] : v[l] - v[r - 1];\n      std::fill(v.begin()\
    \ + l, v.begin() + r, x);\n    }\n    I val = std::accumulate(v.begin(), v.end(),\
    \ I(0));\n    if (val > best.score) {\n      best = {val, std::move(ops)};\n \
    \   }\n  };\n  if (n == 2) {\n    run({{0, 2}});\n    return best;\n  }\n  auto\
    \ spread = [&](std::vector<std::pair<int, int>> ops, int end) {\n    std::pair<int,\
    \ int> other =\n        end == 0 ? std::pair<int, int>{n - 2, n} : std::pair<int,\
    \ int>{0, 2};\n    ops.push_back(other);\n    ops.push_back(other);\n    ops.emplace_back(0,\
    \ n);\n    run(std::move(ops));\n  };\n  if (n == 3) {\n    spread({}, 0);\n \
    \   spread({}, 2);\n    spread({{0, 2}}, 0);\n    spread({{1, 3}}, 2);\n    return\
    \ best;\n  }\n  int i = (int)(std::max_element(a.begin(), a.end()) - a.begin());\n\
    \  if (i == 0 || i == n - 1) {\n    spread({}, i);\n  } else if (i >= 2) {\n \
    \   spread({{0, 2}, {0, 2}, {0, i + 1}}, 0);\n  } else {\n    spread({{n - 2,\
    \ n}, {n - 2, n}, {i, n}}, n - 1);\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EndpointGapOverwriteMaximum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EndpointGapOverwriteMaximum.hpp
layout: document
title: "\u533A\u9593\u3092\u4E21\u7AEF\u306E\u7D76\u5BFE\u5DEE\u3067\u4E0A\u66F8\u304D\
  \u3057\u3066\u6700\u5927\u7DCF\u548C\u3092\u4F5C\u308B"
---

非負整数列で、長さ二以上の連続区間を選び、その全点を操作前の両端値の絶対差にする。到達可能な最大総和と具体的な操作を求める。

## API

`eez::daily::endpoint_gap_overwrite_maximum(a)`

最大総和と、実行順に並べた0始まり半開区間。 零回操作も可。返す構成は過程の操作数を最小化しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間（操作は定数本）。

## 使用例

~~~cpp
#include "daily/algorithm/EndpointGapOverwriteMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=endpoint_gap_overwrite_maximum({1,7,1}); assert(p.score==18);
}
~~~

## 成立する理由

四点以上なら最大要素を残して離れた端の隣接対を二度操作し零にできる。最大要素とその零を結んで最大値の端を作り、反対端を同様に零にして全体へ複製する。三点では最初に触る区間別に残る値の上限が決まり、隣接対を二度上書きする構成でその上限も達せる。

**関連問題：** [CF1763C](https://codeforces.com/contest/1763/problem/C)
