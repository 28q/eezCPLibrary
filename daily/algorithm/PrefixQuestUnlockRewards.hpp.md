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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixQuestUnlockRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixQuestUnlockRewards.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrefixQuestUnlockRewards.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixQuestUnlockRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixQuestUnlockRewards.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct PrefixQuestRewards {\n  std::int64_t score;\n  int first_count,\
    \ repeat_index, repeat_count;\n};\ninline PrefixQuestRewards prefix_quest_unlock_rewards(const\
    \ std::vector<std::pair<int, int>> &a,\n                                     \
    \                 int limit) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (limit\
    \ < 0) {\n    throw std::invalid_argument(\"negative limit\");\n  }\n  using I\
    \ = std::int64_t;\n  PrefixQuestRewards best{0, 0, -1, 0};\n  I prefix = 0;\n\
    \  int top = -1;\n  for (int i = 0; i < (int)a.size(); ++i) {\n    auto [v, w]\
    \ = a[i];\n    if (v < 0 || w < 0) {\n      throw std::invalid_argument(\"negative\
    \ reward\");\n    }\n    if (i >= limit) {\n      continue;\n    }\n    prefix\
    \ += v;\n    if (top < 0 || a[top].second < w) {\n      top = i;\n    }\n    int\
    \ repeat = a[top].second ? limit - i - 1 : 0;\n    I score = prefix + I(repeat)\
    \ * a[top].second;\n    if (score > best.score) {\n      best = {score, i + 1,\
    \ repeat ? top : -1, repeat};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixQuestUnlockRewards.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixQuestUnlockRewards.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u89E3\u7981\u3068\u5024\u5225\u53CD\u5FA9\u9078\u629E\u306B\
  \u3088\u308B\u56DE\u6570\u5236\u9650\u4ED8\u304D\u6700\u5927\u5831\u916C"
---

各位置に初回選択重みと反復選択重みが与えられる。初回選択は添字順でなければならず、選択済み位置は何回でも反復選択できる。回数上限内の最大重み和を求める。

## API

`eez::daily::prefix_quest_unlock_rewards(offers,limit)`

最大値と、達成した初回の件数・反復に選ぶ依頼添字・反復回数を返す。 各組は非負の {初回報酬,再達成報酬}。何もしなくてもよい。反復しない場合の添字は -1。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixQuestUnlockRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=prefix_quest_unlock_rewards({ {4,1},{3,9} },4); assert(p.score==25 && p.repeat_count==2);
}
~~~

## 成立する理由

初回達成した依頼は必ず接頭辞になる。その長さを決めれば、残り回数をその接頭辞の最大反復報酬にまとめて使うのが最適。接頭辞の総和と最大値だけを更新する。

**関連問題：** [CF1914C](https://codeforces.com/contest/1914/problem/C)
