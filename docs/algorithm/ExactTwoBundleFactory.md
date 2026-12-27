---
title: 単品と二つの固定サイズのセットで目標個数をちょうど作る購入費を最小化する
documentation_of: ../../daily/algorithm/ExactTwoBundleFactory.hpp
---

単品の単価と二種類のセットの個数・価格が与えられ、どの種類も無制限に利用できる。目標個数を超えて購入することは禁止する。 最少費用と各セット・単品の使用個数を返す。

## API

`exact_two_bundle_factory(n,single,a,price_a,b,price_b)`。目標個数・サイズ・各価格は $10^9$ 以下、セットサイズは正。目標・価格0にも対応。

~~~cpp
#include "daily/algorithm/ExactTwoBundleFactory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=exact_two_bundle_factory(11,5,4,9,3,8); assert(z.cost==26 && z.bundles_a==2 && z.bundles_b==1);
}
~~~

## 正当性と計算量

単位費の安いセットを $A$（サイズ $a$）、もう一種を $B$（サイズ $b$）とする。$B$ を $a/\gcd(a,b)$ 組使った分は同じ個数の $A$ 群で置き換えられるため、その未満に絞れる。$A$ の個数を全列挙した方が速ければそちらを使う。一方の個数を固定すれば他方のセットは単品より安い間だけ最大個数買えばよい。

時間 $O(1+\min(\lfloor N/a\rfloor,\lfloor N/b\rfloor,a/\gcd(a,b)))$、空間 $O(1)$。特に $O(\sqrt N+1)$。
