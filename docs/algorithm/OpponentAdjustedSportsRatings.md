---
title: 直接対戦分を除いた対戦相手の勝率でリーグの強度指標を求める
documentation_of: ../../daily/algorithm/OpponentAdjustedSportsRatings.hpp
---

チーム間の対戦有無と勝敗が与えられる。各チームについて自分の勝率、自分との試合を除く相手勝率の平均、相手のその平均値を計算する。 三指標と、重み $1:2:1$ の総合RPIをチーム順に返す。

## API

`opponent_adjusted_sports_ratings(table)`。セルは勝ち1・負け0・未対戦.の文字。一対一の試合のみで結果は対称対応、各チームは二試合以上、対角は未対戦。空リーグは空配列。

~~~cpp
#include "daily/algorithm/OpponentAdjustedSportsRatings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> t{".10","0.1","10."}; auto v=opponent_adjusted_sports_ratings(t); assert(v.size()==3 && v[0].overall==0.5L);
}
~~~

## 正当性と計算量

勝数と試合数を全チームで集計する。チーム $i$ の直接対戦相手 $j$ の調整勝率は $(W_j-[j\text{ が }i\text{ に勝利}])/(G_j-1)$。得た相手平均を全チームで一旦確定させてから、もう一度対戦表を走査して二段目の平均を取る。

チーム数 $N$ に対し時間 $O(N^2)$、入力以外の空間 $O(N)$。
