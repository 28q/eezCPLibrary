---
title: ロールバック付き Li Chao 木 (RollbackLiChao)
documentation_of: ../../daily/data-structure/RollbackLiChao.hpp
---

指定した座標で一次式の最小値または最大値を調べます。
直線全体や、横座標を半開区間に制限した一次式を追加できます。
追加の途中状態へ戻せるため、履歴を分岐して探索する用途にも使えます。

```cpp
#include "daily/data-structure/RollbackLiChao.hpp"

int main() {
    eez::daily::RollbackLiChao tree({0, 1, 2});
    tree.add_line({2, 1, 7}); // y = 2x + 1
    auto old = tree.snapshot();
    tree.add_segment(1, 2, {0, 0, 8});
    if (tree.query(1)->id != 8 || tree.query(2)->id != 7) return 1;
    tree.rollback(old);
    return tree.query(1)->value != 3;
}
```

## API

`eez::daily::RollbackLiChao(std::vector<Coord> coordinates, bool maximum=false)`。
問い合わせに使う座標だけを最初に登録します。
順不同・重複を許し、`maximum=true` で最大値を求めます。
`Coord` は符号付き 64 bit 整数です。

- `add_line(Line)`: すべての登録座標に式 `slope*x+intercept` を追加します。
- `add_segment(l,r,Line)`: 同じ式を登録座標のうち `[l,r)` のみに追加します。
  境界座標は未登録でもよい。空区間や登録座標を一つも含まない区間は何もしない。逆向きの区間には `std::invalid_argument` を送出します。
- `query(x) const`: `value,id` の組を `std::optional<Answer>` で返します。
  同値では小さい ID を採用し、候補がなければ `std::nullopt` です。
  未登録座標には `std::out_of_range` を送出します。
- `snapshot() const`: 現在の上書き履歴の深さを返す。追加した直線の本数ではなく、追加によって履歴が増えないこともある。
- `rollback(token)`: 現在の履歴に残っている深さまで戻します。
  深さが現在より大きければ `std::out_of_range` です。
- `commit()`: 木の現在状態を変えず上書き履歴だけを破棄します。

`Line` は `slope, intercept, id` の順で、すべて 64 bit です。
スナップショットは同じ履歴の現在の祖先に対してだけ使えます。
数値が同じでも、破棄された分岐や `commit` 前のトークンは再利用しないでください。
`value` は符号付き 128 bit で、全 64 bit 範囲の座標・係数を正確に比較します。

重複込みの入力座標数を $M$、登録された異なる座標数を $N$ とする。構築は $O(1+M\log(M+1))$。
全体追加・一点問い合わせは $O(1+\log(N+1))$、区間追加は $O(1+\log^2(N+1))$。
空の登録集合に直線を追加しても何も起きず、有効な問い合わせ座標はない。巻き戻しは取り消す上書き件数に比例する。
木は O(N) 領域を使い、これに上書き履歴が加わります。
`commit` 後も履歴の確保済み容量は再利用します。
GCC / Clang の 128 bit 整数を使いますが、SIMD は不要です。
