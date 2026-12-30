---
title: 二つの多重集合を要素移動・置換で一致させる最小回数
documentation_of: ../../daily/algorithm/BalanceSockSides.hpp
---

二つのラベルの多重集合に対し、一要素を他方へ移すか一要素のラベルを任意の値に変更する操作を行う。 二集合を一致させる最小操作回数を求める。

## API

`minimum_sock_side_edits(left,right)` は最小手数か、合計が奇数なら `nullopt`。元の色は32ビットの任意のラベル。各側の個数は32ビット範囲内。

~~~cpp
#include "daily/algorithm/BalanceSockSides.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> l{1,1,2,2},r;
    assert(minimum_sock_side_edits(l,r)==2);
}
~~~

## 正当性と計算量

初めから合う同色ペアは取り除ける。残った多い側から少ない側へ $d$ 足移動する必要がある。多い側の同色二足の片方を移せば、ペアができ染色を一回省ける。この節約は $d$ と同色二足組数の小さい方まで可能。それ以外の不一致ペアには、一手の染色を一回ずつ行う。余分な往復は二手を要し、節約できる染色も高々二回なので改善しない。

合計個数 $N$、色数 $D$ として時間 $O(N\log(D+2))$、追加空間 $O(D)$。
