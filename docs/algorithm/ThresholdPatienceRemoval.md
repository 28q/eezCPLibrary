---
title: 上端最小選択で作る単調スタックのサイズ K 到達時刻
documentation_of: ../../daily/algorithm/ThresholdPatienceRemoval.hpp
---

値が互いに異なるカードが順に到着する。値以上の頂上のうち最小の山に置き、なければ新しい山を作る。山の枚数が $K$ に達したら山全体を除去する。 到着添字ごとに除去された手数を返す。

## API

`threshold_patience_removal(arrivals,k)`。返値は各札の1始まりの除去時刻、未除去は0。正の閾値と相異なる32ビット符号付き札を要求。

~~~cpp
#include "daily/algorithm/ThresholdPatienceRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{4,2,1,3}; assert((threshold_patience_removal(a,2)==std::vector<std::size_t>{2,2,0,0}));
}
~~~

## 正当性と計算量

頂上と各山の末尾札を順序付き集合で管理し、下限検索で規則通りの山を決定する。各札に真下の札へのリンクを保存し、山の消滅時だけ列挙する。除去される札は一度しか辿らない。

時間 $O(N\log N)$、空間 $O(N)$。
