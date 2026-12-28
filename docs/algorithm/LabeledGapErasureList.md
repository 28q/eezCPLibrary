---
title: 指定ラベル直後の挿入と二ラベル間の一括消去を行う
documentation_of: ../../daily/algorithm/LabeledGapErasureList.hpp
---

一意なラベル列に、指定した要素の直後への挿入と、二つの現存ラベルの間の全消去を行う。各消去で取り除いた個数とラベル和を求める。

## API

`eez::daily::LabeledGapErasureList(first=0)`

insert_after(at,label)、erase_between(x,y) が count と sum、contains(label) が生存判定。 挿入に使う int ラベルは過去にも使われていないこと。両端の指定順は任意。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $T$ 個のラベルに対し構築以降の挿入・生存照会 $O(\log T)$、$D$ 点の消去 $O(\log T+D)$。合計領域 $O(T)$。

## 使用例

~~~cpp
#include "daily/algorithm/LabeledGapErasureList.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LabeledGapErasureList s; s.insert_after(0,9); s.insert_after(9,2); auto z=s.erase_between(2,0); assert(z.count==1 && z.sum==9);
}
~~~

## 成立する理由

双方向リストで一方の指定端から左右を同じペースで進み、相手を先に見つけた向きだけ消す。遠い側まで全走査せず、たどる長さは消去数に比例。各点は全操作を通じ高々一度しか消えない。

**関連問題：** [ABC421F](https://atcoder.jp/contests/abc421/tasks/abc421_f)
