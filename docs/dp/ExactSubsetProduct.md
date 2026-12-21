---
title: 部分集合の積が指定値になる個数
documentation_of: ../../daily/dp/ExactSubsetProduct.hpp
---

## 問題

非負整数の列と目標値に対して、選んだ要素の積が目標値になる添字の部分集合を数え、存在する場合は一例を求める。

## API

`exact_subset_product(values, target)`: `std::span<const std::uint64_t>` と `std::uint64_t` の目標値を受け取る。`count` は剰余ではなく符号なし64ビットの正確な個数。
値が同じでも添字が違えば別の要素。`indices` は一例の0始まり昇順添字列で、解なしなら `std::nullopt`。空集合の積は1で、目標1のときは解の一例として空の添字列を返す。要素数は63以下（超過は `std::length_error`）。

目標が 0 なら少なくとも一つゼロを含む集合を数える。目標が正ならゼロは選べない。

## 計算量

$N$ を要素数、$D$ を正の目標値の約数で DP が訪れた状態数とする。
正の目標・非空の入力では時間 $O(ND\log D)$、出力込みの領域 $O(D+N)$。$D=1$ なら時間は $O(N)$。入力が空なら定数時間。ゼロ目標は走査 $O(N)$ で、補助領域・例の長さはいずれも定数。

正の目標に到達できる途中の積は必ずその約数。
約数をあらかじめ列挙・因数分解する必要はない。2以上の要素では上限以下と確認してから掛ける。更新先の積は増えるため、降順更新なら同じ要素は二度使われない。
1 では各状態の個数を倍増する。新しい状態を初めて作った遷移を保存して添字を復元する。
目標がゼロでは、全部分集合からゼロを含まない部分集合を引く。

## 使用例

~~~cpp
#include "daily/dp/ExactSubsetProduct.hpp"
#include <cassert>
int main() {
    const std::uint64_t values[]={2,3,6,1,0};
    const auto result=eez::daily::exact_subset_product(values,6);
    assert(result.count==4&&result.indices);
}
~~~
