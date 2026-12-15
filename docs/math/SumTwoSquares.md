---
title: 二平方和の個数と全列挙
documentation_of: //daily/math/SumTwoSquares.hpp
---

符号なし64ビット整数 n に対して、`x*x+y*y=n` を満たす非負整数の組を数え、または列挙します。
個数だけを求める場合は、組も素数の二平方表現も作りません。

## API

- `eez::daily::SumTwoSquares(n)`：n を因数分解し、個数計算と列挙に使う索引を作ります。
- `count(order)`：指定順での相異なる組の個数。
- `enumerate(order)`：指定順での組を、重複のない辞書順の `vector<pair<uint64_t,uint64_t>>` として返します。
- `TwoSquareOrder::canonical`（既定）は `0<=x<=y` の組のみ、
  `TwoSquareOrder::ordered` は `0<=x,0<=y` の組を両向きで数えます。
  n=0 の唯一の組は `(0,0)`、表現不可能なら個数0・空列です。

```cpp
#include "daily/math/SumTwoSquares.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const SumTwoSquares n(25);
    const auto a = n.enumerate();
    assert(n.count() == 2 && n.count(TwoSquareOrder::ordered) == 4);
    assert(a[0].first == 0 && a[0].second == 5);
    assert(a[1].first == 3 && a[1].second == 4);
}
```

## アルゴリズムと計算量

3 mod 4 の素数が奇数回現れる場合は表現できません。
1 mod 4 の素数 p は、法 p の −1 の平方根と Cornacchia 法から、ノルム p のガウス整数 π に分けます。
p の指数が e のとき、π とその共役の指数の合計が e となる全ての割り振りを列挙します。
他の素因数の寄与を掛けた後で初めて座標を絶対値・順序で正規化します。

割り振り数を C とし、A を n が平方数の場合の1、D を n が平方数の2倍の場合の1とすると、
n>0 の順序付き個数は C+A、標準形の個数は (C+A+D)/2 です。
順序や符号を変えても同じになる軸上・対角線上の表現を補正しています。

前処理時間には `Factor64.hpp` による素因数分解が含まれます。構築後の個数計算は固定64ビット整数平方根
（最大32反復）のみです。列挙は `ModularSquareRoots.hpp` と Cornacchia 法で各素数を処理する時間、
および O(C log(C+1)) 時間・O(C) 作業メモリを使います。
乗算の中間値には GCC / Clang の符号付き128ビット整数拡張を使います。

検証：[Represent A Number As Two Square Sum](https://judge.yosupo.jp/problem/two_square_sum)。
