---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdOverflowResetSubarrays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdOverflowResetSubarrays.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThresholdOverflowResetSubarrays.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdOverflowResetSubarrays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdOverflowResetSubarrays.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct OverflowResetSubarrayCounts {\n  std::int64_t total = 0;\n  std::vector<int>\
    \ from;\n};\ninline OverflowResetSubarrayCounts threshold_overflow_reset_subarrays(const\
    \ std::vector<int> &a,\n                                                     \
    \                 std::int64_t limit) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (limit\
    \ < 0) {\n    throw std::invalid_argument(\"negative threshold\");\n  }\n  int\
    \ n = (int)a.size();\n  std::vector<std::int64_t> p(n + 1);\n  for (int i = 0;\
    \ i < n; ++i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"negative\
    \ score\");\n    }\n    p[i + 1] = p[i] + a[i];\n  }\n  std::vector<int> first(n);\n\
    \  int r = 0;\n  for (int l = 0; l < n; ++l) {\n    r = std::max(l, r);\n    while\
    \ (r < n && p[r + 1] - p[l] <= limit) {\n      ++r;\n    }\n    first[l] = r;\n\
    \  }\n  OverflowResetSubarrayCounts out;\n  out.from.resize(n);\n  int positive\
    \ = n;\n  for (int l = n - 1; l >= 0; --l) {\n    if (a[l] > 0) {\n      positive\
    \ = l;\n    }\n    int j = first[l];\n    out.from[l] = std::max(0, j - positive)\
    \ + (j + 1 < n ? out.from[j + 1] : 0);\n    out.total += out.from[l];\n  }\n \
    \ return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdOverflowResetSubarrays.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdOverflowResetSubarrays.hpp
layout: document
title: "\u7D2F\u7A4D\u5024\u304C\u4E0A\u9650\u3092\u8D85\u3059\u3068\u96F6\u306B\u623B\
  \u308B\u533A\u9593\u51E6\u7406\u306E\u6700\u7D42\u72B6\u614B\u3092\u6570\u3048\u308B"
---

非負整数列から区間を選び、零から左順に各値を足す。上限を超えるたび累積値を零に戻す。最後に累積値が正のまま終わる区間の個数を求める。

## API

`eez::daily::threshold_overflow_reset_subarrays(a,limit)`

全区間の個数と、各開始位置からの個数。 上限は非負の int64_t。零の要素にも対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdOverflowResetSubarrays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=threshold_overflow_reset_subarrays({1,1,1},1); assert(r.total==4);
}
~~~

## 成立する理由

各始点から初回の超過点までは、最初の正の値を読んだ後だけ終点にできる。超過点で累積値が零になるので、その後の成功数は次の始点の答えそのもの。初回超過点は非負性により二ポインタで求まり、答えは右から足せる。

**関連問題：** [CF1994C](https://codeforces.com/contest/1994/problem/C)
