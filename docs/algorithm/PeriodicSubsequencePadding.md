---
title: 整数を挿入して固定幅の窓和が等しい列を作る
documentation_of: ../../daily/algorithm/PeriodicSubsequencePadding.hpp
---

元列を部分列として保ったまま整数を挿入する。長さ $K$ の窓の和がどこでも等しくなる列を一つ構成する。

## API

`eez::daily::periodic_subsequence_padding(a,k)`

周期 `period`、元要素の出力位置 `retained`、展開長 `length`。不能なら `nullopt`。 挿入値には元列の値だけを使う。最短長は保証しない。長さ $K$ 未満では元列をそのまま返す。負数・重複可。$K>0$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $N\ge K$ では $O(N\log K)$（$K=1$ では $O(N)$） 時間、$O(N+K)$ 空間。$N<K$ は $O(N)$ 時間・空間。出力長は最大 $NK$ だが展開不要。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicSubsequencePadding.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=periodic_subsequence_padding({3,1,1,3},2);
    assert(x && x->length==5 && x->retained==std::vector<std::int64_t>({0,1,3,4}));
}
~~~

## 成立する理由

一定窓和と $x_i=x_{i+K}$ は隣接する窓の差を取って同値。したがって $N\ge K$ なら相異なる元要素が $K$ 種以下であることが必要。種類を一回ずつ含む長さ $K$ の周期を繰り返し、元要素を順に貪欲に配置すれば十分。

**関連問題：** [CF1348B](https://codeforces.com/problemset/problem/1348/B)
