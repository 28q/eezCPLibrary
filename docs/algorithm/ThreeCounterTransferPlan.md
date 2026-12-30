---
title: 三変数で指定した二変数間を単位移送する非負性判定
documentation_of: ../../daily/algorithm/ThreeCounterTransferPlan.hpp
---

非負の在庫 $A,B,C$ がある。各手で二つの異なる種類が指定され、どちらかからもう一方へちょうど1個を移す。 どの途中在庫も負にならずに全手を行えるか判定し、各手の受取側を返す。

## API

`three_counter_transfers(initial,pairs)`。各指定は0..2の異なる2種類。空の手順も可。失敗は `nullopt`。初期在庫・手数は32ビット内、内部は64ビット。

~~~cpp
#include "daily/algorithm/ThreeCounterTransferPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint8_t,std::uint8_t>> p{ {0,1},{1,2} }; auto v=three_counter_transfers({1,1,0},p); assert(v && (*v)[0]==1 && (*v)[1]==2);
}
~~~

## 正当性と計算量

片方が0なら方向は強制。総量が1以下では選択の余地がない。総量が2で両方が正なら (1,1,0) で、今回増やす種類だけが残るため、可能なら次の指定にも現れる方を残す。総量が3以上では二種類以上が正の状態から、少ない方を増やすことで二種類以上が正のままになる（両者が1なら第三の種類が正）。一種類だけが正の初期状態でも、初手が可能なら同じ状態に入れる。

時間 $O(Q)$、出力を除く空間 $O(1)$。
