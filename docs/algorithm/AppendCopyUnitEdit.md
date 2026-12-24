---
title: 途中の値を一度コピーして末尾に追加する
documentation_of: ../../daily/algorithm/AppendCopyUnitEdit.hpp
---

一点を 1 増減し、途中で一度だけ既存の値を末尾に足して、長さが 1 大きい列に変える。 最小回数・コピー元・その時点の値。

## API

`eez::daily::append_copy_unit_edit(p,q)`

空の列にはコピー元がない。Q の長さが N+1 でない場合も `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AppendCopyUnitEdit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,9}, q{6,7,5};
    auto a=append_copy_unit_edit(p,q);
    assert(a && a->moves==7 && a->value_when_copied==5);
}
~~~

## 成立する理由

元の各点を目標に動かす距離の総和とコピー一手が下界になる。位置 $i$ が元の値から目標にまっすぐ進む途中の値なら、どれでも余分な移動なしで複製できる。最後の追加要素の目標値をこの区間に射影した値が最良。区間の外まで寄り道してコピーする方法は、寄り道をせず追加要素だけを動かすより安くならない。全位置を比較する。
