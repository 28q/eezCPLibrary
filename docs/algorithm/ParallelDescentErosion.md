---
title: 残存左隣より小さい要素を一斉削除する安定化回数と各削除時刻
documentation_of: ../../daily/algorithm/ParallelDescentErosion.hpp
---

各操作の直前に、残存左隣より小さい全要素を同時に削除する。各要素が削除される操作番号または最後まで残るかを求める。 安定までのラウンド数と元添字別の消滅時刻。

## API

`eez::daily::parallel_descent_erosion(p)`

death[i]=0 は生存。時刻 t の列は death[i]==0 または death[i]>t の位置を順に読む。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelDescentErosion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{5,1,2,3};
    auto a=parallel_descent_erosion(p);
    assert(a.rounds==3 && (a.death==std::vector<std::size_t>{0,1,2,3}));
}
~~~

## 成立する理由

左側で自分以下の値は自分を直接消せない。そのような候補を単調スタックから取り除くと、自分より大きい最も近い候補、またはスタックの空が残る。前者では取り除いた候補が最後に消えた次のラウンドに自分が消え、後者では常に生き残る。各位置は一度だけスタックに入って出る。
