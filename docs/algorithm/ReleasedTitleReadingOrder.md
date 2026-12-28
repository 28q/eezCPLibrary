---
title: 時刻付きで増える本を題名順に読み、各冊の読了時刻を求める
documentation_of: ../../daily/algorithm/ReleasedTitleReadingOrder.hpp
---

各冊の到着時刻・題名・長さに対して、手が空くと到着済みのうち題名が最小の本を選び、途中で中断しない。 入力順に各冊の読了時刻を返す。同じ題名の本は入力順を優先する。

## API

<code>released_title_reading_order(books)</code>。時刻と長さは非負32ビット。読了時刻ちょうどに届く本も次の候補に含める。

~~~cpp
#include "daily/algorithm/ReleasedTitleReadingOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ReleasedTitleBook>b{ {0,"Z",2},{0,"B",3},{3,"A",1} };assert((released_title_reading_order(b)==std::vector<std::uint64_t>{6,3,4}));
}
~~~

## 正当性と計算量

未到着の本は到着順に処理する。手が空いた時刻までに到着したすべてを題名順の集合に移し、その先頭を読めば指定の規則通り。集合が空なら次の到着を待つ。

時間 $O(N\log N)$、空間 $O(N)$。題名比較を除く。
