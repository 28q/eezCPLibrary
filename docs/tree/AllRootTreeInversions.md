---
title: 全ての根での木の転倒数 (AllRootTreeInversions)
documentation_of: ../../daily/tree/AllRootTreeInversions.hpp
---

頂点に比較可能な値が書かれた木が与えられる。各頂点を根としたとき、祖先の値が子孫の値より大きい、異なる二頂点の組数を求める。

## 問題例

根の選び方ごとに、根から下へ進む途中で値が逆順になる祖先・子孫の組を数える。[ABC337 G](https://atcoder.jp/contests/abc337/tasks/abc337_g) は頂点番号を値とした場合の例。

## API

- `all_root_tree_inversions(keys,edges,weak=false,less={})`: 無向木を入力し、根を頂点番号順に変えた答えを返す。
- 既定は厳密な逆順。`weak=true` なら同値も数えるが、同じ頂点を二回選ぶ組は含めない。`less` は値の順序を指定する。
- どの根でも、祖先と子孫の関係にない頂点対は数えない。空の木の答えは空。

## 計算量

時間 $O(N\log(N+2))$、領域 $O(N)$。
$N$ は頂点数。値の比較は定数時間とします。 C++20、AVX2 不要です。

部分木を DFS 順の区間とし、値順に頂点を追加して必要な個数を Fenwick 木で求める。根を隣接頂点に移すと、消える組の祖先は元の根、増える組の祖先は新しい根に限られる。

```cpp
#include "daily/tree/AllRootTreeInversions.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> keys{0,1,2};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        const std::vector<long long> expected{0,1,3};
        assert(all_root_tree_inversions(keys,edges)==expected);
}
```
