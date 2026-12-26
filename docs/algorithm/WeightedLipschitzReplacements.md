---
title: 点置換の費用を最小にして隣接差を制限する
documentation_of: ../../daily/algorithm/WeightedLipschitzReplacements.hpp
---

各点の元の値と変更単価が与えられる。一点を任意の整数に置き換え、隣接差の絶対値を $B$ 以下にする最小費用を求める。

## API

`eez::daily::weighted_lipschitz_replacements(a,price,B)`

最小費用 `cost` と編集後の `values`。 値と価格は `vector<int>`、価格と $B$ は非負。変更量に比例する費用ではない。長さ・非負条件の違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedLipschitzReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=weighted_lipschitz_replacements({1,100,3},{5,2,4},1);
    assert(x.cost==2 && x.values==std::vector<int>({1,2,3}));
}
~~~

## 成立する理由

元の値を保つ位置 $i<j$ が共存できる条件は $|a_i-a_j|\le B(j-i)$。これは $(Bi+a_i,Bi-a_i)$ の両座標が非減少であることと同値。座標を辞書順に並べ、圧縮した第2座標のFenwick木で保持価格の最大鎖を復元する。$B=0$ の同一点は元の添字で並べる。保持点の間は次の保持値へ毎回高々 $B$ だけ近づけばよい。
