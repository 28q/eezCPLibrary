---
title: 半サイズの紙を二枚ずつ貼って一枚を作る最小継ぎ目長を求める
documentation_of: ../../daily/algorithm/DyadicSheetAssemblySeams.hpp
---

各段で二枚貼ると一つ大きな紙となる。各サイズの在庫と一回貼る継ぎ目長が与えられる。 目標紙一枚の最小継ぎ目長と各段で使う既存紙の枚数を返す。達成不能なら解なし。

## API

`dyadic_sheet_assembly_seams(stock,seams)`。先頭が目標の半分、最大60段。各継ぎ目長は有限の非負数。

~~~cpp
#include "daily/algorithm/DyadicSheetAssemblySeams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,2};std::vector<long double>s{2,1};auto z=dyadic_sheet_assembly_seams(a,s);assert(z && z->first==3);
}
~~~

## 正当性と計算量

不足分を1枚作るには次段2枚が必須。既存紙を使わず小さい紙で作るのは、この継ぎ目に追加の非負の貼り付けを課すだけなので、各段の手持ちを先に使えばよい。

段数 $D$ で時間・空間 $O(D)$。長さはlong double、枚数は整数。
