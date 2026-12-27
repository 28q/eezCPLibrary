---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenIntervalContainmentCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ForbiddenIntervalContainmentCounts.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenIntervalContainmentCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenIntervalContainmentCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ForbiddenContainmentCounts {\n  std::int64_t base = 0,\
    \ best = 0;\n  std::vector<std::int64_t> gain;\n};\ninline ForbiddenContainmentCounts\n\
    forbidden_interval_containment_counts(int n, const std::vector<std::pair<int,\
    \ int>> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (n <\
    \ 0) {\n    throw std::invalid_argument(\"negative length\");\n  }\n  if (n >\
    \ std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"sequence\
    \ too long\");\n  }\n  std::vector<std::vector<int>> by(n);\n  for (int i = 0;\
    \ i < (int)a.size(); ++i) {\n    auto [l, r] = a[i];\n    if (l < 0 || l >= r\
    \ || r > n) {\n      throw std::out_of_range(\"forbidden interval\");\n    }\n\
    \    by[l].push_back(i);\n  }\n  using P = std::pair<int, int>;\n  P first{n +\
    \ 1, -1}, second = first;\n  ForbiddenContainmentCounts out;\n  out.gain.resize(a.size());\n\
    \  for (int l = n - 1; l >= 0; --l) {\n    for (int i : by[l]) {\n      P v{a[i].second,\
    \ i};\n      if (v < first) {\n        second = first;\n        first = v;\n \
    \     } else if (v < second) {\n        second = v;\n      }\n    }\n    out.base\
    \ += first.first - l - 1;\n    if (first.second >= 0) {\n      out.gain[first.second]\
    \ += second.first - first.first;\n    }\n  }\n  out.best =\n      out.base + (out.gain.empty()\
    \ ? 0 : *std::max_element(out.gain.begin(), out.gain.end()));\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenIntervalContainmentCounts.hpp
layout: document
title: "\u7981\u6B62\u533A\u9593\u3092\u4E38\u3054\u3068\u542B\u307E\u306A\u3044\u533A\
  \u9593\u6570\u3068\u4E00\u4EF6\u89E3\u9664\u306E\u52B9\u679C"
---

位置列と禁止区間列から、いずれの禁止区間も完全には含まない非空連続区間の数を求める。さらに各禁止区間だけを一つ解除したときに何個増えるかを求める。

## API

`eez::daily::forbidden_interval_containment_counts(n,forbidden)`

元の区間数、一件解除後に得られる最大数、各禁止区間の解除で増える区間数。 禁止区間は 0 始まり非空半開。重複した禁止も別項目として保持し、片方だけ除いても同じ禁止は残る。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・空間（$M$ 個の禁止）。

## 使用例

~~~cpp
#include "daily/algorithm/ForbiddenIntervalContainmentCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=forbidden_interval_containment_counts(3,{ {0,2},{1,3} }); assert(p.base==3 && p.best==4);
}
~~~

## 成立する理由

左端を右から走査し、開始点が現在位置以上の全禁止の右端から最小・二番目を保つ。選べる右端は最小の禁止終了点の直前まで。最小の一項を除いたときだけ、二番目まで延ばせる。

**関連問題：** [ABC377D](https://atcoder.jp/contests/abc377/tasks/abc377_d)
