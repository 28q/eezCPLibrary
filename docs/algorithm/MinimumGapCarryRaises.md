---
title: 一点加算を右へ必要なだけ伝播し区間和を答える
documentation_of: ../../daily/algorithm/MinimumGapCarryRaises.hpp
---

整数列 $A$ と隣接差の下限 $K_i$ があり、初期列は制約を満たす。点を増やすたび、右側を必要最小限だけ増やして制約を維持し、指定区間の総和を答える。

## API

`eez::daily::MinimumGapCarryRaises(a,gaps); increment(i,delta); sum(l,r); at(i)`

オンライン加算、半開区間和、各点の現在値。 下限は負でも可。長さ不一致・制約違反・負の増分は `invalid_argument`。累積下限およびそこからの差の絶対値は $B=\lfloor\mathrm{INT64\_MAX}/(4\max(1,N))\rfloor$ 以下。超過時は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 初期化 $O(N)$、各操作 $O(\log N)$、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumGapCarryRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    MinimumGapCarryRaises p({2,3,7},{1,2}); p.increment(0,3); assert(p.at(2)==8 && p.sum(0,3)==19);
}
~~~

## 成立する理由

下限の累積を引くと初期列は非減少となる。点の新しい値以上の最初の場所まで、変換後の値を一括代入するのが必要十分。最大値と総和を持つ木で境界探索と代入を実行する。

**関連問題：** [CF1136E](https://codeforces.com/contest/1136/problem/E)
