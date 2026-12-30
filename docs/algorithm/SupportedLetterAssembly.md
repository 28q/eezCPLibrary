---
title: 直下のラベルからの半順序制約付きラベル配置順
documentation_of: ../../daily/algorithm/SupportedLetterAssembly.hpp
---

大文字で表された長方形の壁に対し、同じ文字の部分を同時に置き、各マスの直下を床か既設ブロックで支える組立順を求める。

## API

`supported_letter_assembly(wall)`。同じ文字は一体として動く。入力が同色連結かは要求しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SupportedLetterAssembly.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(supported_letter_assembly({"AA","BA"})=="BA"); assert(!supported_letter_assembly({"AB","BA"}));
}
~~~
{% endraw %}

## 正当性

異色の上下隣接に対し、下の文字から上の文字への先行制約が必要で十分。同色内部の接触は同時配置されるので制約でない。入次数0の最小文字から選ぶトポロジカルソートで解を構成する。

## 計算量・制約

固定英大文字で時間 $O(HW)$、追加空間 $O(1)$。
