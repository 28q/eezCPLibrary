---
title: 動的森のパスへの位置依存作用・順序付き集約
documentation_of: ../../fast/tree/PathActionForest.hpp
---

辺を張る・切る操作をしながら、順序付きパスの集約と一括更新を行う。更新を「始点から $$i$$ 番目の頂点に $$a+bi$$ を足す」のように位置依存にできる。パスの向きも指定する。[森の部分木一括作用と集約](https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html) が扱う成分・辺で区切られた側全体ではなく、ここでは二頂点間のパスだけを対象とする。

## API

`eez::fast::PathActionForest<Ops> forest(values,ops)`。頂点 ID は配列順で固定、初期状態は各頂点が孤立する森。

- `size()`, `connected(u,v)`: 頂点数と連結性。
- `link(u,v)`: 違う成分なら辺を追加して true。同じ成分なら変更せず false。
- `cut(u,v)`: 実際にその無向辺があれば切って true。非隣接・非連結・同一頂点なら false。
- `set(v,value)`, `get(v)`: 単点代入・取得。
- `length(u,v)`, `fold(u,v)`: 両端を含むパスの頂点数と、$$u$$ から $$v$$ の順での集約。非可換な結合も可能。
- `apply(u,v,tag)`: 頂点 $$u$$ の位置を 0 とする一括作用。辺の編集後も値は頂点に残る。
- `kth(u,v,k)`: パス上の 0-index $$k$$ 番目の頂点 ID。
- `first_failure(u,v,pred)`: 空を含む各パス接頭辞の集約を `pred` で判定し、最初に false になったとき追加した頂点の ID を返す。全体が true なら −1。空は true で、true の接頭辞長が先頭から連続する必要がある。例えば非負の累計が予算を初めて超える頂点。

頂点数が `INT_MAX` を超えると `std::length_error`。範囲外の頂点・順位は `std::out_of_range`、パスを要求した二点が非連結なら `std::invalid_argument`。不正な述語（空で false など）は `std::invalid_argument` の場合があるが、単調性を全検証はしない。参照操作も内部の補助木を変更する。

## 作用の契約

`Ops::value_type` と `Ops::tag_type` はコピー・代入可能な値型とする。`identity()` と `combine(a,b)` は順序付きモノイド。`apply(t,agg,n)` は位置 0〜$$n-1$$ の列へタグを作用させた後の集約を返す。元の個々の要素を参照せず、集約と長さから求められる必要がある。`Ops` と述語は途中で例外を投げず、同じ森林を再入操作しないこと。オーバーフローしないことは呼び出し側の責任。

- `shifted(t,k)` の位置 $$i$$ は、元のタグの位置 $$k+i$$ に等しい。シフトの繰り返しは変位の和に対応する。
- `reversed(t,n)` の位置 $$i$$ は元の位置 $$n-1-i$$ に等しい。二回反転する、または反転して切り出す操作も対応する座標変換と同じ結果を返す。
- 長さ $$n,m$$ の列を合成して作用させるのは、左に元タグ、右に `shifted(t,n)` を作用してから順に結合するのと等しい。逆順集約では同じ列に `reversed(t,n+m)` を作用させる。
- `compose(newer,older)` は古いタグを先、新しいタグを後に適用する。位置ごとの合成なのでシフト・反転と交換可能。

```cpp
#include "fast/tree/PathActionForest.hpp"
#include <cassert>
struct SumProgression {
    using value_type = long long;
    struct tag_type { long long a,b; };
    long long identity() const { return 0; }
    long long combine(long long a,long long b) const { return a+b; }
    long long apply(tag_type t,long long x,int n) const {
        return x+t.a*n+t.b*(1LL*n*(n-1)/2);
    }
    tag_type shifted(tag_type t,int k) const { return {t.a+t.b*k,t.b}; }
    tag_type reversed(tag_type t,int n) const { return {t.a+t.b*(n-1),-t.b}; }
    tag_type compose(tag_type a,tag_type b) const { return {a.a+b.a,a.b+b.b}; }
};
int main() {
    eez::fast::PathActionForest<SumProgression> f({2,3,5}, {});
    f.link(0,1);
    f.link(1,2);
    f.apply(2,0,{1,2}); // 2→1→0 に +1,+3,+5
    assert(f.fold(0,2)==19 && f.get(0)==7 && f.kth(2,0,2)==0);
    assert(f.first_failure(0,2,[](long long s){ return s<=8; })==1);
}
```

## 仕組みと計算量

Link-cut tree の補助 splay は選好パスの頂点順を保持する。始点を根にして終点を expose すると、ちょうど指定方向のパスが補助木に現れる。順・逆の集約を両方保存し、反転では子と二つの集約を交換し保留タグを座標反転する。タグを伝播するとき、右の子には左部分木長＋1 だけシフトしたタグを使う。頂点自身は左部分木長の位置に対応する。回転や選好辺変更の前に保留処理を下ろすので、切った部分や後から結んだ部分へ過去のタグが漏れない。

$$n$$ の構築・記憶量は $$O(n)$$。各操作はモノイド・タグ・述語が定数時間なら償却 $$O(\log n)$$。順位と接頭辞探索は descend した点を splay するため同じ上界。単一の操作では最悪 $$O(n)$$ で、worst-case logarithmic ではない。根からの push は反復的なスタックを使い、深いパスでも再帰はない。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行の中央値。mod 998244353 で $$x_i\gets a x_i+b+di$$ を作用させ、逆向きも照合。20 万頂点の背骨＋枝で 5,000 回、うち 1,250 回の付け替えでは本実装 73.8 ms、明示パス走査 630 ms（構築を除く）。1 万頂点では 23.0 ms 対 33.7 ms。

20 万頂点のチェーンで 20 万回、5 回に 1 回切断・再接続して円順を回転させる入力では本実装 1.58 秒、回転を添字だけで扱う専用遅延セグ木 0.675 秒。固定チェーンでは 1.45 秒 対 0.696 秒。比較側はパス長と順位を添字から定数時間で求められる。12 頂点・2 万回の回転では本実装 11.7 ms、走査 1.19 ms で小規模は直接法が有利。5,000 頂点・5,000 回では 18.5 ms 対 72.9 ms。両方向の作用・集約を毎回照合し、長いチェーンでは順位も定期的に確認した。

Library Checker の [Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) 15 ケースと [Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) 23 ケースをローカル照合。前者は単点加算、後者は非可換な順序付き合成を検証する。位置依存のパス作用や順位・接頭辞探索は、独立した BFS 経路のテストで検証する。
