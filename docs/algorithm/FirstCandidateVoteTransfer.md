---
title: 辞退票が残った最左候補に集まる選挙を候補別に解く
documentation_of: ../../daily/algorithm/FirstCandidateVoteTransfer.hpp
---

候補を除外するとその票は未定票になり、全未定票は残った最小番号の候補に入る。同票時も最小番号が勝つとして、候補ごとに勝利に必要な最少除外人数を求める。

## API

`eez::daily::first_candidate_vote_transfer(votes,undecided)`

各候補の必要除外人数を元順に返す。本人は除外できない。 得票と未定票は非負 int。空の候補列にも対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力を除く追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/FirstCandidateVoteTransfer.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((first_candidate_vote_transfer({3,0,4},1)==std::vector<int>{0,1,2}));
}
~~~

## 成立する理由

初期勝者の答えは 0。他の候補は自分より前を全員除かなければ未定票を得られず、強いライバルを消しても票は前の候補に集まる。前を消した時点で票数が足りなければ、残った最多得票者をさらに一人除けばよい。

**関連問題：** [CF1978D](https://codeforces.com/contest/1978/problem/D)
