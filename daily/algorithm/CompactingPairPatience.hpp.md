---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompactingPairPatience.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompactingPairPatience.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CompactingPairPatience.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CompactingPairPatience.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompactingPairPatience.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CompactPatienceSolution {\n  int left;\n  std::vector<std::pair<int,\
    \ int>> removals;\n};\ninline CompactPatienceSolution compacting_pair_patience(const\
    \ std::vector<int> &a, int w) {\n  int n = a.size();\n  if (n > 22 || w < 1) {\n\
    \    throw std::invalid_argument(\"size\");\n  }\n  unsigned all = (1U << n) -\
    \ 1;\n  std::vector<signed char> d(all + 1, -1);\n  auto moves = [&](unsigned\
    \ m, auto fn) {\n    std::vector<int> v;\n    for (int i = 0; i < n; ++i) {\n\
    \      if (m >> i & 1U) {\n        v.push_back(i);\n      }\n    }\n    for (int\
    \ i = 0; i < int(v.size()); ++i) {\n      for (int j = 0; j < i; ++j) {\n    \
    \    if (i / w - j / w <= 1 && std::abs(i % w - j % w) <= 1 && a[v[i]] == a[v[j]])\
    \ {\n          if (fn(v[j], v[i], m ^ (1U << v[j]) ^ (1U << v[i]))) {\n      \
    \      return;\n          }\n        }\n      }\n    }\n  };\n  auto rec = [&](auto\
    \ &&self, unsigned m) -> int {\n    if (d[m] >= 0) {\n      return d[m];\n   \
    \ }\n    int best = std::popcount(m);\n    moves(m, [&](int, int, unsigned s)\
    \ {\n      best = std::min(best, self(self, s));\n      return best == std::popcount(m)\
    \ % 2;\n    });\n    d[m] = static_cast<signed char>(best);\n    return best;\n\
    \  };\n  CompactPatienceSolution z{rec(rec, all), {}};\n  unsigned m = all;\n\
    \  while (std::popcount(m) > z.left) {\n    moves(m, [&](int i, int j, unsigned\
    \ s) {\n      if (rec(rec, s) != z.left) {\n        return false;\n      }\n \
    \     z.removals.emplace_back(i, j);\n      m = s;\n      return true;\n    });\n\
    \  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompactingPairPatience.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompactingPairPatience.hpp
layout: document
title: "\u540C\u5024\u8FD1\u63A5\u5BFE\u3092\u6D88\u3057\u3066\u884C\u512A\u5148\u306B\
  \u8A70\u3081\u76F4\u3059\u76E4\u306E\u6700\u5C11\u6B8B\u6570\u3092\u6C42\u3081\u308B"
---

一列のカードを幅Wに折り返す。八近傍の同値対を消し、残りを元順で左上から詰め直す。最少の残存枚数と一手順を返す。

## API

`compacting_pair_patience(cards,width)`。22枚以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CompactingPairPatience.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(compacting_pair_patience({1,2,2,1},2).left==0);
}
~~~
{% endraw %}

## 正当性

残存カードの集合から盤上順序は一意。現在位置の八近傍に限って同値対を列挙し、削除後の最小残枚数を使う。

## 計算量・制約

訪問状態数 $S$ に対し時間 $O(SN^2)$、空間 $O(2^N+N^2)$。
