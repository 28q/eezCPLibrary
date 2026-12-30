---
title: 第 i 項に i を加える反復更新後の MEX
documentation_of: ../../daily/algorithm/RampedAdditionMexTimeline.hpp
---

第 $i$ 成分（1 始まり）に毎回 $i$ を足す全列一斉更新を $M$ 回行う。各更新直後に列に含まれない最小の非負整数を求める。

## API

`eez::daily::ramped_addition_mex_timeline(a, rounds)`

第 1 回から第 $M$ 回までの MEX の列。 元の要素は任意の int。負の回数は `invalid_argument`、回数が INT_MAX/2 を超えると `length_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(M+N\log(N+2))$。

## 使用例

~~~cpp
#include "daily/algorithm/RampedAdditionMexTimeline.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ramped_addition_mex_timeline({-1,-1,-6},3)==std::vector<int>({2,2,0}));
}
~~~

## 成立する理由

$N$ 要素の MEX は高々 $N$。第 $i$ 成分は毎回 $i$ 増えるので、$[0,N)$ に入る更新回は区間を成し、高々 $1+N/i$ 個。該当する回だけ値を登録する。各回の MEX を探す走査回数もその回の登録数に 1 を足したもの以下である。

**関連問題：** [ABC272E](https://atcoder.jp/contests/abc272/tasks/abc272_e)
