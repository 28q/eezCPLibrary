---
title: 小規模順列の制約付き交換・区間反転の最短手順
documentation_of: ../../daily/algorithm/SmallPermutationMoveDistances.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/SmallPermutationMoveDistances.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = weighted_boundary_adjacent_swap_distance({1,0,2},{0,1,2},{7,1});
    assert(p.cost==7);
    assert(minimum_parallel_adjacent_swap_rounds({1,0,3,2},{0,1,2,3}).size()==1);
    assert(minimum_fixed_width_reversals({2,1,0},{0,1,2},3)->size()==1);
}
~~~

<a id="weighted-boundary-adjacent-swap-distance"></a>

## 添字境界ごとの費用付き最小隣接交換費用

2小置換 A,B と各隣接境界の非負費用が与えられる。境界 i の隣接交換のたびに費用 price[i] を払うとき、A から B への最小費用を求める。

`weighted_boundary_adjacent_swap_distance(a,b,price)`：最小64ビット cost と隣接交換左端列 swaps。N≤9。料金は32ビット非負。

各置換を4ビットずつのラベル列で符号化する。隣接2位置交換を価格付きの専用辺とし、Dijkstra法で最小費用を確定する。ゼロ費用も可。時間 $O(N!\,N\log(N!))$、空間 $O(N!\,N)$（優先キューを含む最悪上界）。小さい N 専用で、大きい一般例に対し多項式時間を約束しない。

<a id="minimum-path-parallel-swap-rounds"></a>

## 添字の重ならない隣接対の同時交換による小規模置換変換の最小回数

長さ N≤9 の2置換 A,B に対し、1回の操作で位置を共有しない複数の隣接対を同時に交換できる。A を B にする最小操作回数と手順を求める。

`minimum_parallel_adjacent_swap_rounds(a,b)`：各ラウンドの隣接交換左端集合列。N≤9。

各ラウンドの合法な辺集合は隣接ビットが同時に立たないビットマスクで表せる。全合法集合による交換後の置換を1手の遷移とするBFSで最短ラウンドを確定し、親のマスクを逆に辿る。任意位置の同時交換ではなく、隣接のみ。合法集合数 $F$ に対し時間 $O(N!FN)$、空間 $O(N!+F)$。小さい N の厳密解専用。

<a id="minimum-fixed-width-reversal-schedule"></a>

## 固定長区間の反転だけで置換を一致させる最小回数

2小置換 A,B と固定長 K が与えられる。毎回ちょうど K 項の連続区間を反転する操作に限り、A を B に一致させる最短手順を求める。

`minimum_fixed_width_reversals(a,b,k)`：反転区間左端列、または到達不能の nullopt。1≤K≤N≤9。

固定長の区間を一つだけ反転する遷移を列挙してBFSを行う。他の長さの反転は使用しない。到達時は親から最短手順を復元し、全到達置換を調べても目標がなければ不可。時間 $O(N!(N-K+1)K)$、空間 $O(N!)$。小さい N の厳密解専用。
