---
title: 矩形パターンと完全に一致する全ての位置を求める
documentation_of: ../../daily/algorithm/ExactSubboardOccurrences.hpp
---

文字盤と長方形の文字パターンに対し、回転や反転をせずパターンが一致する全ての左上位置を求める。

## API

`exact_subboard_occurrences(text,pattern)`。正の高さ幅のパターンを指定する。文字はバイト単位。ハッシュや確率的な一致判定は使用しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactSubboardOccurrences.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(exact_subboard_occurrences({"aaa","aaa"},{"aa","aa"}).size()==2);
}
~~~
{% endraw %}

## 正当性

パターン各行を同一長の辞書として Aho–Corasick 法で各行の一致を行IDへ変換する。同じ列端で縦に行ID列がパターンの行ID列と等しければ矩形全体が一致する。縦照合は KMP 法で行う。

## 計算量・制約

本文・パターンの面積を $S,P$、文字集合サイズを $\sigma=256$、本文幅 $W$、出力数 $Z$ として時間 $O(S+\sigma P+Z)$、空間 $O(\sigma P+W+Z)$。
