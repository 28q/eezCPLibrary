---
title: 八近傍障害物数が0の点からの再帰開示で全安全セルを開示する二値盤構成
documentation_of: ../../daily/algorithm/OneClickMineLayout.hpp
---

縦横の寸法と地雷数を指定し、8近傍に地雷がないマスの自動展開を使って、1クリックですべての安全マスを表示できる地雷配置を一つ構成する。

## API

`one_click_mine_layout(h,w,mines)`。クリックは左上に固定できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneClickMineLayout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=one_click_mine_layout(3,3,1); assert(b && (*b)[0][0]=='c'); assert(!one_click_mine_layout(3,3,2));
}
~~~
{% endraw %}

## 正当性

安全マスが1個か一列盤なら直接配置する。二行盤の複数の開示セルは幅2の帯になる。両辺3以上では、隣接するゼロマスの8近傍の合併は、7セル以下なら2×2か2×3の帯に限る（内部のゼロは9、直交する二辺への広がりは最低8）。よって2,3,5,7は不可。構成は先頭2行を同じ幅 a で開き、追加行を長さ2以上 a 以下で幅非増加にする。a≥3、追加行数1以上なら 2a+2 から Ha が全て可能で、a を増やした範囲は連続する。

## 計算量・制約

時間・空間ともに $O(HW)$。
