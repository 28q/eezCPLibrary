---
title: 全ファイルへの相対パス入力が最も短い開始ディレクトリを選ぶ
documentation_of: ../../daily/algorithm/DirectoryBaseTypingCost.hpp
---

## 問題

親へ戻る入力長と各名前長が与えられたディレクトリ木で、全ファイルへの相対参照を一度ずつ書く最少総文字数。

## API

`directory_base_typing_cost(parent, name_length, up=3)`。葉はファイル、内部頂点はディレクトリ、根単独は空ディレクトリとする。`{cost, directory}` は同点なら最小頂点番号を選ぶ。中間の合計が `uint64_t` を超えれば例外。各経路に開始ディレクトリ名は含めない。

## 計算量

$N$ 頂点に対し時間・空間とも $O(N)$。

## なぜ正しいか

親から子への経路に、子がファイルなら名前長だけ、ディレクトリならスラッシュ一文字を足す。根をディレクトリの子へ移すと、その部分木内の全ファイルからこの辺の費用が消え、外の全ファイルには上り一回の費用が増える。各部分木のファイル数と内部の総費用を帰りがけで求め、行きがけで全候補を調べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DirectoryBaseTypingCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto best=directory_base_typing_cost({-1,0,1,1,0},{0,5,2,3,1});
    assert(best.cost==9 && best.directory==1);
}
~~~
{% endraw %}
