---
title: 目標を残すための最少区間削除
documentation_of: ../../daily/string/MinimumBlockErases.hpp
---

## 問題

1 回で現在の文字列の空でない任意の連続区間を削除できる。$P$ を $Q$ に変える最少回数を求める。

## API

`minimum_block_erases(P,Q,cell_limit=50000000)`（名前空間 `eez::daily`）。`optional<size_t>`。空の目標、同じ入力も扱う。一般 DP が上限 $NM$ を超えれば `length_error`。

## 判定と計算量

残る文字が確定すると、削れる元の位置はそれらの間の空隙に分かれる。非空の空隙は各 1 手必要で、まとめて削れば達成できる。埋め込みを選ぶ DP は直前が保持か削除かを区別し、削除区間を新しく始めた時だけ 1 を加える。

$N=\lvert P\rvert, M=\lvert Q\rvert$。最悪時間 $O(NM)$、補助領域 $O(M)$（空の目標は $O(1)$）。

## 使用例

~~~cpp
#include "daily/string/MinimumBlockErases.hpp"
#include <array>
#include <cassert>
int main() {
    assert(eez::daily::minimum_block_erases("axbcy","abc")==2);
    assert(!eez::daily::minimum_block_erases("ba","ab"));
}
~~~
