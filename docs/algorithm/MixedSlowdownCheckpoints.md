---
title: 時刻・位置イベントで単位距離時間が変わる到達時刻の有理数計算
documentation_of: ../../daily/algorithm/MixedSlowdownCheckpoints.hpp
---

## 問題

経過時刻または通過距離が指定値となるたび、単位距離の走行時間が一ずつ増える。全イベントに従った目標距離への到着時刻。

## API

`mixed_slowdown_time<Scalar=Rational64>(finish,times,distances)`。距離・時刻は `uint32_t`。同時に複数の予定があれば件数ぶん減速、ゴール以後の予定は無視。既定の `Rational64` は既約分数が範囲外なら `overflow_error`。より大きな厳密有理数型も指定可能。

## 計算量

予定数 $E$ に対し時間 $O(E\log E)$（有理数演算を単位時間とする）、空間 $O(E)$。

## なぜ正しいか

次に起こるのは、未処理で最も早い時刻指定か最も近い距離指定（あるいはゴール）。現在の一定ペースで両候補の時刻を厳密に比較し、そこまで進めて同時に起きた予定をすべて消費する。以降の予定に対して同じ不変条件が成り立つ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MixedSlowdownCheckpoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> ts{1},ds{1};auto t=mixed_slowdown_time(4,ts,ds);
    assert(t==Rational64(10));
}
~~~
{% endraw %}
