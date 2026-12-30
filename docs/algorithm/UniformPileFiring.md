---
title: 一要素から N 減算し他の全要素へ 1 加算する安定化
documentation_of: ../../daily/algorithm/UniformPileFiring.hpp
---

山が $N$ 個ある。$N$ 個以上ある山を一つ選び $N$ 個を取り、他の $N-1$ 山へ 1 個ずつ配る。 全山が $N$ 未満になるまでの手数と最終各山を求める。

## API

名前空間は `eez::daily`。`complete_pile_stabilization(piles)`。結果は `(手数, 元添字順の最終山)`。空なら 0 手。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniformPileFiring.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=complete_pile_stabilization(A{3,0}); assert(r.first==1 && (r.second==A{1,1}));
}
~~~

## 正当性と計算量

各手で総量が 1 減るので、合法手を続ければ停止する。合計 $T$ 回、山 $i$ を $k_i$ 回選ぶと山は $p_i+T-(N+1)k_i$ になる。各山を $N$ 未満にするには $k_i\ge f_i(T)=\lfloor(p_i+T+1)/(N+1)\rfloor$。逆に $\sum f_i(T)\le T$ なら、合計 $T$ の非負回数ベクトルまで増やして各山を $N$ 未満にできる（最終値が負でもこの上界証明では構わない）。合法手の列はこのベクトルをどの成分でも超えない。初めて超える直前には、その山を上界回数だけ操作済み・他山は上界以下で、対象山は既に $N$ 未満となり矛盾。従って停止手数は上の不等式を満たす最小 $T$、順序に依らない。$T=(N+1)q+r$ と分け、各 $r$ で $q\ge\sum f_i(r)-r$ の最小値を計算する。剰余ヒストグラムで隣り合う $r$ の更新は定数時間。最終各山は $p_i+T$ を $N+1$ で割った余り（合法な停止解なので $N$ にはならない）。

山数 $N$ に対し時間・追加空間とも $O(N)$。初期総量に比例する逐次シミュレーションは不要。
