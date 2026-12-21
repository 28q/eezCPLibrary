---
title: 上下限付き加減算の区間合成と逆像
documentation_of: ../../daily/data-structure/ClampedWalkIndex.hpp
---

区間 $[0,C]$ の整数状態に対し、加減算した直後に指定の上下限へ切り詰める操作列が与えられる。
各操作を更新しながら、指定した途中の区間だけを実行した結果や、
出力が指定範囲内になる入力の範囲を求める。

## API

- `ClampedWalkIndex(capacity,steps)`：最大状態 $C$ と初期操作列。`capacity()`、`size()` は容量と操作数。
- `Step::shift(delta,bounds)`、`Step{amount,direction,bounds}`：符号付き `int64_t` の増分、または `uint64_t` の増減量と `Direction::add` / `Direction::subtract`。上下限の既定値は $[0,C]$。`single(C,step)` は操作一つの写像。
- `set(i,step)`：時刻 $i$ の操作を更新する。
- `query(l,r)`、`all()`：半開区間または全操作を左から適用した `Transfer`。空区間は恒等写像。取得した Transfer は値なので、その後に点更新しても既取得の写像は変わらない。
- `Transfer::identity(C)` は容量 $C$ の恒等写像、`capacity()` で写像の容量を読む。
- `Transfer::apply(x)`、`image()`：状態 $x$ からの出力、または全ての入力で取り得る出力の閉区間。
- `Transfer::preimage({lo,hi})`：その出力閉区間に入る全ての入力の閉区間。妥当な出力区間と実際の出力範囲が交わらない場合は `nullopt`。逆順や容量超えの出力境界は std::out_of_range。
- `Transfer::then(after)`：この写像の後に、同じ全体容量を持つ `after` を適用する。容量が異なれば std::invalid_argument。

座標・容量は `uint64_t`。途中の状態も全体の容量内に収まり、容量自体は点更新で変更できない。
各操作の上下限は $0\le lo\le hi\le C$。加減算は数学上の整数で行ってから切り詰めた値と同じになり、符号なし整数の折り返しは起きない。
容量を超える入力状態、逆向き・範囲外の操作区間、不正な操作の上下限は std::out_of_range。
途中時点の最大値や、初めて上限に達した時刻は返さない。

[ABC196 E](https://atcoder.jp/contests/abc196/tasks/abc196_e) は、状態全体を平行移動して十分大きな容量に収めると、更新なしの全区間合成で解ける。
容量がある在庫・残量のシミュレーションでは、初期値ごとの最終値と、目標範囲に入る初期値を同じ写像から取得できる。

## 計算量

$N$ 操作で構築・領域 $O(N)$、操作変更・区間取得 $O(\log N)$。$N\le1$ の操作と空区間の取得は定数時間。
全区間の取得、写像の合成・適用・逆像の取得は $O(1)$。
最小出力 $A$、最大出力 $B$、立ち上がり位置 $p$ から
$f(x)=A+\min(B-A,\max(0,x-p))$ と表せるため、累積増分の大きな符号付き整数は不要。
