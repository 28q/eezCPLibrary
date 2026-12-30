---
title: 両端削除・再挿入を高々 K 回行って取り出した要素の和を最大化
documentation_of: ../../daily/algorithm/DequeTakeAndReturnBudget.hpp
---

整数列の左右端から1項を取り出すか、取り出した項を任意の端に戻す。高々 K 回の操作後に取り出したままの値の総和を最大化する。

## API

`eez::daily::deque_take_and_return_budget(values,k)`

最大価値、左右からの取得数、最後に返す元添字を返す。 空の持ち物から開始し、操作を一度もしなくてよい。$K\ge0$。負値も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $B=\min(N,K)$ として $O(B^3\log(B+2))$ 時間、$O(B)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DequeTakeAndReturnBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=deque_take_and_return_budget({-4,7,3},3); assert(q.value==10);
}
~~~

## 成立する理由

最終的に持つ元要素は、ある左接頭辞と右接尾辞の中にある。一度取り出したものを途中で戻して再度取る必要はなく、必要な要素の取得後に不要な負値から返せば最適である。

**関連問題：** [ABC128D](https://atcoder.jp/contests/abc128/tasks/abc128_d)
