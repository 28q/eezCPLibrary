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
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SlidingFoldQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SlidingFoldQueue.hpp
  bundledCode: "#line 2 \"daily/data-structure/SlidingFoldQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SlidingFoldQueue.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Queue aggregation in front-to-back order, including\
    \ noncommutative operations.\ntemplate<class T, class Op>\nclass SlidingFoldQueue\
    \ {\n    T identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<std::pair<T,\
    \ T>> in_, out_;\n\n    void transfer() {\n        if (!out_.empty()) return;\n\
    \        while (!in_.empty()) {\n            T value = std::move(in_.back().first);\n\
    \            T suffix = out_.empty() ? value : op_(value, out_.back().second);\n\
    \            out_.emplace_back(std::move(value), std::move(suffix));\n       \
    \     in_.pop_back();\n        }\n    }\n\npublic:\n    SlidingFoldQueue(T identity,\
    \ Op op) : identity_(std::move(identity)), op_(std::move(op)) {}\n    bool empty()\
    \ const noexcept { return in_.empty() && out_.empty(); }\n    std::size_t size()\
    \ const noexcept { return in_.size() + out_.size(); }\n    void push(T value)\
    \ {\n        T prefix = in_.empty() ? value : op_(in_.back().second, value);\n\
    \        in_.emplace_back(std::move(value), std::move(prefix));\n    }\n    const\
    \ T& front() {\n        transfer();\n        if (out_.empty()) throw std::out_of_range(\"\
    empty fold queue\");\n        return out_.back().first;\n    }\n    void pop()\
    \ {\n        transfer();\n        if (out_.empty()) throw std::out_of_range(\"\
    empty fold queue\");\n        out_.pop_back();\n    }\n    T fold() const {\n\
    \        if (out_.empty()) return in_.empty() ? identity_ : in_.back().second;\n\
    \        if (in_.empty()) return out_.back().second;\n        return op_(out_.back().second,\
    \ in_.back().second);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SlidingFoldQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SlidingFoldQueue.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Queue aggregation in front-to-back order, including\
    \ noncommutative operations.\ntemplate<class T, class Op>\nclass SlidingFoldQueue\
    \ {\n    T identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<std::pair<T,\
    \ T>> in_, out_;\n\n    void transfer() {\n        if (!out_.empty()) return;\n\
    \        while (!in_.empty()) {\n            T value = std::move(in_.back().first);\n\
    \            T suffix = out_.empty() ? value : op_(value, out_.back().second);\n\
    \            out_.emplace_back(std::move(value), std::move(suffix));\n       \
    \     in_.pop_back();\n        }\n    }\n\npublic:\n    SlidingFoldQueue(T identity,\
    \ Op op) : identity_(std::move(identity)), op_(std::move(op)) {}\n    bool empty()\
    \ const noexcept { return in_.empty() && out_.empty(); }\n    std::size_t size()\
    \ const noexcept { return in_.size() + out_.size(); }\n    void push(T value)\
    \ {\n        T prefix = in_.empty() ? value : op_(in_.back().second, value);\n\
    \        in_.emplace_back(std::move(value), std::move(prefix));\n    }\n    const\
    \ T& front() {\n        transfer();\n        if (out_.empty()) throw std::out_of_range(\"\
    empty fold queue\");\n        return out_.back().first;\n    }\n    void pop()\
    \ {\n        transfer();\n        if (out_.empty()) throw std::out_of_range(\"\
    empty fold queue\");\n        out_.pop_back();\n    }\n    T fold() const {\n\
    \        if (out_.empty()) return in_.empty() ? identity_ : in_.back().second;\n\
    \        if (in_.empty()) return out_.back().second;\n        return op_(out_.back().second,\
    \ in_.back().second);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SlidingFoldQueue.hpp
  requiredBy:
  - tests/daily_standard_structures.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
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

各照会で、先頭の $a_0$ から末尾の $a_{k-1}$ までを順序を保って結合した値 $a_0\star\cdots\star a_{k-1}$ を求めます。
関数をキューの先頭から順に適用するなら、結合を $f\star g=g\circ f$ と定義します。

## 制約（適用条件）

演算は結合的で、両側単位元が必要です。非可換でもよく、逆元は不要です。
`fold()` は `const` なので、演算オブジェクトも `const` で呼び出せる必要があります。

## API

- `SlidingFoldQueue(identity,op)`：空のキューを作成。
- `push(x)`、`pop()`、`front()`：追加、削除、先頭取得。`front()` は `const T&` を返します。空の `pop`・`front` は `std::out_of_range`。`front` は内部の移し替えを行い得るため非 const。取得した参照は、その先頭要素を除く `pop` やキューの破棄・置換後に使わない。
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

- `push`・`pop`・`front`：償却 $O(1)$。内部の配列の拡張や、先頭側に全要素を移す操作があるため、一度の操作は最悪 $O(N)$（$N$ は操作前の要素数、空なら定数時間）です。
- `fold`：結合は高々1回。値を返り値へコピーする場合があり、値のコピー・移動・破棄と結合を定数時間とした場合に時間 $O(1)$。領域は過去の最大要素数 $P$ に対し $O(P)$ 個の値で、値自身が確保する領域は別。
