---
title: 静的区間の重み付き転倒和
documentation_of: ../../fast/data-structure/InversionTable.hpp
---

固定列の区間を任意の順序で受け取り、キーの**狭義**の転倒に重みを掛けて合計する。クエリの事前登録は不要。キーと重みは変更できない。重みの積の左右は固定で、行列のように積が非可換の環も扱う。

## API

- `eez::fast::InversionTable<F>(key, left, right, block=512, cell_budget=32'000'000, less={})`：各配列は同じ長さの `std::vector`。 `less` はキーの狭義弱順序で、既定は `std::less<>`。両方向とも偽になるキー同士は同順位で、転倒として数えない。呼び出し後に入力を保持する必要はない。
- `query(l,r)`：半開区間 $[l,r)$ の $i<j$ かつ `less(key[j], key[i])` の組について `left[i] * right[j]` の和。空または長さ 1 は 0。
- `cross(a,b,c,d)`：$0\le a\le b\le c\le d\le n$ に対し $i\in[a,b),j\in[c,d)$ の転倒和。同じ積順。空区間なら 0。接していてもよいが、逆順・重複は不可。
- 負座標、区間条件違反は `std::out_of_range`。配列長の不一致や非正のブロック幅は `std::invalid_argument`。 $n>\texttt{INT_MAX}/2$ またはセル予算超過は `std::length_error`。
- `F` は 0 で構築・コピーでき、正確な加算・減算・乗算を備える環。加法は可換、積は非可換でもよい。比較・除算は不要。機械整数を使う場合は途中の表や包除も含めて収まる型を選ぶ。

ブロック幅を $B$、個数を $m=\lceil n/B\rceil$ とする。前処理 $O(n\log(n+1)+(n+1)(m+1))$、各クエリ $O(1+\min(B,n))$、領域 $O((n+1)(m+1))$。予算が制限するのは `F` の表セルちょうど $(n+1)(m+1)$ 個（空でも 1 個）。ブロック幅 512、10 万要素で表だけで 19,700,197 セル、64 ビットなら約 150 MiB。ソート、重み、配列ヘッダ、環要素が所有する領域などは別。

```cpp
#include "fast/data-structure/InversionTable.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> key{3, 3, 1, 2};
    std::vector<long long> left{2, 5, 0, 0}, right{0, 0, 7, 11};
    eez::fast::InversionTable<long long> index(key, left, right, 2);
    assert(index.query(0, 4) == 126);
    assert(index.cross(1, 2, 2, 4) == 90);
}
```

## 原理

ブロック境界を片端に持つ全区間の転倒和を表にする。同一ブロックの境界から伸ばす初期値はキー順位上の Fenwick 木で求める。新しい丸ごとのブロックと他の点の交差分は、全点と追加ブロックを同じキー順に掃引して 1 点ずつ計算し、累積する。毎回ソートし直さず $O(n)$ で表の 1 行を埋める。

両端が別ブロックなら、区間を左端の端数 $L$、中央 $M$、右端の端数 $R$ に分ける。表から `inv(LM)+inv(MR)-inv(M)` を求め、漏れた $L$ と $R$ の交差だけキー順に掃引する。同一ブロックの場合は逆に外側の前後片に対して包除し、両者の交差を足し戻す。 `cross` も 4 区間の包除。いずれも部分和を掛ける際は左位置の `left` を先、右位置の `right` を後に置き、係数を交換しない。

## 検証・計測

Library Checker の Static Range Inversions Query 13 件をローカルで照合（重みを両方 1 にした通常の転倒数のみ）。一般の重み、非可換積、別区間の交差は独立な全組列挙などで確認。オンライン提出ではない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、符号付き 64 ビット重み、3 シード中央値。ランダムな広い区間の $n=q=10^5$ では B=512 の前処理 0.311 s＋オンライン集計 0.476 s、ピーク約 162 MiB。B=1024 は 0.113 s＋0.990 s、約 87 MiB。メモリ値には比較用入力・検証も含む。同じ全クエリを受け取れる重み付きオフライン Mo＋Fenwick は約 0.82 s。幅 100 以下の区間・64 種類のキーなら B=512 合計 0.657 s 対 Mo 0.049 s。12 要素・10 クエリを 1,000 セットでは索引約 1.88 ms 対直接列挙約 0.55 ms。短い区間中心やオフライン可能なら別法も選択肢。
