---
title: 110 を 011 に置き換える二歩移動
documentation_of: ../../daily/algorithm/DoubleJumpBinaryTraffic.hpp
---

二値列で連続する 110 を 011 に書き換え、目標列へ到達する手順を求める。 0 の順番ごとの連続ジャンプ数。総数は最小。

## API

`eez::daily::double_jump_binary_traffic(p,q)`

逆方向の書き換えは不可。zero_rank は左から 0 始まり。同じ 0 を jumps 回連続で二歩左へ動かす。長さ違い・非二値・不能は `std::nullopt`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/DoubleJumpBinaryTraffic.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,1,1,0},q{0,1,1,1,1};
    auto a=double_jump_binary_traffic(p,q);
    assert(a && a->front().jumps==2);
}
~~~

## 成立する理由

0 は他の 0 を追い越せず、一手でちょうど二歩左へ移る。したがって順番ごとに初期位置が目標位置以上で差は偶数であることが必要。左の 0 から順に目標へ動かすと、進路上の他の 0 はすでに目的地の外にあり、未処理の 0 は右側なので、この条件で十分。
