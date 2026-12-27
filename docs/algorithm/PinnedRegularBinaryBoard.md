---
title: 必須の1を保ち全行・全列に同数の1を置く
documentation_of: ../../daily/algorithm/PinnedRegularBinaryBoard.hpp
---

一辺 N の二値盤に高々 K 個の指定位置がある。指定位置を全て1に保ち、どの行・どの列の1の数もちょうど K 個になる配置を構成する。

## API

`pinned_regular_binary_board(n,k,required)`。指定の個数は K 以下、$0\le K\le N$。同一位置の重複も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PinnedRegularBinaryBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=pinned_regular_binary_board(3,1,{{1,0}}); assert(v.size()==3 && std::find(v.begin(),v.end(),Cell{1,0})!=v.end());
}
~~~
{% endraw %}

## 正当性

差 (列−行) mod N が一定の巡回対角線は各行・各列を一度だけ覆う。指定点の属する対角線を全て採用しても本数は K 以下。別の対角線で K 本まで補えばよい。

## 計算量・制約

時間 $O(N+NK)$、追加空間 $O(N)$、出力 $O(NK)$。
