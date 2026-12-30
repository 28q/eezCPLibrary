---
title: 除外した要素の値を最左残存要素に加える操作で最大値にする最小除外数
documentation_of: ../../daily/algorithm/FirstCandidateVoteTransfer.hpp
---

非負整数列と初期加算値が与えられる。要素を除外するとその値が加算値に加わり、加算値の全量を最左残存要素に加える。同値最大なら添字最小を優先し、各添字が選ばれるための最小除外数を求める。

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
