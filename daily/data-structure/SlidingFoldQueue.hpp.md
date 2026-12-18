---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_standard_structures.cpp
    title: tests/daily_standard_structures.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/SlidingFoldQueue.hpp\"\n#include <cstddef>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Queue aggregation in front-to-back order, including noncommutative operations.\n\
    template<class T, class Op>\nclass SlidingFoldQueue {\n    T identity_;\n    [[no_unique_address]]\
    \ Op op_;\n    std::vector<std::pair<T, T>> in_, out_;\n\n    void transfer()\
    \ {\n        if (!out_.empty()) return;\n        while (!in_.empty()) {\n    \
    \        T value = std::move(in_.back().first);\n            T suffix = out_.empty()\
    \ ? value : op_(value, out_.back().second);\n            out_.emplace_back(std::move(value),\
    \ std::move(suffix));\n            in_.pop_back();\n        }\n    }\n\npublic:\n\
    \    SlidingFoldQueue(T identity, Op op) : identity_(std::move(identity)), op_(std::move(op))\
    \ {}\n    bool empty() const noexcept { return in_.empty() && out_.empty(); }\n\
    \    std::size_t size() const noexcept { return in_.size() + out_.size(); }\n\
    \    void push(T value) {\n        T prefix = in_.empty() ? value : op_(in_.back().second,\
    \ value);\n        in_.emplace_back(std::move(value), std::move(prefix));\n  \
    \  }\n    const T& front() {\n        transfer();\n        if (out_.empty()) throw\
    \ std::out_of_range(\"empty fold queue\");\n        return out_.back().first;\n\
    \    }\n    void pop() {\n        transfer();\n        if (out_.empty()) throw\
    \ std::out_of_range(\"empty fold queue\");\n        out_.pop_back();\n    }\n\
    \    T fold() const {\n        if (out_.empty()) return in_.empty() ? identity_\
    \ : in_.back().second;\n        if (in_.empty()) return out_.back().second;\n\
    \        return op_(out_.back().second, in_.back().second);\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Queue aggregation in front-to-back\
    \ order, including noncommutative operations.\ntemplate<class T, class Op>\nclass\
    \ SlidingFoldQueue {\n    T identity_;\n    [[no_unique_address]] Op op_;\n  \
    \  std::vector<std::pair<T, T>> in_, out_;\n\n    void transfer() {\n        if\
    \ (!out_.empty()) return;\n        while (!in_.empty()) {\n            T value\
    \ = std::move(in_.back().first);\n            T suffix = out_.empty() ? value\
    \ : op_(value, out_.back().second);\n            out_.emplace_back(std::move(value),\
    \ std::move(suffix));\n            in_.pop_back();\n        }\n    }\n\npublic:\n\
    \    SlidingFoldQueue(T identity, Op op) : identity_(std::move(identity)), op_(std::move(op))\
    \ {}\n    bool empty() const noexcept { return in_.empty() && out_.empty(); }\n\
    \    std::size_t size() const noexcept { return in_.size() + out_.size(); }\n\
    \    void push(T value) {\n        T prefix = in_.empty() ? value : op_(in_.back().second,\
    \ value);\n        in_.emplace_back(std::move(value), std::move(prefix));\n  \
    \  }\n    const T& front() {\n        transfer();\n        if (out_.empty()) throw\
    \ std::out_of_range(\"empty fold queue\");\n        return out_.back().first;\n\
    \    }\n    void pop() {\n        transfer();\n        if (out_.empty()) throw\
    \ std::out_of_range(\"empty fold queue\");\n        out_.pop_back();\n    }\n\
    \    T fold() const {\n        if (out_.empty()) return in_.empty() ? identity_\
    \ : in_.back().second;\n        if (in_.empty()) return out_.back().second;\n\
    \        return op_(out_.back().second, in_.back().second);\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SlidingFoldQueue.hpp
  requiredBy:
  - tests/daily_standard_structures.cpp
  timestamp: '2026-12-18 18:18:44+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-queue-operate-all-composite.test.cpp
documentation_of: daily/data-structure/SlidingFoldQueue.hpp
layout: document
title: "\u30B9\u30E9\u30A4\u30C9\u533A\u9593\u306E\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04\
  \uFF08SWAG\uFF09"
---

## 与えられるもの

初め空のキューに対し、末尾への追加、先頭の削除、現在の列の集約が与えられます。

## 求めるもの

各照会で、先頭から末尾の順に演算を適用した値を求めます。例えば関数列なら $f_{k-1}\circ\cdots\circ f_0$ を求めます。

## 制約（適用条件）

演算は結合的で、両側単位元が必要です。非可換でもよく、逆元は不要です。

## API

- `SlidingFoldQueue(identity,op)`：空のキューを作成。
- `push(x)`、`pop()`、`front()`：追加、削除、先頭取得。空の `pop`・`front` は例外。
- `fold()`、`size()`、`empty()`：順序付き集約、要素数、空判定。空の集約は単位元です。

```cpp
#include "daily/data-structure/SlidingFoldQueue.hpp"
#include <cassert>
#include <functional>
#include <string>
int main() {
    eez::daily::SlidingFoldQueue q(std::string{},std::plus<>{});
    q.push("ab");
    q.push("cd");
    assert(q.fold()=="abcd");
    q.pop();
    assert(q.fold()=="cd");
}
```

## 計算量

- `push`・`pop`・`front`：償却 $O(1)$。先頭を保持するスタックが空なら一時的に移し替えます。
- `fold`：$O(1)$ 回の結合。領域は最大保持要素数に比例します（型の値操作コストを除く）。
