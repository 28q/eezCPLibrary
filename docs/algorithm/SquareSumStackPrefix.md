---
title: 連番の球を決まった数の柱に順に積み、隣同士の和が平方数になる最長接頭辞を求める
documentation_of: ../../daily/algorithm/SquareSumStackPrefix.hpp
---

球1,2,3,…をこの順に置く。空の柱への配置は自由、空でない柱では上に載せる球とその直下の球の和が完全平方数でなければならない。 置ける最大番号と、そこまで実現する各柱の球番号列を返す。

## API

`square_sum_stack_prefix(pegs)`。0〜60本。柱に置いた後の移動は不可。

~~~cpp
#include "daily/algorithm/SquareSumStackPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=square_sum_stack_prefix(4); assert(a.count==11 && a.stacks.size()==4);
}
~~~

## 正当性と計算量

番号を頂点とし、より大きい数と和が平方数なら辺を張る。接頭辞を $P$ 柱以下で覆える条件は二部最大マッチング数を $m$ として $N-m\le P$。番号を追加しても新しい増加路の終点は新しい右頂点だけ。$q=P+2$ とおくと $\lfloor q^2/2\rfloor+1$ から連続する $P+1$ 個の互いに異なる二数の和は $q^2$ と $(q+1)^2$ の間なので、これらを含む接頭辞は配置不可能。探索は必ず有限で止まる。

判定した最大番号を $N=O((P+1)^2)$ とすると、辺数 $O(N^{3/2})$、時間 $O(N^{5/2})$、空間 $O(N^{3/2})$。
