---
title: 空行・空列を消して元座標との対応を返す
documentation_of: ../../daily/algorithm/NonemptyLineProjection.hpp
---

指定の空白文字しか持たない行・列を盤面からすべて取り除く。残ったセルの順序を保った圧縮盤と、元の行・列へ戻す写像を求める。

## API

`nonempty_line_projection(board,empty='.')`。空白文字は任意の1バイトを指定可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonemptyLineProjection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> b; b.emplace_back("..#"); b.emplace_back("..."); b.emplace_back("A..");
    auto v=nonempty_line_projection(b); assert((v.cols==std::vector<int>{0,2}) && v.board[0]==".#");
}
~~~
{% endraw %}

## 正当性

空行・空列の削除は非空セルを一つも消さない。よって削除の途中で新しく非空行・非空列が空になることはなく、最初に非空セルがある行列だけを一度抽出すればよい。

## 計算量・制約

時間 $O(HW+H+W)$、出力外の空間 $O(H+W)$。
