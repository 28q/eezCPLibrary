---
title: 禁止されたセットを避けて異なる棚から一品ずつ選ぶ
documentation_of: ../../daily/algorithm/ForbiddenMenuPairs.hpp
---

二つの棚に価格つきの品がある。各棚から一品ずつ選ぶが、一部の添字の組は同時に選べない。 合計価格が最大の許可ペアと価格を求める。

## API

`best_allowed_menu_pair(left,right,blocked)`。禁止リストは 0 始まりの `pair<size_t,size_t>`（重複可、不正添字は `out_of_range`）。値は32ビット、答えは `{left,right,total}`。同点なら任意の一組、許可組がなければ `nullopt`。

~~~cpp
#include "daily/algorithm/ForbiddenMenuPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{9,6}, b{8,4};
    std::vector<std::pair<std::size_t,std::size_t>> bad{ {0,0} };
    const auto p=best_allowed_menu_pair(a,b,bad);
    assert(p && p->left==1 && p->right==0 && p->total==14);
}
~~~

## 正当性と計算量

右の棚を価格降順に一度並べる。左の品ごとに、禁止されていない右の品が初めて現れたら、その左に対する最良の組が確定する。失敗した試行はそれぞれ異なる禁止ペアなので、両棚の全組を試す必要はない。

棚のサイズ $N,M$、禁止数 $F$ に対して時間 $O((N+M+F)\log(N+M+F))$、追加空間 $O(M+F)$。
