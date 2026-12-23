---
title: 同じマスクの区間 XOR で目標列に合わせる
documentation_of: ../../daily/algorithm/FixedMaskIntervalXor.hpp
---

整数列 $P,Q$ と固定値 $M$ が与えられる。一回の操作で、選んだ非空区間のすべての要素を $P_i \gets P_i \mathbin{\mathrm{xor}} M$ に置き換える。$Q$ に一致させる最小操作回数と、その回数を達成する区間列を求める。

区間の選び方は次の四通り。例えば $0000$ から $0110$ へは、$M=1$ なら長さ $2$ の区間を一回反転すればよい。長さ $3$ に限定すると到達できない。

| `FixedXorIntervals` の指定 | 一回で選べる区間 |
|---|---|
| `all()`（既定） | 任意の $[l,r)$ |
| `prefix()` | 先頭からの $[0,r)$ |
| `suffix()` | 末尾までの $[l,N)$ |
| `fixed_length(k)` | 長さがちょうど $k$ の $[l,l+k)$ |

## API

名前空間は `eez::daily`。入力は `begin()/end()`・`size()`・添字アクセスを持つ 64 ビット以下の整数の範囲（`vector<int>`、`array`、`vector<bool>` など）。各値は `uint64_t` に変換してビットを比較する。例えば符号付きの $-1$ は上位ビットもすべて $1$。32 ビットのビット列として扱う場合は、先に `uint32_t` に変換する。

- `fixed_mask_interval_xor_count(p,q,mask,allowed)`：最小回数（`optional<size_t>`）。$O(N)$ 時間、$O(1)$ 追加空間。
- `fixed_mask_interval_xor_plan(p,q,mask,allowed)`：最適な区間 `{left,right}` を格納したベクトル。$O(N)$ 時間、出力に $O(K)$ 空間（$K$ は返す区間数）、それ以外は $O(1)$。区間順は保証しないが、どの順でも最終結果は同じ。
- 長さが異なるか、指定した区間だけでは一致しない場合は `std::nullopt`。等しい列は空列を含めて $0$ 回。$M=0$、または固定長が $k=0$ か $k>N$ の場合は等しい列だけが到達可能。

~~~cpp
#include "daily/algorithm/FixedMaskIntervalXor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0,0}, q{0,1,1,0};
    auto plan = fixed_mask_interval_xor_plan(p, q, 1, FixedXorIntervals::fixed_length(2));
    assert(plan && plan->size() == 1);
    assert(plan->front().left == 1 && plan->front().right == 3);
    assert(!fixed_mask_interval_xor_count(p, q, 1, FixedXorIntervals::fixed_length(3)));
    assert(fixed_mask_interval_xor_count(p, q, 1, FixedXorIntervals::prefix()) == 2);
}
~~~

## 判定と最小性

各位置は元の値と、それに $M$ を XOR した値の二つしか取れない。このどちらでもない目標は到達不能。以下は $M\ne 0$ とし、反転が必要な位置を $b_i=1$、それ以外を $0$ と書く。

- **任意区間：** $1$ の連続部分ごとに一回反転する。外側に $0$ を置くと一操作で変わる境界は二つだけなので、これが最小。
- **prefix / suffix：** prefix では $b_{i-1}\ne b_i$ の境界 $i>0$ ごとに $[0,i)$ が必要（$b_N=0$）。suffix では同じ境界 $i<N$ ごとに $[i,N)$ が必要（$b_{-1}=0$）。他の prefix / suffix はその境界の左右を同時に反転するか、どちらにも触れない。
- **固定長：** $x_i$ を先頭 $i$ の区間の使用回数の偶奇とする。$b_{-1}=0$、負の添字の $x$ を $0$ とおくと、境界 $i$ で開始・終了する二種類の区間から
  $$
  x_i=b_i\mathbin{\mathrm{xor}}b_{i-1}\mathbin{\mathrm{xor}}x_{i-k}
  $$
  が強制される。$i+k>N$ となる位置で $x_i=1$ を要求されたら到達不能。そうでなければ $x_i=1$ の各区間を一回使うのが最短。同じ区間を二回使っても打ち消し合う。添字を $k$ で割った余りごとに走査すると $x_{i-k}$ を一つだけ覚えればよい。

## 検証

長さ $0$〜$9$ の全二値差分・四種類の区間を、実際の操作を辺にした幅優先探索と照合し、最短操作列も再生する。固定マスク外の差分、符号ビット、長さ $20$ 万の固定長問題も検査する。
