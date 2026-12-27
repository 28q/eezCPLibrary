---
title: 小さい場札を任意に拾える捨て札ゲームの勝者を判定する
documentation_of: ../../daily/algorithm/PublicLowerCardExchange.hpp
---

二人の手札と共通の場札はすべて公開されている。手番では手札を一枚場に捨て、もともと場にあったそれより小さい札を任意で一枚取る。 空の手札で手番を迎えた方が負けるとき、先手が必勝かを返す。

## API

`public_lower_card_exchange(first,second,table)` は合計12枚まで。値が同じ札も別の枚として扱う。

~~~cpp
#include "daily/algorithm/PublicLowerCardExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{2},b{1},c{1}; assert(public_lower_card_exchange(a,b,c));
}
~~~

## 正当性と計算量

現在の両手札のビット集合を状態とする。どちらの手にもない札が場札なので、各合法手後に役割を入れ替えた状態が一つでも負けなら勝ち。場札を拾えば両手の札の順位和が厳密に減り、拾わなければ札の総数が減るので閉路はない。

枚数 $N$ に対し3通りの所属をメモし、時間 $O(N^2 3^N)$（配列アクセス）、空間 $O(3^N+2^N)$。
