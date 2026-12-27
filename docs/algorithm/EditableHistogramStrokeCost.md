---
title: 高さ変更を K 列まで許してヒストグラムの横塗り回数を最小化する
documentation_of: ../../daily/algorithm/EditableHistogramStrokeCost.hpp
---

非負整数の高さ列が与えられる。高々 $K$ 本を任意の非負高さに変更した後、完成図形内の同じ行の連続マスを一回ずつ塗るときの最少回数を求める。

## API

`eez::daily::editable_histogram_stroke_cost(heights,k)`

変更後の高さ列を列挙せず、必要な横ストローク数を返す。 $0\le K\le N$、各高さは非負 int。ゼロ高を許し、全列変更可能なら 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $S=N-K$ として $O(N\log N+NS\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EditableHistogramStrokeCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(editable_histogram_stroke_cost({3,1,4},1)==3);
}
~~~

## 成立する理由

変更しない二つの高さの間で必要な上昇量は高さの正の差以上で、間を片端の高さにそろえれば等号となる。非変更列をちょうど $N-K$ 本選ぶ DP で、直前が高い場合と低い場合の最小値を高さの範囲ごとに取得する。

**関連問題：** [ABC145F](https://atcoder.jp/contests/abc145/tasks/abc145_f)
