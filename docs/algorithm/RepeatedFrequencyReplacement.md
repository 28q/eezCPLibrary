---
title: 全要素を同じ値の現在の個数へ同時に置き換える反復列を照会する
documentation_of: ../../daily/algorithm/RepeatedFrequencyReplacement.hpp
---

整数列の各位置を、その位置と同じ値を持つ現在の位置数に同時置換する。この更新を何度でも行う。 前処理した履歴に対し、任意位置の指定回反復後の値を返す。

## API

`RepeatedFrequencyReplacement(a).at(i,t)`。時刻0は初期値。64ビット時刻、大きな時刻は安定状態を用いる。空列では照会できない。

~~~cpp
#include "daily/algorithm/RepeatedFrequencyReplacement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{9,9,-5,7}; RepeatedFrequencyReplacement f(a); assert(f.at(2,0)==-5 && f.at(2,1)==1 && f.at(2,1000)==4);
}
~~~

## 正当性と計算量

同じ値を持つ位置の群は決して分裂しない。各更新で同じサイズの群が一つに併合される。最初の分類後、第 $t$ ラウンドで新しく生じる群（初回を第1ラウンドと数える）のサイズは $2^t$ 以上：第2ラウンド以降の併合には直前に生まれた群を少なくとも一つ含み、それと等しいサイズの群が合流する。併合が止まればもう一度のラベル付けで安定。

前処理時間・空間 $O(N\log N)$、各照会 $O(1)$。
