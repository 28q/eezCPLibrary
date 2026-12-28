---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IntervalCoverage.hpp
    title: "\u52D5\u7684\u533A\u9593\u88AB\u8986\uFF08\u9577\u3055\u30FB\u6700\u5927\
      \u91CD\u306A\u308A\u30FB\u70B9\u88AB\u8986\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingletonBearingWindowCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingletonBearingWindowCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingletonBearingWindowCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingletonBearingWindowCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingletonBearingWindowCounts.hpp.html\n\
    #pragma once\n#include \"../data-structure/IntervalCoverage.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ singleton_bearing_window_counts(const std::vector<int> &a) {\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  int n = int(a.size());\n  std::vector<int> bounds(n\
    \ + 1), out;\n  std::iota(bounds.begin(), bounds.end(), 0);\n  IntervalCoverage<int>\
    \ active(std::move(bounds));\n  std::map<int, std::pair<int, int>> last;\n  for\
    \ (int i = 0; i < n; ++i) {\n    auto &z = last.try_emplace(a[i], -1, -1).first->second;\n\
    \    auto [p, q] = z;\n    if (p >= 0) {\n      active.erase_one(q + 1, p + 1);\n\
    \    }\n    active.insert(p + 1, i + 1);\n    z = {i, p};\n    out.push_back(int(active.union_length()));\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/IntervalCoverage.hpp
  isVerificationFile: false
  path: daily/algorithm/SingletonBearingWindowCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingletonBearingWindowCounts.hpp
layout: document
title: "\u4E00\u5EA6\u3060\u3051\u73FE\u308C\u308B\u5024\u3092\u6301\u3064\u533A\u9593\
  \u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
---

整数列の各右端に対して、ちょうど一度だけ出現する値が少なくとも一つある連続区間の個数を求める。

## API

`eez::daily::singleton_bearing_window_counts(a)`

出力 [r] は r を含み r で終わる合法区間数。 同じ区間に一度だけ登場する値が複数あっても1回。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingletonBearingWindowCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((singleton_bearing_window_counts({1,1,2})==std::vector<int>{1,1,3}));
}
~~~

## 成立する理由

値ごとに、直近の出現を含みその前の出現を含まない左端区間を一つ持つ。右端を進めると一つの値の左端区間だけが置換される。既存の区間被覆木でその和集合の長さを保つ。

**関連問題：** [ABC346G](https://atcoder.jp/contests/abc346/tasks/abc346_g)
