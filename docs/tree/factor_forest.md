---
title: 動的な森の因子 DP
documentation_of: ../../fast/tree/FactorForest.hpp
---

森の各頂点に単項因子、各辺に二項因子を付ける。
各頂点の状態を割り当てたときの因子の積を、ある連結成分の中で全割り当てにわたって集計する。
辺の接続・切断や因子の変更を累積でき、指定頂点の状態を固定した値もオンラインで求められる。
重み付き独立集合数や、min-plus での木上の状態割り当てが例となる。

[FactorCavity](https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html) は静的な一般次数の因子を扱い、
元のモデルから独立した一因子差し替えを計算する。
こちらは森上の単項・二項因子に限る代わりに、構造・因子とも累積変更できる。
[WidthDAG](https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html) が固定有向グラフ上の経路を集計するのに対し、
こちらが集計する対象は成分全体の状態割り当てである（枝上の因子も含む）。

## API

`#include "fast/tree/FactorForest.hpp"`、型は `eez::fast::FactorForest<D,Semiring>`。
`D > 0` はコンパイル時に決める全頂点共通の状態数。
`T = Semiring::value_type`、`Row = std::array<T,D>`、
`Matrix = std::array<Row,D>`。状態・頂点とも0始まり。

- `FactorForest(unary, ops)`: `std::vector<Row>` を渡す。初期状態は辺のない森。
  `unary[v][a]` が頂点 `v` の状態 `a` の重み。
- `link(u,v,w)`: 別成分なら辺を張り `true`。既に同じ成分なら
  サイクルを作るため `false`（自己辺・重複辺も含む）。
  `w[a][b]` が `u=a, v=b` のときの二項因子。対称でなくてよい。
- `cut(u,v)`: 両者の間に直接の辺があるときだけ取り除き `true`。
  辺がなければ（間接的に連結でも）`false`。
- `set_edge(u,v,w)`: 直接の辺があれば因子を置き換え `true`、なければ `false`。
  行が今渡した `u`、列が今渡した `v`。接続時と逆順で指定してもよい。
- `set_vertex(v,row)`: 単項因子を置き換える。
- `connected(u,v)`: 同一成分かどうか。
- `joint(u,v)`: 同一成分で `u=a, v=b` に固定した集計値を
  行 `a`、列 `b` に持つ `std::optional<Matrix>`。
  別成分なら `std::nullopt`。同一頂点なら非対角は `zero()`。
- `marginal(v)`: `v` の状態ごとの非正規化集計値を返す。
  `total(v)`: 同一成分の集計値を返す。別成分は含まない。

範囲外の頂点番号は `std::out_of_range`、頂点数が `INT_MAX/2` を超えると
`std::length_error`。失敗を `false` で返す更新は因子と辺を変えない。
照会も内部の補助木を並べ替えるため非 `const`。

半環は `zero(), one(), add(), mul()` を提供する。
加算・乗算とも可換・結合的で、単位元を持ち、乗算は加算へ分配し
`zero()` が乗算を吸収する。逆元・除算は使わない。
値型はデフォルト構築・コピー・代入でき、照会を含む操作中の演算や
値のコピー・移動・代入などが例外を投げないこと。
整数型で実装する場合は全中間演算が表現可能であること。

```cpp
#include "fast/tree/FactorForest.hpp"
#include <cassert>
#include <vector>

struct Counts {
    using value_type = int;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a, int b) const { return a+b; }
    int mul(int a, int b) const { return a*b; }
};
int main() {
    using F = eez::fast::FactorForest<2,Counts>;
    F f(std::vector<F::Row>(3,F::Row{1,1}),Counts{});
    // 0が非選択、1が選択。両端を選ぶ割り当てだけ禁止する。
    const F::Matrix edge{F::Row{1,1}, F::Row{1,0}};
    assert(f.link(0,1,edge) && f.link(1,2,edge));
    assert(f.total(0) == 5 && (*f.joint(0,2))[1][1] == 1);
    f.set_vertex(1,F::Row{1,4});
    assert(f.total(0) == 8);
    assert(f.cut(0,1) && !f.joint(0,2));
    assert(f.total(0) == 2 && f.total(2) == 6);
}
```

## 仕組みと計算量

リンクカット木の優先パスに、その両端点の状態を固定した集計値を行列で持つ。
パス同士を実辺で結合する際には、境界状態を足し上げながら辺の行列を掛ける。
パスに含まれない仮想子の寄与は親の状態ごとのベクトルになる。
各頂点の入射辺AVL木でこれを状態ごとに掛け合わせ、単項因子にも掛ける。
AVL木を使うため、寄与の取り外しで逆元や除算を必要としない。

仮想子の識別子は補助木の根ではなく、実辺で隣接する頂点。
これにより回転しても同じ寄与を更新できる。優先パスに載せ替えるときは
仮想側の寄与を単位元に戻し、更新前にパスを露出して古い仮想寄与を外す。
パスの向きが反転すると端点の行列を転置し、接続に使う辺も逆向きの行列を使う。
露出したパスの集計値には全ての枝が含まれるので `joint` が得られる。

初期化と保持領域は `O(nD²)`。辺の領域は切断後に再利用する。
パスの行列演算・入射辺検索・仮想寄与更新を含めた償却時間は
`O(D³ log n + D log² n)`。
照会も同様で、1操作ごとの最悪時間を保証するものではない。
`D` が大きいと行列のコストが急増する。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シードの中央値。
`D=2`、998244353 上の重み付き独立集合。頂点0を根とする鎖、星、
各頂点の初期親を自分より小さい番号から一様に選ぶ木を使った。
1組は単項または二項因子の更新と、ランダムな2頂点の順序付き `joint`。
ランダム木では約10%の組で切断・非連結確認・別の親への接続を行った。

| 入力 | 初期辺の接続込み | 更新＋照会 | 比較 |
| --- | ---: | ---: | --- |
| ランダム木2,000頂点、1,200組 | 0.00391 s | 0.00734 s | 毎回の根付き線形DP 0.0681 s、全件一致 |
| 鎖20万頂点、4万組 | 0.0280 s | 0.841 s | 大規模の線形DP照合は各シード26件のみ |
| 星20万頂点、4万組 | 0.168 s | 0.247 s | 同上 |
| ランダム木20万頂点、4万組 | 1.00 s | 0.811 s | 同上 |

大規模測定のピークRSSは入力と解を含め約38.4 MiB。
鎖専用の行列セグメント木を同じ4万組で別に比較すると、0.0701 s 対
本実装 0.964 s（全件一致）。固定の鎖には専用実装が速い。
このライブラリの利点は、一般の森で枝の付け替えも同じAPIで扱えることにある。
