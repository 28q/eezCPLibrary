---
title: 行全体・列全体の反転で二値盤面を合わせる最小料金
documentation_of: ../../daily/algorithm/RowColumnTogglePlan.hpp
---

$H$ 行 $W$ 列の二値盤面 $P,Q$ と各行・列の反転料金が与えられる。1 手で **行全体または列全体を 1 本だけ** 選び、その全マスの $0,1$ を入れ替える。$P$ を $Q$ にできるかを判定し、可能なら **最小料金** と反転する行・列を求める。最小料金が同じなら手数も最小にする。

位置が指定された $K$ マスだけを合わせる版もある。指定のないマスは自由に変わってよく、盤面全体を用意する必要はない。長方形の四隅だけを反転する操作には [RectangleCornerFlips](RectangleCornerFlips.hpp.html) を使う。

## 例：1 手よりも無料の 3 手が安い

上段だけを `00` から `11` に変える。上段の反転料金が 10、他はすべて無料なら、下段と 2 列を反転すればよい。「最小手数」が欲しい場合は料金を省略する。

~~~cpp
#include "daily/algorithm/RowColumnTogglePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using F = eez::daily::RowColumnTogglePlan;
    const F::Board p = {"00", "00"}, q = {"11", "00"};
    const std::vector<F::Price> rp = {10, 0}, cp = {0, 0};
    auto best = F::solve(p, q, rp, cp);
    assert(best && best->cost == 0 && best->moves == 3);
    assert(best->rows[1] && best->cols[0] && best->cols[1]);
    assert(best->apply_to(p) == q);
    assert(F::solve(p, q)->moves == 1);

    // 2 マスだけを指定。列 0 を反転すれば両方を満たす。
    const std::vector<F::Cell> cells = { {0, 0, false, true}, {2, 0, true, false} };
    auto partial = F::solve_observed(3, 4, cells);
    assert(partial && partial->moves == 1 && partial->cols[0]);
    assert(!partial->after(2, 0, true));
}
~~~

## API

名前空間は `eez::daily`、以下 `F = RowColumnTogglePlan`。添字は 0 始まり。

| 呼び出し | 結果 |
|---|---|
| `F::solve(p,q[,row_prices,col_prices])` | `vector<string>` の盤面全体を合わせる。各行は `'0','1'` のみ。 |
| `F::solve_observed(h,w,cells[,row_prices,col_prices])` | `Cell{row,col,before,after}` の指定箇所のみを合わせる。同じマスの記録は開始値・終了値とも一致する必要がある。 |
| `plan.cost` / `plan.moves` | 最小料金（`uint64_t`）と、その料金での最小手数。 |
| `plan.rows[i]` / `plan.cols[j]` | 選んだ行・列が 1 のフラグ配列。各 1 本を一度ずつ、任意順で反転する。 |
| `plan.after(i,j,before)` / `plan.apply_to(p)` | 指定マスの反転後の値を $O(1)$ で求める／全盤面に適用したコピーを返す。 |

両方の構成関数とも `optional<Plan>` を返す。到達不能・盤面の形の不一致・同一マスの記録の矛盾は `nullopt`。料金は `uint64_t` で $0$ も可。料金列は行・列別に省略または空なら一律 1。非空ならそれぞれ長さ $H,W$ が必要。空盤面は 0 手。疎な版では $0\times W$ も明示できる。

不揃いな行、二値でない文字、料金列の長さの誤りは `invalid_argument`、範囲外の観測座標は `out_of_range`。形を表現できない場合は `length_error`。到達可能だが **最小料金** が `uint64_t` に収まらない場合に限り、料金計算は `overflow_error` となる。

## なぜ最小になるか

行 $i$ を反転するかを $r_i$、列 $j$ を反転するかを $c_j$、マスの変更の要否を $d_{ij}=[P_{ij}\ne Q_{ij}]$ とする。操作は交換可能で、同じ線を 2 回反転しても元に戻る。非負料金なので 2 回ずつ除いてよく、必要十分条件は各指定マスで $r_i\oplus c_j=d_{ij}$ となること。

- **全マスを指定する場合：** $r_0=0$ と仮定すると、第 0 行から全 $c_j$ が、第 0 列から全 $r_i$ が決まる。残りのマスをすべて検算する。もう一つの候補は全行・全列の選択を同時に反転したものだけ。
- **一部だけの場合：** 指定マスを介してつながる行・列の集合ごとに、最初の 1 本を選ばないと仮定し、反転の要否を伝播する。途中で食い違えば、最初の選択を逆にしても食い違いは消えない。矛盾がなければ各集合で可能なのは得られた選択とその反対の 2 通り。集合間で操作する線は重ならないので、各集合で（料金、手数）の順に小さい方を採用すれば全体でも最小。指定マスに触れない線は反転しない。

全盤面版は入力検証を含め $O(HW+H+W)$ 時間、入力を除いて $O(H+W)$ 空間（非空盤面なら時間は $O(HW)$）。疎な版は $O(H+W+K)$ 時間・空間で、$HW$ 個のマスは確保しない。ただし行・列の本数自体に比例する領域は必要。
