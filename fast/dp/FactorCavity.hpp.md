---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/factor_cavity.cpp
    title: tests/factor_cavity.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/dp/FactorCavity.hpp
  bundledCode: "#line 2 \"fast/dp/FactorCavity.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <vector>\n\nnamespace eez::fast::factor {\ntemplate<class\
    \ T>\nstruct Factor {\n    std::vector<int> scope;\n    std::vector<T> values;\
    \ // row-major in the supplied order, last axis fastest\n};\n\ntemplate<class\
    \ T>\nstruct Evaluation {\n    T total;\n    std::vector<std::vector<T>> marginal;\
    \ // [variable][value], unnormalized\n    std::vector<std::vector<T>> context;\
    \  // [factor][cell], excluding that factor\n};\n\n// Bucket elimination and its\
    \ division-free reverse pass. Both operations\n// of the semiring must be commutative.\
    \ Order is earliest variable first.\ntemplate<class Semiring>\nEvaluation<typename\
    \ Semiring::value_type> evaluate(\n    const std::vector<int>& arity,\n    const\
    \ std::vector<Factor<typename Semiring::value_type>>& factors,\n    const std::vector<int>&\
    \ order, Semiring ops, std::size_t cell_limit = 1u << 24) {\n    using T = typename\
    \ Semiring::value_type;\n    using Row = std::vector<T>;\n    using Size = std::size_t;\n\
    \    static_assert(!std::is_same_v<T,bool>, \"use an integer or wrapper for Boolean\
    \ values\");\n    const Size max = std::numeric_limits<int>::max();\n    if (arity.size()\
    \ >= max || factors.size() >= max-arity.size())\n        throw std::length_error(\"\
    too many variables or factors\");\n    int n = int(arity.size()), m = int(factors.size());\n\
    \    if (order.size() != arity.size()) throw std::invalid_argument(\"invalid order\"\
    );\n    auto charge = [cell_limit](Size& used,Size count) {\n        if (count\
    \ > cell_limit-used) throw std::length_error(\"cell limit exceeded\");\n     \
    \   used += count;\n    };\n\n    Size unary = 0, input = 0, messages = 0, axes\
    \ = 0;\n    std::vector<int> rank(n,-1), seen(n,-1);\n    for (int i = 0; i <\
    \ n; ++i) {\n        int v = order[i];\n        if (v < 0 || v >= n || rank[v]\
    \ != -1) throw std::invalid_argument(\"invalid order\");\n        rank[v] = i;\n\
    \        if (arity[v] <= 0) throw std::invalid_argument(\"invalid arity\");\n\
    \        charge(unary,arity[v]);\n    }\n    std::vector<std::vector<int>> buckets(n+1);\n\
    \    for (int i = 0; i < m; ++i) {\n        int first = n;\n        Size cells\
    \ = 1;\n        for (int v : factors[i].scope) {\n            if (v < 0 || v >=\
    \ n) throw std::out_of_range(\"invalid factor variable\");\n            if (seen[v]\
    \ == i) throw std::invalid_argument(\"duplicate factor variable\");\n        \
    \    seen[v] = i;\n            first = std::min(first,rank[v]);\n            if\
    \ (cells > cell_limit/arity[v]) throw std::length_error(\"factor too large\");\n\
    \            cells *= arity[v];\n        }\n        if (cells != factors[i].values.size())\
    \ throw std::invalid_argument(\"invalid table size\");\n        charge(input,cells);\n\
    \        buckets[first].push_back(i);\n    }\n\n    const T zero = ops.zero(),\
    \ one = ops.one();\n    Evaluation<T> out{zero,std::vector<Row>(n),std::vector<Row>(m)};\n\
    \    std::vector<Factor<T>> msg(n+1);\n    std::vector<Row> outside(n+1);\n  \
    \  auto table = [&](int f)->const Factor<T>& { return f < m ? factors[f] : msg[f-m];\
    \ };\n    auto adjoint = [&](int f)->Row& { return f < m ? out.context[f] : outside[f-m];\
    \ };\n    std::fill(seen.begin(),seen.end(),-1);\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int v = order[i];\n        seen[v] = i;\n        int next =\
    \ n;\n        Size area = 1;\n        for (int f : buckets[i]) for (int x : table(f).scope)\
    \ if (seen[x] != i) {\n            seen[x] = i;\n            if (area > cell_limit/arity[x])\
    \ throw std::length_error(\"separator too large\");\n            area *= arity[x];\n\
    \            next = std::min(next,rank[x]);\n            msg[i].scope.push_back(x);\n\
    \        }\n        if (area > cell_limit/arity[v]) throw std::length_error(\"\
    bag too large\");\n        charge(axes,msg[i].scope.size());\n        charge(messages,area);\n\
    \        msg[i].values.assign(area,zero);\n        outside[i].assign(area,zero);\n\
    \        out.marginal[v].assign(arity[v],zero);\n        buckets[next].push_back(m+i);\n\
    \    }\n    // Constant factors and disconnected components meet at one scalar\
    \ root.\n    msg[n].values.push_back(zero);\n    outside[n].push_back(one);\n\
    \    for (int f = 0; f < m; ++f) out.context[f].assign(factors[f].values.size(),zero);\n\
    \    std::vector<int> digit(n);\n    Row prefix;\n    std::vector<Size> index;\n\
    \    auto visit = [&](int i,bool reverse) {\n        const auto& list = buckets[i];\n\
    \        const auto& scope = msg[i].scope;\n        auto& values = msg[i].values;\n\
    \        const int v = i < n ? order[i] : -1;\n        const int count = v < 0\
    \ ? 1 : arity[v];\n        const Size degree = list.size();\n        prefix.assign(degree+1,one);\n\
    \        index.resize(degree);\n        for (int d = 0; d < count; ++d) {\n  \
    \          if (v >= 0) digit[v] = d;\n            for (Size j = 0; j < values.size();\
    \ ++j) {\n                // Project the same assignment into each factor's own\
    \ layout.\n                for (Size r = 0; r < degree; ++r) {\n             \
    \       const auto& a = table(list[r]);\n                    Size cell = 0;\n\
    \                    for (int x : a.scope) cell = cell*arity[x]+digit[x];\n  \
    \                  index[r] = cell;\n                    prefix[r+1] = ops.mul(prefix[r],a.values[cell]);\n\
    \                }\n                if (!reverse) values[j] = ops.add(values[j],prefix.back());\n\
    \                else {\n                    T suffix = outside[i][j];\n     \
    \               if (v >= 0) {\n                        auto& z = out.marginal[v][d];\n\
    \                        z = ops.add(z,ops.mul(prefix.back(),suffix));\n     \
    \               }\n                    for (Size r = degree; r-- > 0;) {\n   \
    \                     int f = list[r];\n                        auto& z = adjoint(f)[index[r]];\n\
    \                        z = ops.add(z,ops.mul(prefix[r],suffix));\n         \
    \               suffix = ops.mul(suffix,table(f).values[index[r]]);\n        \
    \            }\n                }\n                for (Size a = scope.size();\
    \ a-- > 0;) {\n                    int x = scope[a];\n                    if (++digit[x]\
    \ < arity[x]) break;\n                    digit[x] = 0;\n                }\n \
    \           }\n        }\n        if (v >= 0) digit[v] = 0;\n    };\n    for (int\
    \ i = 0; i <= n; ++i) visit(i,false);\n    out.total = msg[n].values.front();\n\
    \    for (int i = n; i >= 0; --i) visit(i,true);\n    return out;\n}\n} // namespace\
    \ eez::fast::factor\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/FactorCavity.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <type_traits>\n#include <vector>\n\nnamespace eez::fast::factor {\ntemplate<class\
    \ T>\nstruct Factor {\n    std::vector<int> scope;\n    std::vector<T> values;\
    \ // row-major in the supplied order, last axis fastest\n};\n\ntemplate<class\
    \ T>\nstruct Evaluation {\n    T total;\n    std::vector<std::vector<T>> marginal;\
    \ // [variable][value], unnormalized\n    std::vector<std::vector<T>> context;\
    \  // [factor][cell], excluding that factor\n};\n\n// Bucket elimination and its\
    \ division-free reverse pass. Both operations\n// of the semiring must be commutative.\
    \ Order is earliest variable first.\ntemplate<class Semiring>\nEvaluation<typename\
    \ Semiring::value_type> evaluate(\n    const std::vector<int>& arity,\n    const\
    \ std::vector<Factor<typename Semiring::value_type>>& factors,\n    const std::vector<int>&\
    \ order, Semiring ops, std::size_t cell_limit = 1u << 24) {\n    using T = typename\
    \ Semiring::value_type;\n    using Row = std::vector<T>;\n    using Size = std::size_t;\n\
    \    static_assert(!std::is_same_v<T,bool>, \"use an integer or wrapper for Boolean\
    \ values\");\n    const Size max = std::numeric_limits<int>::max();\n    if (arity.size()\
    \ >= max || factors.size() >= max-arity.size())\n        throw std::length_error(\"\
    too many variables or factors\");\n    int n = int(arity.size()), m = int(factors.size());\n\
    \    if (order.size() != arity.size()) throw std::invalid_argument(\"invalid order\"\
    );\n    auto charge = [cell_limit](Size& used,Size count) {\n        if (count\
    \ > cell_limit-used) throw std::length_error(\"cell limit exceeded\");\n     \
    \   used += count;\n    };\n\n    Size unary = 0, input = 0, messages = 0, axes\
    \ = 0;\n    std::vector<int> rank(n,-1), seen(n,-1);\n    for (int i = 0; i <\
    \ n; ++i) {\n        int v = order[i];\n        if (v < 0 || v >= n || rank[v]\
    \ != -1) throw std::invalid_argument(\"invalid order\");\n        rank[v] = i;\n\
    \        if (arity[v] <= 0) throw std::invalid_argument(\"invalid arity\");\n\
    \        charge(unary,arity[v]);\n    }\n    std::vector<std::vector<int>> buckets(n+1);\n\
    \    for (int i = 0; i < m; ++i) {\n        int first = n;\n        Size cells\
    \ = 1;\n        for (int v : factors[i].scope) {\n            if (v < 0 || v >=\
    \ n) throw std::out_of_range(\"invalid factor variable\");\n            if (seen[v]\
    \ == i) throw std::invalid_argument(\"duplicate factor variable\");\n        \
    \    seen[v] = i;\n            first = std::min(first,rank[v]);\n            if\
    \ (cells > cell_limit/arity[v]) throw std::length_error(\"factor too large\");\n\
    \            cells *= arity[v];\n        }\n        if (cells != factors[i].values.size())\
    \ throw std::invalid_argument(\"invalid table size\");\n        charge(input,cells);\n\
    \        buckets[first].push_back(i);\n    }\n\n    const T zero = ops.zero(),\
    \ one = ops.one();\n    Evaluation<T> out{zero,std::vector<Row>(n),std::vector<Row>(m)};\n\
    \    std::vector<Factor<T>> msg(n+1);\n    std::vector<Row> outside(n+1);\n  \
    \  auto table = [&](int f)->const Factor<T>& { return f < m ? factors[f] : msg[f-m];\
    \ };\n    auto adjoint = [&](int f)->Row& { return f < m ? out.context[f] : outside[f-m];\
    \ };\n    std::fill(seen.begin(),seen.end(),-1);\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int v = order[i];\n        seen[v] = i;\n        int next =\
    \ n;\n        Size area = 1;\n        for (int f : buckets[i]) for (int x : table(f).scope)\
    \ if (seen[x] != i) {\n            seen[x] = i;\n            if (area > cell_limit/arity[x])\
    \ throw std::length_error(\"separator too large\");\n            area *= arity[x];\n\
    \            next = std::min(next,rank[x]);\n            msg[i].scope.push_back(x);\n\
    \        }\n        if (area > cell_limit/arity[v]) throw std::length_error(\"\
    bag too large\");\n        charge(axes,msg[i].scope.size());\n        charge(messages,area);\n\
    \        msg[i].values.assign(area,zero);\n        outside[i].assign(area,zero);\n\
    \        out.marginal[v].assign(arity[v],zero);\n        buckets[next].push_back(m+i);\n\
    \    }\n    // Constant factors and disconnected components meet at one scalar\
    \ root.\n    msg[n].values.push_back(zero);\n    outside[n].push_back(one);\n\
    \    for (int f = 0; f < m; ++f) out.context[f].assign(factors[f].values.size(),zero);\n\
    \    std::vector<int> digit(n);\n    Row prefix;\n    std::vector<Size> index;\n\
    \    auto visit = [&](int i,bool reverse) {\n        const auto& list = buckets[i];\n\
    \        const auto& scope = msg[i].scope;\n        auto& values = msg[i].values;\n\
    \        const int v = i < n ? order[i] : -1;\n        const int count = v < 0\
    \ ? 1 : arity[v];\n        const Size degree = list.size();\n        prefix.assign(degree+1,one);\n\
    \        index.resize(degree);\n        for (int d = 0; d < count; ++d) {\n  \
    \          if (v >= 0) digit[v] = d;\n            for (Size j = 0; j < values.size();\
    \ ++j) {\n                // Project the same assignment into each factor's own\
    \ layout.\n                for (Size r = 0; r < degree; ++r) {\n             \
    \       const auto& a = table(list[r]);\n                    Size cell = 0;\n\
    \                    for (int x : a.scope) cell = cell*arity[x]+digit[x];\n  \
    \                  index[r] = cell;\n                    prefix[r+1] = ops.mul(prefix[r],a.values[cell]);\n\
    \                }\n                if (!reverse) values[j] = ops.add(values[j],prefix.back());\n\
    \                else {\n                    T suffix = outside[i][j];\n     \
    \               if (v >= 0) {\n                        auto& z = out.marginal[v][d];\n\
    \                        z = ops.add(z,ops.mul(prefix.back(),suffix));\n     \
    \               }\n                    for (Size r = degree; r-- > 0;) {\n   \
    \                     int f = list[r];\n                        auto& z = adjoint(f)[index[r]];\n\
    \                        z = ops.add(z,ops.mul(prefix[r],suffix));\n         \
    \               suffix = ops.mul(suffix,table(f).values[index[r]]);\n        \
    \            }\n                }\n                for (Size a = scope.size();\
    \ a-- > 0;) {\n                    int x = scope[a];\n                    if (++digit[x]\
    \ < arity[x]) break;\n                    digit[x] = 0;\n                }\n \
    \           }\n        }\n        if (v >= 0) digit[v] = 0;\n    };\n    for (int\
    \ i = 0; i <= n; ++i) visit(i,false);\n    out.total = msg[n].values.front();\n\
    \    for (int i = n; i >= 0; --i) visit(i,true);\n    return out;\n}\n} // namespace\
    \ eez::fast::factor\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/dp/FactorCavity.hpp
  requiredBy:
  - tests/factor_cavity.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/dp/FactorCavity.hpp
