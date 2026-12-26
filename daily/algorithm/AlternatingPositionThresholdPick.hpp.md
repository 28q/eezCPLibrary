---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_24.cpp
    title: tests/sequence_transforms/range2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPositionThresholdPick.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingPositionThresholdPick.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingPositionThresholdPick.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingPositionThresholdPick.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPositionThresholdPick.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct AlternatingPositionPick {\n  int threshold, parity;\n  std::vector<int>\
    \ indices;\n};\ninline AlternatingPositionPick alternating_position_threshold_pick(const\
    \ std::vector<int> &a,\n                                                     \
    \              int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  if (k < 2 || k > n) {\n    throw std::invalid_argument(\"\
    need 2 through n positions\");\n  }\n  auto keys = a;\n  std::sort(keys.begin(),\
    \ keys.end());\n  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());\n\
    \  auto test = [&](int t, int p, std::vector<int> *out) {\n    int ct = 0;\n \
    \   for (int i = 0; i < n && ct < k; ++i) {\n      if (ct % 2 != p || a[i] <=\
    \ t) {\n        ++ct;\n        if (out) {\n          out->push_back(i);\n    \
    \    }\n      }\n    }\n    return ct == k;\n  };\n  int lo = -1, hi = (int)keys.size()\
    \ - 1;\n  while (hi - lo > 1) {\n    int m = (hi + lo) / 2;\n    if (test(keys[m],\
    \ 0, nullptr) || test(keys[m], 1, nullptr)) {\n      hi = m;\n    } else {\n \
    \     lo = m;\n    }\n  }\n  AlternatingPositionPick out{keys[hi], 0, {}};\n \
    \ if (!test(out.threshold, 0, nullptr)) {\n    out.parity = 1;\n  }\n  test(out.threshold,\
    \ out.parity, &out.indices);\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingPositionThresholdPick.hpp
  requiredBy:
  - tests/sequence_transforms/range2_24.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingPositionThresholdPick.hpp
layout: document
title: "\u90E8\u5206\u5217\u306E\u4EA4\u4E92\u306E\u4F4D\u7F6E\u3060\u3051\u306B\u304B\
  \u304B\u308B\u4E0A\u9650\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

長さ $K$ の部分列を残す。奇数順位に並ぶ値の最大と偶数順位に並ぶ値の最大のうち、小さい方を最小化する。選ぶ位置も求める。

## API

`eez::daily::alternating_position_threshold_pick(a,k)`

最適値、選んだ0始まり添字、上限を課した順位の偶奇。 空の順位集合の最大を避けるため $2\le K\le N$。0始まり順位の偶奇を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingPositionThresholdPick.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_position_threshold_pick({5,1,5,1},4); assert(p.threshold==1 && p.parity==1);
}
~~~

## 成立する理由

しきい値と制約する側を決めたら、次の順位が自由か、値がしきい値以下なら最初の要素を取ってよい。後ろの候補を最大限残せるからである。どちらかの偶奇で十分な長さを取れる最小しきい値を二分する。

**関連問題：** [CF1370D](https://codeforces.com/contest/1370/problem/D)
