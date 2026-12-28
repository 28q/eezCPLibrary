---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_55.cpp
    title: tests/sequence_transforms/range2_55.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctRewardPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctRewardPartition.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctRewardPartition.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctRewardPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctRewardPartition.hpp.html\n\
    #pragma once\n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct DistinctRewardCuts {\n  int score;\n  std::vector<int> ends;\n};\ninline\
    \ std::optional<DistinctRewardCuts> distinct_reward_partition(const std::vector<int>\
    \ &a,\n                                                                   int\
    \ k) {\n  if (k < 0) {\n    throw std::invalid_argument(\"negative block count\"\
    );\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {\n\
    \    throw std::length_error(\"sequence too long\");\n  }\n  int n = int(a.size());\n\
    \  if (k > n || (!k && n)) {\n    return std::nullopt;\n  }\n  using P = std::pair<int,\
    \ int>;\n  std::vector<int> previous(n), dp(n + 1, -1);\n  dp[0] = 0;\n  std::map<int,\
    \ int> last;\n  for (int i = 0; i < n; i++) {\n    auto it = last.find(a[i]);\n\
    \    previous[i] = it == last.end() ? -1 : it->second;\n    last[a[i]] = i;\n\
    \  }\n  std::vector<std::vector<int>> cut(k, std::vector<int>(n + 1));\n  for\
    \ (int t = 0; t < k; ++t) {\n    std::vector<P> values;\n    for (int j = 0; j\
    \ < n; ++j) {\n      values.emplace_back(dp[j], j);\n    }\n    auto tree = make_lazy_segment_tree<int>(\n\
    \        std::move(values), P{-1, -1}, [](P x, P y) { return std::max(x, y); },\n\
    \        [](int f, P x) {\n          if (x.first >= 0) {\n            x.first\
    \ += f;\n          }\n          return x;\n        },\n        [](int x, int y)\
    \ { return x + y; });\n    std::fill(dp.begin(), dp.end(), -1);\n    for (int\
    \ r = 0; r < n; ++r) {\n      tree.apply(previous[r] + 1, r + 1, 1);\n      auto\
    \ [v, j] = tree.fold(0, r + 1);\n      dp[r + 1] = v;\n      cut[t][r + 1] = j;\n\
    \    }\n  }\n  DistinctRewardCuts out{dp[n], std::vector<int>(k)};\n  for (int\
    \ t = k, j = n; t-- > 0;) {\n    out.ends[t] = j;\n    j = cut[t][j];\n  }\n \
    \ return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DistinctRewardPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctRewardPartition.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u5024\u306E\u7A2E\u985E\u6570\u306E\u548C\u304C\u6700\
  \u5927\u306E\u5206\u5272\u3092\u6C42\u3081\u308B"
---

整数列を $K$ 個の非空連続区間に分け、各区間に含まれる異なる値の種類数の総和を最大化する。

## API

`eez::daily::distinct_reward_partition(a,k)`

score と昇順の半開終端 ends。分割不可能なら nullopt。 空列を0区間に分ける方法を許す。負の区間数は不可。列長は INT_MAX/4 以下。

**計算量：** $O((K+1)N\log N)$ 時間、復元を含め $O((K+1)N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctRewardPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=distinct_reward_partition({1,2,1,2},2); assert(q && q->score==4 && q->ends.front()==2);
}
~~~

## 成立する理由

右端に値を追加したとき、その値の直前出現より後を区間開始にする候補だけ種類数が1増える。前段DPの各切れ目候補に範囲加算し、最大値と対応する切れ目を取得する。

**関連問題：** [ABC397F](https://atcoder.jp/contests/abc397/tasks/abc397_f)
