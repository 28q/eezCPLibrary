---
title: 仮の一点置換後に区間内順位以上の値をもつ区間数を求める
documentation_of: ../../daily/algorithm/GoodSubarrayOverrideIndex.hpp
---

正整数列の各問い合わせで一点を仮に置換する。各位置の値がその区間での1始まり順位以上になる非空区間の数を返す。問い合わせごとに元の列へ戻る。

## API

`eez::daily::GoodSubarrayOverrideIndex(a); original(); with_point(i,x)`

無変更の個数と、独立な仮置換ごとの個数。 元値・置換値とも正。添字は0始まり。回答は `int64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 前処理 $O(N)$ 時間・空間、一回 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/GoodSubarrayOverrideIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    GoodSubarrayOverrideIndex p({1,1,1}); assert(p.original()==3 && p.with_point(1,2)==4);
}
~~~

## 成立する理由

$v_i=\max(0,i+1-a_i)$ とすると、右端 $r$ に対して許される最小の左端は $v_0,\ldots,v_r$ の最大。置換前の接頭最大と新しい一点を超える右側最初の値までは高さ一定。その先の接頭最大の総量は次の大きい要素を用いて各位置から前計算する。

**関連問題：** [CF1736C2](https://codeforces.com/contest/1736/problem/C2)
