---
title: ロールバック付き Li Chao 木 (RollbackLiChao)
documentation_of: ../../daily/data-structure/RollbackLiChao.hpp
---

照会座標の集合と、直線・半開区間付きの一次式の追加、巻き戻し、照会が与えられる。
指定座標に適用される一次式の最小値または最大値とその ID を求める。
現在の履歴を祖先まで巻き戻せるが、任意の一本だけの削除や破棄済み分岐への移動はできない。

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

重複込みの入力座標数を $M$、登録された異なる座標数を $N$ とする。構築は $O(M\log M)$。$M\le1$ の構築は定数時間。
一点照会は最悪 $O(\log(N+2))$。履歴記録の配列拡張を含め、全体追加は償却 $O(\log(N+2))$、区間追加は償却 $O(\log^2(N+2))$。
空の登録集合に直線を追加しても何も起きず、有効な問い合わせ座標はない。履歴を $K$ 件取り消す巻き戻しは $O(K)$。その件数が $0$ の場合は定数時間。
木は $O(N)$ 領域を使い、これに上書き履歴の確保済み容量が加わる。
`commit` 後も履歴の確保済み容量は再利用します。
GCC / Clang の 128 bit 整数を使いますが、SIMD は不要です。