layout: document
title: "\u56E0\u5B50\u30B0\u30E9\u30D5\u306E\u5909\u6570\u6D88\u53BB\u30FB\u5468\u8FBA\
  \u5024\u30FB\u4E00\u56E0\u5B50\u7F6E\u63DB"
---

離散変数に値を割り当て、割り当てごとの因子の積を全割り当てについて足す。
ユーザー指定の順で変数を消去し、全体値・各変数の非正規化周辺値・
各因子を一つだけ別のテーブルで置き換えるための係数表を一括で計算する。
分布の重み付き数え上げ、制約付き配置、min-plus 上の最小コストなどに使える。
加算・乗算とも可換な半環を使い、除算は不要。

## API

`#include "fast/dp/FactorCavity.hpp"`、名前空間は `eez::fast::factor`。

- `Factor<T>{scope, values}`: 変数番号の列と、積に入れるテーブル。
  `scope` の順番で軸を並べ、最後の軸が最も速く変わる。
  例：状態数が3と2の軸を持つ `scope = {u,v}` なら `values[2*x+y]`
  が `(u,v)=(x,y)` に対応する。空スコープは1セルの定数、同じ変数を
  同一スコープに重複させることは不可。別因子が同じスコープを持つのは可。
- `evaluate(arity, factors, order, ops, cell_limit = 1u << 24)`:
  各 `arity[v]` は正。値の番号は `[0,arity[v])`、変数の番号は
  `[0,arity.size())`。 `order` は最初に消去する変数からの順列。
  自動で最適な順序を探さない。例えばスコープ内の全頂点同士を結んだ
  主グラフに [WidthOrder](https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html) を使って順序を探せる。
