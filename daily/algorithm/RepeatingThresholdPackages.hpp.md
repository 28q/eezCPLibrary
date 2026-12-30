---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingThresholdPackages.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingThresholdPackages.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatingThresholdPackages.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingThresholdPackages.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingThresholdPackages.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdPackage\
    \ {\n  int start;\n  std::uint64_t count;\n};\nclass RepeatingThresholdPackages\
    \ {\n  std::vector<ThresholdPackage> walk_;\n  std::size_t loop_;\n\npublic:\n\
    \  RepeatingThresholdPackages(const std::vector<int> &a, std::uint64_t target)\
    \ {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.empty() || target == 0) {\n      throw std::invalid_argument(\"positive target\
    \ and nonempty ring required\");\n    }\n    int n = static_cast<int>(a.size());\n\
    \    std::uint64_t sum = 0;\n    for (int w : a) {\n      if (w <= 0) {\n    \
    \    throw std::invalid_argument(\"nonpositive item\");\n      }\n      sum +=\
    \ w;\n    }\n    auto laps = (target - 1) / sum, rem = target - laps * sum;\n\
    \    std::uint64_t cur = 0;\n    int right = 0;\n    std::vector<int> next(n),\
    \ seen(n, -1);\n    std::vector<std::uint64_t> count(n);\n    for (int i = 0;\
    \ i < n; ++i) {\n      while (cur < rem) {\n        cur += a[right % n];\n   \
    \     ++right;\n      }\n      next[i] = right % n;\n      count[i] = laps * static_cast<unsigned>(n)\
    \ + static_cast<unsigned>(right - i);\n      cur -= a[i];\n    }\n    int p =\
    \ 0;\n    while (seen[p] < 0) {\n      seen[p] = static_cast<int>(walk_.size());\n\
    \      walk_.push_back({p, count[p]});\n      p = next[p];\n    }\n    loop_ =\
    \ static_cast<std::size_t>(seen[p]);\n  }\n  ThresholdPackage at(std::uint64_t\
    \ k) const {\n    if (!k) {\n      throw std::invalid_argument(\"box numbers start\
    \ at one\");\n    }\n    --k;\n    if (k >= walk_.size()) {\n      k = loop_ +\
    \ (k - loop_) % (walk_.size() - loop_);\n    }\n    return walk_[static_cast<std::size_t>(k)];\n\
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingThresholdPackages.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingThresholdPackages.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdPackage\
    \ {\n  int start;\n  std::uint64_t count;\n};\nclass RepeatingThresholdPackages\
    \ {\n  std::vector<ThresholdPackage> walk_;\n  std::size_t loop_;\n\npublic:\n\
    \  RepeatingThresholdPackages(const std::vector<int> &a, std::uint64_t target)\
    \ {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (a.empty() || target == 0) {\n      throw std::invalid_argument(\"positive target\
    \ and nonempty ring required\");\n    }\n    int n = static_cast<int>(a.size());\n\
    \    std::uint64_t sum = 0;\n    for (int w : a) {\n      if (w <= 0) {\n    \
    \    throw std::invalid_argument(\"nonpositive item\");\n      }\n      sum +=\
    \ w;\n    }\n    auto laps = (target - 1) / sum, rem = target - laps * sum;\n\
    \    std::uint64_t cur = 0;\n    int right = 0;\n    std::vector<int> next(n),\
    \ seen(n, -1);\n    std::vector<std::uint64_t> count(n);\n    for (int i = 0;\
    \ i < n; ++i) {\n      while (cur < rem) {\n        cur += a[right % n];\n   \
    \     ++right;\n      }\n      next[i] = right % n;\n      count[i] = laps * static_cast<unsigned>(n)\
    \ + static_cast<unsigned>(right - i);\n      cur -= a[i];\n    }\n    int p =\
    \ 0;\n    while (seen[p] < 0) {\n      seen[p] = static_cast<int>(walk_.size());\n\
    \      walk_.push_back({p, count[p]});\n      p = next[p];\n    }\n    loop_ =\
    \ static_cast<std::size_t>(seen[p]);\n  }\n  ThresholdPackage at(std::uint64_t\
    \ k) const {\n    if (!k) {\n      throw std::invalid_argument(\"box numbers start\
    \ at one\");\n    }\n    --k;\n    if (k >= walk_.size()) {\n      k = loop_ +\
    \ (k - loop_) % (walk_.size() - loop_);\n    }\n    return walk_[static_cast<std::size_t>(k)];\n\
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatingThresholdPackages.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatingThresholdPackages.hpp
layout: document
title: "\u5186\u74B0\u3092\u9806\u306B\u533A\u5207\u308A\u533A\u9593\u548C\u304C\u521D\
  \u3081\u3066\u95BE\u5024\u4EE5\u4E0A\u306B\u306A\u308B\u7B2C K \u533A\u9593"
---

正整数列を円環上に並べる。位置0から順に、総和が初めて指定値以上になるまで要素を数え、次の位置から同じ操作を行う。第 K 区間の始点と要素数を求める。

## API

`eez::daily::RepeatingThresholdPackages(weights, target); at(k)`

最初の位置（0 始まり）と入った個数。第何箱かは 1 始まり。 円環は非空、重さと目標は正。0 番目の照会や不正入力は `invalid_argument`。目標と照会番号は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、1 問 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatingThresholdPackages.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RepeatingThresholdPackages p({3,4,1},5); assert(p.at(1).count==2 && p.at(2).count==3);
}
~~~

## 成立する理由

どの開始点からも共通数の完全な周を先に消費でき、残りは 1 周分以下。尺取りで各開始点の箱の個数と次の開始点を線形時間で求める。位置 0 からの遷移は有限な関数グラフの一本の軌道であり、最初の重複で得た前置部と周期により任意の箱番号へ飛べる。

**関連問題：** [ABC258E](https://atcoder.jp/contests/abc258/tasks/abc258_e)
