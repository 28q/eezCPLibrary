---
title: 関数グラフのジャンプ・順序付き集約・到達周期
documentation_of: ../../daily/graph/FunctionalGraphFold.hpp
---

各頂点の移動先と出辺の値が一つずつ定まったグラフに対して、指定歩数後の頂点、通った辺値の順序付き集約、指定頂点への到達周期を求める。
二進ダブリング表を64層持たず、グラフの大きさに比例するメモリだけを使います。

## API

- `FunctionalGraphFold(successor, labels, identity, combine)`：0-index の次頂点列 `successor` と、
  各頂点から出る辺の値 `labels` をコピーし、遷移も内部に構築する。構築後に元の両列を保持する必要はない。結合は結合律と単位元を持ち、可換である必要はありません。照会で使う `combine` は `const` で呼び出せる必要があります。
  `combine(a,b)` は a の区間に b の区間を続ける順序です。
- `jump(v, k)`：v から k 歩進んだ頂点。集約演算は呼ばない。`occurrences` も同様。
- `fold(v,k)`：$v$ から $k$ 歩で通る辺の値を順に結合します。$k=0$ は単位元。
  $k=1$ なら開始頂点 $v$ から出る辺の値で、到着頂点のラベルではありません。
- `occurrences(from, target)`：target への到達情報 `{first, period}`。到達不能は `std::nullopt`。
  `period=0` は `first` 歩目に一度だけ到達し、正なら全到達歩数は $\mathrm{first}+j\cdot\mathrm{period}$（$j\ge0$ の整数）です。
  始点と目標が同じなら `first=0`。目標が閉路上なら周期はその閉路長です。

歩数は `uint64_t` の全範囲を扱います。集約値の算術範囲は係数型と `combine` に依存します。
値列と次頂点列の長さが異なる場合は `std::invalid_argument`、
後続頂点や照会の頂点番号が範囲外なら `std::out_of_range`。空のグラフを構築できるが、$k=0$ でも有効な照会頂点はない。

```cpp
#include "daily/graph/FunctionalGraphFold.hpp"
#include <cassert>
#include <cstdint>
#include <functional>
#include <span>

int main() {
    const int next[]{1, 2, 1};
    const std::uint64_t cost[]{4, 7, 1};
    const eez::daily::FunctionalGraphFold graph(std::span<const int>(next),
        std::span<const std::uint64_t>(cost), std::uint64_t(0), std::plus<>());
    assert(graph.jump(0, 3) == 1);
    assert(graph.fold(0, 3) == 12);
    const auto hit = graph.occurrences(0, 1);
    assert(hit && hit->first == 1 && hit->period == 2);
}
```

## アルゴリズム・計算量

頂点数 $N$ に対し、構築・領域は $O(N)$（値のコピー・代入と結合を定数時間とする）。入次数が0の頂点を順番に剥がすと閉路が残ります。
閉路へ入る前の経路は、長さが等しい隣接ブロックを新しい1辺と合わせて
長さ `2^h-1` のブロックに圧縮します（skew binary）。
ジャンプで目標深さを越えるときだけ1辺進み、同じ高さのブロックを展開します。
各高さで使うステップは定数個なので、尾の移動は $O(\log N)$ です。

閉路上では1周分や端数を、閉路を一列に並べたセグメント木から順序を保って求めます。
周回分は二乗法で結合するので、集約は $O(\log N+\log(k+1))$ 回の結合で、$k=0$ なら結合はありません。
到達情報とジャンプは最悪 $O(\log N)$。ジャンプ先が閉路上の場合や、到達情報の目標が閉路上の場合は $O(1)$ です。頂点が $1$ 個なら移動・到達は定数時間、集約は $O(\log(k+1))$ 回の結合。

参考：[Okasaki, Purely Functional Data Structures](https://www.cs.tufts.edu/~nr/cs257/archive/chris-okasaki/dissertation.pdf)。
ローカル例：[ABC367 E](https://atcoder.jp/contests/abc367/tasks/abc367_e)、
[ABC241 E](https://atcoder.jp/contests/abc241/tasks/abc241_e) の公式サンプル。
