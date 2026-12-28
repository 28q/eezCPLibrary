---
title: 元の零セルを含む行と列だけを同時に零で埋める
documentation_of: ../../daily/algorithm/ZeroLineSnapshot.hpp
---

整数行列の初期状態で零を含んでいた行・列の和集合を零で埋める。塗り替えで新たに生じた零は次の消去を引き起こさない。

## API

`zero_line_snapshot(matrix)`。追加配列を作らない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ZeroLineSnapshot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(3,9)); a[0][1]=0; zero_line_snapshot(a); assert(a[1][0]==9 && a[1][1]==0);
}
~~~
{% endraw %}

## 正当性

先頭行と先頭列が元から消去対象かを別に保存する。内部の零で先頭行・先頭列に印を置き、内部を消した後で保存した二つの値に従い先頭を処理する。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(1)$。
