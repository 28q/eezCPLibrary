---
title: 最大の山を定数ずつ削ったときの消滅順
documentation_of: ../../daily/algorithm/LargestPileStrikeOrder.hpp
---

毎手、今もっとも高い正の山から $K$ 個を取り除く（0 で打ち切る）。同じ高さなら元添字が小さい方を選ぶ。 全山の消滅順を求める。

## API

名前空間は `eez::daily`。`largest_pile_elimination_order(heights,k)`。$K>0$ が必要。最初から 0 の山は含めない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/LargestPileStrikeOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(largest_pile_elimination_order(A{7,3,9,0},3)==std::vector<std::size_t>({1,2,0}));
}
~~~

## 正当性と計算量

$K$ より大きい山が残る間は必ずそこが選ばれ、どの山も消えない。全山が $1$ から $K$ に入った時点で、初期高さ $h>0$ の残りは $1+(h-1)\bmod K$。以後は選ぶたびに消滅するため、この残量の降順と元添字の昇順でよい。

山数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
