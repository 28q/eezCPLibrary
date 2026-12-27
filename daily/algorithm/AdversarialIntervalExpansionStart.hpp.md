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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialIntervalExpansionStart.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialIntervalExpansionStart.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdversarialIntervalExpansionStart.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialIntervalExpansionStart.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialIntervalExpansionStart.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct AdversarialExpansionStart {\n  std::int64_t initial = 0;\n  int start =\
    \ -1;\n};\ninline AdversarialExpansionStart adversarial_interval_expansion_start(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (!n) {\n    return {};\n  }\n\
    \  std::vector<I> suffix(n + 1, 0);\n  for (int i = n - 1; i >= 0; --i) {\n  \
    \  if (a[i] < 0) {\n      throw std::invalid_argument(\"negative threshold\");\n\
    \    }\n    suffix[i] = std::max(suffix[i + 1], static_cast<I>(a[i]) + i);\n \
    \ }\n  AdversarialExpansionStart out{std::numeric_limits<I>::max(), -1};\n  I\
    \ left = 0;\n  for (int i = 0; i < n; ++i) {\n    I v = std::max({static_cast<I>(a[i]),\
    \ left, suffix[i + 1]});\n    if (v < out.initial) {\n      out = {v, i};\n  \
    \  }\n    left = std::max(left, static_cast<I>(a[i]) + n - 1 - i);\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdversarialIntervalExpansionStart.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialIntervalExpansionStart.hpp
layout: document
title: "\u3069\u306E\u96A3\u304B\u3089\u9806\u306B\u5E83\u304C\u3063\u3066\u3082\u5FC5\
  \u8981\u5024\u306B\u5C4A\u304F\u6700\u5C0F\u521D\u671F\u91CF\u3092\u6C42\u3081\u308B"
---

列の始点を一つ選び、処理済み区間の左右どちらかの隣へ一箇所ずつ進める。配れる値は一箇所ごとに一ずつ減る。どんな順序でも各点の必要値を満たす最小初期量を求める。

## API

`eez::daily::adversarial_interval_expansion_start(a)`

最少初期量と達成する開始位置。空列は (0,−1)。 必要値は非負の int。最初の点に初期量をそのまま配る。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdversarialIntervalExpansionStart.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adversarial_interval_expansion_start({1,10,1}); assert(p.initial==10 && p.start==1);
}
~~~

## 成立する理由

始点より左の点 $j$ は右側を先に全て処理すると最も遅く、0始まりで $N-1-j$ 手目。右側の点なら同様に最遅は $j$ 手目。これらの制約の最大を接頭・接尾でまとめれば各始点を定数時間で比較できる。

**関連問題：** [CF1901D](https://codeforces.com/contest/1901/problem/D)
