---
title: 同じセルを使い直さない4近傍歩行で読める辞書語を列挙する
documentation_of: ../../daily/algorithm/BoardDictionaryWords.hpp
---

小文字盤と辞書を与える。上下左右に進み、同一語の中で各セルを高々一度通ってつづれる辞書語をすべて列挙する。

## API

`board_dictionary_words(g,dict)`。H,W≤12、語長1..10、英小文字。辞書語をコピーして返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoardDictionaryWords.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((board_dictionary_words({"ab","cd"},{"ac","aa","ba","ac"})==std::vector<std::string>{"ac","ba"}));
}
~~~
{% endraw %}

## 正当性

辞書を trie にし、各始点から未訪問の隣接セルだけに進む。trieにない接頭辞はどの辞書語にも延長できない。同じセルを使わない限り、語の訪問経路は漏れなく探索される。

## 計算量・制約

辞書総文字数 $D$、最長語長 $L$、セル数 $S$ として時間 $O(D+S3^L)$、出力を除く領域 $O(D+S)$。
