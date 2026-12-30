---
title: 総重みに対する比率制約付き隣接セル追加の最大成分重み
documentation_of: ../../daily/algorithm/SlimeFrontierGrowth.hpp
---

正の体積を持つ盤で始点を一つ支配する。辺で領域に接するセルの体積 v が現在の総体積 S に対して $Xv<S$ のときだけ吸収できる。達成できる最大総体積を求める。

## API

`slime_frontier_growth(a,start,x)` 。非空の uint64_t 正整数盤、$X>0$。始点は出力順に含めない。達成体積が uint64_t を超える場合は `overflow_error`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlimeFrontierGrowth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=slime_frontier_growth({{9,2,4,14}},{0,0},2);
    assert(p.volume==15 && p.order.size()==2);
}
~~~
{% endraw %}

## 正当性

吸収で体積は増えるだけで他の候補が消えない。現在の最小境界セルさえ吸収できなければ手詰まり、できれば先に吸収しても将来の可能性を失わない。厳密な積比較は $(S-1)/X$ と比較してあふれを避ける。

## 計算量・制約

セル数 $N=HW$ に対し時間 $O(N\log N)$、領域 $O(N)$。等号では吸収できない。
