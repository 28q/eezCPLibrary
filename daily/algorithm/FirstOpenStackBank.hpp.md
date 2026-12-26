---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_09.cpp
    title: tests/sequence_transforms/range2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstOpenStackBank.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstOpenStackBank.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstOpenStackBank.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstOpenStackBank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstOpenStackBank.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass FirstOpenStackBank\
    \ {\n  int capacity_;\n  std::vector<std::vector<int>> stacks_;\n  std::set<int>\
    \ available_;\n\npublic:\n  explicit FirstOpenStackBank(int capacity) : capacity_(capacity)\
    \ {\n    if (capacity <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ capacity\");\n    }\n  }\n  void push(int value) {\n    int i;\n    if (available_.empty())\
    \ {\n      if (stacks_.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n        throw std::length_error(\"too many stacks\");\n      }\n  \
    \    i = static_cast<int>(stacks_.size());\n      stacks_.emplace_back();\n  \
    \    available_.insert(i);\n    } else {\n      i = *available_.begin();\n   \
    \ }\n    stacks_[i].push_back(value);\n    if (static_cast<int>(stacks_[i].size())\
    \ == capacity_) {\n      available_.erase(i);\n    }\n  }\n  std::optional<int>\
    \ pop_at(int i) {\n    if (i < 0 || static_cast<std::size_t>(i) >= stacks_.size()\
    \ || stacks_[i].empty()) {\n      return std::nullopt;\n    }\n    int v = stacks_[i].back();\n\
    \    stacks_[i].pop_back();\n    available_.insert(i);\n    while (!stacks_.empty()\
    \ && stacks_.back().empty()) {\n      available_.erase(static_cast<int>(stacks_.size())\
    \ - 1);\n      stacks_.pop_back();\n    }\n    return v;\n  }\n  std::optional<int>\
    \ pop() {\n    if (stacks_.empty()) {\n      return std::nullopt;\n    }\n   \
    \ return pop_at(static_cast<int>(stacks_.size()) - 1);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstOpenStackBank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstOpenStackBank.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass FirstOpenStackBank\
    \ {\n  int capacity_;\n  std::vector<std::vector<int>> stacks_;\n  std::set<int>\
    \ available_;\n\npublic:\n  explicit FirstOpenStackBank(int capacity) : capacity_(capacity)\
    \ {\n    if (capacity <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ capacity\");\n    }\n  }\n  void push(int value) {\n    int i;\n    if (available_.empty())\
    \ {\n      if (stacks_.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n        throw std::length_error(\"too many stacks\");\n      }\n  \
    \    i = static_cast<int>(stacks_.size());\n      stacks_.emplace_back();\n  \
    \    available_.insert(i);\n    } else {\n      i = *available_.begin();\n   \
    \ }\n    stacks_[i].push_back(value);\n    if (static_cast<int>(stacks_[i].size())\
    \ == capacity_) {\n      available_.erase(i);\n    }\n  }\n  std::optional<int>\
    \ pop_at(int i) {\n    if (i < 0 || static_cast<std::size_t>(i) >= stacks_.size()\
    \ || stacks_[i].empty()) {\n      return std::nullopt;\n    }\n    int v = stacks_[i].back();\n\
    \    stacks_[i].pop_back();\n    available_.insert(i);\n    while (!stacks_.empty()\
    \ && stacks_.back().empty()) {\n      available_.erase(static_cast<int>(stacks_.size())\
    \ - 1);\n      stacks_.pop_back();\n    }\n    return v;\n  }\n  std::optional<int>\
    \ pop() {\n    if (stacks_.empty()) {\n      return std::nullopt;\n    }\n   \
    \ return pop_at(static_cast<int>(stacks_.size()) - 1);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstOpenStackBank.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstOpenStackBank.hpp
layout: document
title: "\u5DE6\u306E\u7A7A\u304D\u3078\u7A4D\u307F\u53F3\u306E\u975E\u7A7A\u304B\u3089\
  \u4E0B\u308D\u3059\u30B9\u30BF\u30C3\u30AF\u5217\u3092\u7BA1\u7406"
---

等しい容量のスタックが左から無限に並ぶ。空きのある一番左へ積む操作、右端の非空スタックから取り出す操作、指定スタックから取り出す操作を実行する。

## API

`eez::daily::FirstOpenStackBank(capacity); push(x); pop(); pop_at(i)`

取り出した値を返し、該当スタックが空または未使用なら `nullopt`。 容量は正でなければ `invalid_argument`。指定位置は 0 始まり。空の末尾スタックは自動破棄する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 一連の $Q$ 操作の時間 $O(Q\log(Q+2))$、領域 $O(Q)$。

## 使用例

~~~cpp
#include "daily/algorithm/FirstOpenStackBank.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FirstOpenStackBank q(2); q.push(1); q.push(2); q.push(3); assert(q.pop_at(0)==2); q.push(4); assert(q.pop()==3 && q.pop()==4);
}
~~~

## 成立する理由

現存スタックのうち非満杯の添字を平衡木に保持し、最小添字への追加を実現する。末尾から空スタックを除けば通常の取り出し先は末尾でよい。空になった末尾の破棄は、一度のスタック生成につき一回まで。

**関連問題：** [LC1172](https://leetcode.com/problems/dinner-plate-stacks/)
