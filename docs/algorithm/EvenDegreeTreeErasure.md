---
title: 現在次数が偶数の頂点だけを消す全削除順
documentation_of: ../../daily/algorithm/EvenDegreeTreeErasure.hpp
---

## 問題

木から現在次数の偶数な頂点を一つずつ、その接続辺ごと削除する。全頂点を消す順序または不可能を求める。

## API

`order(parent)` は現在次数が偶数の頂点だけを順に消す。返値は0始まりの頂点列。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

残した子部分木の全頂点は親との辺を含めて奇数次数である。親側を切り離せば根だけ偶数になるので、上から順に全削除できる。これを子から処理し、現在の根の次数が偶数ならその部分木を取り除く。偶数次数だけで消すなら消えた辺数も偶数であり、\(N\) は奇数が必要。未削除の根以外は奇数次数で、削除した非根部分木は偶数頂点なので、奇数サイズの木の最後の根は偶数次数になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EvenDegreeTreeErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=EvenDegreeTreeErasure::order({-1,0,0});
    assert(q && q->front()==0 && q->size()==3);
}
~~~
{% endraw %}
