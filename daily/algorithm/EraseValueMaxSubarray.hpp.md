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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EraseValueMaxSubarray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EraseValueMaxSubarray.hpp
  bundledCode: "#line 2 \"daily/algorithm/EraseValueMaxSubarray.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EraseValueMaxSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EraseValueMaxSubarray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EraseValueSubarrayResult {\n  std::int64_t sum;\n\
    \  std::optional<int> erased;\n};\n// The remaining sequence and the scored subarray\
    \ must both be nonempty.\ninline std::optional<EraseValueSubarrayResult> erase_value_max_subarray(const\
    \ std::vector<int> &a) {\n  if (a.empty()) {\n    return std::nullopt;\n  }\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"too many values\");\n  }\n  struct Node {\n\
    \    bool present = false;\n    std::int64_t sum = 0, pref = 0, suff = 0, best\
    \ = 0;\n  };\n  const auto join = [](Node x, Node y) {\n    if (!x.present) {\n\
    \      return y;\n    }\n    if (!y.present) {\n      return x;\n    }\n    return\
    \ Node{true, x.sum + y.sum, std::max(x.pref, x.sum + y.pref),\n              \
    \  std::max(y.suff, y.sum + x.suff), std::max({x.best, y.best, x.suff + y.pref})};\n\
    \  };\n  const auto leaf = [](int x) { return Node{true, x, x, x, x}; };\n  std::size_t\
    \ base = 1;\n  while (base < a.size()) {\n    base *= 2;\n  }\n  std::vector<Node>\
    \ tr(base * 2);\n  std::map<int, std::vector<std::size_t>> pos;\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    tr[base + i] = leaf(a[i]);\n    if (a[i] <\
    \ 0) {\n      pos[a[i]].push_back(i);\n    }\n  }\n  for (std::size_t i = base\
    \ - 1; i > 0; --i) {\n    tr[i] = join(tr[2 * i], tr[2 * i + 1]);\n  }\n  const\
    \ auto set = [&](std::size_t i, Node v) {\n    i += base;\n    tr[i] = v;\n  \
    \  while (i > 1) {\n      i /= 2;\n      tr[i] = join(tr[2 * i], tr[2 * i + 1]);\n\
    \    }\n  };\n  EraseValueSubarrayResult ans{tr[1].best, std::nullopt};\n  for\
    \ (const auto &[value, indices] : pos) {\n    for (auto i : indices) {\n     \
    \ set(i, {});\n    }\n    if (tr[1].present && tr[1].best > ans.sum) {\n     \
    \ ans = {tr[1].best, value};\n    }\n    for (auto i : indices) {\n      set(i,\
    \ leaf(value));\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EraseValueMaxSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EraseValueMaxSubarray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EraseValueSubarrayResult {\n  std::int64_t sum;\n\
    \  std::optional<int> erased;\n};\n// The remaining sequence and the scored subarray\
    \ must both be nonempty.\ninline std::optional<EraseValueSubarrayResult> erase_value_max_subarray(const\
    \ std::vector<int> &a) {\n  if (a.empty()) {\n    return std::nullopt;\n  }\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"too many values\");\n  }\n  struct Node {\n\
    \    bool present = false;\n    std::int64_t sum = 0, pref = 0, suff = 0, best\
    \ = 0;\n  };\n  const auto join = [](Node x, Node y) {\n    if (!x.present) {\n\
    \      return y;\n    }\n    if (!y.present) {\n      return x;\n    }\n    return\
    \ Node{true, x.sum + y.sum, std::max(x.pref, x.sum + y.pref),\n              \
    \  std::max(y.suff, y.sum + x.suff), std::max({x.best, y.best, x.suff + y.pref})};\n\
    \  };\n  const auto leaf = [](int x) { return Node{true, x, x, x, x}; };\n  std::size_t\
    \ base = 1;\n  while (base < a.size()) {\n    base *= 2;\n  }\n  std::vector<Node>\
    \ tr(base * 2);\n  std::map<int, std::vector<std::size_t>> pos;\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    tr[base + i] = leaf(a[i]);\n    if (a[i] <\
    \ 0) {\n      pos[a[i]].push_back(i);\n    }\n  }\n  for (std::size_t i = base\
    \ - 1; i > 0; --i) {\n    tr[i] = join(tr[2 * i], tr[2 * i + 1]);\n  }\n  const\
    \ auto set = [&](std::size_t i, Node v) {\n    i += base;\n    tr[i] = v;\n  \
    \  while (i > 1) {\n      i /= 2;\n      tr[i] = join(tr[2 * i], tr[2 * i + 1]);\n\
    \    }\n  };\n  EraseValueSubarrayResult ans{tr[1].best, std::nullopt};\n  for\
    \ (const auto &[value, indices] : pos) {\n    for (auto i : indices) {\n     \
    \ set(i, {});\n    }\n    if (tr[1].present && tr[1].best > ans.sum) {\n     \
    \ ans = {tr[1].best, value};\n    }\n    for (auto i : indices) {\n      set(i,\
    \ leaf(value));\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EraseValueMaxSubarray.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EraseValueMaxSubarray.hpp
layout: document
title: "\u540C\u3058\u5024\u3092\u4E00\u6589\u306B\u6D88\u3057\u305F\u3042\u3068\u306E\
  \u975E\u7A7A\u533A\u9593\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列からある一つの値の全出現を消すか、何も消さない。残った空でない列の中で連続区間和の最大値を求める。

## API

`eez::daily::erase_value_max_subarray(a)`

最大和 `sum` と、消した値 `erased`。入力が空なら `nullopt`。 全削除は不可。`erased` が `nullopt` なら削除は不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EraseValueMaxSubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=erase_value_max_subarray({-3,2,-2,-1,3,-2,3});
    assert(x && x->sum==7 && x->erased==-2);
}
~~~

## 成立する理由

区間総和・最大接頭辞・最大接尾辞・最大区間和の組を連結する木を用いる。一種類ずつ全出現を空要素にして答えを読み、元に戻す。削除は0の挿入ではないので空の組を明示する。非負な値を消しても元列の最大区間和は超えないため、負の種類だけを試す。全種類を通じて削除・復元位置数は各 $N$ 以下。

**関連問題：** [LC3410](https://leetcode.com/problems/maximize-subarray-sum-after-removing-all-occurrences-of-one-element/)
