---
title: SMAWK による全単調行列の行最適化
documentation_of: ../../daily/algorithm/Smawk.hpp
---

全単調な暗黙行列に対して、各行で最適値を取る最左の列を求める。行列の値は比較関数を通して参照し、実体化しない。

## API

`eez::daily::smawk(rows, cols, better)` は、各行に対する最適列を 0-index で順に返します。
`better(row, candidate, incumbent)` は candidate が incumbent より真に良いときだけ true を返します。
同率なら左の列を返すため、比較関数には同率の方向付けを追加しないでください。

行ごとに比較が一貫していることに加え、任意の行 $i<j$ と列 $a<b$ に対し、
上の行 $i$ で右列 $b$ が左列 $a$ より真に良ければ、下の行 $j$ でも真に良いことが必要です。
行全体で最適列が単調なだけでは足りません。最小化では `a[row][candidate] < a[row][incumbent]` を渡します。
全単調性を検証する機能はありません。不正な比較が必ず検出されるとは限りません。

行数0なら空、行があって列数0なら `std::invalid_argument` です。
行数 $R$、列数 $C$ に対し、比較回数・作業メモリは $O(R+C)$。再帰の深さは $O(\log R)$（$R=1$ は定数）。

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
