---
title: 各要素の初期割当以上の選好を保つ再割当での最良候補
documentation_of: ../../daily/algorithm/BestNoWorseGiftRedistribution.hpp
---

## 問題

各人が一品を持ち、全品の厳密な好み順を持つ。全員が元の品以上に好む品を一つずつ得る配り直しの中で、各人にとって可能な最高の品を求める。

## API

`best_no_worse_gift_redistribution(preference)`。人 $i$ の当初品は $i$。各行は $0,\dots,N-1$ の順列で先頭が一番好み。

## 計算量

時間・空間 $O(N^2)$。

## なぜ正しいか

各人から元以上に好む品の所有者に弧を張る。人 $i$ が品 $j$ を受け取れるなら、配り直しの置換において弧 $i\to j$ はサイクルにある。逆に同じ強連結成分内の弧なら閉じた受渡しを作れ、それ以外の人は当初品を保てる。各行で最もよいこのような品を選べばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BestNoWorseGiftRedistribution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=best_no_worse_gift_redistribution({{1,0},{0,1}});
    assert((z==std::vector<int>{1,0}));
}
~~~
{% endraw %}
