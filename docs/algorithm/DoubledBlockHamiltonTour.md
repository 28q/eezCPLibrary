---
title: 2倍拡大した空地を全マス一度ずつ巡る閉路を構成する
documentation_of: ../../daily/algorithm/DoubledBlockHamiltonTour.hpp
---

各マスが一様な2×2区画に対応する空地・建物の盤に対し、展開後の左上から空きセルをすべて一度ずつ巡って戻る直交移動列を求める。

## API

`doubled_block_hamilton_tour(open)`。1は2×2の空地区画、0は建物。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DoubledBlockHamiltonTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits blocks;
    blocks.emplace_back("11");
    blocks.emplace_back("01");
    auto p = doubled_block_hamilton_tour(blocks);
    assert(p && p->size() == 12);
    int row = 0, col = 0;
    bool visited[4][4] = {};
    for (char step : *p) {
        assert(row >= 0 && row < 4 && col >= 0 && col < 4);
        assert(blocks[row / 2][col / 2] == '1' && !visited[row][col]);
        visited[row][col] = true;
        row += (step == 'S') - (step == 'N');
        col += (step == 'E') - (step == 'W');
    }
    assert(row == 0 && col == 0);
}
~~~
{% endraw %}

## 正当性

空地区画が連結であることは必要。各空地区画に4マスの時計回り閉路を作り、元盤の全域木の各辺に沿って、接する二つの閉路の対向する辺を入れ替える。各操作は二閉路を一閉路にするので全域木を処理した後は全セル一巡となる。

## 計算量・制約

時間・空間ともに $O(HW)$。展開後のセル数が int に収まる盤を扱う。
