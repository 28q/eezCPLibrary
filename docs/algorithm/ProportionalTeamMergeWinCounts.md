---
title: サイズ比例の勝率の成分併合における各要素の期待勝数
documentation_of: ../../daily/algorithm/ProportionalTeamMergeWinCounts.hpp
---

## 問題

選手を各一人のチームに分ける。指定した二選手のチームが人数比例の確率で勝ち、その後必ず合併する。全試合後の各選手の期待勝利数を求める。

## API

`proportional_team_merge_win_counts(n,matches)`。対戦駅対に現在所属するチームは異なること。すべて合併し切らない日程でもよい。$0\le N<998244353$。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

各試合の勝ち分は所属選手全員に、チーム人数を合計人数で割った値だけ加算される。新しい合併節点から左右の旧チームへこの重みを付ける。最後に合併木を根から葉へたどると、各選手に該当する全試合の期待値を一度で足せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ProportionalTeamMergeWinCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=proportional_team_merge_win_counts(2,{{0,1}});
    assert(a[0]==499122177 && a[1]==a[0]);
}
~~~
{% endraw %}
