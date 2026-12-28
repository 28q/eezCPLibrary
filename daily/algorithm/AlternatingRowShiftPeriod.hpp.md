---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingRowShiftPeriod.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingRowShiftPeriod.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingRowShiftPeriod.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingRowShiftPeriod.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingRowShiftPeriod.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <numeric>\n\
    namespace eez::daily::board {\nstruct RowShiftPeriod {\n  int period;\n  std::vector<int>\
    \ individual;\n  bool returns_after(std::uint64_t k) const { return k % period\
    \ == 0; }\n};\ninline RowShiftPeriod alternating_row_shift_period(const Matrix\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  RowShiftPeriod z{1, {}};\n  std::vector<int>\
    \ pi(w);\n  for (auto &r : a) {\n    int p = 1;\n    if (w) {\n      pi[0] = 0;\n\
    \      for (int j = 1; j < w; ++j) {\n        int t = pi[j - 1];\n        while\
    \ (t && r[t] != r[j]) {\n          t = pi[t - 1];\n        }\n        if (r[t]\
    \ == r[j]) {\n          ++t;\n        }\n        pi[j] = t;\n      }\n      p\
    \ = w - pi.back();\n      if (w % p) {\n        p = w;\n      }\n    }\n    z.period\
    \ = std::lcm(z.period, p);\n    z.individual.push_back(p);\n  }\n  return z;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingRowShiftPeriod.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingRowShiftPeriod.hpp
layout: document
title: "\u5076\u6570\u884C\u3068\u5947\u6570\u884C\u3092\u9006\u65B9\u5411\u3078\u56DE\
  \u3059\u53CD\u5FA9\u306E\u6700\u5C0F\u5468\u671F\u3092\u6C42\u3081\u308B"
---

各ステップで偶数行を左へ一つ、奇数行を右へ一つ循環シフトする。盤面が初めて元に戻る周期と、指定回数後に元と一致するかを求める。

## API

`alternating_row_shift_period(matrix)`。`returns_after(k)` は64bitのステップ数に対応。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingRowShiftPeriod.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{1,2,1,2});auto z=alternating_row_shift_period(a);assert(z.period==2 && z.returns_after(4));
}
~~~
{% endraw %}

## 正当性

左右の向きは行の最小周期を変えない。KMPの最長真境界から各行の周期を計算し、それらの最小公倍数を取る。すべて行長の約数なので全体周期も行長以下。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(H+W)$。空盤は周期1。
