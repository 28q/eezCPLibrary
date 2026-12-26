---
title: 班ごとの最大値と最小値の差の合計が予算以下になる班分けを数える
documentation_of: ../../daily/algorithm/BudgetedSkillPartitions.hpp
---

番号付きの人がそれぞれ一つの技能値を持つ。全員を無名の空でない班へ分ける。各班の費用は最大技能値から最小技能値を引いたもの。 全班の費用合計が上限以下となる分け方の個数を指定法で求める。

## API

`budgeted_skill_partitions(values,budget,mod=1000000007)`。技能値は符号付き32ビット、予算は非負32ビット、法は正32ビット。空入力は一通り。

~~~cpp
#include "daily/algorithm/BudgetedSkillPartitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,5,3}; assert(budgeted_skill_partitions(a,2)==3);
}
~~~

## 正当性と計算量

技能値と元添字で昇順に処理する。班の最小値を見て最大値がまだなら「開いた班」と呼ぶ。隣接値差 $d$ を跨ぐたび、開いた班 $j$ 個に合計 $jd$ の費用が加わる。今の人を一人班にする・新規班を開く・既存班に足して開いたままにする・既存班に足して閉じるの四通りを数える。既存班の選び方は各 $j$ 通り。最後に開いた班が0の状態だけを足す。

時間 $O(N^2(B+1))$、空間 $O(N(B+1))$。
