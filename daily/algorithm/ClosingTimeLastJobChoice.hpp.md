---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClosingTimeLastJobChoice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosingTimeLastJobChoice.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClosingTimeLastJobChoice.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosingTimeLastJobChoice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ClosingTimeLastJobChoice.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t closing_time_last_job_value(const std::vector<std::pair<int,\
    \ int>> &a, int T) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (T <\
    \ 0) {\n    throw std::invalid_argument(\"negative deadline\");\n  }\n  using\
    \ I = std::int64_t;\n  I sum = 0;\n  for (auto [d, v] : a) {\n    (void)v;\n \
    \   if (d < 0) {\n      throw std::invalid_argument(\"negative duration\");\n\
    \    }\n    sum += d;\n  }\n  if (!T) {\n    return 0;\n  }\n  int bound = int(std::min<I>(T\
    \ - 1, sum));\n  std::vector<I> timed(bound + 1, -1), late(timed);\n  timed[0]\
    \ = 0;\n  I ans = 0;\n  for (auto [d, v] : a) {\n    if (v <= 0) {\n      continue;\n\
    \    }\n    for (int t = bound; t >= 0; --t) {\n      I old = timed[t], z = late[t];\n\
    \      if (d <= bound - t) {\n        if (z >= 0) {\n          late[t + d] = std::max(late[t\
    \ + d], z + v);\n        }\n        if (old >= 0) {\n          timed[t + d] =\
    \ std::max(timed[t + d], old + v);\n        }\n      }\n      if (old >= 0) {\n\
    \        late[t] = std::max(late[t], old + v);\n      }\n    }\n  }\n  for (I\
    \ z : late) {\n    ans = std::max(ans, z);\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClosingTimeLastJobChoice.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClosingTimeLastJobChoice.hpp
layout: document
title: "\u7DE0\u5207\u524D\u306B\u6700\u7D42\u30B8\u30E7\u30D6\u3092\u958B\u59CB\u3059\
  \u308B\u9078\u629E\u306E\u6700\u5927\u4FA1\u5024"
---

一人で処理する仕事列から好きな順に仕事を選ぶ。全仕事は締切より前に開始する必要があるが、最後の仕事は締切以後に終了してもよい。得られる合計価値の最大値を求める。

## API

`eez::daily::closing_time_last_job_value(jobs,time_limit)`

選ばない選択を含む最大価値を int64_t で返す。 仕事は {所要時間,価値}。所要時間と締切は非負 int、価値は任意の int。締切 0 では一つも開始できない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NT)$ 時間、$O(T)$ 空間（正の締切 $T$）。

## 使用例

~~~cpp
#include "daily/algorithm/ClosingTimeLastJobChoice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(closing_time_last_job_value({ {2,3},{3,7},{100,10} },4)==17);
}
~~~

## 成立する理由

選んだ仕事のうち最後の一件だけを時間免除として記録する。通常時間の総和が締切未満であれば通常の全仕事を先に実行してから最後の一件を開始できる。各仕事は選ばない・通常・最後の三択。

**関連問題：** [ABC145E](https://atcoder.jp/contests/abc145/tasks/abc145_e)
