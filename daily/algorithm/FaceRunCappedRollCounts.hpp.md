---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_46.cpp
    title: tests/sequence_transforms/range2_46.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FaceRunCappedRollCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceRunCappedRollCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FaceRunCappedRollCounts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceRunCappedRollCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FaceRunCappedRollCounts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct FaceRollTotals {\n  int total;\n  std::vector<int> ending;\n};\ninline\
    \ FaceRollTotals face_run_capped_roll_counts(int n, const std::vector<int> &cap)\
    \ {\n  using I = std::int64_t;\n  constexpr int mod = 1000000007;\n  if (n < 0)\
    \ {\n    throw std::invalid_argument(\"negative length\");\n  }\n  if (n > std::numeric_limits<int>::max()\
    \ / 2 ||\n      cap.size() > std::size_t(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"dimension too large\");\n  }\n  for (int r\
    \ : cap) {\n    if (r < 0) {\n      throw std::invalid_argument(\"negative cap\"\
    );\n    }\n  }\n  std::vector<int> total(n + 1);\n  total[0] = 1;\n  std::vector<std::vector<int>>\
    \ end(cap.size(), std::vector<int>(n + 1));\n  for (int t = 1; t <= n; ++t) {\n\
    \    I sum = 0;\n    for (std::size_t j = 0; j < cap.size(); ++j) {\n      I count\
    \ = total[t - 1];\n      if (cap[j] < t) {\n        int z = t - 1 - cap[j];\n\
    \        count -= I(total[z]) - end[j][z];\n      }\n      end[j][t] = int((count\
    \ + mod) % mod);\n      sum += end[j][t];\n    }\n    total[t] = int(sum % mod);\n\
    \  }\n  std::vector<int> ends;\n  for (const auto &x : end) {\n    ends.push_back(x[n]);\n\
    \  }\n  return {total[n], ends};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FaceRunCappedRollCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FaceRunCappedRollCounts.hpp
layout: document
title: "\u5404\u8A18\u53F7\u306E\u6700\u5927\u9023\u7D9A\u51FA\u73FE\u56DE\u6570\u5236\
  \u7D04\u3092\u6E80\u305F\u3059\u5217\u6570"
---

各記号 j に最大連続出現長 R[j] が与えられる。長さ N の列で全制約を満たす総数と末尾記号別内訳を求める。

## API

`eez::daily::face_run_capped_roll_counts(n,cap)`

total と ending[j] を $10^9+7$ で割った非負剰余として返す。 上限 0 の面は使えない。長さ 0 の列は 1 通りで最後の面はない。負の長さ・上限は invalid_argument。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NS+N+S)$ 時間・空間（$S$ は面数、どちらも正なら $O(NS)$）。

## 使用例

~~~cpp
#include "daily/algorithm/FaceRunCappedRollCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=face_run_capped_roll_counts(3,{1,1}); assert(q.total==2 && q.ending[0]==1);
}
~~~

## 成立する理由

最後に面 $j$ を付けるとき、不正になるのは直前の末尾に既にその面が $R_j$ 回並ぶ場合。そこから末尾を除いた列は空または別の面で終わる。この数だけを、長さ $N-1$ の全候補から引く。

**関連問題：** [LC1223](https://leetcode.com/problems/dice-roll-simulation/)
