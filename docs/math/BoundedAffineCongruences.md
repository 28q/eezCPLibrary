---
title: 有界整数区間の一次合同式を追加・撤回
documentation_of: ../../daily/math/BoundedAffineCongruences.hpp
---

複数の周期条件と範囲制限をすべて満たす整数を、列挙せずに数えます。
条件をスタック順に撤回できるため、分岐探索にも使えます。

## API

- `BoundedAffineCongruences(lower,upper)`：両端を含む符号付き64ビット区間。
  逆転した範囲は空集合です。
- `intersect(a,b,m)`：符号付き64ビット a,b に対して ax ≡ b (mod m) を追加。
  m は正の符号なし64ビットです。`intersect_residues(a,b,m)` は
  a,b を符号なし64ビットで渡す版で、内部で法に正規化します。
- `clip(lower,upper)`：閉区間と交差。`snapshot()` は現在の履歴の深さ、
  `rollback(token)` はその祖先状態まで戻します。
  別分岐・別インスタンスのトークンは使えません。履歴を戻すと子のトークンは無効です。
- `count()` は符号なし128ビットで、2^64 個も表せます。
  `first()`、`kth(k)` は0始まりで、範囲外なら `nullopt`。
  `contains(x)` は所属判定。`progression()` は `{first,period,count}`。
  空なら `nullopt`、1点だけなら period=0 です。

現在の等差数列を一次合同式に代入し、添字の合同式を解きます。
2点以上残るときだけ間隔を掛け合わせるため、無制限な CRT 法の積は作りません。
合同式の追加は O(log(m+1))、他の問い合わせは O(1)。履歴の追加は償却 O(1)、撤回にかかる時間は捨てる履歴数以下です。
履歴の領域は現在の更新深さに比例します。

```cpp
#include <cassert>
#include "daily/math/BoundedAffineCongruences.hpp"
int main() {
    eez::daily::BoundedAffineCongruences set(-10,10);
    const auto state=set.snapshot();
    set.intersect(2,4,6); // x ≡ 2 mod 3
    assert(set.first()==-10 && set.kth(1)==-7 && !set.contains(0));
    set.rollback(state);
    assert(set.count()==21);
}
```
