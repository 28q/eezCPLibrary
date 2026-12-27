---
title: 各部品の自重を含んだ耐荷重を守って、積める部品数を最大化する
documentation_of: ../../daily/algorithm/StrengthLimitedTurtleStack.hpp
---

各部品の重さと、自分を含めて支えられる総重量が与えられる。任意の部分集合を自由な順序で一本の塔に積む。 全ての部品の耐荷重を満たす最大段数を返す。

## API

`strength_limited_turtle_stack(items)`。重さ・耐荷重は非負32ビット、件数1万以下。

~~~cpp
#include "daily/algorithm/StrengthLimitedTurtleStack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> v{ {30,60},{20,50},{5,5} }; assert(strength_limited_turtle_stack(v)==3);
}
~~~

## 正当性と計算量

上の部品の耐荷重の方が大きい隣接対は入れ替えてよい。入替後の下は元の下以上の耐荷重を持ち、上は総重量が軽くなる。そこで耐荷重順に次を最下段へ足す。段数ごとの最小総重量だけを保持すれば、同じ段数でそれ以上に重い塔には利点がない。

最大段数 $H$ として時間 $O(N\log N+N(H+1))$、空間 $O(N)$。
