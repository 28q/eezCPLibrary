---
title: 偶数行と奇数行を逆方向へ回す反復の最小周期を求める
documentation_of: ../../daily/algorithm/AlternatingRowShiftPeriod.hpp
---

各ステップで偶数行を左へ一つ、奇数行を右へ一つ循環シフトする。盤面が初めて元に戻る周期と、指定回数後に元と一致するかを求める。

## API

`alternating_row_shift_period(matrix)`。`returns_after(k)` は64bitのステップ数に対応。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingRowShiftPeriod.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{1,2,1,2});auto z=alternating_row_shift_period(a);assert(z.period==2 && z.returns_after(4));
}
~~~
{% endraw %}

## 正当性

左右の向きは行の最小周期を変えない。KMPの最長真境界から各行の周期を計算し、それらの最小公倍数を取る。すべて行長の約数なので全体周期も行長以下。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(H+W)$。空盤は周期1。
