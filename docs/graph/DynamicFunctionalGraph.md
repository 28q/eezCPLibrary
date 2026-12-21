---
title: 行き先を更新できる関数グラフ (DynamicFunctionalGraph)
documentation_of: ../../daily/graph/DynamicFunctionalGraph.hpp
---

各頂点の行き先を一つずつ持つ有向グラフが与えられる。一頂点の行き先を変更しながら、指定頂点から $K$ 回移動した先や、最初に入る閉路を求める。

## 問題例

各部屋に一つの転送先があり、その設定が変わる。指定された部屋から転送を繰り返し、非常に大きい回数の後の部屋やループに入るまでの回数を答える。

## API

- `DynamicFunctionalGraph(next)`: 頂点 `v` の行き先を `next[v]` に設定して構築する。自己ループ・空のグラフも可。`size()` は頂点数。頂点は $0$ 始まりで、範囲外の行き先や照会頂点は `std::out_of_range`、頂点数が `INT_MAX` を超えると `std::length_error`。
- `set_next(u,v)`: 頂点 `u` の行き先だけを `v` に置き換える。`next(u)` で現在の行き先を取得。同じ行き先への設定は補助木を変更しない。
- `jump(v,k)`: `k` 回移動した頂点。`k` は `uint64_t`、0 回なら `v`。
- `orbit(v)`: 閉路に初めて入る頂点 `entry`、そこまでの移動回数 `tail_length`、閉路長 `cycle_length`。`jump` と `orbit` は論理的な辺集合を変えないが、補助木を変更するため `const` では呼べない。

## 計算量

頂点数 $N$ として、全構築は $O(N\log N)$、行き先の変更と `jump`・`orbit` は償却 $O(\log N)$、領域 $O(N)$。空グラフの構築・領域は定数。`next(u)`、`size()`、同じ行き先への設定は定数時間。`jump(v,0)` も補助木の操作を行う。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

各成分の閉路から一辺を外し、残りを根付き link-cut tree で持つ。行き先の変更で閉路が壊れたときは、外していた辺を木へ戻す。

```cpp
#include "daily/graph/DynamicFunctionalGraph.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> next{1,2,1};
        DynamicFunctionalGraph g(next);
        assert(g.orbit(0).tail_length == 1 && g.orbit(0).cycle_length == 2);
        g.set_next(2,0);
        assert(g.orbit(0).cycle_length == 3 && g.jump(0,4) == 1);
}
```
