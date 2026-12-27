---
title: M・E・X の順に選んだ三つ組の MEX 分布を求める
documentation_of: ../../daily/algorithm/MarkedTripleMexDistribution.hpp
---

ラベル M,E,X と値 0,1,2 を持つ列から、この順にラベルが並ぶ三つの添字を選ぶ。三つの値に含まれない最小の非負整数ごとの個数と、その総和を求める。

## API

`eez::daily::marked_triple_mex_distribution(values,labels)`

MEX が 0,1,2,3 となる各個数と MEX 総和を int64_t で返す。収まらないときは overflow_error。 文字列と値列は同じ長さ。選ぶ三つは連続していなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/MarkedTripleMexDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=marked_triple_mex_distribution({0,1,2},"MEX"); assert(q.weighted==3 && q.by_mex[3]==1);
}
~~~

## 成立する理由

中央に選ぶ E を固定し、その左の M と右の X を値ごとに数える。両端の値の九通りを掛け合わせ、三値の MEX の箱に加える。各三つ組の中央は一意なので重複はない。

**関連問題：** [ABC308E](https://atcoder.jp/contests/abc308/tasks/abc308_e)
