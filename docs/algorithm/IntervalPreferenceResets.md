---
title: 各要素の許容区間を満たす列の隣接変化数の最小化
documentation_of: ../../daily/algorithm/IntervalPreferenceResets.hpp
---

時刻ごとに許容される整数区間が与えられる。各時刻の設定値を一つ選び、隣接時刻で値を変更する回数を最小化する。

## API

`eez::daily::interval_preference_resets(bands)`

最少個数の定値区間。各区間の右端は開区間、位置は 0 始まり。 逆順の許容区間は `invalid_argument`。空列の答えは空。変更回数は非空なら区間数から 1 を引く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 出力込み時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalPreferenceResets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=interval_preference_resets({ {1,3},{2,6},{5,7} }); assert(s.size()==2 && s[0].end==2);
}
~~~

## 成立する理由

一つの設定で賄える必要十分条件は全区間に共通点があること。先頭区間を実現可能な限り右へ伸ばしても、それ以後に必要な区間が増えることはない。空交差になった点から同じ議論を繰り返す。

**関連問題：** [CF1704B](https://codeforces.com/problemset/problem/1704/B)
