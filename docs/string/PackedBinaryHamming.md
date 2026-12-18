---
title: 更新できるビット列の区間ハミング距離
documentation_of: ../../daily/string/PackedBinaryHamming.hpp
---

## 問題

更新可能な2つのビット列に対して、指定された同じ長さの区間を比較し、異なる位置の個数や添字を求める。
同じ列の2区間を比較してもよい。

## API

- `eez::daily::PackedBinaryHamming(s)`：`'0'`・`'1'` の列で構築。異なるバイトは `std::invalid_argument`。 `PackedBinaryHamming(n,bit=false)` は初期値を揃える。
- `size()` は長さ。`get(i)`、`set(i,bit)`、`flip(i)` は0始まりで1点の読み取り・更新。範囲外は `std::out_of_range`。
- `distance(l,other,r,len)`：この列の位置 $l$ と `other` の位置 $r$ から長さ `len` を比較。両方の区間が各列に収まること。長さ0なら各列の末尾も開始位置として使える。区間が範囲外なら `std::out_of_range`。64の倍数にそろえる必要はない。
- `first_mismatch(l,other,r,len)` と `mismatches(l,other,r,len)`：最初の不一致位置、または全不一致位置。返す位置は区間先頭からの相対添字。最初の不一致がなければ `std::nullopt`。全不一致位置は相対添字の昇順で返す。

~~~cpp
#include "daily/string/PackedBinaryHamming.hpp"
#include <cassert>
int main() {
    eez::daily::PackedBinaryHamming a("10110");
    const eez::daily::PackedBinaryHamming b("00101");
    assert(a.distance(1, b, 0, 4) == 1 && a.first_mismatch(1, b, 0, 4) == 1);
    a.flip(2);
    assert(a.distance(1, b, 0, 4) == 0);
}
~~~

## 計算量

長さ $N$ の列を $O(\lceil N/64\rceil)$ ワードで保持する。点操作は $O(1)$。
比較長 $L>0$ に対し距離と最初の不一致は最悪 $O(\lceil L/64\rceil)$ ワード演算、後者は不一致が見つかればそのワードで終了する。全列挙はこの時間に不一致数を加えたもの。$L=0$ は定数時間。
