---
title: 低ランク分解と独立な列
documentation_of: ../../daily/linear-algebra/LowRankFactorization.hpp
---

体上の行列 $A$ に対して、独立な列を選び、各列をその線形結合で表す分解 $A=UV$ を求める。

## API

- `low_rank_factorization(a,columns,zero,one,inv)`：選んだ元の列番号 `columns` と、2つの行列 `left`・`right` を返す。
- $U$ は元の列をそのまま並べた行列。$V$ の第 $j$ 列は $A$ の第 $j$ 列を表す係数。階数は選んだ列の数。
- 引数 `columns` は列数。$0$ 行の場合も指定する。体の完全な演算を使う。

## 計算量

$N$ 行 $M$ 列、階数 $r$ として、時間 $O(NM(r+1)+N+M)$、入力を除く領域は $O((N+M)(r+1))$。

~~~cpp
#include "daily/linear-algebra/LowRankFactorization.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    std::vector<std::vector<F>> a(2);
    a[0]={1,2};a[1]={3,6};
    const auto f=eez::daily::low_rank_factorization(a,2,F{0},F{1},[](F v){return v.inv();});
    assert(f.columns.size()==1 && f.columns[0]==0 && f.right[0][1]==F(2));
}
~~~
