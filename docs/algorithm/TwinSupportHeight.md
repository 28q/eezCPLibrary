---
title: 整数列を二つの等和部分集合に分ける最大共通和
documentation_of: ../../daily/algorithm/TwinSupportHeight.hpp
---

各棒を左支柱、右支柱、不使用のいずれかに割り当てる。 左右の高さが等しいときの共通高さの最大を求める。

## API

名前空間は `eez::daily`。`maximum_equal_support_height(rods,total_limit=2000000)`。総長が制限を超えれば `length_error`。空支柱も高さ 0 の解。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwinSupportHeight.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_equal_support_height(A{1,2,3,6})==6);
}
~~~

## 正当性と計算量

高さ差 $d$ ごとに短い方の高さの最大値を持つ。同じ差で両側とも高い状態は常に有利。棒 $x$ を高い側に加えると差は $d+x$。低い側なら差は $|d-x|$、新しい短辺の増分は $\min(d,x)$。不使用も残し、最後に差 0 の最大値を得る。

棒数 $N$、正の総長 $S$ として時間 $O(NS)$、追加空間 $O(S)$。全長 0 なら時間 $O(N)$、追加空間 $O(1)$。
