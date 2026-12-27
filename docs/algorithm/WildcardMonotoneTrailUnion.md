---
title: 方向ワイルドカードの全単調経路が覆う領域を層別に求める
documentation_of: ../../daily/algorithm/WildcardMonotoneTrailUnion.hpp
---

左上から右下へ進む列に D、R、? が与えられる。?を個別に確定した全有効経路のうち、いずれかで訪れるセルの総数と各時刻の到達行範囲を求める。

## API

`wildcard_monotone_trail_union(h,w,word)`。長さはH+W−2。時刻t・行rのセルは(r,t−r)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WildcardMonotoneTrailUnion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=wildcard_monotone_trail_union(2,3,"?R?"); assert(v && v->count==6);
}
~~~
{% endraw %}

## 正当性

?のうち下移動にする総数は固定。接頭辞に割り当てる下移動の数は、残る?だけでは埋まらない分以上、かつ接頭辞の?数と必要総数以下の全整数を取りうる。固定D数を足すと到達行は隙間のない閉区間となり、時刻別の層は互いに交わらない。

## 計算量・制約

時間・出力込み空間ともに $O(H+W)$。
