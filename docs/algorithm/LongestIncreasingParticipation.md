---
title: 各添字が最長増加部分列に含まれるかを全件分類する
documentation_of: ../../daily/algorithm/LongestIncreasingParticipation.hpp
---

整数列について、各要素を最長狭義増加部分列の「どれにも使えない」「一部に使える」「必ず使う」に分類する。

## API

`eez::daily::longest_increasing_participation(a)`

最長長、各添字の状態（0,1,2）、終点としたときの増加列長を返す。 同じ値でも添字は区別する。必須点を一つ消すと最長長が 1 小さくなる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LongestIncreasingParticipation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=longest_increasing_participation({1,3,2,4}); assert((q.kind==std::vector<int>{2,1,1,2}));
}
~~~

## 成立する理由

各位置で終わる増加列長と、そこから始まる増加列長を左右から求める。二つの長さの和から 1 を引いて最長長なら使用可能。同じ到達長を持つ使用可能な点が一つなら、どの最長列でもその順位にその点を選ぶ。

**関連問題：** [ABC354F](https://atcoder.jp/contests/abc354/tasks/abc354_f)
