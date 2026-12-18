---
title: 二部安定マッチング
documentation_of: ../../daily/graph/StableMatching.hpp
---

左右の各参加者の希望順位に対し、マッチしていない二人が互いに現在の相手より好むことがない組合せを求める。

左右の番号はそれぞれ 0 始まり。各順位列は上位から順に並べる。同順位・重複は不可。
両者が相手を列挙した組だけがマッチでき、列挙した相手は未マッチより好ましいものとする。

## API

`stable_matching(left,right)` に左右それぞれの希望順位列を渡す。
`left_match[u]`、`right_match[v]` は相手の番号。相手なしは `-1`。
安定マッチングが複数あるとき、左側の各参加者にとって選べる最善の相手を持つものを返す。

## 計算量

両側の総人数 $N$、希望順位列の総要素数 $P$ として、時間 $O(N+P\log(2+N))$、領域 $O(N+P)$。
右側の順位の逆引きに二分探索を使う。

```cpp
#include "daily/graph/StableMatching.hpp"
int main() {
    std::vector<std::vector<int>> left = { {0,1}, {0} }, right = { {1,0}, {0} };
    auto r=eez::daily::stable_matching(left,right);
    return !(r.left_match==std::vector<int>{1,0});
}
```
