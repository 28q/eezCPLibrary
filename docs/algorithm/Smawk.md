---
title: SMAWK による全単調行列の行最適化
documentation_of: //daily/algorithm/Smawk.hpp
---

値の比較だけで、全単調な暗黙行列の全行の最左最適列を求めます。行列を実体化する必要はありません。

## API

`eez::daily::smawk(rows, cols, better)` は、各行に対する最適列を 0-index で順に返します。
`better(row, candidate, incumbent)` は candidate が incumbent より真に良いときだけ true を返します。
同率なら左の列を返すため、比較関数には同率の方向付けを追加しないでください。

行ごとに一貫した全前順序を定め、全ての `i<j` と `a<b` について
`better(i,b,a) => better(j,b,a)` が必要です。行全体で最適列が単調に並ぶだけでは足りません。
最小化なら小さい値が真に良い比較を渡します。性質を満たすかは検査しません。

行数0なら空、行があって列数0なら `std::invalid_argument` です。
比較回数と作業メモリは O(rows+cols)、再帰は行数に対し対数段です。

```cpp
#include "daily/algorithm/Smawk.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    const int a[3][4] = { {6, 5, 5, 1}, {0, 3, 3, 2}, {0, 1, 3, 4} };
    const auto best = eez::daily::smawk(3, 4, [&](std::size_t i, std::size_t p, std::size_t q) {
        return a[i][p] > a[i][q];
    });
    assert((best == std::vector<std::size_t>{0, 1, 3}));
}
```

## アルゴリズム

候補列を左から走査し、上の行で新しい列が真に優れたときは捨てられる列を取り除きます。
残った列で奇数行を再帰的に処理した後、左右の奇数行の最適列の間だけを偶数行で探索します。

参考：[Aggarwal et al., Geometric Applications of a Matrix-Searching Algorithm](https://hcsoso.github.io/teaching/topology-f21/papers/SMAWK.pdf)。
