---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NarrowRoadPushSequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NarrowRoadPushSequence.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NarrowRoadPushSequence.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NarrowRoadPushSequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NarrowRoadPushSequence.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <iterator>\n#include <limits>\n#include <map>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct NarrowRoadPushes\
    \ {\n  std::vector<std::int64_t> positions, work;\n};\ninline NarrowRoadPushes\
    \ narrow_road_push_sequence(const std::vector<int> &a,\n                     \
    \                             const std::vector<std::pair<int, int>> &moves) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  int n = int(a.size());\n  std::map<int, I> runs;\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (i && a[i - 1] >= a[i]) {\n      throw std::invalid_argument(\"\
    positions not increasing\");\n    }\n    I v = I(a[i]) - i;\n    if (runs.empty()\
    \ || runs.rbegin()->second != v) {\n      runs.emplace_hint(runs.end(), i, v);\n\
    \    }\n  }\n  runs.emplace_hint(runs.end(), n, 0);\n  auto split = [&](int i)\
    \ {\n    auto it = runs.lower_bound(i);\n    if (it->first == i) {\n      return\
    \ it;\n    }\n    return runs.emplace_hint(it, i, std::prev(it)->second);\n  };\n\
    \  NarrowRoadPushes out;\n  out.work.reserve(moves.size());\n  for (auto [i, to]\
    \ : moves) {\n    if (i < 0 || i >= n) {\n      throw std::out_of_range(\"person\
    \ index\");\n    }\n    I v = I(to) - i, cur = std::prev(runs.upper_bound(i))->second,\
    \ work = 0;\n    if (cur < v) {\n      auto it = split(i);\n      while (it->first\
    \ < n && it->second < v) {\n        auto nx = std::next(it);\n        work +=\
    \ (v - it->second) * (nx->first - it->first);\n        runs.erase(it);\n     \
    \   it = nx;\n      }\n      runs.emplace_hint(it, i, v);\n    } else if (cur\
    \ > v) {\n      auto nx = split(i + 1);\n      int end = i + 1;\n      while (nx\
    \ != runs.begin()) {\n        auto it = std::prev(nx);\n        if (it->second\
    \ <= v) {\n          break;\n        }\n        work += (it->second - v) * (end\
    \ - it->first);\n        end = it->first;\n        runs.erase(it);\n      }\n\
    \      runs.emplace_hint(nx, end, v);\n    }\n    out.work.push_back(work);\n\
    \  }\n  out.positions.resize(n);\n  for (auto it = runs.begin(); it->first < n;\
    \ ++it) {\n    for (int j = it->first; j < std::next(it)->first; ++j) {\n    \
    \  out.positions[j] = it->second + j;\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NarrowRoadPushSequence.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NarrowRoadPushSequence.hpp
layout: document
title: "\u6607\u9806\u306E\u76F8\u7570\u306A\u308B\u6574\u6570\u5EA7\u6A19\u306E\u4E00\
  \u70B9\u79FB\u52D5\u3068\u885D\u7A81\u89E3\u6D88\u306E\u7DCF\u79FB\u52D5\u8DDD\u96E2"
---

整数の昇順に並ぶ相異なる点を保持する。指定点を目標座標に移し、衝突する隣接点を同方向に押し出して順序と相異性を保つ。全操作の総移動距離と最終座標を求める。

## API

`eez::daily::narrow_road_push_sequence(initial,moves)`

操作ごとの移動量（動いた全員の歩数の和）と最終位置を返す。 操作は {人の添字,目標座標}。添字は 0 始まり、座標は int。最終座標・操作費用は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、出力込み $O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NarrowRoadPushSequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=narrow_road_push_sequence({0,1,4},{ {0,3} }); assert((p.positions==std::vector<std::int64_t>{3,4,5}) && p.work[0]==7);
}
~~~

## 成立する理由

人 $i$ の位置から $i$ を引くと単調非減少列になる。右へ押すと指定位置以降の目標未満の連続部分を目標で埋め、左は対称となる。同じ値の区間をまとめて消せば、分割・生成された区間は全体で線形個しかない。

**関連問題：** [ABC371F](https://atcoder.jp/contests/abc371/tasks/abc371_f)
