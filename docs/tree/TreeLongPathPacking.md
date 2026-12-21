---
title: 長さ下限付きの辺素な木パス詰め込み (TreeLongPathPacking)
documentation_of: ../../daily/tree/TreeLongPathPacking.hpp
---

非負の辺長を持つ森と下限 $L$ が与えられる。長さが $L$ 以上の空でない単純パスを、同じ辺を二度使わずに選べる最大本数を求める。頂点は共有してよい。

## 問題例

木の辺素なパスを $K$ 本選び、最短パスの長さを最大化する。

## API
- `TreeLongPathPacking(n, edges)`: `Edge{u, v, length}` の列で構築する。自己ループ、多重辺、閉路、範囲外端点は例外。
- `count(L)`: 最大本数。`pack(L)`: 最大本数の `Path{u, v, length}`。端点が一意なパスを指定する。
- `maximize_minimum(k)`: 正の `k` に対し、最大の最短長とちょうど `k` 本のパスを返す。不可能なら `nullopt`。

辺長と全辺長の合計は `uint64_t` に収まること。合計が超過すると例外。`L=0` でも空パスを数えない。
## 計算量

構築 $O(N)$、`count` / `pack` は $O(N\log N)$、`maximize_minimum` は $O(N\log N\log(2+S/k))$（$S$ は辺長合計）。作業領域は $O(N)$。頂点数 $1$ 以下では定数時間。
部分木の外に伸びるパスは親辺を使う高々 1 本だけ。外向きパスを取り除いて部分木内の完成本数が増えるなら、全体の本数は減らない。よって完成本数を先に最大化してよい。

親辺を足して下限に届く端は単独で完成させる。残りの短い端は、最小の端を最大の端と合わせて届けば組にし、届かなければ最小の端を捨てる。最大の組数を減らさず残せる端の添字は整列順で先頭から連続するので、二分探索で最長の端を残せる。 C++20、AVX2 不要です。

各部分木で完成本数を最大化し、同じ本数なら最長の未使用端を親に残す。未使用端を長さ順に並べ、両端からの貪欲で組にする。

```cpp
#include "daily/tree/TreeLongPathPacking.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using T = TreeLongPathPacking;
    const std::vector<T::Edge> edges{ {0, 1, 3}, {0, 2, 4}, {0, 3, 5} };
    const T index(4, edges);
    assert(index.count(5) == 2);
    const auto ans = index.maximize_minimum(2);
    assert(ans && ans->minimum_length == 5 && ans->paths.size() == 2);
}
```
