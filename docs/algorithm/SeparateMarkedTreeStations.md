---
title: 指定駅を残して互いに行き来できなくする最少の中継駅休止数
documentation_of: ../../daily/algorithm/SeparateMarkedTreeStations.hpp
---

## 問題

木上の指定駅を除去せず、どの二指定駅間も切断するために休止する非指定駅の最小数を各問合せで求める。

## API

`SeparateMarkedTreeStations(n, edges, root=0)` で木を前処理し、`.close(marked)` へ指定駅を渡す。答えの頂点を除くと各成分の指定駅は高々一つ。重複指定可。直接隣り合う指定駅は分離できない。

## 計算量

前処理は時間・空間 $O(N)$。指定数 $K\ge2$ の照会は時間 $O(K\log(KN))$、追加空間 $O(K)$。

## なぜ正しいか

指定駅とその LCA の仮想木を作る。各枝は、処理済み子孫の未分離の指定駅が親へまだ繋がるかを返す。指定駅では開いている各子枝を一箇所ずつ切る必要がある。非指定駅で二枝以上が開いていれば、この頂点を切る一回が必要な分離をすべて兼ね、祖先側も安全になる。一枝以下なら後で上にまとめられるため保留する。隣接指定駅以外は仮想辺の内部または非指定端点で切れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SeparateMarkedTreeStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SeparateMarkedTreeStations t(4,{{0,1},{1,2},{1,3}});
    auto p=t.close({0,2,3});
    assert(p && *p==std::vector<int>({1}) && !t.close({1,2}));
}
~~~
{% endraw %}
