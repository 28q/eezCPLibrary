---
title: 無制約の局所最小化 L-BFGS
documentation_of: ../../daily/optimization/LimitedMemoryBFGS.hpp
---

## 問題

多変数の滑らかな実関数について、指定した初期点から目的関数と勾配を評価し、
目的関数が小さくなる点を求める。密な Hessian 行列を持たずに、最近の更新履歴を利用する。

## API

- `limited_memory_bfgs(evaluate,initial,options)`:
  初期点の long double ベクトルと、点を受け取って LBFGSEvaluation{value,gradient} を返す関数を渡す。
  勾配は点と同じ長さ。不正な長さやオプション、非有限な初期点は std::invalid_argument。
- LBFGSOptions: memory（保持する曲率ペア数、0 なら最急降下）、max_iterations（採用更新数の上限）、
  max_backtracks（一方向あたりの直線探索の試行上限）、gradient_tolerance（絶対停止閾値）、
  initial_step（直線探索の初期刻み）、armijo（減少条件の係数）。
- 結果は採用した最後の x、その value、gradient_norm、iterations、evaluations と status。
  converged は勾配ノルムが許容以下。iteration_limit は更新上限。
  line_search_failed は有効な下降ステップを採用できず、breakdown は初期評価や下降方向の数値異常。

直線探索で非有限な評価は不採用として刻みを縮める。評価関数が投げた例外はそのまま伝わる。
曲率が十分に正でない履歴は保存しない。制約付き・非滑らかな最適化や、大域最適性の判定には使わない。
この実装の直線探索は Armijo による減少条件であり、Wolfe 条件の探索ではない。

## 計算量

変数数 \\(N\\)、保存する履歴数 \\(M\\)、直線探索一方向の試行上限 \\(B\\) として、
一更新の付帯処理は $O(N(M+B))$。保存領域は基本状態と履歴1件につき、それぞれ $O(N)$。
評価関数は一更新で最大 \\(2B\\) 回（履歴を捨てて最急降下で再試行する場合を含む）。
初期点の評価は一回。

[Liu・Nocedal の L-BFGS 論文](https://users.iems.northwestern.edu/~nocedal/PDFfiles/limited-memory.pdf) の
履歴を有限個だけ使う逆 Hessian 近似に基づく。

## 使用例

~~~cpp
#include "daily/optimization/LimitedMemoryBFGS.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto r=limited_memory_bfgs([](const std::vector<long double>& x) {
        const auto dx=x[0]-3,dy=x[1]+2;
        return LBFGSEvaluation{dx*dx+dy*dy,{2*dx,2*dy}};
    },{0,0});
    assert(r.status==LBFGSStatus::converged&&std::abs(r.x[0]-3)<1e-10L);
}
~~~
