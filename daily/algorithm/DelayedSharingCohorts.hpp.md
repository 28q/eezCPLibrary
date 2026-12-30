---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSharingCohorts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DelayedSharingCohorts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DelayedSharingCohorts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DelayedSharingCohorts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSharingCohorts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct SharingCohortDay {\n  int newly_informed, active, informed;\n};\ninline\
    \ std::vector<SharingCohortDay> delayed_sharing_cohorts(int n, int delay, int\
    \ forget) {\n  constexpr int mod = 1000000007;\n  if (n < 0 || delay < 1 || forget\
    \ <= delay) {\n    throw std::invalid_argument(\"require positive delay below\
    \ expiry\");\n  }\n  if (n > std::numeric_limits<int>::max() / 2) {\n    throw\
    \ std::length_error(\"time horizon too long\");\n  }\n  std::vector<SharingCohortDay>\
    \ out;\n  out.reserve(n);\n  auto add = [](int x, int y) {\n    int z = x + y;\n\
    \    if (z >= mod) {\n      z -= mod;\n    }\n    if (z < 0) {\n      z += mod;\n\
    \    }\n    return z;\n  };\n  int active = 0, aware = 0;\n  for (int t = 0; t\
    \ < n; ++t) {\n    if (t >= delay) {\n      active = add(active, out[t - delay].newly_informed);\n\
    \    }\n    if (t >= forget) {\n      active = add(active, -out[t - forget].newly_informed);\n\
    \      aware = add(aware, -out[t - forget].newly_informed);\n    }\n    int born\
    \ = t ? active : 1;\n    aware = add(aware, born);\n    out.push_back({born, active,\
    \ aware});\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DelayedSharingCohorts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DelayedSharingCohorts.hpp
layout: document
title: "\u9045\u5EF6 D \u304B\u3089 F\u22121 \u307E\u3067\u306E\u518D\u751F\u7523\u3092\
  \u884C\u3046\u500B\u6570\u6F38\u5316\u5F0F"
---

時刻1に要素1個を生成する。各要素は生成から D 時刻後に新要素を毎時刻1個生成し始め、F 時刻後には消滅して生成しない。各時刻の生成数・生成可能数・残存数を求める。

## API

`eez::daily::delayed_sharing_cohorts(n,delay,forget)`

各日を {newly_informed, active, informed} として順に返す。件数は $10^9+7$ で割る。 $N\ge0$、$1\le D<F$。新しい相手は全員異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、結果を含め $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DelayedSharingCohorts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=delayed_sharing_cohorts(6,2,4); assert(q.back().informed==5);
}
~~~

## 成立する理由

ある日の新規集団は、遅延後に送信者へ加わり、期限に達した日には送信者・保有者の両方から抜ける。この出入りを配列上の対応日から足し引きすると、翌日の新規人数を得る。

**関連問題：** [LC2327](https://leetcode.com/problems/number-of-people-aware-of-a-secret/)
