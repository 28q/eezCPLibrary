---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneEditBalancedCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneEditBalancedCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneEditBalancedCuts.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneEditBalancedCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneEditBalancedCuts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct OneEditBalancedCutsResult\
    \ {\n  int cuts;\n  std::optional<int> position;\n};\n// Counts nontrivial cuts\
    \ of the full array into two parts of equal sum.\ninline OneEditBalancedCutsResult\
    \ one_edit_balanced_cuts(const std::vector<int> &a,\n                        \
    \                                int replacement) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  const auto total = std::accumulate(a.begin(),\
    \ a.end(), std::int64_t{0});\n  std::vector<std::int64_t> balance;\n  std::map<std::int64_t,\
    \ int> left, right;\n  std::int64_t pref = 0;\n  for (int i = 0; i + 1 < n; ++i)\
    \ {\n    pref += a[i];\n    balance.push_back(pref - (total - pref));\n    ++right[balance.back()];\n\
    \  }\n  const auto count = [](const auto &m, std::int64_t x) {\n    auto it =\
    \ m.find(x);\n    return it == m.end() ? 0 : it->second;\n  };\n  OneEditBalancedCutsResult\
    \ ans{count(right, 0), std::nullopt};\n  for (int i = 0; i < n; ++i) {\n    const\
    \ auto d = std::int64_t(replacement) - a[i];\n    const int v = count(left, d)\
    \ + count(right, -d);\n    if (v > ans.cuts) {\n      ans = {v, i};\n    }\n \
    \   if (i + 1 < n) {\n      ++left[balance[i]];\n      --right[balance[i]];\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneEditBalancedCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneEditBalancedCuts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct OneEditBalancedCutsResult\
    \ {\n  int cuts;\n  std::optional<int> position;\n};\n// Counts nontrivial cuts\
    \ of the full array into two parts of equal sum.\ninline OneEditBalancedCutsResult\
    \ one_edit_balanced_cuts(const std::vector<int> &a,\n                        \
    \                                int replacement) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  const auto total = std::accumulate(a.begin(),\
    \ a.end(), std::int64_t{0});\n  std::vector<std::int64_t> balance;\n  std::map<std::int64_t,\
    \ int> left, right;\n  std::int64_t pref = 0;\n  for (int i = 0; i + 1 < n; ++i)\
    \ {\n    pref += a[i];\n    balance.push_back(pref - (total - pref));\n    ++right[balance.back()];\n\
    \  }\n  const auto count = [](const auto &m, std::int64_t x) {\n    auto it =\
    \ m.find(x);\n    return it == m.end() ? 0 : it->second;\n  };\n  OneEditBalancedCutsResult\
    \ ans{count(right, 0), std::nullopt};\n  for (int i = 0; i < n; ++i) {\n    const\
    \ auto d = std::int64_t(replacement) - a[i];\n    const int v = count(left, d)\
    \ + count(right, -d);\n    if (v > ans.cuts) {\n      ans = {v, i};\n    }\n \
    \   if (i + 1 < n) {\n      ++left[balance[i]];\n      --right[balance[i]];\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneEditBalancedCuts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneEditBalancedCuts.hpp
layout: document
title: "\u4E00\u70B9\u3092\u6307\u5B9A\u5024\u306B\u5909\u3048\u3066\u7B49\u548C\u306E\
  \u5206\u5272\u70B9\u3092\u6700\u591A\u306B\u3059\u308B"
---

整数列の高々一点を値 $K$ に書き換える。左右がともに空でなく、和が等しい分割点の個数を最大化する。

## API

`eez::daily::one_edit_balanced_cuts(a,replacement)`

最多個数 `cuts`、変更位置 `position`（不要なら `nullopt`）。 位置は0始まり。長さ1以下では0個。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneEditBalancedCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=one_edit_balanced_cuts({2,-1,2},3);
    assert(x.cuts==1 && x.position.has_value());
}
~~~

## 成立する理由

各分割点に左和−右和を記録する。点 $i$ を $d$ だけ増やすと、変更点が右側にある分割は差が $d$ だけ減り、左側にある分割は $d$ だけ増える。分割点を二つの頻度表で管理し、$i$ を進めるごとに一つ移すと全変更候補を評価できる。

**関連問題：** [LC2025](https://leetcode.com/problems/maximum-number-of-ways-to-partition-an-array/)
