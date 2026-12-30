---
title: 位置別の左方区間への一括移送で先頭に全量を集約する最少回数
documentation_of: ../../daily/algorithm/LeftReachBowlConsolidation.hpp
---

## 問題

位置ごとの左への可動幅と初期の豆の有無に対し、一つの椀の任意個をその左の許容区間へ分配し全量を先頭へ集める最少操作数。

## API

`left_reach_bowl_consolidation(reach, occupied)`。`reach[i]` は $0$ 以上 $i$ 以下、`occupied` は最初に一粒以上あるかの 0/1 列。個数は答えに影響しない。到達不能は `nullopt`。空列は 0。

## 計算量

時間 $O(N)$、空間 $O(1)$（入力列を除く）。

## なぜ正しいか

隣接する初期の非空位置を小さい方から $j,i$ とする（0 は常に目標）。$i$ の豆が初めて $j$ 以下へ渡る一歩は、着地点が区間なので $j$ に変更できる。$j>0$ も必ず一度操作するため、両方をそこでまとめても損はない。従って各区間で $i$ から $j$ へ至る最少手数を足す。$k$ 手以内に到達可能な位置は $i$ から左端まで連続するので、新たに届いた帯のみを走査して次の左端を求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeftReachBowlConsolidation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(left_reach_bowl_consolidation({0,1,2,1,1},{0,0,1,0,1})==3);
}
~~~
{% endraw %}
