---
title: 二部安定マッチング
documentation_of: ../../daily/graph/StableMatching.hpp
---

左右の各参加者の希望順位に対して、安定マッチングを求める。
互いに受け入れ可能で、現在は互いに組んでいない二人が、ともに現在の相手（または未マッチ）より相手を好むことがない組合せを返す。

左右の番号はそれぞれ 0 始まり。各順位列は上位から順に並べる。同順位・重複は不可。
両者が相手を列挙した組だけがマッチ可能。片側だけの希望はマッチ候補にしません。
空の希望列や空の側も許します。範囲外の相手や同じ希望列の重複は `std::invalid_argument`。相互でない希望も入力値として検査します。各側の人数が `INT_MAX` を超えると `std::length_error`。

## API

`stable_matching(left,right)` に左右それぞれの希望順位列を渡す。
`left_match[u]`、`right_match[v]` は相手の番号。相手なしは `-1`。
安定マッチングが複数あるとき、左側の各参加者にとって安定解の中で最善の相手を持つものを返します。
重み和の最適化や、安定性を課さない最大マッチングとは異なります。

## 計算量

両側の総人数 $N$、希望順位列の総要素数 $P$ として、時間 $O(N+P\log N)$、領域 $O(N+P)$。総人数が $1$ 以下では空でない有効な希望順位列がなく、処理は定数時間。
右側の順位の逆引きに二分探索を使う。

```cpp
#include "daily/graph/StableMatching.hpp"
int main() {
    std::vector<std::vector<int>> left = { {0,1}, {0} }, right = { {1,0}, {0} };
    auto r=eez::daily::stable_matching(left,right);
    return !(r.left_match==std::vector<int>{1,0});
}
```
