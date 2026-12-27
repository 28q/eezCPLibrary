---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryPinProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementaryPinProfiles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ComplementaryPinProfiles.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryPinProfiles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementaryPinProfiles.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct PinProfilePairs {\n  std::vector<std::size_t>\
    \ degree;\n  std::uint64_t total;\n};\ninline PinProfilePairs complementary_pin_profiles(const\
    \ std::vector<Bits> &v) {\n  PinProfilePairs ans{std::vector<std::size_t>(v.size()),\
    \ 0};\n  if (v.empty()) {\n    return ans;\n  }\n  auto [h, w] = detail::bits(v[0]);\n\
    \  if (h < 2 || w < 1) {\n    throw std::invalid_argument(\"pin size\");\n  }\n\
    \  std::array<std::vector<std::size_t>, 2> group;\n  std::vector<std::vector<int>>\
    \ height;\n  for (std::size_t i = 0; i < v.size(); ++i) {\n    auto &a = v[i];\n\
    \    if (detail::bits(a) != detail::Shape{h, w}) {\n      throw std::invalid_argument(\"\
    pin dimensions\");\n    }\n    bool upper = a[0][0] == '1';\n    group[upper].push_back(i);\n\
    \    height.emplace_back(w);\n    for (int c = 0; c < w; ++c) {\n      if ((a[0][c]\
    \ == '1') != upper || (a[h - 1][c] == '1') == upper) {\n        throw std::invalid_argument(\"\
    pin base\");\n      }\n      bool gap = false;\n      for (int k = 1; k < h -\
    \ 1; ++k) {\n        int r = upper ? k : h - 1 - k;\n        if (a[r][c] == '0')\
    \ {\n          gap = true;\n        } else if (gap) {\n          throw std::invalid_argument(\"\
    pin overhang\");\n        } else {\n          ++height.back()[c];\n        }\n\
    \      }\n    }\n  }\n  for (auto i : group[0]) {\n    for (auto j : group[1])\
    \ {\n      bool ok = true;\n      for (int c = 0; c < w; ++c) {\n        if (height[i][c]\
    \ > h - 2 - height[j][c]) {\n          ok = false;\n          break;\n       \
    \ }\n      }\n      if (ok) {\n        if (ans.total == UINT64_MAX) {\n      \
    \    throw std::overflow_error(\"pin pairs\");\n        }\n        ++ans.total;\n\
    \        ++ans.degree[i];\n        ++ans.degree[j];\n      }\n    }\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ComplementaryPinProfiles.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComplementaryPinProfiles.hpp
layout: document
title: "\u4E0A\u7AEF\u30FB\u4E0B\u7AEF\u304B\u3089\u4F38\u3073\u308B\u30D4\u30F3\u306E\
  \u5F62\u72B6\u5BFE\u3067\u91CD\u306A\u3089\u306A\u3044\u7D44\u3092\u6570\u3048\u308B"
---

同じ寸法の0/1断面図で、上端が1・下端が0で連続ピンが下へ伸びる上型と、その上下逆の下型を与える。平行移動や回転をせず重ねて、どの列でもピンが重ならない上型・下型の組を数える。

## API

`complementary_pin_profiles(diagrams)`。各図は0/1文字。最低2行1列。等しい形の入力は別個の品として数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComplementaryPinProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Bits> s{{"11","10","00"},{"00","01","11"}}; auto v=complementary_pin_profiles(s); assert(v.total==1);
}
~~~
{% endraw %}

## 正当性

上下のピンは各列で基部から連続するため、各列の内側高さ2個の和が内部高さH−2以下であることと重ならないことが同値。この条件を全列で満たす異種の組を列挙する。

## 計算量・制約

上型 $A$ 個、下型 $B$ 個に対して時間 $O((A+B)HW+ABW)$、空間 $O((A+B)W)$。
