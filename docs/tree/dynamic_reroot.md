---
title: 頂点・辺の値更新付き全方位木 DP
documentation_of: ../../fast/tree/DynamicReroot.hpp
---

辺集合が固定された森で、頂点や有向辺の値を変更しながら、任意の根や辺の片側での DP 値を求める。link/cut は不可。[静的な全方位木 DP](https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html) と違って値更新に対応するが、ポリシーには合成可能な写像表現が必要。

## API

`eez::fast::DynamicReroot<Policy>(vertex_data,edges,policy)`。頂点・辺は入力順の 0-index。`Edge{u,v,uv,vu}` の最後の二つは各方向に異なる値を指定可能。

- `set_vertex(v,data)`, `set_edge(id,uv,vu)`: 値を置換する。変更は以後の問い合わせに反映。
- `root(v)`: 頂点 $$v$$ を根とする成分の DP 値。
- `message(id,from)`: 辺を除いたときの `from` 側の値。`from` はその辺の端点で、除いた辺の作用は含めない。

`Policy` は `vertex_type`, `edge_type`, `value_type`, `map_type` を定義する。`identity()` と結合的な `combine(a,b)` で子の寄与を**入力辺 ID 順**に畳む。可換性は不要。`lift(e,x)` は指定有向辺を経由する寄与、`finish(v,x)` は頂点情報を足した結果。

`pass(v,e,L,R)` は $$x\mapsto\mathrm{finish}(v,\mathrm{combine}(\mathrm{combine}(L,\mathrm{lift}(e,x)),R))$$ を表す。`constant(x)`、`identity_map()`、写像評価 `apply(f,x)` と合成 `compose(f,g)`（先に $$g$$、後に $$f$$）も必要。これらは同じ写像モノイド内で閉じ、任意の入れ子の DP 関数を自動生成するインターフェースではない。例えばスカラー値に作用する `x → x²+1` は一般には affine 写像で表せず、反復合成した多項式の次数も増えるため、固定サイズの affine ポリシーでは扱えない。中間値を正確に表せる型を選び、演算中は例外を投げないこと。

頂点数上限は `INT_MAX/16`。循環や不正な端点、辺に接しない `from` は例外。孤立点は `finish(data,identity())`。

```cpp
#include "fast/tree/DynamicReroot.hpp"
#include <cassert>
struct Sum {
    using vertex_type=int; using edge_type=int;
    using value_type=int;
    struct map_type { int a,b; };
    int identity()const{return 0;}
    int combine(int x,int y)const{return x+y;}
    int finish(int v,int x)const{return v+x;}
    int lift(int edge,int x)const{return edge*x;}
    map_type pass(int v,int e,int l,int r)const{return {e,v+l+r};}
    map_type identity_map()const{return {1,0};}
    map_type constant(int x)const{return {0,x};}
    int apply(map_type f,int x)const{return f.a*x+f.b;}
    map_type compose(map_type f,map_type g)const{return {f.a*g.a,f.a*g.b+f.b};}
};
int main(){
    eez::fast::DynamicReroot<Sum> d({1,2}, { {0,1,3,4} }, {});
    assert(d.root(0)==9 && d.root(1)==5);
    d.set_edge(0,5,7);
    assert(d.message(0,1)==2 && d.root(0)==15 && d.root(1)==7);
}
```

## 仕組みと計算量

初期の根を固定して Heavy–Light 分解する。各頂点には軽い子の寄与の順序付き区間木を持ち、親・重い子のポートをその元の位置へ挿入する。重い道には上向き・下向きの写像の合成を別々に保持する。更新点の道を直してから軽辺の上端へ寄与を伝え、問い合わせでは逆向きに必要な部分だけを合成する。除く辺も同じ順序の中の一要素として飛ばす。軽辺を渡る回数は $$O(\log n)$$。構築とメモリは $$O(n)$$、各値更新・照会は $$O(\log^2 n)$$（ポリシー演算を定数時間とする）。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の affine transport、3 試行の中央値。方向別の係数を別々に変更した。12 頂点・12,000 更新＋照会は本実装 3.10 ms 対、直接 DP 2.39 ms。6,000 頂点の平衡木・2,000 組は構築 2.27 ms＋照会 12.7 ms 対、直接 208 ms（全値一致）。

20 万頂点・20 万組では構築／処理が平衡木 0.112／2.44 秒、乱数木 0.284／1.63 秒、一本道 0.0755／1.03 秒、星形 0.0645／0.521 秒（ピーク RSS の中央値は独立照合用データ込みで約 102〜107 MiB）。照合は平衡木で各試行 194 根・約 779 有向メッセージ、他の形で 50 根・98 メッセージ。更新がない一本道では専用二巡 DP の前処理 15.4 ms＋20 万照会 32.5 ms が汎用版の 137 ms＋276 ms より速い（全根照会一致）。

Library Checker の [Point Set Tree Path Composite Sum](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum) と [Fixed Root](https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root) の各 26 ケースをローカル照合。公式問題が検証するのは affine の特殊化のみ。
