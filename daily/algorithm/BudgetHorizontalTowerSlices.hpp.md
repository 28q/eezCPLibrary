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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetHorizontalTowerSlices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetHorizontalTowerSlices.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BudgetHorizontalTowerSlices.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetHorizontalTowerSlices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetHorizontalTowerSlices.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <functional>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\
    \ budget_horizontal_tower_slices(const std::vector<int> &a,\n                \
    \                                                  std::int64_t cap) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  if (cap < 0) {\n    throw std::invalid_argument(\"negative capacity\");\n \
    \ }\n  auto v = a;\n  std::sort(v.begin(), v.end(), std::greater<int>());\n  I\
    \ used = 0, closed = 0;\n  for (int i = 1; i < (int)v.size(); ++i) {\n    I layers\
    \ = static_cast<I>(v[i - 1]) - v[i], w = i;\n    if (!layers) {\n      continue;\n\
    \    }\n    if (w > cap) {\n      return std::nullopt;\n    }\n    if (used) {\n\
    \      I t = std::min(layers, (cap - used) / w);\n      layers -= t;\n      used\
    \ += t * w;\n      if (layers) {\n        ++closed;\n        used = 0;\n     \
    \ }\n    }\n    if (layers) {\n      I per = cap / w, full = (layers - 1) / per;\n\
    \      closed += full;\n      used = (layers - full * per) * w;\n    }\n  }\n\
    \  return closed + (used > 0);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetHorizontalTowerSlices.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetHorizontalTowerSlices.hpp
layout: document
title: "1\u56DE\u306E\u7DCF\u6E1B\u7B97\u91CF\u5236\u9650\u4ED8\u304D\u306E\u5168\u5217\
  \ chmin \u306B\u3088\u308B\u6700\u5C0F\u7B49\u5024\u5316\u56DE\u6570"
---

各操作で高さ $h$ を選び、これを超える全ての塔を $h$ に切り下げる。一操作で削除できる総量に上限があるとき、全てを同じ高さにする最少回数を求める。

## API

`eez::daily::budget_horizontal_tower_slices(a,cap)`

最少操作数。許される切り下げが足りなければ nullopt。 高さは任意の int、容量は非負 int64_t。初期高さの幅に比例する配列を作らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetHorizontalTowerSlices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(budget_horizontal_tower_slices({1,4,4},3)==3);
}
~~~

## 成立する理由

最も低い塔より下まで削る必要はない。上から順に、一段を除く費用はその段に存在する塔数で決まる。順番固定の段を一操作の容量いっぱいまで詰めるのが最適。同じ本数の段は商で一括して数える。

**関連問題：** [CF1065C](https://codeforces.com/contest/1065/problem/C)
