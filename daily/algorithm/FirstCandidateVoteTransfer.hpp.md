---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_32.cpp
    title: tests/sequence_transforms/range2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCandidateVoteTransfer.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstCandidateVoteTransfer.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FirstCandidateVoteTransfer.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstCandidateVoteTransfer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCandidateVoteTransfer.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<int> first_candidate_vote_transfer(const std::vector<int> &a,\
    \ int undecided) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (undecided\
    \ < 0) {\n    throw std::invalid_argument(\"negative undecided\");\n  }\n  if\
    \ (a.empty()) {\n    return {};\n  }\n  using I = std::int64_t;\n  int n = (int)a.size(),\
    \ winner = 0;\n  I largest = -1;\n  for (int i = 0; i < n; ++i) {\n    if (a[i]\
    \ < 0) {\n      throw std::invalid_argument(\"negative votes\");\n    }\n    I\
    \ v = I(a[i]) + (i == 0 ? undecided : 0);\n    if (v > largest) {\n      largest\
    \ = v;\n      winner = i;\n    }\n  }\n  I s = undecided;\n  std::vector<int>\
    \ out(n);\n  for (int i = 0; i < n; ++i) {\n    s += a[i];\n    out[i] = i ==\
    \ winner ? 0 : i + (s < largest);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstCandidateVoteTransfer.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstCandidateVoteTransfer.hpp
layout: document
title: "\u9664\u5916\u3057\u305F\u8981\u7D20\u306E\u5024\u3092\u6700\u5DE6\u6B8B\u5B58\
  \u8981\u7D20\u306B\u52A0\u3048\u308B\u64CD\u4F5C\u3067\u6700\u5927\u5024\u306B\u3059\
  \u308B\u6700\u5C0F\u9664\u5916\u6570"
---

非負整数列と初期加算値が与えられる。要素を除外するとその値が加算値に加わり、加算値の全量を最左残存要素に加える。同値最大なら添字最小を優先し、各添字が選ばれるための最小除外数を求める。

## API

`eez::daily::first_candidate_vote_transfer(votes,undecided)`

各候補の必要除外人数を元順に返す。本人は除外できない。 得票と未定票は非負 int。空の候補列にも対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力を除く追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/FirstCandidateVoteTransfer.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((first_candidate_vote_transfer({3,0,4},1)==std::vector<int>{0,1,2}));
}
~~~

## 成立する理由

初期勝者の答えは 0。他の候補は自分より前を全員除かなければ未定票を得られず、強いライバルを消しても票は前の候補に集まる。前を消した時点で票数が足りなければ、残った最多得票者をさらに一人除けばよい。

**関連問題：** [CF1978D](https://codeforces.com/contest/1978/problem/D)
