---
title: 隣に 1 個ずつ移して目標列に合わせる（直線・円環）
documentation_of: ../../daily/algorithm/NeighborUnitTransfer.hpp
---

整数列 $P,Q$ が与えられる。一回の操作で、隣り合う二つの位置の一方から $1$ を引き、他方に $1$ を加える。$P$ を $Q$ に一致させる最小回数と、その回数を達成する辺ごとの輸送量・実行順を求める。

直線では両端をつなげず、円環では先頭と末尾も隣り合う。例えば $(3,0,0,0)\to(0,0,0,3)$ は直線なら $9$ 回、円環なら $3$ 回。

## API

名前空間は `eez::daily`。$N\le 2^{31}-1$、各要素は符号付き 64 ビット以下とする。

- `neighbor_unit_transfer_count(p,q,topology,domain)`：最小の単位操作回数。
- `neighbor_unit_transfer_plan(p,q,topology,domain)`：回数 `count` と、高々 $N-1$ 個（空列なら $0$ 個）の圧縮操作 `batches`。各 `{edge, from, to, units}` は、指定された向きに $1$ 個の移動を `units` 回行う。辺 $i$ の基準方向は $i\to i+1$（円環では $N$ で折り返す）。出力にない辺の流量は $0$。
- `topology`：`NeighborUnitTopology::path`（既定）または `cycle`。$N=0,1$ は移動なし。$N=2$ の円環は同じ二位置を結ぶ二辺として番号を付けるが、最小操作回数は直線と同じ。
- `domain`：`NeighborUnitDomain::signed_unrestricted`（既定）は負値も許す。`nonnegative_stock` は全座標を常に非負にする。後者で入力に負値があれば `std::nullopt`。どちらも、長さまたは総和が異なれば `std::nullopt`。
- 回数と各辺の移動量 `NeighborUnitCount` は $2^{64}\,\mathrm{hi}+\mathrm{lo}$ を表す。64 ビットに収まることが既知なら `lo`、表示には `decimal()`。$N>2^{31}-1$ は `std::length_error`。辺容量・通行料・複数品種・中間在庫の上限は扱わない。

~~~cpp
#include "daily/algorithm/NeighborUnitTransfer.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,0,0,0}, q{0,0,0,3};
    assert(neighbor_unit_transfer_count(p, q)->decimal() == "9");
    auto r = neighbor_unit_transfer_plan(p, q, NeighborUnitTopology::cycle,
                                        NeighborUnitDomain::nonnegative_stock);
    assert(r && r->count.decimal() == "3" && r->batches.size() == 1);
    const auto [e, u, v, units] = r->batches.front();
    assert(e == 3 && u == 0 && v == 3 && units.lo == 3);
}
~~~

## 原理と計算量

$S_i=\sum_{j=0}^{i}(P_j-Q_j)$ とする。総和が一致するとき、頂点 $i$ の収支より、辺 $i$ の符号付き流量は直線では $S_i$、円環では全辺に共通な整数 $c$ を用いて $S_i-c$ と表される。逆方向の往復は相殺できるため、流量の絶対値和が必要な単位操作回数となる。

円環で $\sum_i\lvert S_i-c\rvert$ を最小化する $c$ は中央値である。実在する中央値を一つ選ぶと、少なくとも一辺の流量は $0$。残りの辺を輸送方向に向けると直線・円環とも閉路がなくなる。入ってくる辺の輸送をすべて終えた頂点から順に送り出せば、最終的に $Q_i$ 個が残るので、非負在庫モードでも途中で不足しない。よって上の回数は達成可能で、余分な往復は不要である。

在庫の途中値は数学的な整数として扱う。例えば $(H,H,0,0)\to(0,0,H,H)$ を直線でまとめて送ると、第 $2$ 頂点に一時 $2H$ 個が集まる。端点が符号付き 64 ビットに収まっても途中値が収まるとは限らない。再生は十分広い型で行うこと。

| 入力 | 回数のみ：時間 / 空間 | 操作列：時間 / 空間 |
|---|---|---|
| 直線 | $O(N)$ / $O(1)$ | $O(N)$ / $O(N)$ |
| 円環 | 平均 $O(N)$ / $O(N)$ | 平均 $O(N)$ / $O(N)$ |

円環の中央値に `std::nth_element` を使うため、時間は平均計算量。計算は 64 ビット 2 語で行う。一辺の流量は $2^{95}$ 未満（ある連続区間の差の和）、総費用は $2^{126}$ 未満で、全域で正確に表すことができる。

[DynamicTreeTransport](../../daily/tree/DynamicTreeTransport.hpp.html) は木の辺に重みがあり、供給量の変更後も最小費用を繰り返し調べる場合に使う。このライブラリは均一な辺で一度だけ解く場合の円環と、非負在庫でそのまま再生できる順序を扱う。

## 検証

長さ $0$〜$5$ の符号付き列は値域制限なしの深さ制限 BFS、非負在庫は総数 $4$ 以下の全状態間 BFS と照合し、返した操作列を実際に再生する。循環流を直接列挙する照合、符号付き 64 ビット両端・総費用や単一辺輸送量が 64 ビットを超える場合、長さ $20$ 万の直線と円環も確認する。
