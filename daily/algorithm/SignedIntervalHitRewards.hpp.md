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
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedIntervalHitRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedIntervalHitRewards.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SignedIntervalHitRewards.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedIntervalHitRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SignedIntervalHitRewards.hpp.html\n\
    #pragma once\n#include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct SignedIntervalHitPlan {\n  std::int64_t score;\n  std::vector<int>\
    \ points;\n};\ninline SignedIntervalHitPlan\nsigned_interval_hit_rewards(int n,\
    \ const std::vector<std::array<int, 3>> &ranges) {\n  if (n < 0) {\n    throw\
    \ std::invalid_argument(\"negative length\");\n  }\n  if (n > std::numeric_limits<int>::max()\
    \ / 2 ||\n      ranges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many intervals or positions\");\n\
    \  }\n  using I = std::int64_t;\n  using P = std::pair<I, int>;\n  std::vector<std::vector<std::pair<int,\
    \ int>>> end(n + 1);\n  for (auto [l, r, w] : ranges) {\n    if (l < 0 || l >=\
    \ r || r > n) {\n      throw std::out_of_range(\"invalid interval\");\n    }\n\
    \    end[r].push_back({l, w});\n  }\n  constexpr I neg = std::numeric_limits<I>::min();\n\
    \  auto op = [](P a, P b) { return std::max(a, b); };\n  auto map = [](I w, P\
    \ s) {\n    if (s.first != std::numeric_limits<I>::min()) {\n      s.first +=\
    \ w;\n    }\n    return s;\n  };\n  auto compose = [](I a, I b) { return a + b;\
    \ };\n  std::vector<P> init(n + 1, {neg, -1});\n  init[0] = {0, 0};\n  auto tree\
    \ = make_lazy_segment_tree<I>(std::move(init), P{neg, -1}, op, map, compose);\n\
    \  std::vector<int> parent(n + 1);\n  for (int i = 1; i <= n; ++i) {\n    auto\
    \ best = tree.fold(0, i);\n    parent[i] = best.second;\n    tree.set(i, {best.first,\
    \ i});\n    for (auto [l, s] : end[i]) {\n      tree.apply(l + 1, i + 1, I(s));\n\
    \    }\n  }\n  auto [score, i] = tree.all_fold();\n  SignedIntervalHitPlan out{score,\
    \ {}};\n  for (; i; i = parent[i]) {\n    out.points.push_back(i - 1);\n  }\n\
    \  std::reverse(out.points.begin(), out.points.end());\n  return out;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SignedIntervalHitRewards.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedIntervalHitRewards.hpp
layout: document
title: "\u4E00\u70B9\u4EE5\u4E0A\u3092\u9078\u3093\u3060\u533A\u9593\u306E\u7B26\u53F7\
  \u4ED8\u304D\u5831\u916C\u3092\u6700\u5927\u306B\u3059\u308B"
---

列上の位置を任意個選ぶ。指定された各区間に選ばれた位置が一つでもあれば、その区間の報酬を一度得る。負の報酬を含めた総得点を最大化する。

## API

`eez::daily::signed_interval_hit_rewards(n,intervals)`

最大報酬と達成する選択位置列を返す。何も選ばなくてもよい。 区間は空でない 0 始まり半開 {l,r,score}。同じ区間を複数登録した場合、それぞれ一度ずつ数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+M)\log N)$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SignedIntervalHitRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=signed_interval_hit_rewards(3,{ {0,2,5},{1,3,7},{1,2,-20} }); assert(q.score==12);
}
~~~

## 成立する理由

最後に選んだ位置を状態とし、右端を左から走査する。新位置を選ぶ状態は直前全体の最大から始める。その右端で終わる区間報酬は、最後の選択点が区間内の状態すべてに一括加算する。

**関連問題：** [AtCoder DP W](https://atcoder.jp/contests/dp/tasks/dp_w)
