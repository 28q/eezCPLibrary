---
title: 整除鎖の額面を持つ有限多重集合で指定和を作る最少選択数
documentation_of: ../../daily/algorithm/DivisibleCoinInventory.hpp
---

額面が狭義昇順で各次額面が前額面の倍数であり、各額面の在庫個数が与えられる。 指定額の支払いに使う最少枚数の内訳を求める。

## API

名前空間は `eez::daily`。`divisible_inventory_payment(denom,stock,target)`。未達なら `nullopt`。不正な額面・長さは `invalid_argument`。額面 1 は必須ではない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DivisibleCoinInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=divisible_inventory_payment(A{1,3,6},A{4,3,1},10); assert(r && (*r==std::vector<std::uint32_t>{1,1,1}));
}
~~~

## 正当性と計算量

最大額面を、目標を超えず在庫内で可能な限り使う。これより少なく使う解では、小額の支払に大額一枚分以上が含まれる。倍数列の低額硬貨を順に繰り上げると、大額ぴったりの部分集合を取り出せるため、置き換えて枚数を減らせる。同様に残額を下位の額面で処理する。

額面数 $D$ として時間 $O(D)$、出力以外の空間 $O(1)$。
