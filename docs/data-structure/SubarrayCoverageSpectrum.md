---
title: 部分配列の出現回数条件別の個数・長さ統計・MEX 分布
documentation_of: ../../fast/data-structure/SubarrayCoverageSpectrum.hpp
---

## 問題

整数列 $A$ と、順序付きの要求 $(x_0,d_0),\dots,(x_{M-1},d_{M-1})$ が与えられる。$k=0,\dots,M$ について、**最初の $k$ 個の要求をすべて満たす空でない部分配列**の個数を求める。要求 $(x,d)$ は「その区間に値 $x$ が $d$ 回以上現れる」ことを表す。

例えば $A=(2,0,2)$、要求 $(2,1),(0,1)$ なら、答えは $(6,5,3)$。最初からちょうど $k$ 個まで満たす区間数が必要なら、隣接する答えの差を取る。最後の要素はそのまま使う。

要求を $(0,1),(1,1),\dots$ とすると、$k$ 個まで満たす区間は $\mathrm{MEX}\ge k$ と同値。隣り合う個数の差から全 MEX の分布が得られる。

## API

`S = eez::fast::SubarrayCoverageSpectrum` とする。列は `std::span<const std::int64_t>`、要求は `std::span<const S::Requirement>`。C++20 と128ビット整数に対応する GCC/Clang が必要。

| 呼び出し | 結果 |
| --- | --- |
| `S::count(a, requirements)` | 各要求の接頭辞について、区間数（`int64_t`）。要素数は $M+1$。 |
| `S::moments(a, requirements)` | 各接頭辞について `{count,total_length,total_squared_length}`。長さ・長さの二乗の合計は符号付き128ビット。 |
| `S::weighted(a, requirements, left, right)` | 各接頭辞について、両端位置の重みの積の総和（符号付き128ビット）。 |
| `S::mex_histogram(a)` | $0,\dots,N$ をそれぞれ MEX に持つ区間の個数。 |
| `S::mex_weighted_histogram(a, left, right)` | MEX ごとの両端重みの積の総和。 |

`Requirement{symbol,min_count}` の `symbol` は重複不可、`min_count` は正。重みつきの場合、区間 $[l,r)$ の重みを $left[l]\cdot right[r-1]$ とする。両重み列は長さ $N$ の `int64_t` 列で、負可。どの方式でも空区間は数えず、負数は通常の MEX には影響しない。

$N,M$ は `INT_MAX` 未満。重みは $$\sum_i\lvert left[i]\rvert\cdot\sum_i\lvert right[i]\rvert\le 2^{127}-1$$ を要求する。この十分条件を満たさない場合は、答えが実際には小さくても `std::overflow_error`。違反した要求・重み列の長さは `std::invalid_argument`。

## 計算量

長さ $N$ に対し、64ビットの階層ビット集合の高さを $B$ とする（高々 $1+\lfloor\log_{64}(N+1)\rfloor$）。要求の値の照合は $M\ge2$ で $O((N+M)\log M)$、要求が1件なら列長に線形、要求がなければ不要。全要求の集計は $O((N+M)B)$ 時間、追加領域は $O(N+M)$。MEX 専用 API では値の照合が直接参照のため、全体で $O(NB)$ 時間・$O(N)$ 領域。列も要求も空なら定数。

最初の要求が列全体でも満たせないときは、すべての非空の要求接頭辞の答えは0。成立しうる要求が少なければ直接走査を使う。成立しうる各要求がその値の出現をすべて必要とする場合は、強制された位置の左端・右端だけで集計する。MEX の対象が順列の場合もこれに含まれる。

## 仕組み

各開始位置 $l$ について、条件を満たせる最小の終端を持つ。要求 $(x,d)$ を追加すると、$l$ 以降の $d$ 番目の $x$ までその終端を引き上げる。出現の間では引き上げ先が一定なので、出現数に比例する回数の区間更新で足りる。

引き上げを右から左に行うと、最小終端は常に非減少になる。一定値が続く区間の境界だけを管理し、更新で消える境界を順にたどる。全要求で新しく作る境界の個数は $O(N+M)$。同じ最小終端を持つ開始位置の区間と、有効な終了位置の区間の直積から、個数・長さの合計・重みの合計などを一括更新する。

## 使用例

~~~cpp
#include "fast/data-structure/SubarrayCoverageSpectrum.hpp"
#include <cassert>
int main() {
    using S = eez::fast::SubarrayCoverageSpectrum;
    std::vector<std::int64_t> a{2,0,2};
    std::vector<S::Requirement> q{ {2,1}, {0,1} };
    assert(S::count(a,q)==std::vector<std::int64_t>({6,5,3}));
    assert(S::mex_histogram(a)==std::vector<std::int64_t>({2,4,0,0}));
    auto stats=S::moments(a,q);
    assert(stats[2].count==3 && stats[2].total_length==7);
}
~~~

## 実測

`benchmarks/subarray_coverage_spectrum.cpp` で、各 MEX 条件ごとに尺取り法を適用する実装と全出力を比較した。比較側でも、各必要な値が1回しか現れない場合は左右端だけを更新する。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、交互5回の中央値。入力や環境で比は変わる。

| 入力 | 独立比較実装 | 本実装 |
| --- | ---: | ---: |
| 36,000要素、12,000種類が3回ずつ | 2,750 ms | 1.57 ms |
| 36,000要素、64種類 | 27.5 ms | 1.45 ms |
| 200,000要素の順列 | 3.35 ms | 4.62 ms |
| 200,000要素、列全体の MEX が0 | 0.82 ms | 0.84 ms |
| 200,000要素、列全体の MEX が1 | 3.75 ms | 3.32 ms |

多くの要求を同時に集計する場合に効果が大きい。用途専用の単一 MEX 問い合わせや、既に値が添字に変換されている場合の順列専用実装より常に速いわけではない。
