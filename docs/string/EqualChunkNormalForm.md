---
title: 同字をちょうど K 個ずつ消し尽くす
documentation_of: ../../daily/string/EqualChunkNormalForm.hpp
---

## 問題

同じ文字が $K$ 個隣接する部分を選び、その $K$ 個だけを削る。この操作が不可能になるまで続けたときの最終列を求める。

## API

`equal_chunk_normal_form(P,K)`（名前空間 `eez::daily`）。`string` を返す。$K=0$ は `invalid_argument`。途中で止める問題とは契約が異なる。消去回数は $(N-\mathrm{length}(結果))/K$。

## 判定と計算量

重ならない二つの削除は交換可能。重なるなら同一文字の同じランの中にあり、どちらを削っても全く同じ列になる。各手で長さが減るので、長さに関する帰納法で最終列が一意。ランを積むスタックで $K$ 到達時に即座に消去する。

$N=\lvert P\rvert$。時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/EqualChunkNormalForm.hpp"
#include <array>
#include <cassert>
int main() {
    assert(eez::daily::equal_chunk_normal_form("deeedbbcccbdaa",3)=="aa");
}
~~~
