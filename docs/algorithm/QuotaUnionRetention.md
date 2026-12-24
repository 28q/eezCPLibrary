---
title: 2 袋から指定個数だけ残して和集合の種類数を最大にする
documentation_of: ../../daily/algorithm/QuotaUnionRetention.hpp
---

2 袋 $P,Q$ からそれぞれちょうど $a,b$ 個を残し、残りを消す。 両袋を合わせたときの異なる値の数の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_retained_union(p,q,a,b)`。指定数を残せなければ `nullopt`。元の重複は個体として扱う。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/QuotaUnionRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_retained_union(A{1,1,2},A{2,3,4},1,2)==3);
}
~~~

## 正当性と計算量

専用の色はその袋でしか救えず、共通色の保存先はどちらでもよい。片側専用を枠まで優先し、残枠を共通色の保存に充てる。他方で共通色を救えず専用が余る解は、同じ側で交換して種類数を減らさず直せる。残る枠は元々の個体で埋められる。

総要素数 $N$、異なる色数 $D$ に対して時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
