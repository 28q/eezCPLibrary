---
title: 禁止添字を避ける 1〜M の加算で指定位置に到達する最短列
documentation_of: ../../daily/algorithm/SafeLandingDiceRoute.hpp
---

## 問題

進む幅は毎回1以上の指定上限以下。着地できるマスだけを経由し終点にちょうど達する最少手数の出目列。

## API

`safe_landing_dice_route(safe,max_step)`。`safe[i]` は着地可能なら 1。0 から最終マスへの最短の出目列のうち辞書順最小のものを返す。列は空でないこと、最大出目は正。出発・終点が禁止なら `nullopt`。

## 計算量

時間 $O(N)$、空間 $O(K)$（返す出目数）。

## なぜ正しいか

終点から逆に辿り、一手で戻れる着地可能マスのうち最左を選ぶ。任意の経路と終点側から歩数を揃えると、貪欲法の各着地点は他方の対応点より右にはならない（後者の前の点が候補区間内なら選択規則より、区間より右なら自明）。したがって最短で 0 に着き、最短経路同士で順向きに最初に異なる着地でも左側を選ぶので出目列は辞書順最小。一回の探索でとばしたマスはすべて着地禁止なので、次の着地可能マスはこの区間より左。したがって各探索で調べる禁止マスは重複しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SafeLandingDiceRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>ok{1,0,1,1,0,1};auto r=safe_landing_dice_route(ok,3);
    assert((r && *r==std::vector<int>{2,3}));
}
~~~
{% endraw %}
