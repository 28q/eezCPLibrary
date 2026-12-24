---
title: 一点を正の二数に分割して非減少列にする
documentation_of: ../../daily/algorithm/OrderedPositiveSplitRepair.hpp
---

正整数列の要素を、和が元の値である順序付きの正整数二個に分割し、全体を非減少にする。 最小手数と圧縮後の各ブロック。

## API

`eez::daily::ordered_positive_split_repair(p)`

各ブロックは lower を smaller 個、lower+1 を larger 個並べる。非正値は std::nullopt。合計手数の上限超過は std::overflow_error。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPositiveSplitRepair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,9,3};
    auto a=ordered_positive_split_repair(p);
    assert(a && a->moves==2 && a->blocks[1].smaller==3);
}
~~~

## 成立する理由

右から見て次ブロックの先頭が c なら、値 x を上限 c のパーツにするには少なくとも $k=\lceil x/c\rceil$ 個必要。k 個を可能な限り等しくすると最小のパーツも最大限になり、左側の分割を不利にしない。パーツ個数より一少ない回数の二分で構成できる。
