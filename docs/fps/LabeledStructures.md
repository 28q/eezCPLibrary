---
title: 連結グラフ・DAG・写像・葉の数別の木とラベル付き構造の数え上げ
documentation_of: ../../daily/fps/LabeledStructures.hpp
---

## 問題

ラベル付きの組合せ構造をサイズごとに数える。各部品の個数が分かるときに全体を組み立てたり、全体から連結な部品の個数を復元したりできる。
係数の階乗による変換は内部で行う。

## API

法 998244353、名前空間は `eez::daily::fps998`。個数はすべて通常の整数の個数を法で割った余り。指定上限 n を含む。

- `assemblies(block)` はラベル集合を順序なしの非空ブロックに分割して各ブロックに構造を置く方法の個数。block[i] は i 要素の固定ラベル集合上の構造の重みの和。block[0]=0。
- `components(all)` はその逆変換。all[0]=1。どちらも入力長と同じ長さの列を返す。
- `assembly_profile(block,n)` はちょうど n 要素の構造をブロック数 0〜n ごとに集計する。省略された重みは 0。
- `permutations_by_cycle_weight(w)` は各巡回の長さ i に重み w[i] を掛けた順列の重みの和を入力長だけ返す。w[0]=0。
- `connected_graphs(n,w=1)` は無向単純連結グラフを辺 1 本につき重み w で集計。`labeled_dags(n)` は自己ループも多重辺もない有向非巡回グラフの個数。どちらも頂点数 0〜n を返す。
- `functional_graphs(n,w)` は各頂点から 1 本ずつ辺を出す写像を頂点数 0〜n について数える。各有向サイクルの長さ i に w[i] を掛ける。自己ループは長さ 1。w[0]=0、不足分は 0。
- `degree_weighted_trees(n,w)` はちょうど n 頂点の無向ラベル木について各頂点の次数 d ごとに w[d] を掛けた総和。省略分は 0。n=1 では w[0]。
- `trees_by_leaves(n)` はちょうど n 頂点の木を次数 1 の頂点の個数 0〜n ごとに集計する。1 頂点の木の葉は 0 個。木の関数は n が正であること。

## 計算量

サイズ上限 N に対し、assembly_profile と functional_graphs は $O(N\\log^2 N)$ 時間で上限 $2^{20}-1$。追加領域は前者が $O(N)$、後者が $O(N\\log N)$。
その他は $O(N\\log N)$ 時間、$O(N)$ 追加領域。上限は $2^{22}-1$ を目安とし、各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/LabeledStructures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    assert(connected_graphs(4)==Series({0,1,1,4,38}));
    assert(labeled_dags(3)[3]==25);
    assert(trees_by_leaves(4)==Series({0,0,12,4,0}));
    Series block{0,1,1,1,1};
    assert(assembly_profile(block,4)==Series({0,1,7,6,1}));
}
~~~
