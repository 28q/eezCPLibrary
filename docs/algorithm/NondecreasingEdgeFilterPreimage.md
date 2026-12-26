---
title: 前の値以上の項だけ残した出力から最短の入力を作る
documentation_of: ../../daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
---

先頭と、元列で直前の値以上だった各項だけを順に出力するフィルタがある。指定された出力になる最短の入力列を求める。

## API

`eez::daily::nondecreasing_edge_filter_preimage(output)`

最短の元列。入力出力とも空を許す。 比較は最後の出力ではなく、元列の直前項との比較。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NondecreasingEdgeFilterPreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nondecreasing_edge_filter_preimage({4,1,2})==std::vector<int>({4,1,1,2}));
}
~~~

## 成立する理由

隣り合う出力が減少していれば、その間には少なくとも一つ抑制された項がある。減少先の値を一回余分に挿入すると、その複製だけが抑制され次の同値項は出力される。これで各降下に必要な一項だけを挿入する。

**関連問題：** [CF1862B](https://codeforces.com/problemset/problem/1862/B)
