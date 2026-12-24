---
title: 各片の 1 が上限以下になる全幅切断
documentation_of: ../../daily/algorithm/ChocolateFullLineCuts.hpp
---

二値盤面を、端から端まで通る水平線・垂直線で分ける。各長方形内の 1 が高々 $K$ 個になる最小切断数を求める。既存の片だけを切るギロチン分割とは異なる。

## API

`chocolate_full_line_cuts(p,k,short_limit=15)`（名前空間 `eez::daily::board`）

`ChocolatePlan{verdict,rows,columns}`。切れ目はその番号の直前。`solved,impossible,width_limit` を区別する。短辺上限 $0$～$24$、$K\ge0$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChocolateFullLineCuts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=chocolate_full_line_cuts({"11","11"},1);
    assert(v.verdict==ChocolateVerdict::solved && v.rows.size()+v.columns.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

短い軸の切れ目集合を列挙する。それを固定したら、各帯の 1 の合計を維持し、いずれかが超える最初の列の直前に切れ目を置く。非負なので、もっと早く切るより次の区間を狭めず、この貪欲法で切れ目数が最小。単独の一列で容量を超す帯があればその候補は不可。

## 計算量と契約

短辺を $S$ として時間 $O(HW2^S)$、追加空間 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
