---
title: 各値が何個の固定幅窓に現れるかを求める
documentation_of: ../../daily/algorithm/ValueWindowPresenceCounts.hpp
---

整数列と窓幅 $K$ に対し、各値を一度以上含む長さ $K$ の連続区間の個数を求める。

## API

`eez::daily::value_window_presence_counts(a,k)`

値を昇順キーとする map を返す。同じ窓の同じ値は1回だけ数える。 $1\le K\le N$。値は任意の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(D)$ 空間（$D$ は相異なる値数）。

## 使用例

~~~cpp
#include "daily/algorithm/ValueWindowPresenceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(value_window_presence_counts({3,9,2,1,7},3).at(7)==1);
}
~~~

## 成立する理由

位置 i を含む窓の左端は一つの区間をなす。同じ値の出現を順に見ると左右端が非減少なので、その値で最後に数えた右端より後ろの左端だけ加える。

**関連問題：** [LC3471](https://leetcode.com/problems/find-the-largest-almost-missing-integer/)
