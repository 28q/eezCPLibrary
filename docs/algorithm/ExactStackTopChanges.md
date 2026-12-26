---
title: 取り出しと戻しをちょうど K 回行った後の最大の先頭値を求める
documentation_of: ../../daily/algorithm/ExactStackTopChanges.hpp
---

一手でスタックの先頭を取り出すか、以前取り出してまだ戻していない一要素を先頭に戻す。ちょうど $K$ 手後に先頭に置ける最大値を求める。

## API

`eez::daily::exact_stack_top_changes(a, k)`

最大値。合法手が尽きるか先頭が空になるしかないときは `nullopt`。 初期列は先頭から順。値は負でもよい。$K$ は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(\min(N,K)+1)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ExactStackTopChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=exact_stack_top_changes({5,2,2,4,0,6},4); assert(v && *v==5);
}
~~~

## 成立する理由

最終手までに戻した要素を先頭に置くには、元の添字は $K-2$ 以下でなければならない。全手を取り出しに使えば添字 $K$ も候補である。前者のどの候補も $K\le N$ なら最初に $K-1$ 個取り出して最後に戻せる。$K>N$ なら全てを取り出してから戻す順を選び、余分な偶数手は取り出し・復元で消費する。奇数手余る場合も、二要素以上なら先に別要素を戻してから目標を戻せる（以後は偶数手）。一要素だけの場合は偶奇が強制される。

**関連問題：** [LC2202](https://leetcode.com/problems/maximize-the-topmost-element-after-k-moves/)
