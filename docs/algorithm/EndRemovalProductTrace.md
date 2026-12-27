---
title: 左右端を消す直前の全体積を順に求める
documentation_of: ../../daily/algorithm/EndRemovalProductTrace.hpp
---

整数列の左右端のどちらを消すかが順に指定される。各削除の直前に残る列の積を正の法で求める。

## API

`eez::daily::end_removal_product_trace(a,sides,mod)`

指示と同順の剰余列を返す。 指示は L または R で要素数と同じ個数。値 0・負値・合成数の法も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndRemovalProductTrace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((end_removal_product_trace({2,0,3},"LLR",7)==std::vector<int>{0,0,3}));
}
~~~

## 成立する理由

二つのポインタで消える順番を求める。削除を逆にたどれば、残った積に次の一要素を掛けるだけでよく逆元は不要。

**関連問題：** [CF1932C](https://codeforces.com/contest/1932/problem/C)
