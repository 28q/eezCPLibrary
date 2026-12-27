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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleAppointmentRestRelocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleAppointmentRestRelocation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleAppointmentRestRelocation.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleAppointmentRestRelocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleAppointmentRestRelocation.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct RestRelocation {\n  int rest, index, new_day;\n};\ninline RestRelocation\
    \ single_appointment_rest_relocation(const std::vector<int> &a, int horizon) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty()\
    \ || horizon < 1) {\n    throw std::invalid_argument(\"empty or invalid horizon\"\
    );\n  }\n  int n = (int)a.size(), old = 0, minrest = horizon, pos = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    if (a[i] <= old || a[i] > horizon) {\n      throw\
    \ std::invalid_argument(\"not increasing or outside horizon\");\n    }\n    int\
    \ gap = a[i] - old - 1;\n    if (gap < minrest) {\n      minrest = gap;\n    \
    \  pos = i;\n    }\n    old = a[i];\n  }\n  RestRelocation best{minrest, -1, -1};\n\
    \  for (int rm : {pos, pos - 1}) {\n    if (rm >= 0) {\n      std::vector<int>\
    \ v{0};\n      for (int i = 0; i < n; ++i) {\n        if (i != rm) {\n       \
    \   v.push_back(a[i]);\n        }\n      }\n      int m = (int)v.size() - 1;\n\
    \      std::vector<int> pre(m + 1, horizon), suf(m + 1, horizon);\n      for (int\
    \ i = 0; i < m; ++i) {\n        pre[i + 1] = std::min(pre[i], v[i + 1] - v[i]\
    \ - 1);\n      }\n      for (int i = m - 1; i >= 0; --i) {\n        suf[i] = std::min(suf[i\
    \ + 1], v[i + 1] - v[i] - 1);\n      }\n      for (int i = 0; i < m; ++i) {\n\
    \        if (v[i + 1] - v[i] >= 2) {\n          int mid = v[i] + (v[i + 1] - v[i])\
    \ / 2;\n          int r = std::min({pre[i], suf[i + 1], mid - v[i] - 1, v[i +\
    \ 1] - mid - 1});\n          if (r > best.rest) {\n            best = {r, rm,\
    \ mid};\n          }\n        }\n      }\n      if (v.back() < horizon) {\n  \
    \      int r = std::min(pre[m], horizon - v.back() - 1);\n        if (r > best.rest)\
    \ {\n          best = {r, rm, horizon};\n        }\n      }\n    }\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleAppointmentRestRelocation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleAppointmentRestRelocation.hpp
layout: document
title: "\u4E88\u5B9A\u65E5\u3092\u4E00\u3064\u52D5\u304B\u3057\u3066\u5404\u4E88\u5B9A\
  \u76F4\u524D\u306E\u6700\u77ED\u4F11\u307F\u3092\u5EF6\u3070\u3059"
---

異なる日に一件ずつ予定がある。高々一件を空き日のどこかに移した後、各予定の直前にある連続した空き日数の最小を最大化する。

## API

`eez::daily::single_appointment_rest_relocation(days,horizon)`

最大化した休み日数、動かす元の添字と新しい日。変更なしは添字 −1。 予定日は $1\ldots D$ 内の厳密増加列で非空。最終予定後の空きは目的値に含めない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleAppointmentRestRelocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_appointment_rest_relocation({3,5,9},12); assert(p.rest==2);
}
~~~

## 成立する理由

元の最短休みを改良するには、その両端の予定のいずれかを取り除く必要がある。各候補について残った予定間へ入れるなら中央、最後へ入れるなら期限日が最適。前後の最小休みを累積して全候補を走査する。

**関連問題：** [CF1650E](https://codeforces.com/contest/1650/problem/E)
