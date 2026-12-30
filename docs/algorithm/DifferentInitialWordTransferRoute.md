---
title: 連続辺の先頭文字が異なるラベル付きグラフの最小総ラベル長
documentation_of: ../../daily/algorithm/DifferentInitialWordTransferRoute.hpp
---

## 問題

二言語間を結ぶ単語が与えられる。連続二語の頭文字を異ならせて出発言語から目的言語に移るとき、使った単語の総文字数の最小値を求める。

## API

`DifferentInitialWordTransferRoute::minimum(n,words,s,t)`。`Word{u,v,text}` は二言語間で使える空でない小文字 ASCII 語。単語の再利用は可だが同じ先頭文字を続けてはいけない。

## 計算量

入力文字総数を $L$ として時間 $O(L+(N+M)\log(N+M))$、空間 $O(N+M)$（入力を除く）。

## なぜ正しいか

各駅で安い順に取り出した到着のうち、最後の頭文字が異なる最初の二種類だけで十分。ある出発語は一種類の頭文字しか拒まないので、それを利用できる最安到着はこの二種類のどちらかである。初回到着で使えなかった語だけを二番目の到着で展開する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DifferentInitialWordTransferRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using D=DifferentInitialWordTransferRoute;
    std::vector<D::Word> w{{0,1,"red"},{1,2,"rose"},{1,2,"blue"}};
    assert(D::minimum(3,w,0,2)==7);
}
~~~
{% endraw %}
