---
title: 必須値を挿入した列の総変動を最小化する
documentation_of: ../../daily/algorithm/RequiredInsertVariation.hpp
---

整数列 $A$ の順序を保ち、指定された追加値を全て好きな位置・順に挿入する。完成列の隣接絶対差の総和の最小値を求める。

## API

`eez::daily::required_insert_variation(a,extra)`

最少総変動。追加値が整数区間全体なら端点二つを渡すだけでよい。 両列の空入力に対応する。追加値が重複していてもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RequiredInsertVariation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(required_insert_variation({4,7,5},{1,3,9})==12);
}
~~~

## 成立する理由

元の最小値・最大値の間は、隣接値をつなぐ道がすでに訪れている。外側の新しい極値へは端から片道で行くか、既存の極値から往復するかの最小費用だけを払う。下側と上側が両方端から延びるなら、それぞれに適した両端を使える。

**関連問題：** [CF1671D](https://codeforces.com/contest/1671/problem/D)
