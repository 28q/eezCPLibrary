---
title: 各ドミノを反転して片側の記号を一色にする
documentation_of: ../../daily/algorithm/UniformDominoFace.hpp
---

上下に記号のあるドミノを複数並べる。1 手で任意の一枚を反転し、その上下の記号を入れ替えられる。片側は上でも下でもよい。 一色にする最少反転数を求める。

## API

`minimum_uniform_domino_rotations(bones)` に各枚のラベル対を渡す（任意の32ビット記号）。不可能なら `nullopt`、空なら 0。

~~~cpp
#include "daily/algorithm/UniformDominoFace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> v{ {3,1}, {1,4}, {1,2} };
    assert(minimum_uniform_domino_rotations(v)==1);
}
~~~

## 正当性と計算量

最終色はどの一枚にも含まれるので、先頭ドミノの二種類だけが候補。色とそろえる側を固定すると、その側にもともと色がなければ必ず反転が必要。いずれの面にもないドミノがあればこの候補は不可能。

枚数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
