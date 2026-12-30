---
title: 根付き全域森の重み積和（指定辺の必須・禁止・重み置換）
documentation_of: ../../fast/graph/ForestPartition.hpp
---

根ごとの重みを外部頂点への辺で表し、根付き森の重み積和を求める。固定グラフに対して、少数の辺の必須・禁止・重み置換を繰り返し問い合わせる。各更新は独立で、元のグラフは変わらない。

## API

`eez::fast::ForestPartition<F>(n,edges,mode=Mode::directed,capacity=-1)`。実頂点は $0,\ldots,n-1$、外部シンクは $n$。 `Edge{u,v,weight}` の ID は入力順、平行辺は別 ID。自己ループと、有向モードのシンク発の辺は無視する。

- `Mode::directed`：全ての実頂点が出辺を 1 本選び、辿ると必ずシンクに達する。根からシンクへの辺の重みで根を重み付けする。向きは**シンクへ向かう**。
- `Mode::undirected`：シンクを含む全域木。シンクを除いた森の各成分は、シンクにつながる根辺をちょうど 1 本持つ。
- `total()`：全構造の重み積和。 `derivative(id)`：その辺を含む構造だけを集計して辺自身の因子を**省く**。重み 0 の辺でも定義され、除算は使わない。
- `mixed(required,changes={})`：全必須辺を含む構造の重み積和から必須辺の各因子を省く。 `Change{id,weight}` は**重みそのものを置き換える**（加算差分・絶対値演算ではない）。必須辺自身の置換は結果に影響しない。必須 ID の反復は 0、重複した置換 ID は `std::invalid_argument`。
- `constrained(required,forbidden={})`：各リストを集合として扱い、必須辺の元の重みも含める。両集合に現れる辺があれば 0。
- `capacity` は予約する必須辺数（−1 は $n$、他は $[0,n]$）。必須辺が $n$ より多ければ 0。そうでなく予約数を超えた場合は `std::length_error`。ID・頂点範囲違反は `std::out_of_range`。$n+\mathrm{capacity}\le\texttt{INT_MAX}/4$ は表現上限で、実用は行列サイズに依存。capacity=0 でも derivative は使える。
- `F` は正確な体で 0・1、四則（非零元の `.inv()`）、等値比較を持つ型。零因子がある環や浮動小数点の近似判定は不可。固定構造は既存の `MinorIndex.hpp` に依存する。

```cpp
#include "fast/graph/ForestPartition.hpp"
#include <cassert>
struct Bit {
    int v;
    Bit(int x) : v(x&1) {}
    Bit operator+(Bit b) const { return v^b.v; }
    Bit operator-(Bit b) const { return *this+b; }
    Bit operator*(Bit b) const { return v&b.v; }
    bool operator==(Bit b) const { return v==b.v; }
    Bit inv() const { assert(v); return *this; }
};
int main(){
    using G=eez::fast::ForestPartition<Bit>;
    G g(2, { {0,1,1}, {1,2,1}, {0,2,0} }, G::Mode::directed,1);
    assert(g.total()==Bit(1));
    assert(g.derivative(2)==Bit(1));
    assert(g.constrained({2})==Bit(0));
}
```

## 原理と計算量

シンク成分を除いた単位列 $e_v$（$e_n=0$）を使い、$b_i=e_u-e_v$、有向では $a_i=e_u$、無向では $a_i=b_i$ と置く。 $M=\sum_i w_i a_i b_i^T$。Cauchy–Binet で異なる $n$ 辺を選ぶ項に展開すると、閉路や根に達しない選択は退化する。有向では各実頂点の出辺選択が一つずつでシンクに到達する場合にだけ非零で、積の符号は 1。無向では全域木の場合に接続行列の行列式の二乗が 1。従って $\det M$ が求める積和。

必須辺の列を $U=(a_i)$、$V=(b_i)$ として $\det(M+U\operatorname{diag}(z_i)V^T)$ の全 $z_i$ を含む係数は、境界行列 $$\left[\begin{smallmatrix}M&U\\-V^T&0\end{smallmatrix}\right]$$ の行列式。形式変数の分数体上では右下を $\operatorname{diag}(z_i)^{-1}$ にした Schur 補行列式から得られ、列を $z_i$ 倍すれば対角は 1 になり、全 $z_i$ を選ぶ係数だけが右下 0 の境界行列を残す。多項式恒等式なので $M$ が特異でも成り立つ。必須辺の元の重みは同じ rank-one 方向にあり、係数はその値に依存しない。置換 $c$ 本による rank 増加は高々 $c$、 $k$ 本の境界を足した結果の rank は高々 $\mathrm{rank}(M)+c+2k$。よって欠損 $n-\mathrm{rank}(M)>c+k$ なら答えは 0。

$s=n+\mathrm{capacity}$。構築 $O(s^3+m)$ 時間・ $O(s^2+m)$ 領域、総和と辺 1 本の感度は $O(1)$。高々 $5k+4c$ 個の成分編集を既存の小行列式索引へ渡すので、問い合わせは $O((k+c+1)^3)$ に、重複を含む入力リスト長 $L$ の ID 整列 $O(L\log(L+1))$ が加わる。編集個数の上界 $5k+4c$ が INT_MAX/4 を超える入力は length_error、追加領域 $O((k+c+1)^2)$。必須辺が少なければ予約を小さくすると前処理が軽い。

## 検証・計測

独立 7,500 例と 105,000 問い合わせで、零重み・符号相殺・特異行列などを照合。Library Checker の Counting Spanning Tree の有向・無向各 22 件は、元の単位重みの総数だけをローカルで検証した。ジャッジ提出はしていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。200 頂点有向・300 問い合わせで構築 38.8 ms＋索引 1.90 ms 対、毎回再構築 2.03 秒。175 頂点無向・250 問い合わせで 37.7 ms＋3.63 ms 対 1.98 秒。相殺で元が特異な 180 頂点・250 問い合わせでは 32.7 ms＋1.40 ms 対 1.24 秒。一方、有向 200 頂点で一度なら構築 42.0 ms 対再構築 6.73 ms、単純な三角形行列のチェーン 350 頂点・80 問い合わせでも再構築 14.3 ms が構築 44.5 ms より速い。ピーク約 3 MiB（比較用領域含む）。
