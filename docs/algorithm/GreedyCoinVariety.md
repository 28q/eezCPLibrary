---
title: 貪欲な払い出しで最多種類の額面を得る金額を選ぶ
documentation_of: ../../daily/algorithm/GreedyCoinVariety.hpp
---

額面 1 を含む正の相異なる硬貨が無制限にある。銀行は選んだ金額を大きな額面から貪欲に払い出す。 現れる異なる額面数が最大の払い出し金額と、得る額面の一覧を求める。

## API

`greedy_coin_variety(coins)` は `(金額,選んだ額面の昇順列)`。額面は32ビット、重複・額面 1 の欠落は不正。

~~~cpp
#include "daily/algorithm/GreedyCoinVariety.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{1,3,6,8,15}; auto p=greedy_coin_variety(c); assert(p.first==27 && p.second.size()==4);
}
~~~

## 正当性と計算量

ある貪欲払い出しで使用された硬貨を各 1 枚に減らしても、各額面を判定する直前の小額側の残りが増えないので使用種類は保てる。昇順の額面 $c_i$ を残す条件は、これまで選んだ小額分の和 $S$ に対し $S+c_i<c_{i+1}$（最大額面は常に可）。この条件を満たした時点で選べば、同数の小額硬貨をより後で選ぶ場合より小さな累積額で済む。実際、新しい額面を足した後に初めて同数に追いつく他案と比べ、各選択額面が大きくならない。よって貪欲が最大種類数。

時間 $O(N\log N)$、出力込み空間 $O(N)$。
