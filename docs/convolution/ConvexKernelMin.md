---
title: 非等間隔座標での凸カーネル最小化と min-plus 畳み込み
documentation_of: ../../daily/convolution/ConvexKernelMin.hpp
---

## 問題

凸な離散カーネル、コスト付きの点列、照会座標に対して、カーネルの値をコストに足したときの最小値を求める。
入力・照会の座標は等間隔でなくても使えます。

## API

`eez::daily` 名前空間にあります。

- `convex_kernel_min(sources, costs, targets, kernel, first_offset)`：
  各照会座標 y に対し、`costs[j] + kernel[y-sources[j]-first_offset]` の最小値を求めます。
  カーネルの添字が `[0,kernel.size())` の範囲外になる候補は使いません。
  `sources` と `targets` は昇順（重複可）、`costs` は `sources` と同じ長さです。
  照会座標の入力順に `optional<ConvexKernelMinimum>` を返す。点またはカーネルが空の場合を含め、候補なしなら `nullopt`、
  それ以外は `value` と同点なら最小の0始まりの入力添字 `source` を持ちます。
- `minplus_convex_arbitrary(a,b)`：添字を座標とし、
  各 k に対する `min(a[i]+b[j]) (i+j=k)` を値の列として返します。
  a は凸、b は任意です。どちらかが空なら凸性を検査せず空を返す。それ以外は長さ $|a|+|b|-1$。座標の配列は作らない。

入力値は符号付き64ビット整数です。差と和は符号付き128ビットで計算し、値もその型で返します。
カーネル a の隣接差分は非減少である必要があります。座標順・長さ・凸性の違反は
`std::invalid_argument` を送出します。GCC / Clang の128ビット整数拡張を使います。

```cpp
#include "daily/convolution/ConvexKernelMin.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> x{0, 3}, b{4, 1}, y{0, 4, 6}, a{2, 0, 2};
    const auto sparse = convex_kernel_min(x, b, y, a, 0);
    assert(sparse[0]->value == 6 && sparse[0]->source == 0);
    assert(sparse[1]->value == 1 && sparse[1]->source == 1 && !sparse[2]);
    const auto dense = minplus_convex_arbitrary(a, b);
    assert((dense == std::vector<__int128_t>{6, 3, 1, 3}));
}
```

## アルゴリズムと計算量

有効な4セルについて、凸性から「右の候補が上の行で真に良ければ、下の行でも真に良い」が成立します。
照会座標が増えると有効な列区間が右へ移ります。
その区間より左の無効列には「右ほど良い」、右の無効列には「すべて同率で左側の無効列より良い」
という順序を与えると、無効セルを含めてもこの含意が保たれます。
この暗黙行列に SMAWK を適用します。無効列が選ばれた行には候補がありません。

入力点数 s、照会点数 t、カーネル長 k に対し、時間 O(s+t+k)、追加メモリ O(s+t) です。
畳み込みの計算も2列の長さの和に対して線形です。

検証：[Convex and Arbitrary](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary)、
[Convex and Convex](https://judge.yosupo.jp/problem/min_plus_convolution_convex_convex)。
非等間隔座標は別の全探索で検証します。
