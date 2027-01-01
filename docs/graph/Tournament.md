---
title: トーナメントの辺操作・強連結成分・到達判定
documentation_of: ../../daily/graph/Tournament.hpp
---

異なる各二頂点間にちょうど一方向の辺を持つ有向グラフを扱う。頂点は `0..N-1`。辺の向きを保持し、次数、強連結成分、到達可能性、推移性、ハミルトン路・閉路を求める。

## 構築と辺操作

- `eez::daily::Tournament(n = 0)`: `u < v` のとき `u -> v` である推移的トーナメントを作る。辺が未設定の状態はない。
- `Tournament(n, beats)`: `beats(u,v)` が真なら `u -> v`。各 unordered pair の両方向を一度ずつ呼び、一方だけが真か確認する。コールバックは構築中に向きを変えないこと。`beats(v,v)` は呼ばない。照会回数は `N(N-1)`。
- `Tournament(matrix)`: `std::vector<std::string>` の正方 `0`/`1` 行列から作る。`matrix[u][v]=='1'` が `u -> v`。対角は `0`、異なる二頂点ではちょうど一方が `1` であること。
- `size()`, `beats(u,v)`: 頂点数と辺の向き。`beats(v,v)` は false。
- `out_degree(v)`, `in_degree(v)`: 出次数と入次数。`out_degrees()` は全出次数への const 参照、`in_degrees()` は全入次数のコピーを返す。
- `out_neighbors(v)`, `in_neighbors(v)`: 出近傍・入近傍を頂点番号の昇順で返す。自分自身は含めない。
- `source()`, `sink()`: 入次数 0・出次数 0 の頂点を `std::optional<int>` で返す。存在すればそれぞれ一意。空グラフや該当頂点がない場合は `std::nullopt`。1 頂点ならどちらも 0。
- `flip_edge(u,v)`: 一辺の向きを反転し、両端の次数を更新する。強連結成分のキャッシュを無効にする。自己ループの反転は不可。
- `induced(vertices)`: 指定頂点の誘導トーナメントを独立した値として返す。新しい頂点 `i` は元の `vertices[i]` に対応する。同じ頂点の重複指定は不可。
- `reversed()`: 全辺を反転した独立したトーナメントを返す。頂点番号を保ち、元のグラフは変更しない。

## 解析

- `scc()`: `Decomposition` への const 参照。`id[v]` は頂点の成分番号、`groups[id]` はその成分の頂点列。番号は始点側から終点側の順で、`i < j` なら `groups[i]` の全頂点から `groups[j]` の全頂点に辺がある。成分内は出次数の降順、同次数なら頂点番号順。
- `reachable(u,v)`: `u` から `v` に到達できるか。長さ 0 の路を認め、`reachable(v,v)` は true。
- `is_strongly_connected()`: 非空かつ成分が一つなら true。1 頂点では true、空グラフでは false。
- `is_transitive()`: 推移的トーナメントか。これは非巡回であること、すべての強連結成分が 1 頂点であることと同値。空グラフでも true。
- `topological_order()`: 推移的なら始点側からの唯一のトポロジカル順序を返す。そうでなければ `std::nullopt`。空グラフは値を持つ空列。
- `hamiltonian_path()`: 全頂点を一度ずつ通る有向路。空グラフは空列。
- `path(k)`: **頂点数がちょうど k** の単純有向路を返す。`0 <= k <= N` なら必ず存在する。`k=0` は値を持つ空列、`k>N` は `std::nullopt`。実装は頂点 `0..k-1` の誘導トーナメントのハミルトン路を使う。
- `path_of_length(k)`: **辺数がちょうど k** の単純有向路、つまり頂点数 `k+1` の路を返す。`0 <= k < N` なら必ず存在する。`k>=N` は `std::nullopt`。空グラフに辺数 0 の路はない。
- `shortest_path(s,t)`: 始点・終点を指定した最短有向路を返す。到達不能なら `std::nullopt`、`s==t` なら `{s}`。重みはなく、辺数を最小にする。頂点数を指定する `path(k)` の始点・終点には制約を付けない。
- `directed_triangle()`: 3 頂点の有向閉路があれば `std::array<int,3>` で巡回順を返し、なければ `std::nullopt`。先頭を末尾に繰り返さない。トーナメントでは、3 閉路がないことと推移的であることが同値。
- `cycle(k)`: **頂点数・辺数がともにちょうど k** の単純有向閉路を巡回順で返す。先頭を末尾に繰り返さない。`3 <= k <= N` かつ大きさ k 以上の強連結成分があれば必ず構成できる。それ以外は `std::nullopt`。負の k は `std::invalid_argument`。グラフ全体の強連結性は不要。
- `hamiltonian_cycle()`: ハミルトン閉路が存在すればその巡回順、なければ `std::nullopt`。先頭を末尾に繰り返さない。`N<3` では存在しない。

