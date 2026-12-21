---
title: 点更新付き区間の存在集合・mex・欠番順位
documentation_of: ../../daily/data-structure/DynamicRangePresenceBitmap.hpp
---

整数列に一点の置換が加わる。
指定した区間 $[l,r)$ に対し、値域 $[0,U)$ の各値が出現するかを調べる。

出現しない最小値、存在・欠番それぞれの個数、昇順の第 $k$ 値を求められる。
同じ位置区間に対して何度も照会する場合は、その時点の存在集合を一度保存して使い回せる。

## API

- `DynamicRangePresenceBitmap(values,universe,block_width)`：初期列、値域の上端 $U$、ブロック幅 $B$ を指定する。既定の幅は $256$。
- `set(i,x)`、`get(i)`：位置 $i$ の値を置換・取得する。 `size()`、`universe()`：列長と値域の上端。
- `contains(l,r,x)`：区間に値 $x$ が存在するか。
- `mex(l,r)`：値域内の最小の欠番。値域がすべて埋まる場合は $U$。
- `snapshot(l,r)`：その時点の存在集合を保存する。保存結果はマスクと順位表を所有し、後の置換や元の管理器の破棄の影響を受けない。
- `Snapshot::contains(x)`、`rank_present(r)`：値の存在、または $[0,r)$ の存在値の個数。
- `Snapshot::count_present(l,r)`、`count_missing(l,r)`：**値域** $[l,r)$ 内の存在値・欠番の種類数。
- `Snapshot::kth_present(k)`、`kth_missing(k)`：存在値・欠番のそれぞれ昇順の $0$ 始まり第 $k$ 値。該当しなければ `nullopt`。
- `Snapshot::mex()`：保存した存在集合の最小欠番。なければ $U$。

区間は半開。負の値や $U$ 以上の値は配列に保持するが、存在集合には含めない。`contains` は値域外の照会値に対し偽。元の配列への照会ではその場合も位置境界を先に検査する。
通常の非負整数全体についての mex が必要なら、例えば $U=N+1$ と指定する。
$N,U\le 2^{32}-1$。添字・位置区間やスナップショットの集計値域が範囲外なら `std::out_of_range`、幅 $0$ は `std::invalid_argument`。$U=0$ は有効で mex は $0$、両順位は常に `nullopt`。

## 計算量

$K=\lceil N/B\rceil$ をブロック数、$W=\lceil U/64\rceil$ を値域マスクのワード数、
$H=\log(K+2)$ とする。

- 構築 $O(1+N\log(B+1)+(K+1)W)$、領域 $O(1+N+(K+1)W)$。保存したスナップショット一つにつき別に $O(W)$ 領域（$W=0$ なら定数）。
- 一点置換 $O(\log(B+1)+H)$。ビットの有無が変わったワードだけを木で更新する。
- 位置区間の存在判定 $O(B+H)$、スナップショットの作成 $O(B+(W+1)H)$。
- 直接の mex は、欠番を見つけるまでに見たワード数を $w$ として $O(B\log(B+1)+(w+1)H)$。
- 保存後の存在・個数照会は $O(1)$、両種類の順位照会と保存後の mex は $O(\log(W+2))$。

値域が極めて広い場合はマスクの領域と照会時間が増える。
[ABC330 E](https://atcoder.jp/contests/abc330/tasks/abc330_e) のように常に列全体の mex だけを求めるなら `MexSet` の方が適する。
この構造は照会する位置区間が変わる場合や、欠番の個数・順位も必要な場合に使う。
