---
title: 同色だけで、全袋の個数差を 1 以下にする
documentation_of: ../../daily/algorithm/MonochromeBalancedPacking.hpp
---

色別個数を、各袋が一色のみで全袋の大きさの差が 1 以下となるように袋詰めする。 空袋を使わない最小袋数を求める。

## API

名前空間は `eez::daily`。`balanced_monochrome_packs(counts)` は最小袋数。入力が空またはすべて 0 なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MonochromeBalancedPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(balanced_monochrome_packs(A{3,5})==3);
}
~~~

## 正当性と計算量

袋サイズを $k,k+1$ に限ると、色ごとの必要最小袋数は $b=\lceil f/(k+1)\rceil$。$bk\le f$ なら各袋へ 1 個ずつ余りを足せて達成可能。下限 $k$ が大きいほど必要袋数は増えないので、最小正頻度から下げて最初に可能な値を使う。失敗した色については $k$ を下げても必要袋数は $b$ 以上なので、次の上限を $\lfloor f/b\rfloor$ まで下げられる。

色数 $D$、最小正頻度 $m$ として最悪時間 $O(Dm)$（全て 0 なら $O(D)$）、追加空間 $O(1)$。
