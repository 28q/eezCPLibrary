---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingParticipation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestIncreasingParticipation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LongestIncreasingParticipation.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestIncreasingParticipation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingParticipation.hpp.html\n\
    #pragma once\n#include \"LongestIncreasingSubsequence.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct IncreasingParticipation\
    \ {\n  int length;\n  std::vector<int> kind, rank;\n};\ninline IncreasingParticipation\
    \ longest_increasing_participation(const std::vector<int> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  int n = (int)a.size();\n \
    \ IncreasingParticipation out{0, std::vector<int>(n), std::vector<int>(n)};\n\
    \  if (!n) {\n    return out;\n  }\n  auto left = longest_increasing_subsequence(a);\n\
    \  std::vector<int> rev(a.rbegin(), a.rend());\n  auto right = longest_increasing_subsequence(rev,\
    \ LisOrder::strict, std::greater<int>{});\n  out.length = int(left.indices.size());\n\
    \  std::vector<int> per(out.length + 1);\n  for (int i = 0; i < n; ++i) {\n  \
    \  int l = int(left.ending_length[i]), r = int(right.ending_length[n - 1 - i]);\n\
    \    out.rank[i] = l;\n    if (l + r - 1 == out.length) {\n      out.kind[i] =\
    \ 1;\n      ++per[l];\n    }\n  }\n  for (int i = 0; i < n; ++i) {\n    if (out.kind[i]\
    \ && per[out.rank[i]] == 1) {\n      out.kind[i] = 2;\n    }\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  isVerificationFile: false
  path: daily/algorithm/LongestIncreasingParticipation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestIncreasingParticipation.hpp
layout: document
title: "\u5404\u6DFB\u5B57\u304C\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\u306B\u542B\
  \u307E\u308C\u308B\u304B\u3092\u5168\u4EF6\u5206\u985E\u3059\u308B"
---

整数列について、各要素を最長狭義増加部分列の「どれにも使えない」「一部に使える」「必ず使う」に分類する。

## API

`eez::daily::longest_increasing_participation(a)`

最長長、各添字の状態（0,1,2）、終点としたときの増加列長を返す。 同じ値でも添字は区別する。必須点を一つ消すと最長長が 1 小さくなる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LongestIncreasingParticipation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=longest_increasing_participation({1,3,2,4}); assert((q.kind==std::vector<int>{2,1,1,2}));
}
~~~

## 成立する理由

各位置で終わる増加列長と、そこから始まる増加列長を左右から求める。二つの長さの和から 1 を引いて最長長なら使用可能。同じ到達長を持つ使用可能な点が一つなら、どの最長列でもその順位にその点を選ぶ。

**関連問題：** [ABC354F](https://atcoder.jp/contests/abc354/tasks/abc354_f)
