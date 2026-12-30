---
title: 2変数整数線形計画の目的値順位・小さい方から k 点の目的値和
documentation_of: ../../fast/optimization/LatticeIndex2.hpp
---

閉じた整数座標の箱と一次不等式で定義される格子点を、
**(目的値, x, y) の昇順**で引ける索引です。
点を列挙せずに、最小の点だけでなく、任意順位の点や、目的値が閾値未満の個数、
先頭 k 点の目的値の和を求められます。
整数係数の 2 変数・有界問題に限ります。

## API

ヘッダー: `fast/optimization/LatticeIndex2.hpp`。名前空間: `eez::fast::ilp2`。

- `LatticeIndex2(box, rows, px, py)`:
  `Box{xl,xr,yl,yr}` は両端を含みます。`rows` は
  `std::vector<Constraint>` で、各 `Constraint{a,b,c}` は `a*x+b*y <= c` です。
  目的値は `px*x+py*y`。箱・制約・目的係数は符号付き `long long` で、
  `LLONG_MIN`、`LLONG_MAX` も使えます。
- `size() -> Integer`: 実行可能な格子点の個数です。
- `select(k) -> std::optional<Solution>`: **0 始まり順位** k の点と目的値です。
  `Solution` は `x, y, value`。k が `[0,size())` 外なら `nullopt` です。
- `rank(x,y) -> std::optional<Integer>`: 点の 0 始まり順位です。
  実行不可能な点なら `nullopt` です。
- `count_less(z) -> Integer`: 目的値が z **未満**の点の個数です。
- `prefix_sum(k) -> Integer`: 順位 `[0,k)` の点の目的値の和です。
  `0 <= k <= size()`。範囲外は `std::out_of_range` です。
  目的値が負なら和も負になり得ます。

目的値が同じ場合は x、続いて y が小さい順です。
目的係数が両方 0 なら全点をこの辞書順に並べ、累積目的値はすべて 0 になります。
箱が空または実行可能な点がなければ `size()=0`、`count_less(z)=0`、
`select` と `rank` は `nullopt`、`prefix_sum(0)=0` です。

`Integer` は既存の [有界 2 変数整数線形計画](https://28q.github.io/eezCPLibrary/fast/optimization/BoundedILP2.hpp.html) と同じ
Boost.Multiprecision の任意精度整数型です。点の座標自体は `long long` ですが、
順位、個数、目的値、累積値は 64 bit や 128 bit に収まるとは限りません。
内部比較にも浮動小数点は使いません。既存の `BoundedILP2.hpp` の API は変更しません。

## 使用例

```cpp
#include "fast/optimization/LatticeIndex2.hpp"
#include <cassert>

int main() {
    using namespace eez::fast::ilp2;
    const std::vector<Constraint> rows = { {1, 1, 2} };
    const LatticeIndex2 index(Box{0, 4, 0, 4}, rows, 1, 1);

    assert(index.size() == 6);
    const auto point = index.select(2);
    assert(point && point->x == 1 && point->y == 0 && point->value == 1);
    assert(index.rank(1, 1) == 4);  // 目的値 2 の中では 2 番目
    assert(index.count_less(2) == 3);
    assert(index.prefix_sum(4) == 4);
}
```

## 仕組み

目的係数を最大公約数で割った原始整数方向に沿う t と、
Bézout 係数で作る s に座標変換します。行列式 1 の変換なので整数格子を保ちます。目的係数が両方 0 なら t=x として処理し、目的値は 0 にします。
t を固定したときの s の上限と負の下限を、それぞれ一次式の下側包絡として持ちます。
両方の式が固定される区間で切り、空になる部分を除いて
`floor(upper(t)) + floor(neg_lower(t)) + 1` を t 列の点数とします。
幅 0 の線上では合同式を解き、点が存在する t を等差数列で表せます。

各区間で床関数の和を計算して個数を保ちます。累積目的値には t で重み付けした和も必要です。
`f(i)=floor((a*i+b)/d)` の一次部分を除き、残りを `0 <= a,b < d` にします。
高さ `j=1,...,h`（`h=f(n−1)`）に達する最初の添字を
`r_j=ceil((d*j−b)/a)` とすると、階段の下を横と縦の両方から数えることで
次の三つを同時に求められます。

- `Σ f = n*h − Σ r_j`
- `Σ i*f = h*n(n−1)/2 − (Σ r_j² − Σ r_j)/2`
- `Σ f² = n*h² − Σ(2j−1)r_j`

`r_j` も床関数になるので、分母を小さくするユークリッド型再帰を使えます。

順位の二分探索では、床関数の小数部分の周期平均を使って、点数を二次式で見積もります。
傾きが a/d、切片が c/d、`g=gcd(a,d)`、`r=c mod g` のとき、
周期は `d/g`、小数部分の平均は `(d−g+2r)/(2d)` です。
周期の整数倍ではこの補正は厳密です。
残りを連分数の近似分母 q で切り分けると、長さ q の区間は等間隔 q 点の位相と比べて
一方向にずれ、各点のずれは 1/q 未満で境界をまたぐのは高々 1 点です。
区間ごとの小数部分の和の誤差は高々 2 で、使用する区間数は連分数の部分商の和で抑えられます。
計算した誤差幅だけでは大小が決まらないときは、**厳密な床和**で判定します。
誤差幅が大きい入力では高速化が効きにくくなりますが、結果は変わりません。

## 計算量

制約数を m、関連する整数のビット長の上限を B とし、任意精度整数の演算を
1 回として数えます（ビット計算量ではありません）。

| 操作 | 任意精度演算回数 |
| --- | --- |
| 構築 | `O(m(log m+B))` |
| `rank` / `count_less` | `O(log m+B)` |
| `select` / `prefix_sum` | `O(log m+B²)` |

保持する区間と一時的な再帰を合わせて `O(m+B)` 個の整数を使います。
実時間・バイト数は各整数のビット長にも依存します。
点の個数に比例する列挙は行いません。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 シードの中央値です。
比較対象は、周期平均による判定や線上の特別処理を使わず、毎回床和で二分探索する版です。

| 入力 | この索引の構築 | 順位選択（この実装 / 比較版） | 累積和（この実装 / 比較版） |
| --- | ---: | ---: | ---: |
| 約 92 万点・各 1,000 件 | 約 0.069 ms | 12.6 / 33.4 ms | 22.9 / 41.2 ms |
| 約 9,167 億点、1 万制約・各 1 万件 | 約 50.8 ms | 7.0 / 5.0 ms | 4.0 / 3.2 ms |
| `2^128` 点の符号付き 64 bit 全域の箱・各 100 件 | 約 1.51 ms | 70.7 / 779 ms | 106 / 757 ms |

約 92 万点の入力は、点を列挙・整列して累積配列を作ると約 80 ms、ピーク RSS は約 23 MiB
（この索引のみは約 1.8 MiB）でした。一方、列挙後の 1,000 件の配列引きと照合は約 0.038 ms
なので、点列を保てて問い合わせが多ければ列挙の方が有利です。
巨大な点集合・前処理とメモリを抑えたい場面向けであり、比較版より常に速いわけではありません。
