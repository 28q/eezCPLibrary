---
title: 一票だけを好きな位置に挿せる開票で、途中優勢の発表列の種類数を求める
documentation_of: ../../daily/algorithm/MovableBallotLeadTraces.hpp
---

A票・B票が固定順に並び、もう一枚だけ自由な位置に挿入できる。開票ごとにA優勢、B優勢、同点のどれかを発表する。 挿入位置をすべて変えたときの相異なる発表列の数を返す。

## API

`movable_ballot_lead_traces(fixed,movable)`。票の文字はAかB。固定票が空なら発表列は一種類。

~~~cpp
#include "daily/algorithm/MovableBallotLeadTraces.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(movable_ballot_lead_traces("ABB",'A')==3);
}
~~~

## 正当性と計算量

自由票を左から右へ一票ずつ越えて動かす。隣り合う二票を交換すると、一票目の直後以外はすべて同じ。そこだけの優勢が変われば新しい列で、この位置の発表は以後二度と変わらないため過去の列に戻らない。固定接頭辞の得票差からその一箇所の変化だけを数える。

時間 $O(N)$、空間 $O(1)$。
