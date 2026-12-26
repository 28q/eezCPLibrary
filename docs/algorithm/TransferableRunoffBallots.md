---
title: 順位票を移譲し最下位を同時除外する選挙を集計する
documentation_of: ../../daily/algorithm/TransferableRunoffBallots.hpp
---

全候補の厳密な順位を書いた複数の票がある。各票を残存候補のうち最上位に数え、過半数なら当選、全員同数なら全員同着、そうでなければ最下位を全員同時に除外して繰り返す。 最終当選候補の添字と各回で除外した候補を求める。

## API

`transferable_runoff(candidates,ballots)` は `winners` と `eliminated`。入力各票は全候補の順列。0 票なら全候補が同着、候補数 0 なら当選なし。

~~~cpp
#include "daily/algorithm/TransferableRunoffBallots.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> votes{ {0,1,2},{1,2,0},{0,2,1},{2,1,0} };
    auto p=transferable_runoff(3,votes); assert((p.winners==std::vector<std::size_t>{0}));
}
~~~

## 正当性と計算量

各票の現在の投票先を候補別バケットに保持する。最下位の集合全体を先に除外し、その後でバケットを移すため、同時脱落の票を誤って相互に移さない。各順位カーソルは同じ候補を二度読まない。

票数 $B$、候補数 $N$ に対し時間 $O(BN+B+N^2)$、入力を除き出力込み空間 $O(B+N)$。
