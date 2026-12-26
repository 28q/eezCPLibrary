---
title: 開花日の列から連続した花束を必要数作れる最初の日を求める
documentation_of: ../../daily/algorithm/ActivationBouquetPacking.hpp
---

各花が利用可能になる日が与えられる。重ならない長さ $K$ の連続区間を $M$ 個採れる最も早い日を求める。

## API

`eez::daily::activation_bouquet_packing(days, bouquets, width)`

最初の日と、選択した花束の開始位置。 日は非負。$M\ge 0,K\ge1$。条件外は `invalid_argument`、$M=0$ は日 0、不足なら `nullopt`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大日を $D$ として時間 $O(N\log(D+2))$、出力以外の補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ActivationBouquetPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=activation_bouquet_packing({1,10,3,10,2},3,1); assert(x && x->day==3);
}
~~~

## 成立する理由

ある日で使える花を極大連続区間に分けると、各長さ $L$ の区間では左から順に $\lfloor L/K\rfloor$ 本取れる。作れる本数は日に対し単調なので最初の可行日を二分探索する。

**関連問題：** [LC1482](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/)
