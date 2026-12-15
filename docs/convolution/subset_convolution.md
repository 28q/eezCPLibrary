---
title: 部分集合畳み込み
documentation_of: ../../daily/convolution/subset_convolution.hpp
---

集合を二つの互いに素な部分集合に分ける DP を一括で計算する。
要素に 0 始まりの番号を付け、集合をビットマスクで表す。

## API

```cpp
#include "daily/convolution/subset_convolution.hpp"
using eez::daily::subset_convolution;
```

- `subset_convolution(f, g)` は同じ長さの二つの `std::vector<F>` を受け取り、
  同じ長さの結果を返す。マスク $S$ の結果は
  $h[S] = \sum_{T\subseteq S} f[T]g[S\setminus T]$。
- 長さは $2^n$。長さ 1 は積、両方空なら空。
  長さ不一致や正の非 2 冪長は `std::invalid_argument`。
- `F` は環のように加減乗算ができる型。`F(0)`、`+=`、`-=`、`*` が必要。
  乗算の順は `f` の項が左、`g` の項が右。乗算に可換性は不要。
  整数型を渡す場合は、途中の値も含めオーバーフローしないこと。

```cpp
#include "daily/convolution/subset_convolution.hpp"

int main() {
    const std::vector<int> f{1, 2, 3, 4};
    const std::vector<int> g{0, 5, 6, 7};
    const auto h = eez::daily::subset_convolution(f, g);
    return h[3] == 34 ? 0 : 1;
}
```

### 原理と計算量

部分集合の大きさごとにゼータ変換し、サイズを次数として積を取る。
メビウス反転で和集合を $S$ に限定し、次数 $|S|$ の項だけを取れば
二つの部分集合が重なる項は除かれる。

$n$ 要素に対して $O((n+1)^2 2^n)$ 回の環演算、
補助空間は $O((n+1)2^n)$ 要素。長さ $2^n$ の表だけでなく、
各マスクの各サイズに対応する作業領域が必要。
