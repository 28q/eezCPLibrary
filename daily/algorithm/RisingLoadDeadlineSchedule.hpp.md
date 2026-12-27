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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RisingLoadDeadlineSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingLoadDeadlineSchedule.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RisingLoadDeadlineSchedule.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingLoadDeadlineSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RisingLoadDeadlineSchedule.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RisingLoadSchedule {\n  std::int64_t\
    \ peak = 0;\n  std::vector<int> order;\n};\ninline RisingLoadSchedule rising_load_deadline_schedule(const\
    \ std::vector<std::pair<int, int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = int(a.size());\n  if (!n) {\n    return {};\n  }\n\
    \  I hi = 0, lo = -1;\n  for (auto [h, s] : a) {\n    if (h < 0 || s < 0) {\n\
    \      throw std::invalid_argument(\"negative load\");\n    }\n    hi = std::max(hi,\
    \ I(h) + I(n - 1) * s);\n  }\n  auto deadline = [&](int i, I at) {\n    auto [h,\
    \ s] = a[i];\n    return at < h ? -1 : !s ? n - 1 : int(std::min<I>(n - 1, (at\
    \ - h) / s));\n  };\n  auto ok = [&](I at) {\n    std::vector<int> c(n);\n   \
    \ for (int i = 0; i < n; ++i) {\n      int t = deadline(i, at);\n      if (t <\
    \ 0) {\n        return false;\n      }\n      ++c[t];\n    }\n    int sum = 0;\n\
    \    for (int t = 0; t < n; ++t) {\n      sum += c[t];\n      if (sum > t + 1)\
    \ {\n        return false;\n      }\n    }\n    return true;\n  };\n  while (hi\
    \ - lo > 1) {\n    I m = lo + (hi - lo) / 2;\n    if (ok(m)) {\n      hi = m;\n\
    \    } else {\n      lo = m;\n    }\n  }\n  std::vector<int> v(n);\n  std::iota(v.begin(),\
    \ v.end(), 0);\n  std::sort(v.begin(), v.end(), [&](int i, int j) { return deadline(i,\
    \ hi) < deadline(j, hi); });\n  return {hi, std::move(v)};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RisingLoadDeadlineSchedule.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RisingLoadDeadlineSchedule.hpp
layout: document
title: "\u6642\u9593\u3068\u3068\u3082\u306B\u5897\u3048\u308B\u4ED5\u4E8B\u306E\u51E6\
  \u7406\u6642\u6700\u5927\u5024\u3092\u6291\u3048\u308B"
---

各仕事の初期負荷と一刻当たりの増分が与えられる。時刻 0 から一刻につき一つを処理し、処理時の負荷の最大値を最小にする順番を求める。

## API

`eez::daily::rising_load_deadline_schedule(items)`

最小の最大負荷と、それを達成する仕事添字の順列を返す。 {初期負荷,増分} はいずれも非負 int。増分 0 に対応する。空列では最大負荷を 0 とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(H+2)+N\log N)$ 時間、$O(N)$ 空間。$H$ は全件を最終時刻まで待たせた負荷の最大値。

## 使用例

~~~cpp
#include "daily/algorithm/RisingLoadDeadlineSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=rising_load_deadline_schedule({ {10,1},{2,15} }); assert(q.peak==11 && q.order[0]==1);
}
~~~

## 成立する理由

負荷上限を固定すると各仕事の最終可能時刻が定まる。どの時刻までにも、その時刻を締切とする仕事の累計が使用できる時刻数を超えないことが必要十分。上限を二分探索して最後に締切順を復元する。

**関連問題：** [ABC023D](https://atcoder.jp/contests/abc023/tasks/abc023_d)
