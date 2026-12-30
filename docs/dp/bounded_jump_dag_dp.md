---
title: 有界辺長 DAG の動的経路集約（最短路・最長路・経路数）
documentation_of: ../../fast/dp/BoundedJumpDAGDP.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 頂点 0,...,N−1 と、前向き辺の重みの代入・削除、始点 s と終点 t の照会が与えられます。

### 求めるもの

- s から t までの経路の集約値を返します。最長路なら報酬の最大値、経路数なら和を返します。

## 制約（適用条件）

- 各辺は 1 ≤ v−u ≤ W。同じ端点対は一つのスロットです。
- 半環でパスを集約する問題向けです。任意の DAG や後退辺には使えません。

## API

- ヘッダー: `fast/dp/BoundedJumpDAGDP.hpp`
- 型: `eez::fast::BoundedJumpDAGDP<Semiring>`
- `BoundedJumpDAGDP(n, W, semiring, B=32)`:
  頂点数 `n`、最大ジャンプ幅 `W`、ブロック幅 `B` を指定します。
  初期状態は全頂点の seed と全辺の重みが加法単位元です。
- `BoundedJumpDAGDP(n, W, incoming, seeds, semiring, B=32)`:
  初期値をまとめて構築します。`incoming` は長さ `n*W` の一次元配列で、
  v 行目の j 列は `v-W+j → v` の重みです。負の始点に対応する値は無視します。
  `seeds` は長さ `n` です。一方が空なら、その配列のみをすべて加法単位元として扱います。
- `set_edge(u, v, weight)` / `erase_edge(u, v)`:
  指定辺の重みを置換・削除します。並行辺は別々に保持しません。
  同じ端点の選択肢をまとめたい場合は semiring の加法で合成してください。
- `clear_in(v)` / `clear_out(v)` / `clear_incident(v)`:
  入辺・出辺・その両方を削除します。seed は変えません。
- `set_seed(v, value)`: 点 v から開始するときの寄与を置換します。
- `dp(v)`: 全 seed を使った `f[v] = seed[v] ⊕ Σ(f[u] ⊗ weight(u,v))` の値です。
- `path(u, v)`: 全 seed を無視し、u だけを乗法単位元で開始した u から v への値です。
  `u == v` では乗法単位元、`u > v` や到達不能では加法単位元です。

`Semiring` は `value_type` と、const 呼び出し可能な `zero()`、`one()`、
`add(a,b)`、`mul(a,b)` を提供します。`value_type` はコピー・代入と
`==` ができる型です（`bool` の代わりに整数やラッパー型を使ってください）。
加法には可換性、乗法には両側からのゼロの吸収性を含む半環の法則が必要です。
乗法は非可換でも、経路に沿って左から右へ順序を保ちます。
演算中の値は利用する型の表現範囲に収めてください。現在の seed からは到達不能でも、
ブロック行列に現れる経路や途中の積・和はこの条件に含まれます。

`n >= 0`、`W > 0`、`B > 0` が必要です。範囲外の頂点・辺は
`std::out_of_range`、不正な次元・初期配列は `std::invalid_argument`、
内部配列を表現できない大きさは `std::length_error` です。

## 使用例

整数時刻の重み付き区間スケジューリングです。`i → i+1` を待機、
`u → v` を区間 `[u,v)` の採用とします。区間長は最大 W です。長さ 1 の仕事がある場合は、待機と仕事が同じ辺になるため、
辺の重みには `max(0, 有効な仕事の最大重み)` を設定します。
有効な仕事がなくなっても辺は削除せず、待機用の 0 に戻します。

```cpp
#include "fast/dp/BoundedJumpDAGDP.hpp"
#include <cassert>

struct MaxPlus {
    using value_type = long long;
    static constexpr value_type inf = -(1LL << 60);
    value_type zero() const { return inf; }
    value_type one() const { return 0; }
    value_type add(value_type a, value_type b) const { return a > b ? a : b; }
    value_type mul(value_type a, value_type b) const {
        return a == inf || b == inf ? inf : a + b;
    }
};

int main() {
    eez::fast::BoundedJumpDAGDP schedule(6, 3, MaxPlus());
    for (int i = 0; i < 5; ++i) schedule.set_edge(i, i + 1, 0);
    schedule.set_edge(0, 2, 7);
    schedule.set_edge(2, 5, 8);
    assert(schedule.path(0, 5) == 15);

    schedule.set_seed(2, 20);
    assert(schedule.dp(5) == 28);
    assert(schedule.path(0, 5) == 15); // seed は使わない
}
```

## 計算量

`K = ceil(n/B)` とし、演算コストは半環の演算回数で数えます。

| 操作 | 時間 |
| --- | --- |
| 一括構築 | `O(nW² + KW³)` |
| 辺の置換・削除、入辺の一括削除、seed 更新 | `O(BW² + W³ log K)` |
| 出辺・入出辺の一括削除 | `O(W + tBW² + (t + log K)W³)` |
| `dp` / `path` | `O(BW + W² log K)` |

`t` は変更した隣接ブロックの個数で、`B >= W` なら高々 2 です。
使用領域は `O(nW + KW²)` です。

直前 W 点の DP 値と seed 用の定数座標を状態にします。
ブロック内はシフトを含む疎な遷移で構築し、ブロック間だけ密行列積を保持します。
クエリでは行列を合成せず、順に状態ベクトルへ作用させます。

## ローカル計測

20 万頂点、`W=8` の max-plus（`long long`）を Linux 上で計測しました。
GCC C++20、`-O3 -mno-avx -mno-avx2`、各条件 3 回の中央値です。
辺の置換・削除を混ぜた 6,000 更新と、`dp` / `path` を混ぜた 10,000 問い合わせの合計時間です。

| ブロック幅 | ピーク RSS | 更新 | 問い合わせ |
| --- | ---: | ---: | ---: |
| `B=1` | 約 339 MiB | 約 57 ms | 約 24 ms |
| `B=32` | 約 25 MiB | 約 70 ms | 約 19 ms |

`B=32` はこの条件でメモリを大きく減らしましたが、更新まで速くなるとは限りません。
