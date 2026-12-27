---
title: 一部の入札者を一時的に除いた競売で、落札者と実際の落札額を求める
documentation_of: ../../daily/algorithm/AbsentBidderAuction.hpp
---

金額が厳密に増加する入札履歴を前処理する。各質問では指定した入札者を除き、同一者が連続する入札はその最初だけを採用する。 各質問で最後に採用される入札者とその金額を返す。参加者がいなければ解なし。

## API

`AbsentBidderAuction(bids)` は(入札者ID,金額)列。各 `query(absent)` は独立で、不参加を恒久削除しない。重複除外IDも可。

~~~cpp
#include "daily/algorithm/AbsentBidderAuction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint64_t>> b{ {1,10},{2,20},{1,30} }; AbsentBidderAuction a(b); std::vector<std::uint32_t> gone{2}; assert(a.query(gone)->second==10);
}
~~~

## 正当性と計算量

勝者は残った各人の最終入札額が最も高い人。他の全員の最終額を上回った最初の自分の入札から末尾まで、残るのはその人だけである。その閾値を上回る最小入札を勝者の履歴で二分探索する。

入札数 $N$ に対し前処理 $O(N\log N)$、空間 $O(N)$。除外リスト長 $K$ の質問は $O((K+1)\log(K+2)+\log(N+1))$。
