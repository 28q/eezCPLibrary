---
title: 回転ダイヤルを回して指定文字列を打つ
documentation_of: ../../daily/algorithm/DialSpellingRoute.hpp
---

## 問題

文字のある円盤を左右どちらにも単位回転でき、先頭位置を押すと1文字出力する。指定文字列を出力する最少回転・押下手数を求める。

## API

`dial_spelling_route(ring,word)` は最少手数、出せない文字があれば `nullopt`を返す。

初期位置は ring の先頭。文字はバイト単位、重複可。押下した文字は消えない。

## 計算量

N は円盤長、M は出力長。 時間 $O(NM+N+M)$、領域 $O(N)$。

## なぜ正しいか

各文字の前に円周上の両向き距離を前後走査で緩和し、その文字を持つ位置からだけ押下して次へ進む。各向きの走査を繰り返して境界をまたぐ最短経路も含める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DialSpellingRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=dial_spelling_route("godding","gd"); assert(v && *v==4);
}
~~~
{% endraw %}
