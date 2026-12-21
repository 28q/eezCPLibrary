---
title: カクタス上の単純路積和
documentation_of: ../../daily/graph/CactusPathFold.hpp
---

両向きに辺ラベルを持つ無向カクタス森と二頂点の照会に対し、各単純路で始点から終点へ順にラベルを掛け、その積を全単純路について足し合わせる。
グラフは各二重頂点連結成分が橋1本・単純な閉路・孤立点のいずれかとなる
無向カクタス森です。辺IDが異なれば別の辺とし、平行2辺の閉路も扱います。

## API

- `CactusPathFold<T, Add, Multiply>(n, edges, one, add, multiply)`：
  頂点は `[0,n)`、`Edge{u,v,uv,vu}` は両向きのラベルを持ちます。
  自己ループ、カクタスでないグラフ、範囲外の辺端点は例外です。
  `one` は積の単位元、`add` は可換、`multiply` は非可換でも構いません。
  加法と乗法は結合的で、乗法は加法の両側に分配するものとします。
  ラベルはコピー構築・コピー代入でき、関数は `const` 呼び出しできること。加法単位元の指定は不要で、単純路が存在しない場合は `nullopt` と区別する。
- `fold(u,v)`：単純路の積和。同じ頂点では空路1本の `one`、
  非連結なら `nullopt`。範囲外の頂点は例外です。

頂点数 $N$、辺数 $M$ とすると、前処理・領域は $O(N+M)$、照会は $O(\log^2(N+M))$。コピー・演算を定数時間とする。同じ頂点の照会と別成分の照会は定数時間。

$N+M≤1$ でも有効な照会は定数時間。
各閉路を根側の頂点から出る星に置き換え、通常は重軽分解で星の値を畳み込みます。
折り返すところで同じ閉路を通る左右の星辺は、閉路上の直接の2経路で置き換えます。
これにより、同じ閉路を通り直す組を数えずに済みます。

```cpp
#include <cassert>
#include "daily/graph/CactusPathFold.hpp"

int main() {
    const auto add = [](int x, int y) { return x + y; };
    const auto mul = [](int x, int y) { return x * y; };
    using Fold = eez::daily::CactusPathFold<int, decltype(add), decltype(mul)>;
    const Fold::Edge es[] = { {0,1,2,3}, {1,2,5,7}, {2,0,11,13} };
    const Fold fold(4, es, 1, add, mul);
    assert(fold.fold(1,2) == 5 + 3*13);
    assert(!fold.fold(0,3));
}
```

全辺の重みを1にすると経路数になります。
[ABC266 F](https://atcoder.jp/contests/abc266/tasks/abc266_f) の一意性判定はその特殊例です。
