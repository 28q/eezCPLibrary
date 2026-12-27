---
title: 残った品の順位で加算される費用のもとで必須品を集める
documentation_of: ../../daily/algorithm/RemainingRankPurchaseCost.hpp
---

品の列、品ごとの基本価格、残っている品の中での順位ごとの追加費用が与えられる。任意の順番で買い、必須添字をすべて取得する最少総額を求める。

## API

`eez::daily::remaining_rank_purchase_cost(base,surcharge,required)`

必須品以外も買ってよい場合の最小総費用。 価格・追加費用は非負 int で同じ長さ。required は 0 始まりの添字列、重複を許す。空の必須集合の答えは 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RemainingRankPurchaseCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(remaining_rank_purchase_cost({1,1},{1,100},{1})==4);
}
~~~

## 成立する理由

元添字 $i$ より下位で買う品が $j$ 個なら、$i$ を買う時の 0 始まり残存順位は $i-j$ から $i$ まで選べる。選択済みの小さい添字の購入順列に $i$ を適切な位置で挿入すれば各順位を実現できる。その範囲の最安加算費用を取り、選択個数で DP する。

**関連問題：** [ABC288E](https://atcoder.jp/contests/abc288/tasks/abc288_e)
