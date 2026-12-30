---
title: 一度の辺逆走を許す有向グラフの最大異なる頂点数の閉歩道
documentation_of: ../../daily/algorithm/SingleReversedArcRoundtrip.hpp
---

## 問題

指定地点から戻る閉歩道で高々一度だけ道路を逆向きに通る。訪問した異なる頂点数の最大値。

## API

`single_reverse_roundtrip(n,arcs,s)` は各辺を通常は順方向に通り、全行程で高々一度だけ一辺を逆向きに通る閉歩道の最大訪問数。始点も 1 頂点に数える。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

強連結成分は通過の際に全頂点を訪ねられる。縮約 DAG 上で、逆に使う辺を $v\to u$ とすると、行きは $s$ から $u$、帰りは $v$ から $s$ の順向き経路。二経路は始点成分以外で交わると DAG に閉路ができるため独立に最大化できる。最大経路重みの二つの DP 表で各辺を照合する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleReversedArcRoundtrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{2,1},{2,0}};
    assert(single_reverse_roundtrip(3,e,0)==3);
}
~~~
{% endraw %}
