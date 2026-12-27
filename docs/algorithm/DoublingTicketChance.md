---
title: 一様な初期得点から失敗せず倍々に賭けて閾値へ届く確率を求める
documentation_of: ../../daily/algorithm/DoublingTicketChance.hpp
---

初期得点は1から $N$ で一様。未達の間、公平なコインを投げ、表なら得点が倍、裏なら即失敗。目標 $T$ 以上なら終了。 成功確率と、必要な表の回数ごとの初期得点数を返す。

## API

`doubling_ticket_chance(n,target)`。$N$ は正の64ビット、目標は非負64ビット。`starts[k]` がちょうど $k$ 回の表を必要とする初期値数。

~~~cpp
#include "daily/algorithm/DoublingTicketChance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=doubling_ticket_chance(2,4); assert(v.probability==0.375L && v.starts[2]==1);
}
~~~

## 正当性と計算量

表が高々 $k$ 回でよい最低の初期値は $\lceil T/2^k\rceil$。この境界を切り上げ半分に更新すると、$[1,N]$ 内で新たに増えた個数がちょうど $k$ 回の層になる。各層の人数に $2^{-k}$ を掛け $N$ で割る。

時間・返値空間ともに $O(\log(T+2))$。
