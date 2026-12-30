---
title: 四近傍にちょうど3点を持つ点の欠損近傍を反復追加する閉包
documentation_of: ../../daily/algorithm/ComfortableCowClosure.hpp
---

指定された格子点に牛を1頭ずつ置く。四近傍のうち丁度3セルに仲間がいる牛があれば、残り1セルにも牛を追加する。これをなくなるまで繰り返すとき、各指定挿入後の追加頭数の最小値を求める。

## API

`comfortable_cow_closure(requested)`。座標は負でもよい。重複して同じ場所を指定しても手動配置は一頭と数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComfortableCowClosure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=comfortable_cow_closure({{0,0},{0,1},{1,0},{0,-1},{-1,0}});
    assert((p==std::vector<std::size_t>{0,0,0,1,0}));
}
~~~
{% endraw %}

## 正当性

周囲4セルのうち3セルがある牛では最後のセルも必須であり、どの解もすべての強制追加を含む。1セル追加したとき影響があるのは自身と四近傍だけ。新セルの行±列は既存の隣接セルの値の範囲内にあるので、初期指定座標の斜め境界を超えず、処理は必ず停止する。

## 計算量・制約

指定数 $Q$、全期間に置いた異なる牛数 $A$ とすると、時間 $O((Q+A)\log(A+2))$、領域 $O(Q+A)$（結果込み）。
