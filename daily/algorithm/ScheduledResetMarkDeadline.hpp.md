---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_43.cpp
    title: tests/sequence_transforms/range2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledResetMarkDeadline.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledResetMarkDeadline.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ScheduledResetMarkDeadline.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledResetMarkDeadline.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledResetMarkDeadline.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<int>\
    \ scheduled_reset_mark_deadline(const std::vector<int> &a,\n                 \
    \                                       const std::vector<int> &cal) {\n  using\
    \ I = std::int64_t;\n  if (std::max(a.size(), cal.size()) > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"calendar too long\");\n  }\n  int n =\
    \ int(a.size()), d = int(cal.size());\n  I baseline = n;\n  for (int x : a) {\n\
    \    if (x < 0) {\n      throw std::invalid_argument(\"negative counter\");\n\
    \    }\n    baseline += x;\n  }\n  std::vector<int> first(n, d);\n  for (int t\
    \ = 0; t < d; ++t) {\n    int i = cal[t];\n    if (i < -1 || i >= n) {\n     \
    \ throw std::out_of_range(\"calendar item\");\n    }\n    if (i >= 0) {\n    \
    \  first[i] = std::min(first[i], t);\n    }\n  }\n  auto possible = [&](int L)\
    \ {\n    I gain = 0;\n    std::priority_queue<int, std::vector<int>, std::greater<int>>\
    \ used;\n    for (int i = L - 1; i >= 0; --i) {\n      int j = cal[i];\n     \
    \ if (j >= 0 && first[j] == i && a[j] > 1) {\n        int w = a[j] - 1;\n    \
    \    used.push(w);\n        gain += w;\n      }\n      if (int(used.size()) >\
    \ (L - i) / 2) {\n        gain -= used.top();\n        used.pop();\n      }\n\
    \    }\n    return baseline - gain <= L;\n  };\n  if (!possible(d)) {\n    return\
    \ std::nullopt;\n  }\n  int l = 0, r = d;\n  while (l < r) {\n    int mid = l\
    \ + (r - l) / 2;\n    if (possible(mid)) {\n      r = mid;\n    } else {\n   \
    \   l = mid + 1;\n    }\n  }\n  return l;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScheduledResetMarkDeadline.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScheduledResetMarkDeadline.hpp
layout: document
title: "\u4E00\u70B9\u6E1B\u7B97\u30FB\u6642\u523B\u5225\u8A31\u53EF\u4F4D\u7F6E\u306E\
  0\u4EE3\u5165\u30FB0\u78BA\u5B9A\u306E\u6700\u5C0F\u5B8C\u4E86\u6642\u523B"
---

非負整数列と時刻ごとの指定添字が与えられる。各時刻に正の任意要素を1減らす、当日指定の要素を0にする、任意の0要素を確定する、または何もしない。全要素を確定できる最小時刻を求める。

## API

`eez::daily::scheduled_reset_mark_deadline(counters,calendar)`

可能なら必要日数、全日を使っても不可能なら nullopt。 calendar は 0 始まりの添字または -1。完了日が指定される LC3048 とは異なる。空列の日数は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $D$ 日について $O(N+D\log(D+2)\log(N+2))$ 時間、$O(N+D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ScheduledResetMarkDeadline.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(scheduled_reset_mark_deadline({3,2,3},{0,2,1,1,1,1,2})==6);
}
~~~

## 成立する理由

リセットは各添字の最初の許可日が最善で、後日に一日分の印が必要。各接尾辞で選ぶリセット数はその日数の半分以下であれば、印を後ろから対応付けられる。日を逆に見て上限超過時に最も節約の小さい候補を外し、期限の可否を二分探索する。

**関連問題：** [LC3049](https://leetcode.com/problems/earliest-second-to-mark-indices-ii/)