- 戻り値 `Evaluation<T>`: `total` は全体値、`marginal[v][x]` は
  変数 `v=x` を固定したときの全体値、`context[f][i]` は
  因子 `f` を積から除き、同因子のスコープをセル `i` の値に固定したときの全体値。
- 元と同じスコープで置換表 `g` を与えると、新しい全体値は
  `add` で集計した `mul(context[f][i], g[i])`。元の問題から独立に
  一つだけ差し替える問い合わせに限る。同時差し替えや累積更新では再計算が必要。

半環ポリシーは `using value_type = T` と `zero(), one(), add(T,T), mul(T,T)`
を提供する。加算は `zero()` を単位元、乗算は `one()` を単位元とする
可換モノイドで、乗算は加算に分配し `zero()` を吸収すること。
`T` はコピー・代入可能で `bool` 以外（論理演算は整数やラッパーで表現）。
全中間演算でオーバーフローを起こさないこと。孤立変数にも全ての値の
割り当てがあり、変数も因子も空なら全体値は `one()`。

`cell_limit` は (1)全変数の状態数の和、(2)全入力テーブルのセル数の和、
(3)全メッセージ出力テーブルのセル数の和、(4)全メッセージの軸数の和、
(5)各バッグの状態数の積、のそれぞれに独立にかける上限。
(3)(4) に仮想根は含まない。これはバイト数や実行時間の上限ではない。
サイズ制限違反は `std::length_error`、範囲外の因子内変数番号は
`std::out_of_range`、状態数・順列・重複軸・テーブル長の不正は
`std::invalid_argument`。変数数と因子数の和は `INT_MAX` 未満。

