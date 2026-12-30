---
title: 唯一空き位置への方向付き隣接移動・飛越による最短列変換
documentation_of: ../../daily/algorithm/ToadFrogExchange.hpp
---

## 問題

唯一の空きマスがある方向付きの列から、前へ1歩または逆向きの1匹を跳び越して指定列にする最短手順を求める。

## API

`toad_frog_exchange(p,q,limit=100000)` は各手で動かす元マス番号列、不能なら `nullopt`を返す。

文字は > と < とピリオド。横幅25以下、状態予算超過は length_error。後退・同じ向きの個体の飛び越しは禁止。

## 計算量

N は幅、S は生成状態数。 時間 $O(SN\log(S+1))$、領域 $O(SN)$。

## なぜ正しいか

空きマスの左右2マス以内を調べれば全合法手を尽くす。実際の配置の幅優先探索と親位置の逆追跡で最短手順が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ToadFrogExchange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=toad_frog_exchange(">.<","<.>"); assert(a && a->size()==3);
}
~~~
{% endraw %}
