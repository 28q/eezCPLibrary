---
title: 挿入・削除できる Wavelet Matrix
documentation_of: ../../fast/data-structure/DynamicWaveletMatrix.hpp
---

<!-- eez:problem-statement -->

## 問題

非負整数列に対し、位置を指定した挿入・削除・上書きを処理する。
各照会で、区間 $[l,r)$ の $k$ 番目に小さい値や、値が $[a,b)$ に入る要素数を求める。

## 制約（適用条件）

- `T` は `bool` 以外の整数型、`LOG` は 1〜64。
- 格納する値 $x$ は `T` で表せる非負整数で、$x < 2^{\mathrm{LOG}}$。
- 列の長さは `int` に収まる。位置・順位は 0 始まり、区間は半開区間。

負の値を要素として格納するときは、取り得る値を順序を保って座標圧縮する。

## API

名前空間は `eez`。型は `DynamicWaveletMatrix<T, LOG>`。

- `insert(i,x)`、`erase(i)`、`set(i,x)`：位置 $i$ に挿入、削除、上書きする。`erase` と `set` は変更前の値を返す。
- `kth_smallest(l,r,k)`：区間の $k$ 番目に小さい値。`kth_smallest_with_count` は、その値より小さい要素数と等しい要素数も返す。
- `range_freq(l,r,a,b)`：$a\le x<b$ となる要素数。`range_freq(l,r,b)` は $x<b$ となる要素数。
- `count_less_pair(l,r,a,b)`：$a\le b$ を指定し、$x<a$ と $x<b$ の個数を同時に返す。
- `rank_all(l,r,x)`：$x$ より小さい、等しい、大きい要素数。
- `neighbors(l,r,x)`：$x$ 未満の最大値と $x$ 以上の最小値。存在しなければ `std::nullopt`。
- `access(i)`、`access_many(indices)`：指定位置の値。後者は元の問い合わせ順に返す。

### 更新後に照会が続く場合

既定の設定では、構築時に読み取り用の索引も作る。
更新後も準備なしですべての照会を使える。まとまった更新の後に照会が続く場合は、
`prepare_queries()` で二進の rank 索引を、または `prepare_quad_queries()` で
2 ビットずつたどる照会用の索引を作れる。値や列長が変わる更新では索引が無効になる。

## 計算量

長さを $N$、ビット幅を $W$ として、構築 $O(NW)$、更新・照会 $O(W\log(N+1))$。
照会用の索引が使える間、1 点の参照や区間の順位・個数の照会は $O(W)$。

## 高速化が効く入力

- 全要素で同じビットでは、安定分割を省く。値が 2 種類だけなら、最初に分かれてできた 2 つの並びを使い回す。
- AVX2・BMI2 の両方が使える x86-64 では、構築時に隣り合う 2 ビットをまとめて処理する。
  これらを使わないビルドも、同じ API で動く。
- 2 つの値を境界とする照会では、同じ先頭桁を持つ間、読み取り用の索引を一度だけたどる。
  境界が早く分かれる場合や更新が多い場合は、この効果は小さい。

GCC 14 `-O3`、Xeon Platinum 8573C の同一コア。旧版 `e5bd49e4` と同じ入力・操作を
交互に 7 回実行したスレッド CPU 時間の中央値。構築と照会は別計測。

| 条件 | 計測対象 | 旧版 | 高速化後 |
| --- | --- | ---: | ---: |
| AVX2・BMI2、28 万要素、31 ビット一様 | 構築 | 102 ms | 21.9 ms |
| AVX2・BMI2、20 万要素、64 ビット一様 | 構築 | 229 ms | 38.8 ms |
| AVX2・POPCNT なし、28 万要素、5 ビットに収まる値 | 構築 | 89.3 ms | 16.7 ms |
| AVX2・BMI2、14 万要素、共通の上位ビットを持つ境界 | 両側の頻度照会 12 万件 | 95.1 ms | 62.8 ms |
| AVX2・POPCNT なし、14 万要素、更新後に索引を作り直さない | 混合照会 10 万件 | 479 ms | 353 ms |
| AVX2・BMI2、96 要素から始まる細い区間の混合操作 | 6 万操作（構築込み） | 134 ms | 142 ms |

小さな列で更新を繰り返すと同等か遅くなる場合もある。
幅の広い値での更新と照会の混合や、境界同士が離れた照会では差が小さい場合もある。
比較コードは `benchmarks/dynamic_wavelet_matrix.cpp`。たとえば共通の上位ビットを持つ境界は
`rf_common 140000 120000 31 0 7` で再現できる。

## 使用例

~~~cpp
#include "fast/data-structure/DynamicWaveletMatrix.hpp"
#include <cassert>
#include <vector>

int main() {
    eez::DynamicWaveletMatrix<int,8> w(std::vector<int>{5,2,2,9});
    assert(w.kth_smallest(0,4,1)==2);
    assert(w.set(1,7)==2);
    w.prepare_quad_queries();
    assert(w.range_freq(0,4,5,9)==2);
    auto count=w.count_less_pair(0,4,5,9);
    assert(count.first==1 && count.second==3);
}
~~~
