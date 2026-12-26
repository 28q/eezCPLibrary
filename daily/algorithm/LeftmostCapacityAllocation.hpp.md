---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_10.cpp
    title: tests/sequence_transforms/range2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostCapacityAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostCapacityAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftmostCapacityAllocation.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostCapacityAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostCapacityAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass LeftmostCapacityAllocation {\n  int n_;\n  std::size_t cap_ = 1;\n\
    \  std::vector<int> tree_;\n\npublic:\n  explicit LeftmostCapacityAllocation(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int x : a) {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative\
    \ capacity\");\n      }\n    }\n    n_ = static_cast<int>(a.size());\n    while\
    \ (cap_ < a.size()) {\n      cap_ *= 2;\n    }\n    tree_.assign(2 * cap_, -1);\n\
    \    std::copy(a.begin(), a.end(), tree_.begin() + cap_);\n    for (std::size_t\
    \ i = cap_; i-- > 1;) {\n      tree_[i] = std::max(tree_[2 * i], tree_[2 * i +\
    \ 1]);\n    }\n  }\n  std::optional<int> request(int amount) {\n    if (amount\
    \ < 0) {\n      throw std::invalid_argument(\"negative amount\");\n    }\n   \
    \ if (tree_[1] < amount) {\n      return std::nullopt;\n    }\n    std::size_t\
    \ p = 1;\n    while (p < cap_) {\n      p *= 2;\n      if (tree_[p] < amount)\
    \ {\n        ++p;\n      }\n    }\n    int idx = static_cast<int>(p - cap_);\n\
    \    tree_[p] -= amount;\n    while (p > 1) {\n      p /= 2;\n      tree_[p] =\
    \ std::max(tree_[2 * p], tree_[2 * p + 1]);\n    }\n    return idx;\n  }\n  int\
    \ remaining(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid slot\");\n    }\n    return tree_[cap_ + i];\n  }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostCapacityAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostCapacityAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass LeftmostCapacityAllocation {\n  int n_;\n  std::size_t cap_ = 1;\n\
    \  std::vector<int> tree_;\n\npublic:\n  explicit LeftmostCapacityAllocation(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int x : a) {\n      if (x < 0) {\n        throw std::invalid_argument(\"negative\
    \ capacity\");\n      }\n    }\n    n_ = static_cast<int>(a.size());\n    while\
    \ (cap_ < a.size()) {\n      cap_ *= 2;\n    }\n    tree_.assign(2 * cap_, -1);\n\
    \    std::copy(a.begin(), a.end(), tree_.begin() + cap_);\n    for (std::size_t\
    \ i = cap_; i-- > 1;) {\n      tree_[i] = std::max(tree_[2 * i], tree_[2 * i +\
    \ 1]);\n    }\n  }\n  std::optional<int> request(int amount) {\n    if (amount\
    \ < 0) {\n      throw std::invalid_argument(\"negative amount\");\n    }\n   \
    \ if (tree_[1] < amount) {\n      return std::nullopt;\n    }\n    std::size_t\
    \ p = 1;\n    while (p < cap_) {\n      p *= 2;\n      if (tree_[p] < amount)\
    \ {\n        ++p;\n      }\n    }\n    int idx = static_cast<int>(p - cap_);\n\
    \    tree_[p] -= amount;\n    while (p > 1) {\n      p /= 2;\n      tree_[p] =\
    \ std::max(tree_[2 * p], tree_[2 * p + 1]);\n    }\n    return idx;\n  }\n  int\
    \ remaining(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid slot\");\n    }\n    return tree_[cap_ + i];\n  }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftmostCapacityAllocation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftmostCapacityAllocation.hpp
layout: document
title: "\u8981\u6C42\u3054\u3068\u306B\u53CE\u5BB9\u53EF\u80FD\u306A\u6700\u3082\u5DE6\
  \u306E\u5834\u6240\u3092\u9078\u3073\u6B8B\u91CF\u3092\u66F4\u65B0\u3059\u308B"
---

残量のある場所が一列に並ぶ。要求が来るたびに、その量を一箇所で賄える最も左の位置を選び、そこから要求量を引く。

## API

`eez::daily::LeftmostCapacityAllocation(a); request(amount); remaining(i)`

成功時は割り当て位置。不足時は `nullopt` で残量は変更しない。 容量と要求は非負。負値は `invalid_argument`、不正な参照位置は `out_of_range`。空列への要求は不成功。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、要求 $O(\log N)$、残量参照 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/LeftmostCapacityAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LeftmostCapacityAllocation p({2,5,3}); assert(p.request(4)==1 && !p.request(4) && p.remaining(1)==1);
}
~~~

## 成立する理由

各節点に区間の最大残量を保存する。根が足りないなら全候補が失敗する。足りるときは左部分が要求以上なら左へ、そうでなければ右へと降りると実現可能な最左位置に着く。引き落とし後は祖先の最大を更新する。

**関連問題：** [CSES 1143](https://cses.fi/problemset/task/1143/)
