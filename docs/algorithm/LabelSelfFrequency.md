---
title: 各種類の頻度をラベル値そのものにそろえる
documentation_of: ../../daily/algorithm/LabelSelfFrequency.hpp
---

非負整数の袋から一個ずつ削除できる。残った各値 $x$ はちょうど $x$ 個含まれる必要がある。 条件を満たす最少削除個数を求める。

## API

`minimum_self_frequency_deletions(values)` は `size_t` の削除数。0 は全消去、空袋は 0。全種類に共通の頻度を選ぶ問題ではなく、種類ごとに目標が固定される。

~~~cpp
#include "daily/algorithm/LabelSelfFrequency.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,2,2,4,1,0};
    assert(minimum_self_frequency_deletions(a)==3);
}
~~~

## 正当性と計算量

ある種類が $f$ 個なら、$f<x$ では残せず、$f\ge x$ では $x$ 個残すのが最も多い。種類間に制約がないので個別の最少削除数を足せる。

個数 $N$、異なる値の種類数 $D$ に対して時間 $O(N\log(D+2))$、追加空間 $O(D)$。
