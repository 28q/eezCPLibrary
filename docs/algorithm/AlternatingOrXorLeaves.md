---
title: 各段で OR と XOR が交替する列折り畳みを一点更新する
documentation_of: ../../daily/algorithm/AlternatingOrXorLeaves.hpp
---

長さが 2 のべき乗の列について、隣接二項の OR、次の段では XOR、以後交互に折り畳んで一値にする。元の一点を書き換えた直後の結果を求める。

## API

`eez::daily::AlternatingOrXorLeaves(a); assign(i,x); value()`

各更新後の根の値。`value()` は書き換えなしの値。 値は `uint32_t`。空列・二冪以外は `invalid_argument`、不正添字は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、一点更新 $O(\log N)$、値の参照 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingOrXorLeaves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AlternatingOrXorLeaves p({1,2,3,4}); assert(p.value()==4 && p.assign(0,4)==1);
}
~~~

## 成立する理由

各段のノードに、その下の連続した葉を問題指定の順に折り畳んだ値を保持する。書き換えた葉から根までの祖先以外は変わらない。葉の直上の OR から演算を切り替えて再計算すれば不変条件が戻る。

**関連問題：** [CF339D](https://codeforces.com/problemset/problem/339/D)
