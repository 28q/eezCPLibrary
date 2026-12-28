---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedNondecreasingRuns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedNondecreasingRuns.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ContainedNondecreasingRuns.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedNondecreasingRuns.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedNondecreasingRuns.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\nnamespace eez::daily {\n\
    class ContainedNondecreasingRuns {\n  std::vector<int> end_;\n  std::vector<std::int64_t>\
    \ prefix_;\n\npublic:\n  explicit ContainedNondecreasingRuns(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    int\
    \ n = int(a.size());\n    end_.resize(n);\n    prefix_.resize(n + 1);\n    for\
    \ (int i = n - 1; i >= 0; --i) {\n      end_[i] = i + 1 < n && a[i] <= a[i + 1]\
    \ ? end_[i + 1] : i + 1;\n    }\n    int w = 0;\n    for (int i = 0; i < n; ++i)\
    \ {\n      w = i && a[i - 1] <= a[i] ? w + 1 : 1;\n      prefix_[i + 1] = prefix_[i]\
    \ + w;\n    }\n  }\n  std::int64_t count(int l, int r) const {\n    if (l < 0\
    \ || l > r || r > int(end_.size())) {\n      throw std::out_of_range(\"invalid\
    \ range\");\n    }\n    if (l == r) {\n      return 0;\n    }\n    int e = std::min(r,\
    \ end_[l]);\n    std::int64_t t = e - l;\n    return t * (t + 1) / 2 + prefix_[r]\
    \ - prefix_[e];\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ContainedNondecreasingRuns.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContainedNondecreasingRuns.hpp
layout: document
title: "\u6307\u5B9A\u7BC4\u56F2\u306E\u4E2D\u306E\u975E\u6E1B\u5C11\u533A\u9593\u6570\
  \u3092\u5B9A\u6570\u6642\u9593\u3067\u6C42\u3081\u308B"
---

整数列を前処理し、指定した半開範囲内に完全に含まれる非空非減少連続区間の個数を求める。

## API

`eez::daily::ContainedNondecreasingRuns(a).count(l,r)`

count(l,r) は int64_t。空区間は0。範囲外は out_of_range。

**計算量：** 構築 $O(N)$ 時間・空間、照会 $O(1)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/ContainedNondecreasingRuns.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ContainedNondecreasingRuns q({3,1,2}); assert(q.count(0,3)==4);
}
~~~

## 成立する理由

各左端からの極大非減少ランの終点と、各右端で終わるランの長さの累積和を持つ。左端のランだけ三角数で数え、それ以降のランの寄与は累積差で足す。

**関連問題：** [LC3748](https://leetcode.com/problems/count-stable-subarrays/)
