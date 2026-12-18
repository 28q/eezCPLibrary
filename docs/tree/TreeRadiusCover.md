---
title: 森の指定頂点を覆う最少の中心
documentation_of: ../../daily/tree/TreeRadiusCover.hpp
---

辺重みなしの森、指定頂点の集合、距離上限に対し、全指定頂点がいずれかの中心から上限以内になる最少個数の中心を求める。

中心には指定されていない頂点も選べます。距離は辺数で、各成分を独立に覆います。
  半径は非負の `int64_t`。半径が $0$ なら、異なる指定頂点をすべて中心にします。指定頂点の重複は結果を増やしません。

## 問題例

木状の道路網に指定集落がある。各集落から所定距離以内に消防拠点が一つ以上あるよう、拠点の個数を最小にする。

## API

`cover_tree_terminals(n, edges, terminals, radius)` に、$0$ 始まりの森と指定頂点列を渡す。範囲外の頂点は `std::out_of_range`、負の半径・閉路（自己ループ・平行辺を含む）などは `std::invalid_argument`。
- `centers`：最少個数の中心の列。指定頂点がなければ空だが、森の検査と前処理は行う。
- `separated`：指定頂点の部分集合。同じ成分の二頂点は距離が半径の $2$ 倍を超え、別成分の二頂点も一つの中心では同時に覆えない。
  `centers[i]` は `separated[i]` を処理したときに選んだ中心です。集合の大きさが中心数に一致し、最適性の証明になります。

## 計算量

頂点数 $N$、重複込みの指定頂点数 $T$、実際に選んだ中心数 $K$ とする。重心分解とダブリングを含む時間は $O(1+(N+T)\log(N+2)+T\log(T+2)+K\log(N+2)\log(K+2))$、領域 $O(1+N\log(N+2)+T)$。
指定頂点ごとの最近傍探索は $O(\log(N+2))$。中心を追加する場合だけ各重心の集合を更新する。深い指定頂点から見て未被覆なら、半径分の祖先（途中で根に達すれば根）を選ぶ。

```cpp
#include "daily/tree/TreeRadiusCover.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    std::vector<int> points={0,2};
    auto a=eez::daily::cover_tree_terminals(3,e,points,1);
    return !(a.centers==std::vector<int>{1} && a.separated.size()==1);
}
```
