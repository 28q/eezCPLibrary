---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_14.cpp
    title: tests/sequence_transforms/range2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedBlockSumCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedBlockSumCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/RankedBlockSumCuts.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedBlockSumCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedBlockSumCuts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct RankedSumCutPlan\
    \ {\n  std::int64_t value;\n  std::vector<int> starts;\n};\ninline RankedSumCutPlan\
    \ ranked_block_sum_cuts(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  L all = 0;\n  for (int x : a) {\n    all += x;\n  }\n  RankedSumCutPlan\
    \ ans{all, {}};\n  if (a.empty()) {\n    return ans;\n  }\n  ans.starts.push_back(0);\n\
    \  L suffix = all;\n  for (int i = 1; i < (int)a.size(); ++i) {\n    suffix -=\
    \ a[i - 1];\n    if (suffix > 0) {\n      if (ans.value > std::numeric_limits<L>::max()\
    \ - suffix) {\n        throw std::overflow_error(\"optimal weighted sum overflows\"\
    );\n      }\n      ans.value += suffix;\n      ans.starts.push_back(i);\n    }\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedBlockSumCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedBlockSumCuts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct RankedSumCutPlan\
    \ {\n  std::int64_t value;\n  std::vector<int> starts;\n};\ninline RankedSumCutPlan\
    \ ranked_block_sum_cuts(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  L all = 0;\n  for (int x : a) {\n    all += x;\n  }\n  RankedSumCutPlan\
    \ ans{all, {}};\n  if (a.empty()) {\n    return ans;\n  }\n  ans.starts.push_back(0);\n\
    \  L suffix = all;\n  for (int i = 1; i < (int)a.size(); ++i) {\n    suffix -=\
    \ a[i - 1];\n    if (suffix > 0) {\n      if (ans.value > std::numeric_limits<L>::max()\
    \ - suffix) {\n        throw std::overflow_error(\"optimal weighted sum overflows\"\
    );\n      }\n      ans.value += suffix;\n      ans.starts.push_back(i);\n    }\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedBlockSumCuts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedBlockSumCuts.hpp
layout: document
title: "\u533A\u9593\u756A\u53F7\u3092\u91CD\u307F\u3068\u3059\u308B\u533A\u9593\u548C\
  \u3092\u6700\u5927\u306B\u5206\u5272\u3059\u308B"
---

整数列を非空の連続ブロックに分ける。左から $j$ 番目のブロック和に $j$ を掛けた総和を最大化する。

## API

`eez::daily::ranked_block_sum_cuts(a)`

最大の重み付き和と実現するブロックの開始位置。 空列は零。最大値が `int64_t` に入らなければ `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedBlockSumCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ranked_block_sum_cuts({1,-3,7,-6,2,5}); assert(p.value==32 && p.starts.front()==0);
}
~~~

## 成立する理由

初期の一ブロックから、位置 $i$ に切れ目を加える効果は後方全体のブロック番号が一つ上がることだけ。各切れ目の利益が独立なので、正の接尾和の場所をすべて選べばよい。

**関連問題：** [CF1903C](https://codeforces.com/contest/1903/problem/C)
