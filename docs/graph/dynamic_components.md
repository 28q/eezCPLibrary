---
title: 完全動的連結性・連結成分の一括更新と集約
documentation_of: ../../fast/graph/DynamicComponents.hpp
---

無向多重グラフで辺の追加・削除と連結性をオンラインで扱う。
さらに、頂点に値を持たせて現在の連結成分を集約し、
成分内の全頂点をまとめて更新できる。辺は重みを持たず、
保持する全域森は最小全域森ではない。

グラフが常に森なら、階層探索のない [TourForest](https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html) が軽い。
入力全体が既知で、一括作用が不要なら
[OfflineLifetimes](https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html) とロールバック Union-Find
を組み合わせる単純なオフライン解も使える。こちらは辺の将来の追加・削除を知らなくてよい。

## API

`#include "fast/graph/DynamicComponents.hpp"`、
`eez::fast::DynamicComponents<Algebra>`。
`TourForest.hpp` に依存する。

- `DynamicComponents(values, ops)`: 初期値の `std::vector<value_type>` を渡す。
  最初は辺のないグラフ。頂点は0始まり、頂点数は固定。
- `insert(u,v)`: 辺を追加し、0から始まる新しいIDを返す。
  平行辺・自己ループも異なるIDを持ち、1本ずつ削除できる。
- `erase(id, int* replacement = nullptr)`: 現存辺なら削除して `true`。
  既に削除済みなら `false`。ポインタを渡した場合、削除により
  新たに全域森へ入った辺のID、なければ `-1` を格納する。
  置換辺は内部の全域森に対するもので、最小ID等は保証しない。
- `active(id)` / `tree_edge(id)`: 現存する / 現在の全域森に含まれるか。
  自己ループと削除済みの辺は木辺にならない。
- `connected(u,v)` / `components()` / `component_size(v)`:
  連結性 / 孤立点を含む連結成分数 / 頂点 `v` の成分サイズ。
- `get(v)` / `set(v,x)`: 頂点値の取得 / 上書き。
- `fold(v)` / `apply(v,f)`: 現時点の連結成分の集約 / 一括作用。
  後で成分が分割・連結されても、実行済みの作用は当時の頂点の値として残る。
  後から成分に入った頂点には過去の作用を適用しない。

範囲外の頂点番号・未発行の辺IDは `std::out_of_range`。
空グラフは構築可。頂点数の上限は `INT_MAX/4`、累計挿入数の上限は
`INT_MAX-1`。超過は `std::length_error`。
辺IDは削除後も再利用しない。照会の一部も補助木を組み替えるため非 `const`。

