---
title: 円環で札を数えて配置・除去する
documentation_of: ../../daily/algorithm/CircularCardRankProcesses.hpp
---

名前空間は `eez::daily::arrangement`。添字・座席・順列値は記載のない限り0始まり。

<a id="ranked-circular-reveal-deck"></a>

## 増加する数え上げで順番に開く初期の札列を構成する

円環の札を先頭から回し、第 $i$ 回に $i$ 番目の札を除く。取り出し順が $1,2,\ldots,N$ となる初期配置を求める。

- **API:** `ranked_circular_reveal_deck(n,rule=RevealRule::count_top)`。値1..Nのデッキ。第i回にi枚回してから次の札を開く規則も指定できる。後者はRevealRule::rotate_then_reveal。
- **根拠:** 空き席の順位をFenwick木で引く。第i回に使う席は生存順で先頭から数えて一意で、その席へのiの記入・除去の後、次席が先頭になる。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [GCJ2008 Mousetrap](https://github.com/google/coding-competitions-archive/tree/main/codejam/2008/round_1b/mousetrap)。

<a id="two-cursors-simultaneous-ring-selection"></a>

## 逆向きの二つのカーソルによる同時選択順を求める

円環上の生存席から順向きの第K席と逆向きの第M席を同時に除く。同一なら一席だけ除く。各手で選んだ席を求める。

- **API:** `two_cursor_ring_selection(n,k,m)`。順向き・逆向きの席の対を選択順に返す。初手は0とN−1から数え、以降は各自が選んだ席の先から数える。歩数は正の64ビット整数。
- **根拠:** 各カーソルを最初の席までの生存数で表し、同一の生存順位表上で両方の席を確定してから除く。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [UVa133](https://onlinejudge.org/external/1/133.pdf)。

<a id="ring-replacement-survivor-position"></a>

## 脱落位置を次の選択者で埋める円環で開始点を求める

第K番のラベルを除き、続く第K番の生存ラベルをその空席に移す。移動先の次から数え直すとき、指定ラベルが最後に残る開始席を求める。

- **API:** `start_for_ring_replacement_survivor(n,step,desired=0)`。開始席の番号。非空円環・正の歩数。
- **根拠:** 席0から始めた生存者が分かれば全開始席の生存者は回転で求まる。空席を一時的に順位表から除いて補充元を選び、ラベルを移す。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [UVa130](https://onlinejudge.org/external/1/130.pdf)。

<a id="split-hand-circular-last-player"></a>

## 二枚に分かれてから裏返る手札の巡回ゲームで勝者を求める

選択された閉じ札は二枚に分かれ、表の札は裏返り、裏の札は除かれる。毎回S番目を選ぶ円環で最後に残る参加者を求める。

- **API:** `split_hand_circle_winner(n,syllables)`。0始まりの勝者。分裂直後は新しい一枚目、それ以外は次の札から数える。
- **根拠:** 一人が占める二席をあらかじめ確保し、分裂までは後者を空席とする。札の各段階は一回しか通らない。
- **計算量:** $O(N\log N)$ 時間・$O(N)$ 空間。
- **出典:** [Kattis coconut](https://open.kattis.com/problems/coconut)。

## 使用例

~~~cpp
#include "daily/algorithm/CircularCardRankProcesses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::arrangement;
    assert(ranked_circular_reveal_deck(4)==std::vector<int>({1,4,2,3}));
    auto round=two_cursor_ring_selection(10,4,3).front();
    assert(round.first==3 && round.second==7);
    assert(start_for_ring_replacement_survivor(5,2)==2);
}
~~~
