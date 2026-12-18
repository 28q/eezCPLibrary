---
title: 有向単純閉路の全列挙
documentation_of: ../../daily/graph/DirectedSimpleCycles.hpp
---

有向グラフに対し、同じ頂点を二度通らない閉路を、巡回シフトによる重複を除いて列挙する。

閉路は最小番号の頂点から始まり、先頭を末尾に繰り返さない頂点列です。
自己ループは一要素の閉路、平行辺は一本とみなします。辺番号の選択は区別しません。
向きの異なる頂点列は、巡回シフトで一致しない限り別の閉路です。

## 問題例

依存グラフで循環参照をすべて列挙する。同じ循環を開始位置違いで重複表示せず、上限件数で停止する。

## API

`enumerate_directed_simple_cycles(graph, emit)` に $0$ 始まりの有向隣接リストを渡す。関数は値渡しで、渡した左辺値を変更しない。範囲外の端点は `std::out_of_range`、頂点数が `INT_MAX` を超えると `std::length_error`。
`emit(span<const int>)` が偽を返すと、その閉路が最後の候補であっても関数は偽を返します。
すべてのコールバックが続行を返せば真。閉路がなければ呼び出さず真を返す。閉路の最小頂点は非減少だが、同じ最小頂点を持つ閉路の順序は契約しない。列を後から使うにはコールバック内でコピーする。

## 計算量

Johnson の列挙法。頂点数 $N$、入力辺数 $M$、重複除去後の辺数 $D$、実際にコールバックへ渡した閉路数 $C$ とする。
コールバックの費用を除く時間は $O(1+N+M\log(M+2)+(C+1)(N+D)\log(N+2))$、領域 $O(1+N+M)$。列挙開始前の端点検査と整列は途中停止でも行う。閉路数は指数的になり得る。強連結成分内で不要な再探索をブロックする。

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
