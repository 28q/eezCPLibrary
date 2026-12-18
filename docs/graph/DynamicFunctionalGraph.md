---
title: 行き先を更新できる関数グラフ (DynamicFunctionalGraph)
documentation_of: ../../daily/graph/DynamicFunctionalGraph.hpp
---

各頂点の行き先を一つずつ持つ有向グラフが与えられる。一頂点の行き先を変更しながら、指定頂点から $K$ 回移動した先や、最初に入る閉路を求める。

## 問題例

各部屋に一つの転送先があり、その設定が変わる。指定された部屋から転送を繰り返し、非常に大きい回数の後の部屋やループに入るまでの回数を答える。

## API

- `DynamicFunctionalGraph(next)`: 頂点 `v` の行き先を `next[v]` に設定して構築する。自己ループを許す。
- `set_next(u,v)`: 頂点 `u` の行き先だけを `v` に置き換える。`next(u)` で現在の行き先を取得。
- `jump(v,k)`: `k` 回移動した頂点。`k` は `uint64_t`、0 回なら `v`。
- `orbit(v)`: 閉路に初めて入る頂点 `entry`、そこまでの移動回数 `tail_length`、閉路長 `cycle_length`。クエリは内部の補助木を変更する。

## 計算量

構築 $O(N\log(N+2))$、更新・クエリ $O(\log(N+2))$、領域 $O(N)$。
$N$ は頂点数。link-cut tree による計算量は償却です。`next(u)` だけなら定数時間。 C++20、AVX2 不要です。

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
