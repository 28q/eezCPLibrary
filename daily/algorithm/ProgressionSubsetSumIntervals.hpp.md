---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProgressionSubsetSumIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProgressionSubsetSumIntervals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ProgressionSubsetSumIntervals.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProgressionSubsetSumIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProgressionSubsetSumIntervals.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ProgressionSumRanges {\n  std::int64_t\
    \ step;\n  std::map<std::int64_t, std::vector<std::pair<std::int64_t, std::int64_t>>>\
    \ quotients;\n  std::uint64_t distinct;\n};\ninline ProgressionSumRanges progression_subset_sum_intervals(int\
    \ n, int first, int delta) {\n  using I = std::int64_t;\n  if (n < 0 || n > 1000000)\
    \ {\n    throw std::invalid_argument(\"length must be 0..1000000\");\n  }\n  if\
    \ (delta == 0) {\n    I s = first < 0 ? -I(first) : I(first);\n    if (!s) {\n\
    \      return {1, {{0, {{0, 0}}}}, 1};\n    }\n    return {s, {{0, {{first > 0\
    \ ? 0 : -I(n), first > 0 ? I(n) : 0}}}}, std::uint64_t(n) + 1};\n  }\n  I d =\
    \ delta > 0 ? I(delta) : -I(delta);\n  ProgressionSumRanges out{d, {}, 0};\n \
    \ for (int k = 0; k <= n; ++k) {\n    I bias = I(k) * first, rem = bias % d;\n\
    \    if (rem < 0) {\n      rem += d;\n    }\n    I q = (bias - rem) / d, lo =\
    \ I(k) * (k - 1) / 2, hi = I(k) * (2 * I(n) - k - 1) / 2;\n    if (delta < 0)\
    \ {\n      I z = lo;\n      lo = -hi;\n      hi = -z;\n    }\n    out.quotients[rem].emplace_back(q\
    \ + lo, q + hi);\n  }\n  for (auto &kv : out.quotients) {\n    auto &v = kv.second;\n\
    \    std::sort(v.begin(), v.end());\n    std::size_t s = 0;\n    for (auto [l,\
    \ r] : v) {\n      if (s && l <= v[s - 1].second + 1) {\n        v[s - 1].second\
    \ = std::max(r, v[s - 1].second);\n      } else {\n        v[s++] = {l, r};\n\
    \      }\n    }\n    v.resize(s);\n    for (auto [l, r] : v) {\n      out.distinct\
    \ += std::uint64_t(r - l + 1);\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProgressionSubsetSumIntervals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProgressionSubsetSumIntervals.hpp
layout: document
title: "\u7B49\u5DEE\u6570\u5217\u306E\u90E8\u5206\u96C6\u5408\u548C\u3092\u5270\u4F59\
  \u3054\u3068\u306E\u533A\u9593\u306B\u5206\u89E3\u3059\u308B"
---

初項 $A$、公差 $D$、長さ $N$ の等差数列から部分集合を選ぶ。可能な和の全体を圧縮して表し、異なる和の数を求める。

## API

`eez::daily::progression_subset_sum_intervals(n,first,delta)`

distinct は個数、quotients[r] は閉区間 [l,h] の列。各整数和は r+step×q（q が区間内）。 空部分集合も含む。$0\le N\le10^6$。符号反転を自由に選んだ全体和の種類数も distinct に等しい。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ProgressionSubsetSumIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=progression_subset_sum_intervals(3,1,1); assert(q.distinct==7 && q.quotients.at(0).front().second==6);
}
~~~

## 成立する理由

k 個選ぶと添字和は先頭 k 個と末尾 k 個の和の間の整数をすべて取る。選択位置を1ずつ右へずらして両端をつなげるためである。各 k で和の剰余が固定されるため、同じ剰余の商区間を併合する。

**関連問題：** [ABC147F](https://atcoder.jp/contests/abc147/tasks/abc147_f)
