---
title: 倍率条件を満たす大小の箱を 1 対 1 に重ねる
documentation_of: ../../daily/algorithm/DisjointNestedPairs.hpp
---

箱を互いに重ならない大小のペアにし、内箱 $x$ に対し外箱 $y$ は $y\ge rx$ を満たす必要がある。箱を 2 段以上連鎖させない。 作れるペア数の最大値を返す。

## API

名前空間は `eez::daily`。`maximum_nested_pairs(sizes,r)`。倍率 $r\ge1$ が必要。0 なら `invalid_argument`。箱のサイズ自体は 0 でもよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DisjointNestedPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_nested_pairs(A{1,1,3,9},3)==2);
}
~~~

## 正当性と計算量

$k$ 組できるなら、内箱たちを最小 $k$ 個、外箱たちを最大 $k$ 個に置き換えても条件を損なわない。各組は昇順に対応させてよい（交差を解消できる）。従って前半を内箱候補、後半を外箱候補に固定し、最小の未使用内箱を収納できたとき最小の空き外箱に詰める。

箱数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
