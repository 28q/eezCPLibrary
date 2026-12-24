---
title: 同一の箱で 2 種の品を一緒に減らして全箱をそろえる
documentation_of: ../../daily/algorithm/PairedGiftEqualization.hpp
---

各箱に品 A・品 B がある。一手は 1 箱だけで A を 1 減らす、B を 1 減らす、または両方を 1 減らす。 全箱の A 個数と B 個数をそれぞれ等しくする最少手数を求める。

## API

名前空間は `eez::daily`。`paired_gift_equalization(first,second)`。長さ不一致なら `invalid_argument`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/PairedGiftEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(paired_gift_equalization(A{1,4,2},A{3,1,4})==8);
}
~~~

## 正当性と計算量

共通目標はそれぞれ元の最小値より大きくできず、最小値をそのまま使えば費用が最小。一箱の余剰が $(u,v)$ のとき、一手で各種類は 1 ずつしか減らせないので $\max(u,v)$ が下界。同時に減らせるだけ減らせば達成でき、箱間で手は共有できない。

箱数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
