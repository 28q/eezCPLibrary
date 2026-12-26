---
title: 失効時刻の違う入荷ロットを日々できるだけ消費する
documentation_of: ../../daily/algorithm/PerishableLotConsumption.hpp
---

各ロットには入荷日 $s$、失効日 $e$、個数がある。利用日は $s\le d<e$ で、全ロット合計で 1 日に 1 個まで消費できる。 消費可能な最大個数を、日付ごとの配列に展開せず求める。

## API

`consume_perishable_lots(lots)` は最大個数。`PerishableLot{arrival,expires,units}` の各値は非負64ビット、$e\le s$ のロットは消費不能。

~~~cpp
#include "daily/algorithm/PerishableLotConsumption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<PerishableLot> a{ {0,2,3},{1,4,2} }; assert(consume_perishable_lots(a)==4);
}
~~~

## 正当性と計算量

各日に在庫のうち最も早く失効するものを優先する。最適解が別の品を使っていたら、今の品とより早い期限の品を入れ替えても後の消費を妨げない。不使用日にも使える在庫を消費してよい。次の入荷までは同じ先頭ロットを、残数や期限に達するまで日単位のループなしで消費する。

ロット数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
