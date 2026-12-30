---
title: 二点の同時移動による先行訪問制約付き木全頂点巡回
documentation_of: ../../daily/algorithm/TwoPassTreePaintingTour.hpp
---

## 問題

木の二駒が各手に隣へ移る。第一駒は未処理の駅を下塗りし、第二駒は下塗り済みの駅を仕上げる。全駅の仕上げに必要な最少手数を求める。

## API

`TwoPassTreePaintingTour::minimum(parent,a,b)` は手数を返す。各手に第一駒、第二駒の順で隣へ一歩動く。初期駅 `a` は下塗り済み、`a==b` なら上塗り済み。親と頂点は 0 始まり、根の親は `-1`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

二駒間の距離を $d$、$h=\lceil d/2\rceil$、第二駒から第一駒への道を $h$ 進んだ駅を $c$ とする。最初の仕上げ駅 $v$ では両駒が訪問済みである。木の中点で距離を分け、奇数距離のときは第二駒の到着時刻の偶奇も考えると、その時刻は少なくとも $h+\operatorname{dist}(c,v)$。そこから全駅を仕上げるには $2(N-1)-\operatorname{ecc}(v)$ 歩以上かかり、遠心距離は一辺で高々 1 変わる。一方 $h$ 手で第二駒を $c$ へ寄せ、第一駒を同所または巡回の一手先に置ける。以後は同期して巡り、最遠の葉で終えると下界と一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoPassTreePaintingTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};
    assert(TwoPassTreePaintingTour::minimum(p,0,2)==4);
}
~~~
{% endraw %}
