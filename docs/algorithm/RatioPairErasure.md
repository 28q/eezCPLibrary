---
title: 一定倍率の組を消して空にする
documentation_of: ../../daily/algorithm/RatioPairErasure.hpp
---

非負整数の多重集合から、$x$ と $rx$ を 1 個ずつ消す。 全要素をペアにできるか判定する。

## API

名前空間は `eez::daily`。`ratio_pair_erasable(values,r)` は倍率 $r\ge2$ 専用（それ以外は `false`）。0 同士はペアにできる。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RatioPairErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(ratio_pair_erasable(A{0,0,3,6,6,12},2));
}
~~~

## 正当性と計算量

正の最小値は大きい側になれない。その全個数に等しい個数を $rx$ 側から引く操作が強制される。反復で空になれば十分。0 は正の値と組めないので偶数個が必要十分。積の比較は 64 bit で行う。

要素数 $N$、異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
