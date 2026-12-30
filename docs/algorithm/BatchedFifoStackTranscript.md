---
title: 二つのスタックで FIFO の一括挿入・削除を実現する操作列
documentation_of: ../../daily/algorithm/BatchedFifoStackTranscript.hpp
---

品の入荷個数と先着順の出荷個数が順に与えられる。二つの山は上から一つずつ取り出せ、山間移動も一個ずつである。 各要求に対する一括の入荷・山間移動・出荷を返す。在庫不足なら解なし。

## API

`batched_fifo_stack_transcript(requests)`。各要求は(入荷か,個数)。返却要素は{要求番号,種別,個数}で種別0=第二山へ入荷、1=第二山から第一山へ移動、2=第一山から出荷。

~~~cpp
#include "daily/algorithm/BatchedFifoStackTranscript.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<bool,std::uint64_t>>q{ {true,5},{false,3} };auto z=batched_fifo_stack_transcript(q);assert(z && z->size()==3 && z->back()[2]==3);
}
~~~

## 正当性と計算量

新しい品は第二山の上、最も古い品は第一山の上に置く。第一山を使い切ったときのみ第二山を一度に転送して順序を反転する。よって各品の山間移動は高々一度。

要求数 $Q$ に対して時間・空間 $O(Q)$。各要求は3指示以下。
