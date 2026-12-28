---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPhaseSegmentAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPhaseSegmentAssignment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedPhaseSegmentAssignment.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPhaseSegmentAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPhaseSegmentAssignment.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct PhaseSegmentAssignment {\n  std::int64_t score;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<PhaseSegmentAssignment>\nordered_phase_segment_assignment(const\
    \ std::vector<std::vector<int>> &scores) {\n  using I = std::int64_t;\n  if (scores.empty())\
    \ {\n    return PhaseSegmentAssignment{0, {}};\n  }\n  auto size = scores[0].size();\n\
    \  for (const auto &s : scores) {\n    if (s.size() != size) {\n      throw std::invalid_argument(\"\
    unequal phase lengths\");\n    }\n  }\n  if (scores.size() > size) {\n    return\
    \ std::nullopt;\n  }\n  if (size > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int k =\
    \ int(scores.size()), n = int(size);\n  std::vector<std::vector<bool>> begin(k,\
    \ std::vector<bool>(n));\n  std::vector<std::optional<I>> dp(k);\n  for (int i\
    \ = 0; i < n; ++i) {\n    for (int j = std::min(i, k - 1); j >= 0; --j) {\n  \
    \    std::optional<I> move = j ? dp[j - 1] : (i == 0 ? std::optional<I>(0) : std::nullopt);\n\
    \      if (move && (!dp[j] || *move > *dp[j])) {\n        dp[j] = move;\n    \
    \    begin[j][i] = true;\n      }\n      if (dp[j]) {\n        *dp[j] += scores[j][i];\n\
    \      }\n    }\n  }\n  PhaseSegmentAssignment out{*dp[k - 1], std::vector<int>(k)};\n\
    \  int j = k - 1;\n  out.ends[j] = n;\n  for (int i = n; i-- > 0 && j > 0;) {\n\
    \    if (begin[j][i]) {\n      --j;\n      out.ends[j] = i;\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedPhaseSegmentAssignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedPhaseSegmentAssignment.hpp
layout: document
title: "\u56FA\u5B9A\u9806\u306E\u5C40\u9762\u306B\u975E\u7A7A\u533A\u9593\u3092\u4E00\
  \u3064\u305A\u3064\u5272\u5F53\u3066\u308B\u6700\u9069\u5207\u308C\u76EE\u3092\u6C42\
  \u3081\u308B"
---

局面別の得点列が与えられる。全位置を各局面に順番に、非空の連続区間として割り当てて得点和を最大化する。

## API

`eez::daily::ordered_phase_segment_assignment(scores)`

score と各局面の半開終端 ends。位置より局面が多ければ nullopt。 各行が一局面で幅は共通。得点は負も可。空の得点表は空割当。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 局面数 $K$・列長 $N$ に対し $O(KN)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPhaseSegmentAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ordered_phase_segment_assignment({ {4,0,0},{0,3,7} }); assert(q && q->score==14 && q->ends.front()==1);
}
~~~

## 成立する理由

位置 i を局面 j に入れる場合、前の位置は同じ局面かその一つ前だけ。二者のよい方に得点を足し、局面を開始した遷移を記録すれば全ての切れ目を復元できる。

**関連問題：** [ABC438D](https://atcoder.jp/contests/abc438/tasks/abc438_d)
