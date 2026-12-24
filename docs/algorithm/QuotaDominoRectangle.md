---
title: 横向き枚数を指定してドミノで敷き詰める
documentation_of: ../../daily/algorithm/QuotaDominoRectangle.hpp
---

空の長方形に対し、横向きドミノをちょうど $K$ 枚使い、残りを縦向きドミノにして全セルを一度ずつ覆う配置を求める。

## API

`quota_domino_rectangle(h,w,k)`（名前空間 `eez::daily::board`）

`optional<vector<pair<Cell,Cell>>>`。各要素は実際の一枚の両端。奇面積や数量不足では `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuotaDominoRectangle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=quota_domino_rectangle(3,4,2);
    assert(p && p->size()==6);
}
~~~
{% endraw %}

## 判定の根拠

高さが奇数なら各列で縦ドミノだけでは埋まらないため、少なくとも幅の半分の横ドミノが必要。最初の行を横で埋める。幅が奇数なら同様に一列を縦で埋める。残った偶数×偶数では横枚数は偶数でなければならない（交互の列にあるセル数を法二で数える）。$2\times2$ ごとに横二つか縦二つを選べば、許される全偶数を実現できる。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
