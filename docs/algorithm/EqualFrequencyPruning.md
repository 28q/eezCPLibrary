---
title: 削除後の正頻度をすべてそろえる
documentation_of: ../../daily/algorithm/EqualFrequencyPruning.hpp
---

ラベル別の個数が与えられる。1 個ずつ削除し、残るすべてのラベルの個数を等しくする。 最小削除数と選んだ共通頻度を返す。

## API

名前空間は `eez::daily`。`equal_frequency_pruning(counts)` の戻り値の `removed` は最小削除数、`frequency` は同率なら最小の正頻度。空なら両方 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EqualFrequencyPruning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=equal_frequency_pruning(A{2,3,5}); assert(r.removed==4 && r.frequency==2);
}
~~~

## 正当性と計算量

目標頻度 $f$ を固定すると、$f$ 個以上あるラベルはすべてちょうど $f$ 個残すのが最適。それ以外は全消去する。残せる総数は、ラベル数が変わらない区間では $f$ に比例するため、元の正頻度のみを候補にすればよい。

色数 $D$ に対して時間 $O(D\log D)$、追加空間 $O(D)$。
