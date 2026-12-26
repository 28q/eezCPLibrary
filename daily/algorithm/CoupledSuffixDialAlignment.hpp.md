---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CoupledSuffixDialAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoupledSuffixDialAlignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/CoupledSuffixDialAlignment.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoupledSuffixDialAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoupledSuffixDialAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <cstdlib>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CoupledDialPlan {\n  std::int64_t cost;\n  std::vector<int>\
    \ turns;\n};\ninline CoupledDialPlan coupled_suffix_dial_alignment(const std::vector<int>\
    \ &a,\n                                                     const std::vector<int>\
    \ &target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != target.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::array<std::int64_t, 10> next{},\
    \ cur{};\n  std::vector<std::array<int, 10>> move(n);\n  for (int i = n - 1; i\
    \ >= 0; --i) {\n    if (a[i] < 0 || a[i] > 9 || target[i] < 0 || target[i] > 9)\
    \ {\n      throw std::invalid_argument(\"nondecimal digit\");\n    }\n    for\
    \ (int c = 0; c < 10; ++c) {\n      int up = (target[i] - a[i] - c + 20) % 10,\
    \ down = (10 - up) % 10;\n      auto x = up + next[(c + up) % 10], y = down +\
    \ next[c];\n      move[i][c] = x < y ? up : -down;\n      cur[c] = std::min(x,\
    \ y);\n    }\n    next = cur;\n  }\n  std::vector<int> turns;\n  int carry = 0;\n\
    \  for (auto &row : move) {\n    int q = row[carry];\n    turns.push_back(q);\n\
    \    if (q > 0) {\n      carry = (carry + q) % 10;\n    }\n  }\n  return {next[0],\
    \ turns};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoupledSuffixDialAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoupledSuffixDialAlignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <cstdlib>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CoupledDialPlan {\n  std::int64_t cost;\n  std::vector<int>\
    \ turns;\n};\ninline CoupledDialPlan coupled_suffix_dial_alignment(const std::vector<int>\
    \ &a,\n                                                     const std::vector<int>\
    \ &target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != target.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::array<std::int64_t, 10> next{},\
    \ cur{};\n  std::vector<std::array<int, 10>> move(n);\n  for (int i = n - 1; i\
    \ >= 0; --i) {\n    if (a[i] < 0 || a[i] > 9 || target[i] < 0 || target[i] > 9)\
    \ {\n      throw std::invalid_argument(\"nondecimal digit\");\n    }\n    for\
    \ (int c = 0; c < 10; ++c) {\n      int up = (target[i] - a[i] - c + 20) % 10,\
    \ down = (10 - up) % 10;\n      auto x = up + next[(c + up) % 10], y = down +\
    \ next[c];\n      move[i][c] = x < y ? up : -down;\n      cur[c] = std::min(x,\
    \ y);\n    }\n    next = cur;\n  }\n  std::vector<int> turns;\n  int carry = 0;\n\
    \  for (auto &row : move) {\n    int q = row[carry];\n    turns.push_back(q);\n\
    \    if (q > 0) {\n      carry = (carry + q) % 10;\n    }\n  }\n  return {next[0],\
    \ turns};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CoupledSuffixDialAlignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CoupledSuffixDialAlignment.hpp
layout: document
title: "\u5897\u52A0\u304C\u5F8C\u7D9A\u3078\u9023\u52D5\u3059\u308B\u5341\u9032\u30C0\
  \u30A4\u30E4\u30EB\u5217\u3092\u76EE\u6A19\u306B\u5408\u308F\u305B\u308B"
---

十進数字列の位置 $i$ で、接尾辞全体を 1 増やすか、その一点だけを 1 減らす。数字は 10 で循環する。目標列までの最小回転数を求める。

## API

`eez::daily::coupled_suffix_dial_alignment(a, target)`

最小回転数と位置順の符号付き回転。正なら接尾辞加算、負なら一点減算。 双方の長さは同じで、各成分は 0 以上 9 以下。条件外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 十進を固定し時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CoupledSuffixDialAlignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=coupled_suffix_dial_alignment({3,2,6},{4,4,6}); assert(p.cost==4);
}
~~~

## 成立する理由

前方で確定した接尾辞回転の合計を 10 で割った余りだけを状態に持つ。同じ位置で両方向へ回す一対は、後続位置での接尾辞加算一回と同じ効果で割高なので不要。よって現在の数字を合わせる二方向の最短回転を比較すれば足りる。

**関連問題：** [BOJ2494](https://www.acmicpc.net/problem/2494)
