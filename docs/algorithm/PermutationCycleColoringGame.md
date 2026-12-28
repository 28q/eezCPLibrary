---
title: 置換のサイクルを一色にする着色ゲーム
documentation_of: ../../daily/algorithm/PermutationCycleColoringGame.hpp
---

名前空間 `eez::daily::arrangement`、置換は0始まり。

~~~cpp
#include "daily/algorithm/PermutationCycleColoringGame.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(!permutation_cycle_coloring_game_first_wins({1,0},1));
    assert(permutation_cycle_coloring_game_first_wins({1,0,2},1));
}
~~~

<a id="permutation-cycle-coloring-game"></a>

## 同色交換で置換整列できる着色をめぐる二人ゲーム

置換Pと正整数Kが与えられる。2人が交互に未着色の1〜K要素を選び、その全てを赤または青の一色に塗る。最後に同色要素同士の任意交換で置換を整列できると先手勝ち、それ以外は後手勝ち。両者最善のときの勝者を求める。

`permutation_cycle_coloring_game_first_wins(p,k)`：先手勝利なら true。$1\le K\le20$。

整列可否は全置換サイクルが単色であることと同値。先手最初の操作は完全なサイクル群を一色にする必要がある。部分的に着色したサイクルを残すと、後手が残りの一点を逆色にして即座に不可能にできる。

その後、後手が異なるサイクルを1点ずつ塗ると、先手が同じ手番で全未完サイクルを補完する必要がある。必要数の最大は未着色サイクルの長さsに対するs−1の上位K個の和。これがK以下であることが安全条件。安全なら補完の度にサイクルが減るので安全条件は保たれる。全サイクルの長さがK以下なら、後手が完全なサイクルだけを塗った場合も先手は別の完全なサイクルを選べる。長さ2以下のサイクルだけなら常に安全であり、それ以外は残りのs−1総和がK以下であることと同値。

全サイクル長がK以下なら、先手は容量K内で非空の完全サイクル群を取り除き、長さ3以上のサイクルを全て消すか、残りのs−1総和をK以下にできれば勝てる。後者はサイズを費用、s−1を価値とするナップサックで判定する。長さK+2以上があれば後手勝ち。K≥2で長さK+1が残る場合、安全にするには他の非自明なサイクルを先手最初の操作で全て消さねばならない。以降後手が大サイクルを部分着色すれば先手は補完して勝てるので、双方は残る長さ1サイクルを1〜K個ずつ消し、どちらが大サイクルへ触るかの取り合いになる。従って先手の初手後に残る長さ1サイクル数がK+1の倍数なら勝ち。K=1で長さ2サイクルがある場合も同様に、長さ1サイクル数の初期偶奇で決まる。時間 $O(NK)$、空間 $O(N+K)$。[CF 2276 F](https://codeforces.com/problemset/problem/2276/F)。
