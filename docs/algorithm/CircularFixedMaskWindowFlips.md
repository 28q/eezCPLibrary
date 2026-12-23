---
title: 円環の固定長区間を同じマスクで XOR する最小回数
documentation_of: ../../daily/algorithm/CircularFixedMaskWindowFlips.hpp
---

## 問題

長さ $N$ の整数列 $P,Q$、マスク $h$、長さ $k$ が与えられる。1 手で開始位置 $i$ を選び、円環上の $k$ 個 $i,i+1,\ldots,i+k-1$ のすべてに同じ $h$ を XOR する（添字は $N$ を法とする）。$P$ を $Q$ にできるかと、可能なら**最小手数**およびその開始位置列を求める。

たとえば $[0,0,0,0,0]\to[7,7,0,0,7]$ は $k=3,h=7$ のとき 1 手。位置 4 から始めて、右端をまたいで位置 0,1 まで変更する。

## 使用例

~~~cpp
#include "daily/algorithm/CircularFixedMaskWindowFlips.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p(5), q{7,7,0,0,7};
    auto h = circular_fixed_mask_window_plan(p,q,7,3);
    assert(h && h->size()==1 && h->front()==4);
    for (auto s : *h)
        for (unsigned d=0; d<3; ++d) p[(s+d)%p.size()] ^= 7;
    assert(p==q);
}
~~~

## API と計算量

| API (`eez::daily`) | 結果 |
|---|---|
| `circular_fixed_mask_window_count(p,q,h,k)` | 最小手数 (`optional<size_t>`) |
| `circular_fixed_mask_window_plan(p,q,h,k)` | 最短手順の開始添字を 0 始まりで返す。各位置は最大 1 回。順序は任意 |

両 API は $O(N)$ 時間。回数の補助領域は $O(1)$、手順は出力 $S$ 個の保存に $O(S)$。解の個数や操作順の通り数は数えない。端をまたげない問題には [直線上の固定マスク区間 XOR](../algorithm/FixedMaskIntervalXor.hpp.html) を使う。

列の長さが違う場合、または到達不能なら `nullopt`。要素は 64 bit 以内の整数で、双方を `uint64_t` に変換して比較する。各要素の差分 XOR は 0 か $h$ に限られる。$k=0$・$k>N$（許可区間なし）・$h=0$ では一致しているときだけ 0 手。空列同士も 0 手。$k=N>0$ では全体を 1 回反転するか、何もしないかの二択となる。

## 判定と最小化

$P_i\ne Q_i$ を $b_i=1$、変更不要を $b_i=0$ とする。同じ開始点を 2 回選ぶと打ち消し合うので、開始点 $i$ を使うかをビット $x_i$ で表せばよい。位置 $i$ の被覆パリティはそこを覆う $k$ 開始点の XOR。それがすべての $i$ で $b_i$ と一致するのが必要十分である。

隣り合う被覆の式を XOR すると、中間の $k-1$ 個が消えて

$$
x_i\mathbin\oplus x_{i-k}=b_i\mathbin\oplus b_{i-1}.
$$

$g=\gcd(N,k)$ とおく。添字を $k$ ずつ進めると $g$ 個の独立な閉路になる。各閉路で最初の $x$ を 0 に固定すれば残りは一意。1 周して値が合わないなら不可能。合えば、この候補と**閉路全体を反転した候補**だけが残る。

隣接差はもう一致しているので、最後に位置 0 の被覆だけを合わせれば全位置で一致する。位置 0 を覆う連続した $k$ 開始点には、各閉路の要素がちょうど $k/g$ 個含まれる。まず閉路ごとに 1 の少ない側を選ぶ。これで位置 0 が合えば最小。合わず、$k/g$ が偶数なら閉路を反転しても変わらず不可能。奇数なら反転する閉路数を奇数にすればよく、手数の増分が最小の閉路を一つだけ反転すれば最適となる。

## 検証

短い円環では各開始点を実際に反転する BFS の最短距離と全目標を照合し、返された開始点を再生する。大きいケースでは奇数・偶数長、全周、端越え、および閉路数が多い場合を別実装で検証する。
