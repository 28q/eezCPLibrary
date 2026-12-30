---
title: 色別個数上限付き幅2以上の単色帯による全盤敷き詰め
documentation_of: ../../daily/algorithm/StockedStripePainting.hpp
---

高さ $H$、幅 $W$ の盤面と色別の塗料個数に対し、盤面全体を同方向の帯で覆う。各色は高々一本、帯幅は二以上、各セルが塗料一個を消費する。

## API

`stocked_stripe_painting(h,w,stock)`（名前空間 `eez::daily::board`）

`optional<StripePlan>`。`horizontal` と各 `{color,begin,end}` が軸に沿う半開区間。部分的な塗り方・縦横混在・余り一マスの帯は不可。空盤面は空の解。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StockedStripePainting.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=stocked_stripe_painting(3,5,{9,6});
    assert(v && !v->horizontal && v->runs.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

各向きで在庫を帯の長さで割り、各色の最大幅を得る。幅二未満を捨て、容量が大きい条件から目標幅に届くまで選ぶ。この最少色数を $m$ とすると、$2m$ が目標幅を超えればどの選択も不可。そうでなければ各帯に二ずつ配り、残りを各容量まで順に配れる。

## 計算量と契約

色数を $C\ge2$ として時間 $O(C\log C)$、空間 $O(C)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
