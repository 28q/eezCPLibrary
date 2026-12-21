---
title: 有界整数区間の一次合同式を追加・撤回
documentation_of: ../../daily/math/BoundedAffineCongruences.hpp
---

## 問題

整数の閉区間と、一次合同式・範囲制限の追加および撤回に対して、現在の全条件を満たす整数の個数や、小さい方から指定順位の整数を求める。

## API

- `BoundedAffineCongruences(lower,upper)`：両端を含む符号付き64ビット区間。
  逆転した範囲は空集合です。
- `intersect(a,b,m)`：符号付き64ビット a,b に対して ax ≡ b (mod m) を追加。
  m は正の符号なし64ビットです。`intersect_residues(a,b,m)` は
  a,b を符号なし64ビットで渡す版で、内部で法に正規化する。法 $0$ は解集合が空でも `std::invalid_argument`。
- `clip(lower,upper)`：閉区間と交差。`snapshot()` は現在の履歴の深さ、
  `rollback(token)` はその祖先状態まで戻します。
  トークンは深さの整数で、由来は検査しない。同一インスタンスの現在の祖先状態のものだけを使う。深さが現在より大きければ `std::out_of_range`。別分岐に移った後は、以前の深さが再登場しても古い状態を指さない。
- `count()` は符号なし128ビットで、2^64 個も表せます。
  `first()` は最小解、空なら `std::nullopt`。`kth(k)` は昇順の0始まりで、範囲外なら `std::nullopt`。
  `contains(x)` は所属判定。`progression()` は `{first,period,count}`。
  空なら `nullopt`、1点だけなら period=0 です。

現在の等差数列を一次合同式に代入し、添字の合同式を解きます。
2点以上残るときだけ間隔を掛け合わせるため、無制限な CRT 法の積は作りません。
法 $m\ge2$ の合同式の追加は $O(\log m)$、$m=1$ の追加と他の問い合わせは定数時間。履歴の追加は償却 O(1)、撤回にかかる時間は捨てる履歴数以下です。
履歴の要素数は現在の更新深さに比例する。ただし巻き戻しても配列の確保済み容量は残り得る。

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