```cpp
#include "fast/dp/FactorCavity.hpp"
#include <cassert>
#include <vector>

struct Counts {
    using value_type = int;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a, int b) const { return a + b; }
    int mul(int a, int b) const { return a * b; }
};
int main() {
    // 隣接する2頂点の独立集合。頂点0を選ぶ重みは2。
    using namespace eez::fast::factor;
    const std::vector<Factor<int>> factors{ { {0,1}, {1,1,1,0} }, { {0}, {1,2} } };
    auto a = evaluate({2,2}, factors, {0,1}, Counts{});
    assert(a.total == 4 && a.marginal[0][1] == 2);
    // 頂点0を選ぶ重みだけを5に差し替える。
    assert(a.context[1][0] + 5 * a.context[1][1] == 7);
}
```

## 仕組みと計算量

各因子を、そのスコープ内で最も早く消去する変数のバケットに入れる。
各バケットでは、残す軸を固定し、消去変数について因子の積を足し合わせる。
できたメッセージは残りの軸の最も早い変数に渡す。
定数因子や互いに独立な成分の最後のメッセージはスカラーの仮想根で掛け合わせる。

逆順の走査は、仮想根の外側を `one()` として始める。
バッグの各割り当てに対し、半環の接頭積と接尾積（外側値を含む）で
任意の1因子だけを外した積を作り、因子の対応セルに加える。
これが因子に対する外側値で、メッセージなら子バケットへ伝わる。
全因子を含む積に外側値を掛ければ変数の周辺値になる。
どの寄与も除算なしに構成するので、ゼロの入力や零因子があっても使える。

