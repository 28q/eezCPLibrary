---
title: 有向単純閉路の全列挙
documentation_of: ../../daily/graph/DirectedSimpleCycles.hpp
---

有向グラフに対し、同じ頂点を二度通らない閉路を、巡回シフトによる重複を除いて列挙する。

閉路は最小頂点から始まる頂点列で渡す。始点の重複は含まない。自己ループは一要素の閉路、平行辺は一本とみなす。辺番号ごとの異なる選択は数えない。

## 問題例

依存グラフで循環参照をすべて列挙する。同じ循環を開始位置違いで重複表示せず、上限件数で停止する。

## API

`enumerate_directed_simple_cycles(graph, emit)` に有向隣接リストを渡す。`emit(span<const int>)` が偽を返すと停止し、関数も偽を返す。最後まで処理した場合は真。コールバックに渡る列の参照は呼出終了後に保持しない。

## 計算量

Johnson の列挙法。出力閉路数 $C$ のとき、コールバックの費用を除いて時間 $O(M\log(M+2)+(C+1)(N+M)\log(N+2))$、領域 $O(N+M)$。閉路数は指数的になり得る。強連結成分内で不要な再探索をブロックする。

```cpp
#include "daily/graph/DirectedSimpleCycles.hpp"
int main() {
    int n=0;
    bool done=eez::daily::enumerate_directed_simple_cycles({ {1},{0} },[&](auto c){
        if(c.size()==2) ++n;
        return false;
    });
    return !(!done && n==1);
}
```
