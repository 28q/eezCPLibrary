---
title: 代入と加算の命令列からの省略で最終値を最大化
documentation_of: ../../daily/algorithm/SkipSetAddStream.hpp
---

整数変数への定数代入・定数加算の列が与えられる。高々 $K$ 個を飛ばし、残りを記載順に実行した後の最終値を最大化する。

## API

`eez::daily::skip_set_add_stream(operations, k, initial = 0)`

到達可能な最終値の最大値。 `SetOrAddStep{assignment, value}` の `assignment=true` は代入、false は加算。予算が負なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SkipSetAddStream.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=skip_set_add_stream({ {false,8},{true,-4},{false,2} },1); assert(v==10);
}
~~~

## 成立する理由

最後に実行する代入を固定すれば、それ以降の代入は全て飛ばす必要がある。残予算を絶対値の大きい負加算の省略に使うのが最善。右から走査して省略中の負加算をヒープに置き、代入を飛ばして予算が減ったら、一番損の少ない負加算を復活させる。初期値を仮の代入と扱えば代入を全て飛ばす場合も含まれる。

**関連問題：** [ABC249F](https://atcoder.jp/contests/abc249/tasks/abc249_f)
