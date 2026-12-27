---
title: 一斉解禁後に選んだ区間だけを倍速にする最短所要時間
documentation_of: ../../daily/algorithm/LateSectionAccelerations.hpp
---

## 問題

順番に通る区間の長さ、速度変更の解禁時刻、変更できる区間数上限が与えられる。解禁後の選んだ区間だけ速度を二倍にするとき、全区間を通過する最短時間を求める。

## API

`twice_time(length, unlock, limit)`。平常は 1 距離に 2 時間、解禁後の選択区間のみ 1 時間。`uint32_t` の距離列は非空でなくてもよい。真の答えの二倍が `uint64_t` を超える場合は `overflow_error`。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

解禁時刻までは区間選択によらず全て同じ軌跡を進む。解禁瞬間に残っていた区間ごとに、通常時の残り時間を $r_i$ とすると、その区間を選ぶ効果は $r_i/2$ で他区間と独立。大きい効果から上限個数まで選ぶ。時間を二倍して解禁が区間途中でも丸めない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LateSectionAccelerations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3};assert(LateSectionAccelerations::twice_time(a,1,1)==7);
}
~~~
{% endraw %}
