---
title: 右辺を取り替える連立一次方程式と矛盾証明
documentation_of: ../../daily/linear-algebra/LinearConsistencyPlan.hpp
---

## 問題

体上の同じ係数行列 $$A$$ と複数の右辺 $$b$$ が与えられる。各 $$Ax=b$$ の一解、または矛盾を証明する線形結合を求める。

## API

`LinearConsistencyPlan<F>(cols,A), solve(b), rank(), left_kernel(), right_kernel()`

行列サイズは $$m\times n$$、ランク $$r$$。列数は明示し、行列は厳密な体上で扱う。
`solve` は `consistent` と、成立時の `particular` を返す。矛盾時の `contradiction` は $$y^\top A=0,\ y^\top b=1$$ を満たす。
左右の核基底を取り出せる。入力を何度も消去する必要はないが、左変換を保存するため通常の一回限りの消去より領域を使う。

## 計算量

構築 $$O((r+1)m(m+n)+n)$$、照会 $$O(m^2+n)$$、領域 $$O(m(m+n))$$。基底出力の領域は別。

## 使用例

~~~cpp
#include "daily/linear-algebra/LinearConsistencyPlan.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::LinearConsistencyPlan<F> p(1,{ {1},{1} });
    const auto r=p.solve(std::vector<F>{2,3});
    assert(!r.consistent && r.contradiction[0]+r.contradiction[1]==F(0));
}
~~~
