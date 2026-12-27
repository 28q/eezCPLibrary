---
title: 始点・終点を各一度しか使えない区間加算で高さを揃える
documentation_of: ../../daily/algorithm/UniqueEndpointRaiseCovers.hpp
---

連続区間に一を足す。各開始位置は高々一回、各終了位置も高々一回しか使わない。全要素を指定高にする相異なる区間集合の個数を求める。

## API

`eez::daily::unique_endpoint_raise_covers(a,height,mod)`

操作順を区別しない区間集合の個数を正の指定法で返す。 長さ一の区間も可。値・目標は任意の int。空列は空の区間集合一通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UniqueEndpointRaiseCovers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(unique_endpoint_raise_covers({0,0,0},1,100)==4);
}
~~~

## 成立する理由

必要被覆数が隣へ一増えれば新区間を開始する。一減ればそこを覆う区間のどれか一つを閉じる。同数なら何もしないか、一つを閉じて次の位置で一つ開始できる。左右端の被覆数にも開始・終了の上限一がかかる。

**関連問題：** [CF466D](https://codeforces.com/contest/466/problem/D)
