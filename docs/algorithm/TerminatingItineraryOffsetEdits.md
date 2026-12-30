---
title: 機能グラフの一オフセット変更で範囲外へ到達する選択数
documentation_of: ../../daily/algorithm/TerminatingItineraryOffsetEdits.hpp
---

## 問題

位置ごとの固定オフセットが与えられる。位置と新しいオフセットを一つ選び書き換えた後、先頭発の反復移動が範囲外で終了する選択数を求める。

## API

`TerminatingItineraryOffsetEdits::count(offset)` は `uint64_t` を返す。位置は $[0,N)$、0 から開始し、現在位置に `offset[i]` を加える。変更値は $[-N,N]$ の整数から選ぶ。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

全範囲外の移動先を一つの終端とし、その逆向き木で終わる頂点と各部分木サイズを求める。元の軌道を通らない位置の変更は結果を変えない。通る位置 $x$ の置換では、範囲外へ向かう値が常に $N+1$ 通り。内部への遷移は終端に至る頂点のうち、途中で再び $x$ を通らないものだけが成功し、該当する逆部分木を引けばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TerminatingItineraryOffsetEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{0};
    assert(TerminatingItineraryOffsetEdits::count(a)==2);
}
~~~
{% endraw %}
