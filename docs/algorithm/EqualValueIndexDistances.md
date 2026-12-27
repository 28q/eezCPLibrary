---
title: 同じ値を持つ全位置までの距離を各位置で合計する
documentation_of: ../../daily/algorithm/EqualValueIndexDistances.hpp
---

整数列に対して、各 $i$ と同じ値を持つ全添字 $j$ への距離 $|i-j|$ の和を求める。

## API

`eez::daily::equal_value_index_distances(a)`

入力順で各位置の距離和を int64_t で返す。 負のラベルや同値が一件しかない場合にも対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、出力以外に $O(D)$ 空間（$D$ は相異数）。

## 使用例

~~~cpp
#include "daily/algorithm/EqualValueIndexDistances.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto d=equal_value_index_distances({8,3,8,8}); assert(d[0]==5 && d[2]==3 && d[3]==4);
}
~~~

## 成立する理由

左の同値位置の個数を $c$、添字和を $s$ とすると左からの寄与は $ci-s$。右から逆向きに同じ集計を行い $s-ci$ を加える。

**関連問題：** [LC2121](https://leetcode.com/problems/intervals-between-identical-elements/)
