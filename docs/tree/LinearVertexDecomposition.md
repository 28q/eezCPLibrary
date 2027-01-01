---
title: 部分木サイズの XOR による線形時間の頂点分解
documentation_of: ../../fast/tree/LinearVertexDecomposition.hpp
---

無向森の各パスを、その上のただ一つの頂点に割り当てる。
重心分解と同様に、各頂点から分解木の根までの祖先を $O(\log N)$ 個に抑えられる。
分解木の構築時間と領域はともに $O(N)$。元の森の走査も親鎖の併合も再帰を使わない。

## 使い方

```cpp
#include "fast/tree/LinearVertexDecomposition.hpp"
#include <cassert>

int main() {
    std::vector<std::pair<int,int>> edges;
    for (int i=1; i<8; ++i) edges.emplace_back(i-1,i);
    eez::fast::LinearVertexDecomposition t(8,edges);
    assert(t.get_root()==0 && t.level(0)==3);
    assert(t.parent(4)==0 && t.priority(4)==7);
    int count=0;
    for (int c=7; c!=-1; c=t.parent(c)) ++count;
    assert(count==4);
}
```

8 頂点のパスでは端点 0 が最初に選ばれ、7 頂点が残る。
各分割でサイズが半分以下になることを使う場合は [重心分解](https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html) を選ぶ。

## API

`LinearVertexDecomposition(n, edges)` に頂点数と 0 始まりの端点対の列を渡す。
孤立点と空の森も扱える。負の頂点数・辺数過多・閉路（自己ループ、平行辺を含む）は
`std::invalid_argument`、頂点番号の範囲外は `std::out_of_range`。

| 操作 | 返り値 |
| --- | --- |
| `size()` | 元の頂点数 |
| `get_root()` | 分解木の根のうち最小の番号。空なら −1 |
| `roots()` | 全成分の分解木の根を昇順に並べた配列への const 参照 |
| `get()` | 各頂点の分解木での子の配列への const 参照 |
| `parent(v)` | 分解木の親。根なら −1 |
| `priority(v)` | 部分木サイズから計算した正の奇数 |
| `level(v)` | 優先度の最上位ビットの位置。最下位を 0 とする |

各操作は $O(1)$。親に進むと `level` は狭義増加し、途中の値を飛ばすこともある。

## パスの数え上げ

各成分を最小番号の頂点で根付き木にし、部分木サイズを $s_v$ とする。
優先度を $a_v=s_v\mathbin{\mathrm{xor}}\bigoplus_{u\text{ は }v\text{ の子}}s_u$ とする。
任意の連結部分集合で最高レベルの頂点は一意であり、これを取り除いた各成分を再帰的に分けたものが分解木になる。
同じ木の $x,y$ について、分解木での LCA が元のパス上で最高レベルの頂点になる。

各中心 $c$ から元の森を走査するとき、来た辺を除き、最初の一歩から
`t.priority(v) < t.priority(c)` を満たす隣接頂点 $v$ だけに進む。
比較対象は常に出発点 $c$ に固定する。$c$ が端点になるパスと、別々の枝を結ぶパスを処理すれば重複しない。
同じレベルの走査範囲は互いに素なので、全中心からの走査は合計 $O(N\log N)$。

## 構築が線形になる理由

$s_v=1+\sum s_u$ の加算で下位から第 $i$ ビットに入る繰り上がりは
$C_i(v)=\lfloor s_v/2^i\rfloor-\sum_u\lfloor s_u/2^i\rfloor$。
この偶奇が $a_v$ の第 $i$ ビットで、最上位の非零の繰り上がりは必ず 1 になる。
連結部分集合の最大レベルを $k$ とすると、集合内では第 $k+1$ ビットへの繰り上がりがない。
第 $k$ ビットの加算式を集合内で足すと内側の辺の項が消え、レベル $k$ の個数は集合の根の第 $k$ ビット以下、すなわち 1 個となる。

レベル $i$ の頂点数は $\sum_v C_i(v)\le N/2^i$ 以下。
辺を 1 本加えるたびに両端から分解木の根までの親鎖を昇順に併合する。
各成分の最大レベルに 1 を足した値を $H$ とすると、比較回数は両成分の $H$ の小さい方以下。
これは併合で減る $\sum H$ に等しく、初期値は $N+\sum_{i\ge1}iN/2^i=3N$ 以下。

参考記事は [yuugureyuu の原典](https://www.luogu.com.cn/article/2mnmg3kj) と [5ab の解説](https://qoj.ac/blog/5ab/blog/9431)。
応用例として [森での最寄り有効頂点](https://28q.github.io/eezCPLibrary/fast/tree/IncrementalNearestTreeVertex.hpp.html) がある。
