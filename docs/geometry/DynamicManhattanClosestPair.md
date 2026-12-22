---
title: 点の追加・削除を含むマンハッタン最近点対
documentation_of: ../../fast/geometry/DynamicManhattanClosestPair.hpp
---

## 問題

各点の座標 $(x_i,y_i)$ と有効期間 $[l_i,r_i)$ が与えられる。時刻ごとに、その時点で有効な異なる 2 点 $i,j$ を選び、

$$
  |x_i-x_j|+|y_i-y_j|+w_i+w_j
$$

を最小化する。$w_i$ は各点の補正値で、通常のマンハッタン距離なら 0。必要なら、選ぶ 2 点の色が異なるという制約も付けられる。

## API

- `DynamicManhattanPoint{x,y,offset,color,begin,end}`：座標・補正値・色はすべて符号付き 64 bit。`begin<=t && t<end` の時刻で有効。同じ座標の点は別の入力として扱う。空期間は無視する。
- `eez::fast::dynamic_manhattan_closest_pair(T, points[, distinct_colors[, method]])`：時刻は $0,\ldots,T-1$。`result.answers[t]` は `optional<DynamicManhattanPair>`。選べる対がなければ `nullopt`。
- 解の `first,second` は昇順の 0 始まり入力番号。同じ最小値なら番号対が辞書順で最小のもの。`score` は負にもなりうる符号付き `__int128_t`。各入力が符号付き 64 bit 全域でも、安全に計算する（結果は $[-2^{64},3\cdot2^{64}-4]$）。GCC・Clang の 128 bit 整数拡張を使う。
- `distinct_colors=true` は異なる色の対のみ。方式は `DynamicManhattanMethod::Automatic`（既定）、`StaticSweep`、`Rollback` のいずれか。`result.method` で選ばれた方式を確認できる。負の時刻数や不正な期間は `invalid_argument`。レコード数は `INT_MAX/2` 以下。
- 1 レコードは 1 有効期間。再追加は別レコードにする。時刻が大きく飛ぶ場合、必要な問い合わせ時刻だけを昇順に並べ、期間の端を二分探索でその番号に直してから渡す。未来の期間が分からない完全オンライン版ではない。

~~~cpp
#include "fast/geometry/DynamicManhattanClosestPair.hpp"
#include <cassert>
int main() {
    using namespace eez::fast;
    const DynamicManhattanPoint points[]{
        {0,0, 0,1,0,3}, {2,0,-1,2,1,4}, {0,1,0,1,2,4}
    };
    auto result=dynamic_manhattan_closest_pair(4,points,true);
    assert(!result.answers[0]);
    assert(result.answers[1]->score==1);
    assert(result.answers[2]->first==0 && result.answers[2]->second==1);
    assert(result.answers[3]->score==2);
}
~~~

## 計算量

入力レコード数 $N$、時刻数 $T$、有効点集合が変わらない連続区間の個数 $K$ とする。時刻方向は先に $K$ 区間に圧縮する。$L=\log(N+1)$、区間 $s$ の有効点数 $A_s$、その最大を $A$ とする。

| 方式 | 時間 | 空間（出力込み） |
|---|---|---|
| `StaticSweep` | $O(T+NL+L\sum_s A_s)$ | $O(T+N)$ |
| `Rollback` | $O(T+(N+P)L^2)$ | $O(T+P+NL+AL^2)$ |

$P$ は、時間セグメント木に分解した全有効期間の区間数で、$O(N\log(K+1))$。`StaticSweep` は各有効点集合に対する平面掃引を行い、同じ集合が連続する時刻では結果を再利用する。`Automatic` は $\sum_s A_s$ と、時間木への格納回数・Fenwick 木の深さから見積もった処理量を比較する。最速を保証するものではない。特に `Rollback` の復元履歴は大きくなりうる。

## 仕組み

座標軸の符号をそれぞれ反転した 4 通りで考える。ある向きで $x_i\le x_j,\ y_i\le y_j$ なら、点 $j$ と組む最良の $i$ は、範囲内で $x_i+y_i-w_i$ が最大の点。色制約がある場合も、各 Fenwick 木のセルに色の異なる上位 2 点を持てば、$j$ の色を除いた最大値が得られる。

`Rollback` では、点の有効期間を時間セグメント木に分ける。根から葉に進むとき、追加する点と今ある点の最良の組を 2 次元 Fenwick 木で調べてから、その点を追加する。各葉では必要な点がちょうど 1 回ずつ追加されているため、追加順で後に来た点の時点で各点対を考慮できる。子から戻るときに Fenwick 木の変更を取り消す。4 通りの反転は順に処理し、同時に 4 個の表は確保しない。

関連研究：[Eppstein, Dynamic Euclidean Minimum Spanning Trees and Extrema of Binary Functions](https://doi.org/10.1007/BF02574030)。このライブラリは期間が与えられるオフライン版で、論文のオンライン計算量は主張しない。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。入力生成は除き、期間の圧縮と前処理・全時刻の解の生成を含む。静的掃引・ロールバック・自動選択で、すべてのスコアと番号対が一致した。

| 有効期間 | レコード数 / 時刻数 | 静的掃引 | ロールバック | 自動 |
|---|---:|---:|---:|---:|
| 長く重なる・異色制約あり | 2,800 / 1,600 | 1,041 ms | 109 ms | 109 ms（ロールバック） |
| 長く重なる・異色制約なし | 2,800 / 1,600 | 837 ms | 90.3 ms | 89.0 ms（ロールバック） |
| 1〜12 時刻だけ有効 | 5,000 / 1,600 | 15.4 ms | 51.0 ms | 15.6 ms（静的） |
| 期間がすべて同じ | 5,000 / 1,600 | 5.00 ms | 30.5 ms | 5.06 ms（静的） |
| 時刻が少ない | 3,000 / 20 | 16.4 ms | 36.1 ms | 16.5 ms（静的） |

[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/dynamic_manhattan_closest_pair.cpp)。ロールバックの利点は、多数の点が重なる状態が何度も変化し、掃引を繰り返す費用が大きい入力で出る。
