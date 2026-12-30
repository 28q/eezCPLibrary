---
title: 交互に前進・後退するオフセット遷移の初期移動幅別累積費用
documentation_of: ../../daily/algorithm/AlternatingJumpTollProfile.hpp
---

## 問題

先頭の歩幅を変え、現在地の歩幅だけ右・左へ交互に進む。各初手で場外へ出るまでの総歩幅、または永久に巡回するかを求める。

## API

`totals(tail)` は先頭以外の正の歩幅を受け取る。返値の添字 `i-1` が初手 `i`。

## 計算量

時間・空間ともに \(O(N)\)。

## なぜ正しいか

先頭以外では位置と次の方向が同じなら以後の道は固定である。先頭に戻って右向きなら初期状態の反復、左向きなら初手と同じ量を一度払い場外に出る。各状態を一度だけ確定する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingJumpTollProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=AlternatingJumpTollProfile::totals({1,3});
    assert(z[0] == std::nullopt && z[1] == 5);
}
~~~
{% endraw %}
