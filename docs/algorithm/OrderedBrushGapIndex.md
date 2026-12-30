---
title: 指定除外区間を残す色番号の非減少上書きの最小操作回数
documentation_of: ../../daily/algorithm/OrderedBrushGapIndex.hpp
---

数値が大きいほど濃い色を表す目標列が与えられる。区間を同一値で上書きできるが、既に設定済みの値を下げる上書きは不可。指定区間を未更新として、それ以外を目標値にする最小操作回数を区間ごとに求める。

## API

`eez::daily::OrderedBrushGapIndex(colors); strokes(l,r)`

複数の空白区間候補を独立に問い合わせる索引。 大きい値が濃色。0 始まり。空の空白区間（$l=r$）なら列全体を跨いで塗れる。範囲外は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、問い合わせ $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedBrushGapIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    OrderedBrushGapIndex p({1,2,1}); assert(p.strokes(1,2)==2 && p.strokes(1,1)==2);
}
~~~

## 成立する理由

左から筆の色を増加スタックで管理する。目標より濃い筆はこの点を越えられず、取り除く必要がある。そのあと同色筆が残れば再利用でき、無ければ新しい一筆が必要。この選択は下界を達成する。空白が非空なら筆がそこを越えることはできず、左右の独立な最小値を足す。

**関連問題：** [USACO 2021 January Silver No Time to Paint](https://usaco.org/index.php?page=viewproblem2&cpid=1087)
