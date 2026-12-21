---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_games_and_forests.cpp
    title: tests/daily_graph_games_and_forests.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/GraphGameRetrograde.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphGameRetrograde.hpp
  bundledCode: "#line 2 \"daily/graph/GraphGameRetrograde.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GraphGameRetrograde.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nenum class GraphGameOutcome\
    \ { draw, win, lose };\nstruct GraphGameState {\n    GraphGameOutcome outcome=GraphGameOutcome::draw;\n\
    \    int plies=-1;  // A winner minimizes termination time, a loser maximizes\
    \ it.\n    int next=-1;\n};\n\ninline std::vector<GraphGameState> solve_graph_game(const\
    \ std::vector<std::vector<int>>& graph) {\n    using Size=std::size_t;\n    if\
    \ (graph.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"game graph size\");\n    const int n=static_cast<int>(graph.size());\n\
    \    using Outcome=GraphGameOutcome;\n    std::vector<GraphGameState> ans(n);\n\
    \    std::vector<std::vector<int>> reverse(n);\n    std::vector<Size> remaining(n);\n\
    \    std::vector<int> queue;\n    for (int u=0;u<n;++u) {\n        remaining[u]=graph[u].size();\n\
    \        if (!remaining[u]) { ans[u]={Outcome::lose,0,-1}; queue.push_back(u);\
    \ }\n        for (int v:graph[u]) {\n            if (v<0 || v>=n) throw std::out_of_range(\"\
    game graph edge\");\n            reverse[v].push_back(u);\n        }\n    }\n\
    \    for (Size i=0;i<queue.size();++i) {\n        const int v=queue[i];\n    \
    \    for (int u:reverse[v]) if (ans[u].outcome==Outcome::draw) {\n           \
    \ if (ans[v].outcome==Outcome::lose) {\n                ans[u]={Outcome::win,ans[v].plies+1,v};\n\
    \                queue.push_back(u);\n            } else if (--remaining[u]==0)\
    \ {\n                ans[u]={Outcome::lose,ans[v].plies+1,v};\n              \
    \  queue.push_back(u);\n            }\n        }\n    }\n    for (int u=0;u<n;++u)\
    \ if (ans[u].outcome==Outcome::draw)\n        for (int v:graph[u]) if (ans[v].outcome==Outcome::draw)\
    \ { ans[u].next=v; break; }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphGameRetrograde.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/GraphGameRetrograde.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nenum class GraphGameOutcome\
    \ { draw, win, lose };\nstruct GraphGameState {\n    GraphGameOutcome outcome=GraphGameOutcome::draw;\n\
    \    int plies=-1;  // A winner minimizes termination time, a loser maximizes\
    \ it.\n    int next=-1;\n};\n\ninline std::vector<GraphGameState> solve_graph_game(const\
    \ std::vector<std::vector<int>>& graph) {\n    using Size=std::size_t;\n    if\
    \ (graph.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"game graph size\");\n    const int n=static_cast<int>(graph.size());\n\
    \    using Outcome=GraphGameOutcome;\n    std::vector<GraphGameState> ans(n);\n\
    \    std::vector<std::vector<int>> reverse(n);\n    std::vector<Size> remaining(n);\n\
    \    std::vector<int> queue;\n    for (int u=0;u<n;++u) {\n        remaining[u]=graph[u].size();\n\
    \        if (!remaining[u]) { ans[u]={Outcome::lose,0,-1}; queue.push_back(u);\
    \ }\n        for (int v:graph[u]) {\n            if (v<0 || v>=n) throw std::out_of_range(\"\
    game graph edge\");\n            reverse[v].push_back(u);\n        }\n    }\n\
    \    for (Size i=0;i<queue.size();++i) {\n        const int v=queue[i];\n    \
    \    for (int u:reverse[v]) if (ans[u].outcome==Outcome::draw) {\n           \
    \ if (ans[v].outcome==Outcome::lose) {\n                ans[u]={Outcome::win,ans[v].plies+1,v};\n\
    \                queue.push_back(u);\n            } else if (--remaining[u]==0)\
    \ {\n                ans[u]={Outcome::lose,ans[v].plies+1,v};\n              \
    \  queue.push_back(u);\n            }\n        }\n    }\n    for (int u=0;u<n;++u)\
    \ if (ans[u].outcome==Outcome::draw)\n        for (int v:graph[u]) if (ans[v].outcome==Outcome::draw)\
    \ { ans[u].next=v; break; }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/GraphGameRetrograde.hpp
  requiredBy:
  - tests/daily_graph_games_and_forests.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/GraphGameRetrograde.hpp
layout: document
title: "\u6709\u5411\u30B2\u30FC\u30E0\u30B0\u30E9\u30D5\u306E\u52DD\u6557\u3068\u624B\
  \u6570"
---

有向グラフ上で交互に現在頂点を行き先へ移すゲームに対し、各開始頂点から手番側が勝ち・負け・引き分けのいずれかを求める。

行き先がないプレイヤーが負け、無限に続けば引き分けとする。引き分け頂点からは両プレイヤーが引き分けを維持できる。勝てる側は勝利までの手数を最小にし、負ける側は敗北までの手数を最大にする。

## 問題例

手を往復できるボードゲームで、開始マスごとに先手が勝てるか、最短で何手か、引き分けなら維持する手を求める。

## API

`solve_graph_game(graph)` に有向隣接リストを渡す。
頂点順の結果列を返す。空グラフは空列。自己ループ・平行辺を許し、範囲外の行き先は `std::out_of_range`、頂点数が `INT_MAX` を超える場合は `std::length_error`。

- `outcome`: 手番側の `win, lose, draw`。
- `plies`: この手数規則で終局までにかかる遷移回数（1 プレイヤーの移動を 1 手と数える）。終局頂点は 0、引き分けは `-1`。
- `next`: 次に移動する頂点 ID（辺 ID ではない）。勝ちでは最短で勝つ遷移、負けでは最長まで粘る遷移、引き分けでは引き分けを維持する遷移を一つ返す。終局頂点では `-1`。勝ち・負けの同着時に最小 ID となる保証はない。引き分けでは入力の隣接リストで最初に現れる引き分け頂点を選ぶ。

## 計算量

時間・領域 $O(N+M)$。終局を負けと置き、逆辺を用いて確定手数の昇順に伝播する。負けに進める頂点は勝ち、全ての行き先が勝ちに確定した頂点は負け、残りは引き分け。

```cpp
#include "daily/graph/GraphGameRetrograde.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1,2},{},{2} };
    auto a=eez::daily::solve_graph_game(g);
    using O=eez::daily::GraphGameOutcome;
    return !(a[0].outcome==O::win && a[0].plies==1 && a[2].outcome==O::draw);
}
```
