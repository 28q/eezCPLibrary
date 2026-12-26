---
title: ある票団が加わることで初めて可決される連合の数を求める
documentation_of: ../../daily/algorithm/PivotalVotingCoalitions.hpp
---

各票団の票数と可決に必要な票数 $Q$ がある。票団 $i$ を含まない連合で、参加前は否決、$i$ 参加後は可決となるものを数える。 全票団について自身が決定票となる連合の個数を返す。

## API

`pivotal_voting_coalitions(weights,quota)`。票数・可決票数は非負32ビット。票団60以下で厳密64ビット計数。可決票数0なら全員0。票団は同票数でも区別する。

~~~cpp
#include "daily/algorithm/PivotalVotingCoalitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>w{2,1,1}; assert((pivotal_voting_coalitions(w,3)==std::vector<std::uint64_t>{3,1,1}));
}
~~~

## 正当性と計算量

全票団から選んで重み和 $s<Q$ にする個数 $F_s$ を計算する。要素 $i$ を除いた個数は $G_s=F_s-G_{s-w_i}$ で小さい和から復元できる。$Q-w_i\le s<Q$ の $G_s$ を集計する。重み0の票団は決定票にならず、その存在は他の票団に対する連合数を倍にする。

時間 $O(NQ+N)$、補助空間 $O(Q)$。
