---
title: 順序を保って本棚に詰める総段高を最小にする
documentation_of: ../../daily/algorithm/OrderedBookShelfHeight.hpp
---

順序が決まった本を連続区間ごとの棚に並べる。各棚は幅制限があり、その段高は載せた本の最大高さ。全段の高さの和を最小化する。

## API

`eez::daily::ordered_book_shelf_height(books, width)`

最小高さと各段の右端（0 始まり、右端を含まない）。一冊でも幅が合わなければ `nullopt`。 本は `(厚み,高さ)`。厚み・段幅は正、高さは非負。違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedBookShelfHeight.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_book_shelf_height({ {1,1},{2,3},{2,3},{1,1},{1,1},{1,1},{1,2} },4); assert(p && p->height==6);
}
~~~

## 成立する理由

最後の段の先頭を右から左へ列挙する。厚み和が幅を超えれば以降も不可能。その段の最大高さと、それ以前の全ての本を収める最適な高さの和を比較し、最良の区切りを逆にたどる。

**関連問題：** [LC1105](https://leetcode.com/problems/filling-bookcase-shelves/)
