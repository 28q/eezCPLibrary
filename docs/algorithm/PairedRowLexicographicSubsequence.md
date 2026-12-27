---
title: 同じ添字で切り出した上下二列を連結して辞書順最小化する
documentation_of: ../../daily/algorithm/PairedRowLexicographicSubsequence.hpp
---

同じ長さの整数列 $A,B$ から共通の非空添字列 $I$ を選ぶ。$A[I]$ を並べた後に $B[I]$ を連結した列を辞書順で最小にする。

## API

`eez::daily::paired_row_lexicographic_subsequence(a,b)`

indices は選択添字、sequence は辞書順最小列。 入力は非空・同長。先頭一致の場合は短い列を小さいとする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PairedRowLexicographicSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=paired_row_lexicographic_subsequence({1,3,2},{4,0,5}); assert(q.sequence==std::vector<int>({1,2,4,5}));
}
~~~

## 成立する理由

最小の上段値 $m$ に対し、対応する下段の最小値が $m$ 以下ならその一組でよい。それ以外では最初の下段値 $b$ が確定する。下段に入るより小さい上段の接尾最小値はすべて取る方がよい。$b$ と等しい上段を取るかは、固定済み下段で最初の $b$ 以外が $b$ より大きいかで決まる。なければ短い方が勝つ。

**関連問題：** [ARC134D](https://atcoder.jp/contests/arc134/tasks/arc134_d)
