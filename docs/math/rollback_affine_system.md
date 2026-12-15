---
title: ロールバック付き連立一次方程式
documentation_of: ../../daily/math/rollback_affine_system.hpp
---

体上の連立一次方程式に等式を足し、以前の状態へ戻す。
任意の線形形式がすべての解で同じ値を取るかも調べられる。
変数が一意に決まらなくても、変数の和などは決まる場合がある。

## API

- `RollbackAffineSystem<F> s(d)`：変数数 `d`、制約なしの状態を作る。
- `s.add(a, b)`：等式 `a · x = b` を追加する。
- `s.snapshot()`：現在のチェックポイントを返す。
- `s.rollback(t)`：現在の履歴上のチェックポイント `t` まで戻す。
  捨てた分岐で取得した番号は再利用できない。同じ番号でも同じ状態とは限らない。
- `s.rank()`：係数行列の階数。右辺や解の有無によらない。
- `s.consistent()`：解があるかを返す。
- `s.solution()`：自由変数を 0 にした解を返す。解がなければ `std::nullopt`。
- `s.forced(a)`：すべての解での `a · x` の共通値を返す。
  その値が解によって異なれば `std::nullopt`。解がなければ `std::logic_error`。

係数は長さ `d` の `std::vector<F>`。長さ不一致、負の変数数、
現在の履歴長より大きいチェックポイントには `std::invalid_argument`。
`F` は素数 modint などの厳密な体。`F(0)`, `F(1)`, `==`, `-`, `*`,
`-=`, `*=`, 非零元の `.inv()` が使えること。

```cpp
#include "daily/math/rollback_affine_system.hpp"
#include "daily/convolution/ntt998.hpp"

int main() {
    using F = eez::daily::ntt998::mint;
    eez::daily::RollbackAffineSystem<F> s(3);
    s.add({2, 4, 6}, 14);
    const auto t = s.snapshot();
    s.add({1, 2, 3}, 0); // 矛盾
    s.rollback(t);
    return s.consistent() && s.forced({1, 2, 3}) == F(7)
           && !s.forced({1, 0, 0}) ? 0 : 1;
}
```

### 原理と計算量

新しい等式を既存のピボットで消去する。既存行は編集せず、
新しいピボット、従属、矛盾のいずれかを履歴に記録する。
線形形式の係数を同じ方法で消去し、余りが零なら共通値が決まる。

`add`、`solution`、`forced` は高々 $O(d^2)$ 回の体演算。
その他の照会は $O(1)$。ロールバックは戻す追加の件数に線形
（自明に破棄できない `F` では破棄する係数の分もかかる）。
履歴長を $h$ として空間は $O(d^2+h)$。
