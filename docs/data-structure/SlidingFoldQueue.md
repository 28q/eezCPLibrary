---
title: スライド区間の順序付き集約（SWAG）
documentation_of: ../../daily/data-structure/SlidingFoldQueue.hpp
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
