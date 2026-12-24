---
title: 他の山をすべて吸収できる初期山を列挙する
documentation_of: ../../daily/algorithm/AbsorbableStartingPiles.hpp
---

非負の質量を持つ山の一つを選ぶ。現在の質量以下の未使用の山を 1 個吸収し、その質量を得る。 すべて吸収可能な初期山の元添字を返す。

## API

名前空間は `eez::daily`。`absorb_all_start_indices(values)` の出力は元の添字の昇順。質量 0 も許す。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/AbsorbableStartingPiles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(absorb_all_start_indices(A{5,1,2,6})==std::vector<std::size_t>({0,3}));
}
~~~

## 正当性と計算量

昇順の $j$ 番目から開始すればそれより前のすべてを吸収できる。整列後の累積質量が次の値未満であれば、その境界より手前からの開始は失敗する。一番右のそのような境界の右側からは、そこまでを吸収した後、残りを昇順に取り込めばよい。

山数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
