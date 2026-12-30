---
title: 整数対の成分交換で全対の一方の成分を統一する最小回数
documentation_of: ../../daily/algorithm/UniformDominoFace.hpp
---

整数対の列がある。一操作で任意の対の二成分を交換できる。全対について第一成分が等しいか、第二成分が等しい状態にする。 必要な最少成分交換数を求める。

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
