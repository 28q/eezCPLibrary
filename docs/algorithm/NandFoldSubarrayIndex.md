---
title: 左から NAND を畳んで 1 になる部分区間の個数
documentation_of: ../../daily/algorithm/NandFoldSubarrayIndex.hpp
---

ビット列と一点代入に対して、指定区間に含まれる非空部分区間のうち、左から順に NAND を適用して結果が 1 になる個数を求める。

## API

`eez::daily::NandFoldSubarrayIndex(a); set(i,bit); count(l,r); total()`

半開区間の個数を int64_t で返す。長さ 1 の結果は元のビット。全体の個数も得られる。 入力値は 0 または 1。部分区間の括弧付けは必ず左結合。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・区間照会 $O(\log N)$、全体照会 $O(1)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/NandFoldSubarrayIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    NandFoldSubarrayIndex p({1,1,0}); assert(p.total()==4); p.set(1,0); assert(p.count(0,2)==2);
}
~~~

## 成立する理由

各節点が前から来る 0/1 をどちらに移すかと、各入力で 1 にする接頭辞数を持つ。左の接尾辞結果と右の接頭辞数を掛ければ境界をまたぐ部分区間を重複なく数えられる。NAND 自体の結合法則は仮定しない。

**関連問題：** [ABC310E](https://atcoder.jp/contests/abc310/tasks/abc310_e)
