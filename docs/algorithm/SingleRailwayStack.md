---
title: 1 本のスタックを通した列の並べ替え（重複・最小容量・数え上げ）
documentation_of: ../../daily/algorithm/SingleRailwayStack.hpp
---

## 問題

列 $P$ を左から順に 1 本の空スタックへ push する。途中で好きなときに先頭（top）を pop し、その値を出力列の末尾に付ける。全要素を 1 回ずつ push / pop して出力が $Q$ になるかを判定し、可能なら手順を返す。厳密に解く範囲では**必要な最小スタック容量**と、**全ての合法な push/pop 手順の個数**も求める。

重複値では「top が次の出力と一致すればすぐ pop」は必要十分でない。例えば $P=[0,1,0,2], Q=[0,2,1,0]$ は、最初の $0$ を取っておき、2 個目の $0$ を先に出すと成功する。最小容量は 3。

## 使用例

~~~cpp
#include "daily/algorithm/SingleRailwayStack.hpp"
#include <cassert>
#include <vector>
int main() {
    using T = eez::daily::SingleRailwayStack;
    std::vector<int> p{0,1,0,2}, q{0,2,1,0};
    auto r = T::solve(p,q);
    assert(r.state == T::State::feasible && r.min_peak == 3 && r.count_mod == 1);
    assert(r.fits_capacity(2) == false && r.fits_capacity(3) == true);
    std::vector<int> out;
    for (auto [action, source_id] : r.witness)
        if (action == T::Action::pop) out.push_back(p[source_id]);
    assert(out == q);
    // 重複 DP の上限を 3 にすると、この入力では「不可能」でなく「不明」。
    assert(T::solve(p,q,1000,3).state == T::State::unknown);
}
~~~

## API・結果

- `SingleRailwayStack::from_permutation(q, mod=998244353)`：入力が $[0,1,\ldots,N-1]$ の場合。`q` は出力したい元添字を並べた `vector<size_t>`。順列でない出力も含め、可否・容量・個数・手順は常に厳密。
- `SingleRailwayStack::solve(p,q, mod=998244353, duplicate_limit=96, cmp={})`：相異なる値の列、または重複のある列を受け取る。同じ型の列を用い、コピー可能な値を厳密弱順序 `cmp` で比較する。長さまたは多重集合が異なれば不可能。`mod` は正の 32 ビット符号なし整数（素数でなくてよい）。0 は例外 `std::invalid_argument`。
- `state` は `feasible`（手順あり）、`infeasible`（不可能と証明）、`unknown`（大きな重複入力で判定できず）。`unknown` を No として扱わない。
- `witness` の各ステップは `{Action::push / Action::pop, source_id}`。同じ値でも元の $P$ の添字で出現を区別する。成功時は常に $2N$ ステップ。
- `witness_peak` は返した手順で同時に積む最大個数。`min_peak` は**最小値が証明できたときだけ**値を持つ。
- `count_mod` は、成功する全ての push/pop 手順数の剰余。最小容量を達成する手順だけの個数ではない。法で 0 でも解がある場合があるので、可否は `state` を見る。数えていない場合は `nullopt`。
- `r.fits_capacity(h)` は容量 $h$ での可否を `optional<bool>` で返す。最小値が未計算でも、既知の手順が容量内なら `true`。判断材料がなければ `nullopt`。

**上限**：重複があれば $N\le\min(\texttt{duplicate_limit},160)$ のみ厳密 DP を用いる。上限を超えた場合は多重集合を確認してから貪欲を 1 回試し、成功時だけ実際の手順付きの `feasible` を返す（個数は未計算、容量も通常は上界）。失敗時は `unknown`。160 はメモリ・時間のための固定上限。重複がなければ上限は適用されない。

## 根拠

**全て相異なる場合**：次の出力が top にあれば、今 pop するしかない（新しく積むと、その要素を先に出さなければならない）。top にない間は次の入力を積むしかない。したがって、可能なら手順は一意であり、そのピークが最小容量。

**重複する場合**：$P[i,i+\ell)$ を処理し、下に既にある要素には手を付けず $Q[j,j+\ell)$ を出力する部分問題を考える。最初に積んだ $P_i$ の pop が、この区間内での $k$ 番目の出力（0 始まり）だとすると $P_i=Q_{j+k}$。その前に積んだ他の要素は全て先に pop されるから、2 つの独立な部分問題に分かれる。

1. $P[i+1,i+1+k)$ から $Q[j,j+k)$ を出す。この間は $P_i$ が底に 1 個残っている。
2. $P_i$ を pop した後に $P[i+k+1,i+\ell)$ から $Q[j+k+1,j+\ell)$ を出す。

両方が可能な各 $k$ について、子の最小容量を $h_1,h_2$ とすればその分割での最小容量は $\max(1+h_1,h_2)$。これを最小化し、選んだ分割を辿って手順を復元する。個数は子の個数の積を足し合わせる。各手順で最初の要素を pop する時点は一意なので、同じ値が何個あっても二重に数えない。空区間は容量 0、手順 1 通り。

## 計算量

$N$ を列長、$D$ を異なる値の数とし、対数は 1 以上とする。

| 入力 | 時間 | 領域 |
|---|---|---|
| 元添字の順列 | $O(N)$ | $O(N)$ |
| 一般のラベル、相異なる、または重複 DP 上限超過 | $O(N\log D)$（順序圧縮後は $O(N)$） | $O(N)$ |
| 上限内の重複列を厳密に解く | **$O(N^4)$** | **$O(N^3)$** |

重複 DP は大きな列を想定したアルゴリズムではない。区間長と入出力の開始位置で $O(N^3)$ 状態、それぞれで最初の要素の出力位置を $O(N)$ 通り試す。

## 検証

小さな二値・三値の列について push/pop 列そのものを全列挙し、出力別の手順数・最小ピークと照合する。全ての返却手順を元添字まで再生し、法 1・合成数・32 ビット上限、不可能と不明の区別も検査。全要素同値なら全手順数は Catalan 数なので、DP 上限でも独立に比較する。

## 対応する問題

[UVa 514 — Rails（公式問題 PDF）](https://onlinejudge.org/external/5/514.pdf) では車両が番号 $1,2,\ldots,N$ の順で入り、引き込み線は 1 本で容量制限はない。指定された出力順は重複のない順列なので、各番号から 1 を引いて `vector<size_t> q` に入れ、`SingleRailwayStack::from_permutation(q)` を呼べばよい。`state == SingleRailwayStack::State::feasible` なら `Yes`、それ以外は `No`。この順列用 API では `unknown` は生じない。

入力の 0 は車両番号ではなく、並べ方のブロックまたは全入力の終端である。出力は各ブロックの後に空行を置く。公式サンプルの 2 ブロック・3 順列から、空行を含む出力をローカルで照合した（オンライン提出ではない）。
