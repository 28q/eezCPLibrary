---
title: 長さ k を先頭に持つブロックへの最小削除数と部分列数
documentation_of: ../../daily/algorithm/LengthCodedSubsequenceBlocks.hpp
---

整数列から要素を削り、正の値 $k$ の直後にデータがちょうど $k$ 個続くブロックを連結する。最少削除でできる列と、成立する非空部分列の個数を求める。

## API

`eez::daily::length_coded_best(a); length_coded_count(a,mod)`

最少削除の保持添字と、別APIによる有効な添字部分列の総数。 負数と零はデータには使えるがブロックの先頭にはできない。最少削除では空列も可、数え上げでは空列を除外。法は正。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最長復元は $O(N)$。数え上げは $O(N(B+1))$ 時間・$O(B+1)$ 空間（$B$ は後続個数内に収まる最大の見出し値）。

## 使用例

~~~cpp
#include "daily/algorithm/LengthCodedSubsequenceBlocks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=length_coded_best({2,9,8,1,7}); assert(a.size()==5 && length_coded_count({1,4,5},12)==2);
}
~~~

## 成立する理由

見出しを残すとき最適化では直後の必要個数をすぐ採れば、その後の候補を減らさない。数え上げでは逆順に、先に無条件であと何点取ってから完全なブロック列を作るかを状態にする。

**関連問題：** [CF1881E](https://codeforces.com/contest/1881/problem/E)
