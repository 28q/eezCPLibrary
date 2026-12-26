---
title: 所属が変わるたびに各組の最高評価のうち最も低い値を求める
documentation_of: ../../daily/algorithm/MovableGroupMaxima.hpp
---

各人が評価値と所属する組を持つ。指定された人を別の組に移す。 空の組を除き、各組の最高評価の最小値を動的に求める。

## API

`MovableGroupMaxima(groups,members)` は各人の組・符号付き32ビット評価の対（組は0始まり）から構築。`move(person,to)` は所属を更新して `floor()` を返す。全体が空なら `nullopt`。

~~~cpp
#include "daily/algorithm/MovableGroupMaxima.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::int32_t>> a{ {0,7},{0,3},{1,5} }; MovableGroupMaxima g(2,a); assert(g.floor()==5 && g.move(0,1)==3);
}
~~~

## 正当性と計算量

各組で評価を多重集合に保つ。全組から最高評価だけを別の多重集合に一つずつ登録する。移籍元と移籍先の古い寄与を一つずつ取り消し、移籍後に組が非空なら新しい寄与を戻すので、先頭が求める値。

組数 $G$・人数 $N$ として初期化 $O(G+N\log(N+2))$、移籍 $O(\log(N+2))$、照会 $O(1)$、空間 $O(G+N)$。
