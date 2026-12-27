---
title: 二候補への既知の票を無作為順に開き、全接頭辞で先行する確率を分数で返す
documentation_of: ../../daily/algorithm/StrictBallotLeadFraction.hpp
---

二候補の票数が与えられ、全投票用紙を一様ランダムな順に開票する。最初の候補が毎回の開票直後に厳密にリードする必要がある。 条件を満たす確率の既約分子・分母を返す。

## API

`strict_ballot_lead_fraction(a,b)`。非負32ビット票数。空列については判定すべき非空接頭辞がないため確率1。

~~~cpp
#include "daily/algorithm/StrictBallotLeadFraction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto [p,q]=strict_ballot_lead_fraction(7,3); assert(p==2 && q==5);
}
~~~

## 正当性と計算量

最終的に $a\le b$ なら非空列で成立しない。$a>b$ のとき先頭はA票で、以後の接頭辞は残り列でA票数がB票数以上という条件になる。反射原理で有効列数は $\binom{a+b-1}{b}-\binom{a+b-1}{b-1}$。全列数 $\binom{a+b}b$ で割れば $(a-b)/(a+b)$ となる。

既約化を含め時間 $O(\log(a+b))$、空間 $O(1)$。
