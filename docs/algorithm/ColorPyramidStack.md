---
title: 隣り合う2色の上に許された色を積み三角形を完成させる
documentation_of: ../../daily/algorithm/ColorPyramidStack.hpp
---

下段の色列と許可された3色の三角タイルに対し、隣接する左右2個を土台として上に一個ずつ置き、頂点まで埋められるかを求める。

## API

`color_pyramid_stack(bottom,allowed)`。A〜Fの6色、底辺1〜6個。タイルXYZは左X・右Yの上がZ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColorPyramidStack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> tiles;
    tiles.emplace_back("BCC"); tiles.emplace_back("CDE"); tiles.emplace_back("CEA");
    auto x=color_pyramid_stack("BCD",tiles);
    assert(x && x->size()==3 && x->at(0)=="BCD" && x->at(1)=="CE" && x->at(2)=="A");
}
~~~
{% endraw %}

## 正当性

左右ペアごとの許可色表から直上の一段を漏れなく生成する。一段が一致すればその上に可能な形は過去の作り方によらないため、完成不能と確定した段だけを再利用する。

## 計算量・制約

底辺長 $N\le6$。失敗段のメモ化があっても全探索であり、保守的に時間 $O(N6^{2N})$、空間 $O(N6^N+N^2)$。
