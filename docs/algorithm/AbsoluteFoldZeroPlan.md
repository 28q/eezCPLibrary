---
title: 絶対差を取る全体操作で整数列をすべて零にする
documentation_of: ../../daily/algorithm/AbsoluteFoldZeroPlan.hpp
---

非負整数列に対し一手で整数 $x$ を選び、全要素を同時に $|a_i-x|$ へ置き換える。列を全零にできるかと、そのための中心列を求める。

## API

`eez::daily::absolute_fold_zero_plan(a)`

実現する中心の列。不能なら `nullopt`。最短手数は保証しない。 中心も非負整数。空列または既に全零なら零手。入力の負値は拒否する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(1+\log(V+1)))$ 時間、作業列 $O(N)$。$V$ は初期最大値。

## 使用例

~~~cpp
#include "daily/algorithm/AbsoluteFoldZeroPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=absolute_fold_zero_plan({2,6,10}); assert(p && !p->empty());
}
~~~

## 成立する理由

一手で全点の偶奇は同時に変化するので偶奇の混在は解消できない。揃っていれば最大と最小の中点は整数であり、折り畳み後の最大値は差の半分以下。単一値になればその値を中心にして零になる。

**関連問題：** [CF1991C](https://codeforces.com/contest/1991/problem/C)
