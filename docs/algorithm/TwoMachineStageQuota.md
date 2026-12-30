---
title: 予算内で各群の選択能力和の最小値を最大化（二種類ずつ選択可）
documentation_of: ../../daily/algorithm/TwoMachineStageQuota.hpp
---

各工程には能力と価格の違う二機種の設備があり、いずれも何台でも導入できる。工程の能力はその工程に買った設備能力の和。 全工程を通す共通処理能力の予算内での最大値を求める。

## API

`two_machine_stage_quota(stages,budget)`。各 `MachineStage{units_a,price_a,units_b,price_b}` は正、各能力は1万以下。予算は32ビット、工程は1以上。

~~~cpp
#include "daily/algorithm/TwoMachineStageQuota.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<MachineStage> a{ {4,3,7,6},{2,1,5,3} }; assert(two_machine_stage_quota(a,7)==4);
}
~~~

## 正当性と計算量

目標 $t$ が定まれば工程別の最低購入額を合計する。能力単価の安い側を $A$ としたとき、高い方の台数が $a/\gcd(a,b)$ 以上なら同じ能力の安い機種に交換できる。その未満の台数だけ列挙し、残りを安い機種で埋める。実現性は $t$ に単調なので二分探索する。

工程数 $N$、一機の最大能力 $U$、能力上界 $T$ として時間 $O(NU\log(T+2))$、入力以外の空間 $O(1)$。
