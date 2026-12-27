---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeAddMonotoneSplitPeak.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeAddMonotoneSplitPeak.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RangeAddMonotoneSplitPeak.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeAddMonotoneSplitPeak.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeAddMonotoneSplitPeak.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass RangeAddMonotoneSplitPeak {\n  using\
    \ I = std::int64_t;\n  I initial_ = 0, rise_ = 0;\n  std::vector<I> d_;\n  static\
    \ I plus(I x, I y) {\n    if ((y > 0 && x > std::numeric_limits<I>::max() - y)\
    \ ||\n        (y < 0 && x < std::numeric_limits<I>::min() - y)) {\n      throw\
    \ std::overflow_error(\"monotone split accumulator\");\n    }\n    return x +\
    \ y;\n  }\n\npublic:\n  explicit RangeAddMonotoneSplitPeak(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.empty()) {\n      throw std::invalid_argument(\"empty array\");\n    }\n\
    \    d_.resize(a.size());\n    initial_ = a[0];\n    for (int i = 1; i < (int)a.size();\
    \ ++i) {\n      d_[i] = static_cast<I>(a[i]) - a[i - 1];\n      rise_ += std::max<I>(0,\
    \ d_[i]);\n    }\n  }\n  void add(int l, int r, int delta) {\n    if (l < 0 ||\
    \ r < l || r > (int)d_.size()) {\n      throw std::out_of_range(\"invalid range\"\
    );\n    }\n    if (l == r) {\n      return;\n    }\n    I a0 = l ? initial_ :\
    \ plus(initial_, delta), rise = rise_;\n    std::array<std::pair<int, I>, 2> uv{};\n\
    \    int cnt = 0;\n    if (l) {\n      uv[cnt++] = {l, plus(d_[l], delta)};\n\
    \    }\n    if (r < (int)d_.size()) {\n      uv[cnt++] = {r, plus(d_[r], -static_cast<I>(delta))};\n\
    \    }\n    for (int i = 0; i < cnt; ++i) {\n      rise -= std::max<I>(0, d_[uv[i].first]);\n\
    \    }\n    for (int i = 0; i < cnt; ++i) {\n      rise = plus(rise, std::max<I>(0,\
    \ uv[i].second));\n    }\n    (void)plus(a0, rise);\n    for (int i = 0; i < cnt;\
    \ ++i) {\n      d_[uv[i].first] = uv[i].second;\n    }\n    initial_ = a0;\n \
    \   rise_ = rise;\n  }\n  I minimum_peak() const {\n    I sum = plus(initial_,\
    \ rise_);\n    return sum / 2 + (sum % 2 > 0);\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RangeAddMonotoneSplitPeak.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeAddMonotoneSplitPeak.hpp
layout: document
title: "\u533A\u9593\u52A0\u7B97\u5F8C\u306B\u5897\u52A0\u5217\u3068\u6E1B\u5C11\u5217\
  \u3078\u5206\u3051\u308B\u3068\u304D\u306E\u6700\u5C0F\u30D4\u30FC\u30AF\u3092\u5F97\
  \u308B"
---

整数列 $A_i=B_i+C_i$ で $B$ を非減少、$C$ を非増加にする。区間加算のたびに、両列全体の最大値をどこまで下げられるか求める。

## API

`eez::daily::RangeAddMonotoneSplitPeak(a); add(l,r,x); minimum_peak()`

現在の最適最大値。元列や二つの分解列を毎回再計算しない。 初期列は非空の int。半開区間に int を加える。保持する差・正差和・先頭値との合計の int64_t 範囲を超える更新は適用せず overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、更新・取得 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeAddMonotoneSplitPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeAddMonotoneSplitPeak p({1,3,2}); assert(p.minimum_peak()==2); p.add(1,3,2); assert(p.minimum_peak()==3);
}
~~~

## 成立する理由

正の隣接差は必ず $B$ が吸収する。正の差のみを $B$ に割り当てると $B_{N-1}+C_0=A_0+\sum\max(0,A_i-A_{i-1})$ が最小。初期値の振り分けを変えて両端を均衡させれば、その半分の天井を達成する。区間加算は境界二差だけに作用する。

**関連問題：** [CF1406D](https://codeforces.com/contest/1406/problem/D)
