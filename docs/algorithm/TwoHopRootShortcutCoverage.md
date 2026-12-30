---
title: 根からの全頂点距離を2以下にする最少辺追加
documentation_of: ../../daily/algorithm/TwoHopRootShortcutCoverage.hpp
---

## 問題

木の本部から各駅への最短距離が全て二以下となるよう新しい無向路線を追加する。最少本数と新設する路線の例を求める。

## API

`endpoints(parent)`。木の根を本部とする。返り値の各頂点に本部から道路を一本ずつ追加すれば達成できる。任意の二駅間の道路を許しても必要本数は減らない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

任意の解を、本部に接する新辺は保ち、その他の新辺を使って二手目に到着した駅は本部への直接辺に置く形へ変換できる。非本部の新辺の両端とも一手目で届く場合、この新辺を使う必要はなく、それ以外では二手目の到着候補は高々一つなので新辺本数は増えない。深さ三以上でまだ覆われない最深駅 $v$ を選び、その親 $p$ を本部と結ぶと、$p$ と全隣接駅を覆う。$v$ を既存の最後の辺で覆う候補は $v,p$ と子である。このうち深さが $v$ 以下の未処理点について $p$ が少なくとも同じ範囲を覆う。直接の新辺で $v$ だけを覆う場合も置換できる。これを深い順に反復する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHopRootShortcutCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2,3};auto a=TwoHopRootShortcutCoverage::endpoints(p);
    assert(a.size()==1 && a[0]==3);
}
~~~
{% endraw %}
