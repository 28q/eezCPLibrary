---
title: 少数の追加出口を持つ順方向環状線の指定手数の旅程数
documentation_of: ../../daily/algorithm/SparseExitCircularJourneys.hpp
---

## 問題

順方向の環状線に追加の片道出口が与えられる。指定駅からちょうど $K$ 回移動したときの旅程数を各終点について求める。

## API

`counts(n, exits, s, k, mod)`。既定は $0\to1\to\cdots\to N-1\to0$。余分な `exits` は同じ辺を重ねて数えないため自己辺・既定辺・重複は禁止。結果を駅番号順で返す。

## 計算量

追加辺数 $M$、手数 $K$ に対し時間 $O(N+M\log M+K(M+1))$、空間 $O(N+M)$。

## なぜ正しいか

既定辺だけの遷移は個数配列を一つ巡回シフトすることに等しい。論理座標の先頭索引を一つずらせば要素のコピーは不要。シフト前に各追加辺の始点の値を保存し、シフト後の終点へ足すことで同一ステップ内の連鎖を防ぐ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SparseExitCircularJourneys.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SparseExitCircularJourneys;std::vector<P::Edge> e{{0,2}};
    auto r=P::counts(3,e,0,2);assert(r[0]==1 && r[2]==1);
}
~~~
{% endraw %}
