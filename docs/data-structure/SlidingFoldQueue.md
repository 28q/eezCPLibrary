---
title: スライド区間の順序付き集約（SWAG）
documentation_of: ../../daily/data-structure/SlidingFoldQueue.hpp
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
