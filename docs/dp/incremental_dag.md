---
title: 辺重み更新付き DAG DP（値変更の伝播）
documentation_of: ../../fast/dp/IncrementalDAG.hpp
---

頂点番号がトポロジカル順になっている DAG で、辺・頂点入力を変更しながら
DP 値を照会する。辺や入力の更新は後でまとめて評価され、
実際に値が変わった頂点からだけ後続へ伝播する。
一般の関数で使えるが、変更が広く伝わる入力を高速に処理する保証はない。

## API

`#include "fast/dp/IncrementalDAG.hpp"`、
型は `eez::fast::IncrementalDAG<Policy>`。
辺は `0 <= u < v < n` の `u -> v`、同じ順序対に1本だけ。

- `IncrementalDAG(std::vector<Seed> seeds, Policy op)`: 頂点番号は0始まり。
  辺が空の初期 DP を各頂点で直ちに計算する。
- `set_seed(v,seed)`: 頂点入力を置換する。
  `set_edge(u,v,weight)`: 辺がなければ挿入、あれば重みを置換。
  一括挿入用の特別なAPIはなく、複数の編集は照会まで自動的にまとめられる。
- `erase_edge(u,v)`: 直接の辺を削除し、存在した場合だけ `true`。
  `clear_in(v)` / `clear_out(v)` / `clear_incident(v)` は入辺・出辺・両方を消す。
  これらは辺を実際に巡回し、定数時間の全消去ではない。
  `edge_count()` は現在の辺数。
- `dp(v)`: 現在の DP 値。
  `for_each_input(v,visit)`: 入辺を始点番号の昇順に走査し、
  `visit(u,weight,dp_u)` を呼ぶ。
- 集約ポリシーの場合、`input(v)` は現時点での全入辺の集約値
  （空なら単位元）。頂点入力や `finish` は含まない。

照会は必要な番号以下の未処理頂点を解決する。
`dp(v)` は `v` 以下、入力を読む操作は `v` 未満。
`v` の祖先だけを選別するのではなく、番号順の接頭辞なので
無関係な未処理頂点も計算し得る。
任意始点からの経路に絞る照会や、区間内の経路だけを問う機能はない。
逆向き・自己辺は `std::invalid_argument`、頂点範囲外は `std::out_of_range`、
頂点数または辺枠上限を超えると `std::length_error`。

### ポリシー

共通で `seed_type, weight_type, value_type` を定義する。
`value_type` の `==` は、両値が後続の計算で同じ意味になることを表す。
大小順・逆元・半環は不要。ポリシーと訪問関数は決定的かつ再入禁止。
演算や値の移動・代入等は例外を投げず、未処理の始点状態を使った一時集約も
含めて、全ての中間値でオーバーフローしないこと。

- **集約型**: `aggregate_type, identity(), lift(u,v,w,dp_u),
  combine(lhs,rhs), finish(v,seed,aggregate)`。
  `combine` は結合的で、`identity()` は両側単位元。
  始点番号順に結合するので可換である必要はない。
  空の入力は単位元であり、max-plus のようなポリシーで負の無限大を
  使うなら演算時に別扱いする。
- **列挙型**: `aggregate_type` を置かず、
  `finish_each(v,seed,scan)` の中で `scan(visitor)` を呼ぶ。
  `visitor(u,w,dp_u)` は始点番号の昇順に呼ばれる。
  `scan` や受け取った参照は呼び出しの外へ保存しない。

```cpp
#include "fast/dp/IncrementalDAG.hpp"
#include <algorithm>
#include <cassert>

// この例の重み・値は非負なので、この集合で max の単位元は0。
struct Fold {
    using seed_type = int;
    using weight_type = int;
    using value_type = int;
    using aggregate_type = int;
    int identity() const { return 0; }
    int lift(int, int, int w, int x) const { return w+x; }
    int combine(int a,int b) const { return std::max(a,b); }
    int finish(int,int seed,int input) const { return std::max(seed,input); }
};
struct Direct {
    using seed_type = int;
    using weight_type = int;
    using value_type = int;
    template<class Scan> int finish_each(int,int seed,Scan scan) const {
        scan([&](int,int w,int x){seed=std::max(seed,w+x);});
        return seed;
    }
};
int main() {
    eez::fast::IncrementalDAG<Fold> a({4,0,0},Fold{});
    eez::fast::IncrementalDAG<Direct> b({4,0,0},Direct{});
    a.set_edge(0,1,3); a.set_edge(1,2,2);
    b.set_edge(0,1,3); b.set_edge(1,2,2);
    assert(a.input(2) == 9 && a.dp(2) == b.dp(2));
    a.set_seed(0,10);
    assert(a.dp(2) == 15);
    a.clear_out(1);
    assert(a.dp(2) == 0);
}
```

## 仕組みと計算量

未評価頂点を番号順のヒープで管理し、同じ頂点は一度だけ登録する。
値を読み出す前に必要な接頭辞を解決するため、辺の始点は終点より先に評価される。
入辺は始点で並べた AVL 木に、出辺は双方向リストに置く。
集約型では編集時に古い始点状態を使って一時的に入辺集約を作る場合があるが、
始点状態が変わると終点を評価する前に対応する入辺の集約を更新する。
評価値が変わらない場合は出辺を走査しない。

最大入次数は頂点数 `n` 以下なので、辺の挿入・置換・削除は
`O(log n)`（キューと AVL、配列拡張は償却）。
入辺全消去は `O(indegree(v)+log n)`（キュー登録込み、空なら `O(1)`）。
出辺全消去は出次数だけ辺削除を実行する。
照会で評価した頂点が `D` 個、値が変わった頂点から出る辺が `E'` 本なら、
集約型の追加費用は
`O((D+E') log n)`。
列挙型では状態が変わった辺を辿る際に集約を更新しないが、
各評価で `scan` を1回呼ぶなら、評価した頂点の入次数和が加わる。
複数回呼ぶ場合はその回数分の走査・呼び出しが発生し、
`finish_each` 自身が行う計算時間は別途加わる。
`for_each_input` 自体は読み出す入辺数に線形。
領域は `O(n + 過去の最大同時辺数)`。削除枠を再利用するが、
配列の容量は削除しても縮めない。

## 実測

Linux GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、3シード中央値。
max-plus の同一入力を集約型・列挙型・全接頭辞再計算に与え、全答え一致。
局所例では16頂点以下のグループを更新し、照会の7/8が
全頂点から入辺を持つ終点。1回の照会の前に1〜4編集をまとめた。
表は初期構築を除く。

| 入力 | 集約型 | 列挙型 | 全再計算 |
| --- | ---: | ---: | ---: |
| 局所、2,000頂点・1,800照会 | 1.62 ms | 6.80 ms | 12.6 ms |
| 局所、80,000頂点・3,000照会 | 8.31 ms | 704 ms | 867 ms |
| 同じ80,000頂点、同じ値の再設定・3,000照会 | 0.030 ms | 0.031 ms | 974 ms |
| 鎖80,000頂点、全頂点に変化が波及・80照会 | 59.3 ms | 48.1 ms | 10.1 ms |

8万頂点の局所例は224,997辺で、構築は集約型62.7 ms、列挙型30.9 ms。
プロセス全体のピークRSSは
入力を含め約31.5 MiB。同値の再設定は伝播なしの人工例。
鎖では幅1の [BoundedJumpDAGDP](https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html) が約0.0118 msで、
構造に特化できる場合はそちらが速い。
一般の編集・順序付き集約・列挙は独立の再計算で検証した。
