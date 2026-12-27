---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingDistinctValueGap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingDistinctValueGap.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SlidingDistinctValueGap.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingDistinctValueGap.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingDistinctValueGap.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\n#include\
    \ <iterator>\nnamespace eez::daily::board {\ninline std::vector<std::vector<std::int64_t>>\
    \ sliding_distinct_value_gap(const Matrix &a, int k) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (k <= 0) {\n    throw std::invalid_argument(\"window\");\n  }\n  if (k >\
    \ h || k > w) {\n    return {};\n  }\n  using I = std::int64_t;\n  std::vector<std::vector<I>>\
    \ ans(h - k + 1, std::vector<I>(w - k + 1));\n  for (int r = 0; r <= h - k; ++r)\
    \ {\n    std::map<int, int> freq;\n    std::multiset<I> gaps;\n    auto change\
    \ = [&](int x, bool plus) {\n      auto it = freq.lower_bound(x);\n      if (plus\
    \ && it != freq.end() && it->first == x) {\n        ++it->second;\n        return;\n\
    \      }\n      if (!plus && --it->second > 0) {\n        return;\n      }\n \
    \     auto right = plus ? it : std::next(it);\n      auto gap = [&](I len, bool\
    \ add) {\n        if (add) {\n          gaps.insert(len);\n        } else {\n\
    \          gaps.erase(gaps.find(len));\n        }\n      };\n      if (it != freq.begin())\
    \ {\n        int left = std::prev(it)->first;\n        gap(I(x) - left, plus);\n\
    \        if (right != freq.end()) {\n          gap(I(right->first) - left, !plus);\n\
    \        }\n      }\n      if (right != freq.end()) {\n        gap(I(right->first)\
    \ - x, plus);\n      }\n      if (plus) {\n        freq.emplace_hint(it, x, 1);\n\
    \      } else {\n        freq.erase(it);\n      }\n    };\n    for (int c = 0;\
    \ c < w; ++c) {\n      for (int y = r; y < r + k; ++y) {\n        if (c >= k)\
    \ {\n          change(a[y][c - k], false);\n        }\n        change(a[y][c],\
    \ true);\n      }\n      if (c >= k - 1) {\n        ans[r][c - k + 1] = gaps.empty()\
    \ ? 0 : *gaps.begin();\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SlidingDistinctValueGap.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SlidingDistinctValueGap.hpp
layout: document
title: "\u5404\u7A93\u3067\u7570\u306A\u308B\u4E8C\u5024\u306E\u6700\u5C0F\u5DEE\u3092\
  \u6C42\u3081\u308B"
---

整数盤の各K×K窓について、その中の相異なる値の絶対差の最小を求める。同じ数字しかない場合は0とする。

## API

`sliding_distinct_value_gap(a,k)`。kは正。窓が置けなければ空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlidingDistinctValueGap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,8},{3,-2}}; auto v=sliding_distinct_value_gap(a,2); assert(v[0][0]==2);
}
~~~
{% endraw %}

## 正当性

異なる値を昇順に並べると最小差は隣同士にある。窓内の値の多重度と隣接差の多重集合を保持し、新しい値の挿入と最後の同値の削除で隣の最大3本の差だけを変更する。各段の次の窓へは左右の1列だけを入れ替える。

## 計算量・制約

窓の行数を $R=H-K+1$ として時間 $O(RWK\log(K+2))$、出力外の空間 $O(K^2)$。
