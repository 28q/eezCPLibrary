---
title: 単一辺の削除・重み変更後の最短距離 (ReplacementPaths)
documentation_of: ../../daily/graph/ReplacementPaths.hpp
---

始点と終点を固定した無向グラフで、1 本の辺を除いたときや、
その辺だけの重みを変えたときの最短距離を求めます。
複数の問い合わせは、いずれも変更前のグラフに対するものです。
同じ始点・終点について道路の通行止めや料金変更を個別に比較する用途に使えます。

```cpp
#include "daily/graph/ReplacementPaths.hpp"

int main() {
    eez::daily::ReplacementPaths d(3, { {0, 1, 2}, {1, 2, 3}, {0, 2, 8}}, 0, 2);
    if (d.distance() != 5 || d.without(0) != 8) return 1;
    if (d.reweighted(0, 1) != 4 || d.reweighted(0, 9) != 8) return 1;
    return d.distance() != 5;  // 元のグラフは変わらない
}
```

## API

名前空間は `eez::daily`、型名は `ReplacementPaths` です。

- `Edge{int u, int v, long long weight}`: 無向辺。多重辺と自己ループを許します。
- `ReplacementPaths(int n, std::vector<Edge> edges, int s, int t)`:
  頂点数 `n`、辺列、始点 `s`、終点 `t` を渡します。
  頂点と辺の ID は 0 始まりで、辺 ID は入力順です。
  元の辺の重みは正で、全辺の重みの合計は `long long` に収まる必要があります。
- `long long distance() const`: 元の最短距離。
- `long long without(int id) const`: 指定の辺を取り除いた場合の最短距離。
- `long long reweighted(int id, long long w) const`:
  指定の辺の重みだけを `w >= 0` に変更した場合の最短距離。

到達不能なら `-1`、始点と終点が同じなら 0 です。経路自体は返しません。
不正な頂点 ID・元の非正重み・変更後の負の重みには
`std::invalid_argument`、問い合わせの不正な辺 ID には `std::out_of_range` を送出します。
元の全辺重みの合計、または変更後の有限な最短距離が範囲外なら
`std::overflow_error` を送出します。

## 仕組みと計算量

元の最短路 P を 1 本選びます。P に含まれない辺を削除しても距離は変わりません。
始点側と終点側の最短路木の両方に P を含め、各頂点について
最短路木で P に接続する位置を求めます。

P に属さない辺を両方向から見て、始点側の木と終点側の木をつなぎます。
P の接続位置が i から j なら、得られた迂回路は P の i 以上 j 未満の辺を使いません。
各迂回路の距離をこの範囲に最小値更新し、辺を除いた場合の答えを一括で求めます。

同じ頂点の始点側の接続位置は、終点側の接続位置より後にはなりません。
後にあると仮定すると、その 2 か所を P に沿ってつなぐことで、
片方の最短路木が最短であることに矛盾します（P の辺の重みは正）。
したがって除いた辺を避ける任意の経路で、終点側の接続位置が
初めてその辺の右側に移る場所を見れば、列挙した迂回路が見つかります。
その前後を最短路木の経路に置き換えても距離は増えません。

P 上の辺を重くした場合は、除いた場合の距離と P の変更後の距離を比較します。
軽くした場合は、元の距離と、変更辺を両方向から通る候補を比較します。

構築は頂点数 N・辺数 M に対して O(N + M log(M + 1))、領域は O(N + M)。
各問い合わせは O(1) です。C++20 で動作し、AVX2 は不要です。