バケット `b`（仮想根を含む）の状態数の積を `A_b`、
バケット内の各因子またはメッセージについて `1 + 軸数` を足した値を `D_b` とする。
索引への射影を含む時間は `O(n + m + Σ_b A_b (1+D_b))`。
追加メモリは変数・因子の管理情報、周辺値、因子コンテキスト、
各メッセージの軸と内外テーブルの総和に比例する。
バッグの全割り当て表は保存しないが、幅と各軸の状態数の積が時間を左右する。

## 実測

Linux、GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、3シードの中央値。
二値の重み付き独立集合数を 998244353 で計算し、元の問題に対する独立した
単項因子の置換を、毎回の専用転送DPによる再計算と比較した。

| 入力 | 汎用の全因子コンテキスト | 専用DP・全単項コンテキスト | 置換ごとに専用DPを再計算 |
| --- | ---: | ---: | ---: |
| 20万頂点の鎖、80置換 | 0.188 s（約123 MiB） | 0.00966 s | 0.167 s |
| 5×2000の格子、200置換 | 0.0562 s（約11.2 MiB） | 0.00225 s | 0.104 s |
| 4×10000の格子、100置換 | 0.130 s（約34.3 MiB） | 0.00632 s | 0.102 s |

汎用側は二項因子も含む全てを前計算し、表の置換は前計算後に
数マイクロ秒の内積でまとめて答えた。専用側の全単項コンテキストは
二項因子の差し替えに対応せず、単項だけでよければ大幅に速い。
全体値を1回求めるだけなら、専用DPはどの例でも約0.7〜2.5 ms。
このヘッダは高速な専用DPの代替ではなく、固定モデルの多数の
因子表を入力し、各因子に対する内値・外値を求める場合に使います。
