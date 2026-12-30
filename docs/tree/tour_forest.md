---
title: 動的森の辺で分離した片側への一括更新・集約
documentation_of: ../../fast/tree/TourForest.hpp
---

頂点に値を持つ無向の森で、辺の接続・切断を行いながら、
連結成分全体、または指定した1辺の片側の頂点を一括更新・集約する。
片側を指定するときは、根を固定する代わりに親方向を引数で渡す。
部分木の頂点に対する可換な集約であり、パス上の順序付き集約ではない。

固定された木で足りるなら、[Heavy–Light 分解](https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html) や
DFS順の遅延セグメント木がより単純な場合がある。
[FactorForest](https://28q.github.io/eezCPLibrary/fast/tree/FactorForest.hpp.html) は単項・二項因子を持つ状態割り当ての総和のための構造。
こちらは頂点ごとに1値を持ち、辺に因子を置かない代わりに頂点への一括作用を扱う。

## API

`#include "fast/tree/TourForest.hpp"`、型は `eez::fast::TourForest<Algebra>`。

- `TourForest(const std::vector<value_type>& values, Algebra ops)`:
  頂点番号は初期配列の0始まり。初期状態は全頂点が孤立し、頂点数は固定。
- `connected(u,v)`: 同じ連結成分か。
- `link(u,v)`: 別成分なら辺を追加して `true`。
  既に同一成分（自己辺・重複辺を含む）なら `false`。
- `cut(u,v)`: 直接の辺があれば削除して `true`。なければ `false`。
- `set(v,x)` / `get(v)`: 頂点値の上書き / 現在値。
- `component_size(v)` / `fold(v)` / `apply(v,f)`:
  `v` の連結成分の頂点数 / 集約値 / 一括作用。
- `side_size(v,p)` / `fold_side(v,p)` / `apply_side(v,p,f)`:
  **辺 `{v,p}` を仮に取り除いたときの `v` 側**の頂点数 / 集約値 / 一括作用。
  実際に辺を削除しない。直接の辺がなければそれぞれ `0` / `std::nullopt` /
  `false`。辺があるときの `apply_side` は `true`。
  引数を逆にすると反対側になる。

頂点番号が範囲外なら `std::out_of_range`。空の森も構築できる。
`(INT_MAX-1)/3` を超える頂点数は `std::length_error`。
照会も補助木を並べ替えるため非 `const`。

### Algebra

`value_type` と `action_type`、可換モノイドの `identity()`、
`combine(lhs,rhs)`、作用の `apply(tag,aggregate,count)`、
`compose(newer,older)` を用意する。
作用は `older`、次に `newer` の順で合成する。
同じ作用を部分集合にかけてから結合しても、結合後に合計頂点数で作用させても
結果が同じで、空集合には影響しないこと。辺の区切りは頂点数に含まれない。
値・タグのコピー・移動・代入やポリシーの演算は操作中に例外を投げないこと。
整数演算では合成や集約の中間値も含め、オーバーフローしないこと。

```cpp
#include "fast/tree/TourForest.hpp"
#include <cassert>

struct Add {
    using value_type = long long;
    using action_type = long long;
    long long identity() const { return 0; }
    long long combine(long long a,long long b) const { return a+b; }
    long long apply(long long d,long long sum,int n) const { return sum+d*n; }
    long long compose(long long newer,long long older) const { return newer+older; }
};
int main() {
    eez::fast::TourForest<Add> f({1,2,3,4},Add{});
    assert(f.link(0,1) && f.link(1,2));
    assert(f.apply_side(1,0,10)); // 頂点1と2だけを更新。
    assert(f.fold_side(1,0) == 25 && f.fold_side(0,1) == 1);
    assert(f.cut(1,0) && f.link(2,3));
    assert(f.fold(1) == 29 && f.fold(0) == 1);
}
```

## 仕組みと計算量

各成分を巡回 Euler ツアーとして表す。各頂点の値トークンは1個だけ、
各無向辺の区切りトークンは両方向に1個ずつ持つ。
辺側を露出するには、入る区切り `p->v` で巡回列を始め、
出る区切り `v->p` を splay 木の根にする。
その左部分木は `v` 側の全頂点と値を持たない入る区切りを含む。
成分の接続・切断も、列の回転・分割・連結で実装する。

splay の前に経路上の遅延を押し下げてから回転や付け替えを行うので、
接続前の一括作用が新たに入ってきた成分にかかることはない。
集約するのは頂点値だけで、区切りの値は常に単位元。
頂点IDは変わらず、切断された辺の区切りトークンは再利用する。

初期化 `O(n)`、領域 `O(n)`。各操作は定数回の splay と列の分割・連結、
必要に応じた `std::map` の辺検索・更新で `O(log n)` 償却時間。
splay の償却評価に、各分割・連結のポテンシャル変化を加えても同じ上界。
単一操作では最悪で `O(n)` ノードを訪問することがある。
再帰走査や全体の再構築は行わず、splay の経路は予約済みの `O(n)` 補助領域で
反復的に辿って遅延を押し下げるため、深い木でも再帰スタックを消費しない。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シードの中央値。
符号付き64ビットの和を用い、係数が `−1, 0, 1` のアフィン作用を
成分全体や辺の片側にかけ、点操作・集約も混ぜた。
動的ケースは背骨となる鎖に葉を持ち、約10%の操作で葉を切断し、
単独の間に作用をかけた後、ランダムな背骨頂点へ再接続する。

| 入力 | 操作数 | 本実装・操作時間 | 比較 |
| --- | ---: | ---: | --- |
| 動的100頂点 | 10,000 | 5.44 ms | 独立BFS 8.35 ms、結果一致 |
| 動的2,500頂点 | 15,000 | 18.6 ms | 独立BFS 279 ms、結果一致 |
| 固定の鎖20万頂点 | 20万 | 1.09 s | 鎖を区間として扱う専用遅延セグメント木 55.6 ms、結果一致 |
| 動的20万頂点 | 20万 | 1.40 s（約58 MiB） | 各シード16頂点を20時点で独立照合 |

最後の構築は初期辺の接続を含め約0.436 s。大規模な動的例の照合は
抽出した点値のみで、全集約の再計算ではない。
鎖のように部分木が簡単な固定区間なら専用構造が速い。

Library Checker の `dynamic_tree_subtree_add_subtree_sum` の公式生成18ケースを
ローカルで公式チェッカーと照合した。一般のアフィン作用や成分操作は
別途独立BFSで確認した。オンライン提出は行っていない。
