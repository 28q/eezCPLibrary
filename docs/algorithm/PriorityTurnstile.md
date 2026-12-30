---
title: 直前の種別を優先する到着イベントの処理時刻
documentation_of: ../../daily/algorithm/PriorityTurnstile.hpp
---

## 問題

人ごとの到着時刻と入場・退場方向に対し、毎秒1人だけ、直前の通行方向を優先するゲートでの各人の通過時刻を求める。

## API

`priority_turnstile(arrive,direction,idle_priority=1)` は元番号順の通過時刻列を返す。

空き時間の直後は idle_priority を優先。方向内は到着順、同時到着は元番号順。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

二方向の先頭と直前の方向だけで次の通行者が一意に決まる。両方空の区間では次の到着まで時計を進めて初期優先に戻す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityTurnstile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=priority_turnstile(std::vector<std::uint64_t>{0,0,1},std::vector<int>{0,1,1}); assert(t[0]==2);
}
~~~
{% endraw %}
