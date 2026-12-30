---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_39.cpp
    title: tests/sequence_transforms/range2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdGiftMoodBatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdGiftMoodBatch.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThresholdGiftMoodBatch.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdGiftMoodBatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdGiftMoodBatch.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t> threshold_gift_mood_batch(const\
    \ std::vector<std::array<int, 3>> &g,\n                                      \
    \                     const std::vector<std::int64_t> &q) {\n  using I = std::int64_t;\n\
    \  if (std::max(g.size(), q.size()) > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"input too long\");\n  }\n  int n = int(g.size()),\
    \ U = 0;\n  std::vector<I> loss(n + 1);\n  for (int i = 0; i < n; ++i) {\n   \
    \ auto [p, a, b] = g[i];\n    if (std::min({p, a, b}) < 0) {\n      throw std::invalid_argument(\"\
    negative gift\");\n    }\n    if (I(p) + a > 2000000) {\n      throw std::length_error(\"\
    small mood bounds too large\");\n    }\n    U = std::max(U, p + a);\n    loss[i\
    \ + 1] = loss[i] + b;\n  }\n  std::vector<I> ans(q.size());\n  std::vector<std::vector<std::pair<int,\
    \ int>>> bucket(n + 1);\n  for (int j = 0; j < int(q.size()); ++j) {\n    I x\
    \ = q[j];\n    if (x < 0) {\n      throw std::invalid_argument(\"negative mood\"\
    );\n    }\n    if (x - U > loss.back()) {\n      ans[j] = x - loss.back();\n \
    \     continue;\n    }\n    int t = int(std::lower_bound(loss.begin(), loss.end(),\
    \ x - U) - loss.begin());\n    bucket[t].emplace_back(j, int(std::max<I>(0, x\
    \ - loss[t])));\n  }\n  std::vector<int> v(U + 1), w(U + 1);\n  for (int x = 0;\
    \ x <= U; ++x) {\n    v[x] = x;\n  }\n  for (int i = n;; --i) {\n    for (auto\
    \ [idx, x] : bucket[i]) {\n      ans[idx] = v[x];\n    }\n    if (i == 0) {\n\
    \      break;\n    }\n    auto [p, a, b] = g[i - 1];\n    for (int x = 0; x <=\
    \ U; ++x) {\n      w[x] = v[x <= p ? x + a : std::max(0, x - b)];\n    }\n   \
    \ v.swap(w);\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdGiftMoodBatch.hpp
  requiredBy:
  - tests/sequence_transforms/range2_39.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdGiftMoodBatch.hpp
layout: document
title: "\u95BE\u5024\u4ED8\u304D\u52A0\u7B97\u30FB\u6E1B\u7B97\uFF08\u4E0B\u96500\uFF09\
  \u306E\u5408\u6210\u95A2\u6570\u306E\u591A\u70B9\u8A55\u4FA1"
---

各写像は入力 x が指定閾値以下なら x+a、超えるなら max(0,x−b) に写す。順番に合成した値を、指定された複数の初期値について求める。

## API

`eez::daily::threshold_gift_mood_batch(gifts,initial)`

大きな開始値を前半の連続減算と小さい値の後半遷移に分けて一括評価する。 贈り物は {しきい値,増分,減分} の非負 int。初期値は非負 int64_t。$U=\max(P_i+A_i)$ の実装上限は 200 万。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NU+Q\log N+N+Q)$ 時間、$O(N+Q+U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdGiftMoodBatch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=threshold_gift_mood_batch({ {3,2,1},{3,2,1} },{0,3,10}); assert((q==std::vector<std::int64_t>{4,4,8}));
}
~~~

## 成立する理由

現在値が $U$ を超えている間は減算だけである。減少量の累積和から初めて小範囲に入る地点を求め、そこからは値が $[0,U]$ を出ない。末尾から遷移表を一行ずつ作り、その地点の質問だけを解決する。

**関連問題：** [ABC417D](https://atcoder.jp/contests/abc417/tasks/abc417_d)
