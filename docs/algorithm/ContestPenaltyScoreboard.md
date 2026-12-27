---
title: 提出記録から初正解までの誤答時間を含む大会順位表を作る
documentation_of: ../../daily/algorithm/ContestPenaltyScoreboard.hpp
---

記録は時刻順。各問題の最初の正解に限り、提出時刻とそれ以前の誤答回数に応じた時間を加える。その他の判定は得点に影響しない。 参加者を正解数降順、総時間昇順、番号昇順で返す。

## API

`contest_penalty_scoreboard(log,penalty=20)`。記録は `ContestSubmission{team,problem,time,verdict}`。Cは正解、Iは誤答、残りは無採点。時刻の逆行は例外、64ビット集計が範囲外なら例外。

~~~cpp
#include "daily/algorithm/ContestPenaltyScoreboard.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ContestSubmission>a{ {1,1,10,'I'},{2,1,12,'R'},{1,1,20,'C'} }; auto v=contest_penalty_scoreboard(a); assert(v[0].penalty==40 && v[1].solved==0);
}
~~~

## 正当性と計算量

各参加者・問題ごとに未正解時の誤答数を保持し、初正解時に一度だけ加算する。未正解問題は最終的に時間を一切加えない。無採点の提出しかない参加者も表に載せ、結果の三つのキーで整列する。

記録数 $S$、チーム数 $T$ に対し時間 $O(S\log(S+2)+T\log(T+2))$、空間 $O(S+T)$。