`Algebra` は [TourForest の作用規約](https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html#algebra) と同じ。
`identity()` と可換な `combine`、頂点数を受け取る `apply`、
古い作用を先に実行する `compose(newer,older)` を用意する。
空集合への作用は単位元を保つ。整数の中間値もオーバーフローさせないこと。
値やタグのコピー・移動・代入と演算は操作中に例外を投げないこと。
領域確保に失敗した場合の強い例外保証はない。

```cpp
#include "fast/graph/DynamicComponents.hpp"
#include <cassert>

struct Add {
    using value_type = long long;
    using action_type = long long;
    long long identity() const { return 0; }
    long long combine(long long a,long long b) const { return a+b; }
    long long apply(long long d,long long sum,int n) const { return sum+d*n; }
    long long compose(long long a,long long b) const { return a+b; }
};
int main() {
    eez::fast::DynamicComponents<Add> d({1,2,3,4},Add{});
    int e = d.insert(0,1);
    int parallel = d.insert(0,1);
    d.insert(1,2);
    d.apply(0,10);
    int replacement = -1;
    assert(d.erase(e,&replacement) && replacement == parallel);
    assert(d.fold(2) == 36);
    assert(d.erase(parallel) && !d.connected(0,1));
    assert(d.fold(0) == 11 && d.fold(2) == 25);
    d.insert(2,3);
    assert(d.get(3) == 4 && d.fold(3) == 29);
}
```

## 仕組みと計算量

Holm–de Lichtenberg–Thorup の階層法
[Poly-Logarithmic Deterministic Fully-Dynamic Algorithms, §3](https://u.cs.biu.ac.il/~rodittl/p723-holm.pdf)
に従う。辺はレベル0で追加され、レベル `i` 以上の木辺からなる森
`F_i` を、Euler ツアーと splay 木で持つ。
レベル `i` の非木辺の両端は `F_i` でつながり、
`F_i` の成分サイズは高々 `n/2^i`。

木辺を削除したら、そのレベルから0へ降りながら、
各レベルで分割後の小さい側に付くそのレベルの非木辺を調べる。
分割をまたぐ辺が見つかれば全域森の置換辺になる。
最初に同じ側に閉じた非木辺が見つかった時だけ、その側に含まれる
レベルがちょうど `i` の木辺を `i+1` へ上げる。
その後で内部非木辺を順に `i+1` へ上げられる。
小さい側は `n/2^(i+1)` 以下なので森のサイズ制約を守れ、
内部辺の端点は昇格した木辺を含む森で引き続き連結する。
候補がなかったり、最初から置換辺が見つかったりした場合は
木辺を昇格させる必要がない。各レベルを調べても置換がなければ
連結成分が二つに分かれる。

検索用の各レベルに頂点値は複製しない。レベル0の全域森に同期する
一つの TourForest で値と作用を管理する。
実際に保存されている頂点値は木辺をつなぎ替えても変わらず、
成分への作用を何度も適用することはない。

`n` 頂点、累計挿入数 `I` として、領域は `O(n log n+I)`。
探索用ノードはページ単位で遅延確保し、木辺トークンは再利用する。
辺IDの記録は削除しても残る。構築は保守的に `O(n log n)`。
辺の追加・削除は償却 `O(log² n)`。各辺が高々
`O(log n)` 回しか昇格せず、各昇格を対数償却時間で処理するため。
成分・頂点の操作と連結性は償却 `O(log n)`、
`components`、`active`、`tree_edge` は `O(1)`。

単一の splay は最悪 `O(n)` ノードを辿り、一度の削除で複数の
レベルを調べて多数の候補を処理するため、個々の更新の最悪時間は対数ではない。
単発削除は現存辺数を `m` とし、粗い上界では
`O(n(n+m) log n)`。挿入時のID配列再確保も単発では `O(I)`。
深い補助木の操作やレベル探索は反復で行い、グラフの深さに応じた
再帰スタックは使わない。

## 実測

Linux GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、各3シード中央値。
小・中規模では辺更新・点操作・成分アフィン作用・成分照会を混ぜ、
独立BFSに全照会が一致。時間は初期構築を除く。

| 入力 | 操作数 | この実装 | 比較 |
| --- | ---: | ---: | ---: |
| 2頂点 | 120,000 | 5.20 ms | 2頂点直接管理 0.984 ms |
| 1,500頂点・初期750辺、疎な成分 | 16,000 | 8.43 ms | BFS 7.04 ms |
| 1,500頂点・初期4,500辺、大きな成分 | 16,000 | 20.1 ms | BFS 967 ms |
| 10万頂点・動的な森のみ | 15万 | 1.34 s | TourForest 0.977 s |
| 10万頂点・一時的な閉路も追加 | 15万 | 1.28 s | この規模でのBFS比較なし |

大規模例は背骨となる鎖と付け替える葉を使い、成分加算・成分和・点値と
一時的な内部辺を混ぜた。閉路ありの例は構築約0.365 s、ピークRSS約46.5 MiB
（入力と操作列を含む）。独立した全体加算オフセットと点値で結果を確認。
別の階層ストレス（32,768頂点）では、区間を半分ずつ分離しながら
32,767回の置換と両側サイズを確認、中央値90.3 ms。
計測専用版で木辺32,752回・内部非木辺16,383回の昇格を確認した。

Library Checker の `dynamic_graph_vertex_add_component_sum` の公式生成19ケースを
ローカルの公式チェッカーで検証。これは点加算と成分和の特殊化で、
成分一括作用は別途BFSオラクルで確認した。オンライン提出は行っていない。

入力出力ハッシュと公式チェッカーを確認した19ケースのうち、
独立ローカル計測で重かった `link_and_cut_00` は、遅延昇格版で
CPU約3.25秒・ピークRSS約101,800 KiB（早期昇格の試作は約7.92秒・139,432 KiB）。
実行時間は環境に依存し、オンラインのAC記録ではない。
同じ問題に対する既存のオフライン検証ファイルも残している。
