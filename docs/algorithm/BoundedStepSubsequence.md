---
title: 採用後の隣接差が指定範囲の最長部分列を復元する
documentation_of: ../../daily/algorithm/BoundedStepSubsequence.hpp
---

整数列から要素を削除する。残った列の隣接差「次の値−直前の値」が毎回 $[L,R]$ に入るようにして、最も多くの位置を残す。

## API

`eez::daily::bounded_step_subsequence(a, lo, hi)`

最長の残存部分列の元添字リスト。 $L>R$ の場合は `invalid_argument`。非減少に限定されず負の範囲・差 0 も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedStepSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=bounded_step_subsequence({1,4,3,7,6},1,3); assert(p.size()==3);
}
~~~

## 成立する理由

値 $v$ を末尾に採用する直前の値は $[v-R,v-L]$ の中から選ぶ。この範囲での最長長とその末尾添字を値圧縮したセグメント木で持ち、現在位置を読んでから一点を更新する。親ポインタをたどれば元位置の増加も保証される。

**関連問題：** [ABC339E](https://atcoder.jp/contests/abc339/tasks/abc339_e)
