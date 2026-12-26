---
title: 隣接和への縮約で回文の整数列を最少回数で作る
documentation_of: ../../daily/algorithm/AdjacentSumPalindromeMerges.hpp
---

正整数列の隣り合う二要素をその和に置き換えられる。回文列にする最少回数と、最後に一つにする各ブロックの位置を求める。

## API

`eez::daily::adjacent_sum_palindrome_merges(a)`

最少縮約回数と左から並べたブロックの右端。 0 や負の値は `invalid_argument`。空列なら 0 回・空分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentSumPalindromeMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_sum_palindrome_merges({1,4,5,1}); assert(p.merges==1);
}
~~~

## 成立する理由

外側で和が一致する最初の二ブロックを確定する。正数なので、不一致なら和が小さい側は少なくとももう一要素を含める必要がある。最初の一致を見送った解でも、その左右端からこの等和部分を同時に切り出せば残りも等しく、ブロック数は減らない。よって確定を繰り返すと最大個数の回文分割が得られる。

**関連問題：** [LC2422](https://leetcode.com/problems/merge-operations-to-turn-array-into-a-palindrome/)