路・閉路は同じ頂点を二度通らない。辞書順最小の保証はない。単に「長さ」と言うと辺数と頂点数を混同しやすいため、短い名前の `path(k)` は頂点数、`path_of_length(k)` はグラフ理論での長さである辺数を明示している。

経路と閉路は既存の [TournamentHamiltonian](https://28q.github.io/eezCPLibrary/daily/graph/TournamentHamiltonian.hpp.html) を利用する。行列を保持せずコールバックだけで求めたい場合は、そちらの自由関数を直接使える。

更新後の最初の `scc`・到達判定・強連結判定・推移性判定などで成分を再計算する。成分の過去の状態を保持するときは `auto snapshot = g.scc();` とコピーする。`const auto&` で受け取った成分やその内部への参照・イテレータは、更新後の再計算をまたいで使わないこと。

負の頂点数・要求する路や閉路の頂点数・長さ、不正な行列・コールバックの向き、自己ループの反転、誘導頂点の重複には `std::invalid_argument`。範囲外の頂点には `std::out_of_range`。行列や誘導頂点列の長さが `int` の最大値を超える場合は `std::length_error`。

```cpp
#include "daily/graph/Tournament.hpp"
#include <cassert>

int main() {
    eez::daily::Tournament g(4); // Initially 0 -> 1 -> 2 -> 3, with all forward edges.
    g.flip_edge(0, 2);          // 0 -> 1 -> 2 -> 0, and each of them beats 3.
    auto snapshot = g.scc();
    assert((snapshot.groups == std::vector<std::vector<int>>{ {0, 1, 2}, {3} }));
    assert(g.reachable(2, 1) && !g.reachable(3, 0));
    assert(!g.is_transitive() && !g.hamiltonian_cycle());
    assert(g.hamiltonian_path().size() == 4);
    assert(g.path(3)->size() == 3);            // Three vertices, two edges.
    assert(g.path_of_length(3)->size() == 4);  // Three edges, four vertices.
    assert(g.path(0)->empty() && !g.path(5));
    assert((g.shortest_path(2, 1) == std::optional<std::vector<int>>{ {2, 0, 1} }));
    assert(!g.shortest_path(3, 0) && g.directed_triangle());
    auto three_cycle = g.cycle(3);
    assert(three_cycle && three_cycle->size() == 3);
    assert(g.beats(three_cycle->back(), three_cycle->front()));
    assert(!g.cycle(2) && !g.cycle(4)); // The largest SCC has only three vertices.
    assert((g.out_neighbors(2) == std::vector<int>{0, 3}));
    assert(!g.source() && g.sink() == 3 && g.reversed().source() == 3);

    auto sub = g.induced({2, 0, 1});
    auto cycle = sub.hamiltonian_cycle();
    assert(cycle && cycle->size() == 3 && sub.beats(cycle->back(), cycle->front()));

    g.flip_edge(2, 0);
    assert(g.is_transitive());
    assert((g.topological_order() == std::optional<std::vector<int>>{ {0, 1, 2, 3} }));
    assert(snapshot.groups.size() == 2); // The saved copy is unchanged.
}
```

## 仕組みと計算量

トーナメントの強連結成分を縮約すると、成分間の辺はすべて同じ向きで、縮約グラフは推移的トーナメントになる。成分 A が成分 B より前なら、A の頂点の出次数は B のどの頂点の出次数よりも大きい。A の頂点は B の全頂点と B より後ろの全頂点に勝つ一方、B の頂点は B 内で高々 `|B|-1` 頂点と後続成分にしか勝てないためである。したがって出次数の降順に頂点を並べれば、各成分は連続区間になる。

この順序の先頭 `k` 頂点の集合を S とすると、出次数の総和は内部辺 `k(k-1)/2` と S から外側への辺の本数の和になる。これが `k(k-1)/2 + k(N-k)` に一致することは、外側から S への辺がないことと同値であり、ちょうど成分の区切りを表す。次数の集計には符号付き 64 bit 整数を使う。成分番号が前なら後ろの成分へ直接辺があるので、到達判定は `id[u] <= id[v]` だけでよい。

`shortest_path` は隣接行列上の BFS で親を記録して復元する。`directed_triangle` はハミルトン路上で、添字の差が最小の逆向き辺 `p[j] -> p[i]` を探す。隣接頂点間の逆向き辺はないため `j-i>=2`。最小性から `p[i] -> p[j-1]` であり、`p[i],p[j-1],p[j]` が 3 閉路になる。逆向き辺が一つもなければすべての辺が前向きで、トーナメントは推移的である。

`cycle(k)` は大きさ k 以上の強連結成分を一つ選び、その内部の 3 閉路から始めて長さを一つずつ増やす。現在の閉路に対して入辺と出辺の両方を持つ外部頂点 v があれば、閉路上に `c[i] -> v -> c[i+1]` となる場所があり、v を挿入できる。

そのような頂点がなければ、外部頂点は閉路全体に勝つ集合 A と閉路全体に負ける集合 B に分かれる。選んだ成分の強連結性から、B の頂点 b から A の頂点 a に向かう辺が存在する。これがなければ、A が非空のとき A には外から到達できず、A が空のときは B から閉路へ到達できない。そこで `c[0],c[1],c[2],...` の c[1] を b,a に置き換える。`c[0] -> b -> a -> c[2]` なので閉路を保ちながら長さが一つ増える。取り除いた頂点は再び外部頂点として扱う。この操作は選んだ強連結成分の頂点を使い切るまで続けられるため、途中で任意の長さ k に達する。単にハミルトン閉路を途中で切り取る方法は使わない。

| 操作 | 時間 |
| --- | --- |
| 各コンストラクタ | `O(N²)` |
| 頂点数・辺の向き・単頂点の次数・辺反転・全出次数への参照 | `O(1)` |
| 全入次数のコピー | `O(N)` |
| 入出近傍・`source()`・`sink()` | `O(N)` |
| 強連結成分の初回構築・更新後の再構築 | `O(N log N)` |
| キャッシュ構築後の `scc()`・到達判定・強連結判定・推移性判定 | `O(1)` |
| トポロジカル順序のコピー | `O(N)`、必要なら成分再構築が加わる |
| ハミルトン路 | `O(N²)` |
| `path(k)`・`path_of_length(k)` | それぞれ `O(k²)`・`O((k+1)²)`。存在しない範囲なら `O(1)` |
| `shortest_path(s,t)`・`directed_triangle()` | 最悪 `O(N²)` |
| ハミルトン閉路 | 最悪 `O(N³)` |
| `cycle(K)` | 最悪 `O(N³)`。選んだ成分の大きさ S に対し `O(N + K S²)`、必要なら成分再構築 `O(N log N)` が加わる |
| `K` 頂点の誘導トーナメント | `O(N + K²)` |
| 全辺を反転したコピー | `O(N²)` |

保持領域は `std::vector<bool>` の行列に `O(N²)` bit、次数と成分に `O(N)` words。成分構築の追加領域は `O(N)`。グラフ自体の構築を含む全体の計算量は `O(N²)` であり、成分再構築の `O(N log N)` は次数を既に保持している場合の計算量。

## 検証

`tests/tournament.cpp` は 0〜6 頂点の全 33,868 トーナメントを列挙し、独立した Floyd–Warshall 到達行列と成分・到達判定を照合する。各グラフでハミルトン路・閉路の頂点重複と辺の向きを検査し、一辺反転後と戻した後のキャッシュも確認する。全要求サイズの路、全頂点対の最短路と独立に求めた距離、3 閉路と全 3 頂点集合の列挙、近傍・始点・終点、二重反転も照合する。`cycle(k)` の全要求長については、最小頂点を始点に固定する独立した部分集合DPによる存在判定と突き合わせ、返された列の長さ・頂点重複・閉路の全辺を検査する。ランダム更新、コピーの独立性、並べ替えを含む誘導部分グラフ、不正入力、3,000 頂点の多数成分・推移的トーナメントも検証する。大きなランダムグラフの最短路は始点ごとに終点を選んで確認する。
