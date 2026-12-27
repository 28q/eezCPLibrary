---
title: ランプ配置の全ての部分集合について照らされる床数を合計する
documentation_of: ../../daily/algorithm/AllLampSubsetIllumination.hpp
---

壁に遮られるまで上下左右を照らすランプを、任意の床の部分集合に置く。全ての配置について照らされる床数の合計を指定法で求める。

## API

`all_lamp_subset_illumination(wall, mod)`。0は床、1は壁、法は正。空の配置も含める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AllLampSubsetIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(all_lamp_subset_illumination({"00"},97)==6);
}
~~~
{% endraw %}

## 正当性

床 x を照らせる候補は、横の連続床と縦の連続床の和から x の重複を除いた V 個。全 K 床からの全配置のうち x を照らさないのはその V 個を一つも使わない配置だけなので、寄与は $2^K-2^{K-V}$。

## 計算量・制約

時間・空間 $O(HW)$。
