---
title: 長方形内の k 番目の値と小さい方から k 個の和（オフライン）
documentation_of: ../../fast/data-structure/OfflineRectangleOrderStatistics.hpp
---

## 問題

整数座標 $(x_i,y_i)$、値 $v_i$、個数 $m_i$ を持つ点が与えられる。各クエリで、長方形 $[l,r)\times[b,t)$ に入る点の値をそれぞれ $m_i$ 個ずつ並べた多重集合から、**小さい方から $k$ 番目の値**と、**小さい方から $k$ 個の和**を求める。順位は1始まり。

例えば長方形の中に値 $-3$ が2個、値 $5$ が3個ある場合、$k=3$ の答えは値 $5$、和 $-1$。

## API

`S = eez::fast::OfflineRectangleOrderStatistics` とする。

| 型・呼び出し | 意味 |
| --- | --- |
| `Point{x,y,score,multiplicity}` | 点の座標、比較する値、個数。個数の既定は1。 |
| `Query{l,r,b,t,k}` | 横方向 $[l,r)$、縦方向 $[b,t)$、1始まりの順位。 |
| `S::solve(points,queries)` | 各クエリの答えを `vector<optional<Result>>` で入力順に返す。 |
| `Result::kth` / `Result::sum` | $k$ 番目の値（`int64_t`）と小さい方から $k$ 個の和（符号付き128ビット）。 |

座標・値・個数・順位の型は `int64_t`。同じ座標の点は別のレコードとして扱い、同じ値のコピーは個数に含める。個数0の点は無視する。負の個数は `std::invalid_argument`、全点の個数の合計が `INT64_MAX` を超えると `std::overflow_error`。入力の点数は `INT_MAX` 未満、クエリ数は `INT_MAX/2` 未満。C++20 と128ビット整数に対応したGCC/Clang向け。

$k\le0$、長方形が空または端点が逆、または長方形内の個数が $k$ 未満のとき、そのクエリは `std::nullopt`。右・上の端点は含めない。座標の比較時に1を足し引きしない。

## 計算量と仕組み

点数を $N$、クエリ数を $Q$、個数が正の点に現れる値の種類数を $U$ とする。$N\ge2$ で値の分割を使う経路は、整列を含めて

$$
O((N+Q)(\log(N+Q)+\log N\log U))
$$

時間、$O(N+Q)$ 領域。$U=1$ なら分割せず、1回の掃引の費用は第1項で抑えられる。$U=0$ なら候補がない。バッチが小さい、または横か縦の範囲に入る点が少ない場合は、その点だけを抽出し、個数を考慮した選択で処理する。

値を小さい側と大きい側に分け、小さい側の点だけを使ってクエリ長方形の個数と値の和を求める。横座標で掃引し、縦座標を Fenwick 木で集計する。求める順位が小さい側に収まるならそちらに進む。収まらなければ、小さい側の全ての和を加え、その個数を順位から引いて大きい側に進む。

値が1種類になるまで繰り返した後、その長方形に十分な個数がある場合だけ答えを返す。点と長方形の左右端のイベントは横順を保ったまま分割し、作業領域を再利用する。固定された値の和だけなら [OfflinePointRectangleSum](https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html) を使える。

## 使用例

~~~cpp
#include "fast/data-structure/OfflineRectangleOrderStatistics.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OfflineRectangleOrderStatistics;
    std::vector<S::Point> p{ {1,1,-3,2}, {2,2,5,3}, {3,2,-99,7} };
    std::vector<S::Query> q{ {0,3,0,3,3}, {0,3,0,3,6} };
    auto r=S::solve(p,q);
    assert(r[0] && r[0]->kth==5 && r[0]->sum==-1);
    assert(!r[1]); // x=3 の点は右端と同じなので含めない。
}
~~~

## 実測

`benchmarks/offline_rectangle_order_statistics.cpp` で、KD木で点を列挙し、レコードの中央値を使って個数つきの順位を得る独立実装と全結果を比較した。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、構築込み、交互5回の中央値。

| 入力 | KD木＋選択 | 本実装 |
| --- | ---: | ---: |
| 12,000点・広い長方形2,800件 | 127 ms | 20.7 ms |
| 20,000点・値8種類・広い長方形2,800件 | 192 ms | 15.9 ms |
| 20,000点・細い長方形1,800件 | 4.76 ms | 5.06 ms |
| 16,000点・広い長方形16件 | 3.25 ms | 2.85 ms |
| 20,000点・各軸の範囲は広いが、外れた対角線上に点がある1,800件 | 2.52 ms | 14.2 ms |

各軸の候補数だけでは長方形内の点数を決められない。点群と長方形がほとんど交わらない分布では、空間的に枝刈りする実装が有利になることがある。
