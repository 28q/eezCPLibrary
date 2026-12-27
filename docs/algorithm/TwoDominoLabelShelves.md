---
title: 両端に番号を持つ札を、同じ番号が重ならない二つの棚へ分ける
documentation_of: ../../daily/algorithm/TwoDominoLabelShelves.hpp
---

各札には番号が二つ記される。全札をいずれかの棚に置き、一本の棚に同じ番号の出現が二つ以上あってはいけない。 二分できるなら各札の棚番号を、できないなら解なしを返す。

## API

`two_domino_label_shelves(dominoes)`。任意の符号付き64ビットラベル。自己対は不可能。空入力は空の割当。

~~~cpp
#include "daily/algorithm/TwoDominoLabelShelves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> d{ {1,2},{2,3},{3,1} }; assert(!two_domino_label_shelves(d));
}
~~~

## 正当性と計算量

番号は合わせて二回までしか使えず、二回使われる番号の二枚は反対の棚に置く必要がある。これらの相違制約だけを辺としたグラフを二色に塗ることが必要十分。

札数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
