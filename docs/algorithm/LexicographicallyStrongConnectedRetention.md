---
title: 指定サイズで連結な木頂点部分集合の逆添字辞書順最大化
documentation_of: ../../daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
---

## 問題

木で指定数の駅を閉鎖し、残る駅を連結に保つ。大きい駅番号から見た存続指標が辞書順最大となる閉鎖駅集合を求める。

## API

`lexicographically_strong_connected_retention(parent,close)`。$0\le close<N$。駅番号は $0,\dots,N-1$ で大きい順を優先する。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

最大番号駅は含めてよいので、これを根に取り直す。未確保の駅を残すには、既に残した根側領域へつなぐ一本道も残さなければならない。この長さを二分リフトで求め、残枠に入る最高番号駅は直ちに経路ごと採用する。連結集合はいずれの指定サイズにも一駅ずつ拡張できるので、後で完成できなくなることはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LexicographicallyStrongConnectedRetention.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto closed=lexicographically_strong_connected_retention({-1,0,1,2,1},2);
    assert((closed==std::vector<int>{0,3}));
}
~~~
{% endraw %}
