---
title: 到着時に頂点値を法12で加算する木歩道の全頂点一致の始点
documentation_of: ../../daily/algorithm/ClockTreeStarts.hpp
---

## 問題

木の辺を歩き到着した都市の時計が一つ進む。初期位置は進めない。全時計を同時に12にできる出発点を全列挙。

## API

`clock_tree_starts(reading,roads)`。初期値は 1～12、木は空以外。0 手での成功も可。戻り値は昇順の出発頂点。根を変えて全探索せずに判定する。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

木の二部彩色を考える。閉歩道の到着回数は両色で同数、始点と異なる色で止まると相手色が一回多い。よって両色の時計和の差（始点色−相手色）は 12 を法として 0 または 1 が必要。葉を整理する深さ優先往復で、葉と親の間を必要回数往復して根以外を 12 にし、最後の根も 12 なら終了する。根が 1 のときは最後に根へ戻る直前で終了できる。単頂点では移動できないので初めから 12 のときだけ成功する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ClockTreeStarts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>v{11,12};std::vector<std::pair<int,int>>e{{0,1}};
    assert((clock_tree_starts(v,e)==std::vector<int>{1}));
}
~~~
{% endraw %}
