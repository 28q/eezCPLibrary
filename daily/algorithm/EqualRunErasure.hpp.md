---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_equal_run_erasure.cpp
    title: tests/daily_equal_run_erasure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualRunErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualRunErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct EqualRunErasureMove { std::size_t\
    \ l, r; }; // erase all still-live original positions in [l,r)\nstruct EqualRunErasurePlan\
    \ {\n    std::size_t minimum = 0;\n    std::vector<std::size_t> kept; // original\
    \ positions spelling the target, in order\n    std::vector<EqualRunErasureMove>\
    \ moves;\n};\n\nnamespace equal_run_erasure_detail {\nusing U = std::size_t;\n\
    using C = std::uint32_t;\ninline constexpr C inf = std::numeric_limits<C>::max();\n\
    inline U cells(U rows, U stride) {\n    if (rows > std::vector<C>{}.max_size()/stride)\
    \ throw std::length_error(\"equal-run erasure DP\");\n    return rows*stride;\n\
    }\ntemplate<bool plan, class P, class Q, class Eq>\nstd::optional<EqualRunErasurePlan>\
    \ solve(const P& p, const Q& q, Eq& eq) {\n    const U original=p.size(), m=q.size();\n\
    \    if (m>original) return std::nullopt;\n    if (original>=inf) throw std::length_error(\"\
    equal-run erasure sequence\");\n    U matched=0;\n    for (U i=0;i<original &&\
    \ matched<m;++i) if (eq(p[i],q[matched])) ++matched;\n    if (matched!=m) return\
    \ std::nullopt; // survivors must be a subsequence\n    EqualRunErasurePlan out;\n\
    \    if (original==m) {\n        if constexpr (plan) { out.kept.resize(m); std::iota(out.kept.begin(),out.kept.end(),U{0});\
    \ }\n        return out;\n    }\n\n    // With an empty target and one or two\
    \ equivalence classes, the remaining\n    // runs alternate. Erase odd-indexed\
    \ runs, then all of the first class.\n    if (!m) {\n        U runs=1, second=0;\n\
    \        bool binary=true;\n        for (U i=1;i<original;++i) if (!eq(p[i-1],p[i]))\
    \ {\n            ++runs;\n            if (runs==2) second=i;\n            else\
    \ if (!eq(p[i],p[(runs&1)?0:second])) { binary=false; break; }\n        }\n  \
    \      if (binary) {\n            out.minimum=runs/2+1;\n            if constexpr\
    \ (plan) {\n                out.moves.reserve(out.minimum);\n                U\
    \ start=0;\n                bool erase=false;\n                for (U i=1;i<=original;++i)\
    \ if (i==original || !eq(p[i-1],p[i])) {\n                    if (erase) out.moves.push_back({start,i});\n\
    \                    start=i; erase=!erase;\n                }\n             \
    \   out.moves.push_back({0,original});\n            }\n            return out;\n\
    \        }\n    }\n\n    // For empty targets only: adjacent equivalent copies\
    \ may be erased together without loss.\n    std::vector<U> run;\n    if (!m) for\
    \ (U i=0;i<original;++i)\n        if (!i || !eq(p[i-1],p[i])) run.push_back(i);\n\
    \    const U n=m?original:run.size(), R=n-m, stride=R+1;\n    auto pos=[&](U i)->U\
    \ { return m?i:(i==n?original:run[i]); };\n    std::vector<C> clear(cells(n+1,stride));\n\
    \    auto d=[&](U l,U r)->C& { return clear[l*stride+(r-l)]; };\n    for (U len=1;len<=R;++len)\
    \ for (U l=0;l<=n-len;++l) {\n        const U r=l+len;\n        C ans=1+d(l+1,r);\n\
    \        for (U k=l+1;k<r;++k)\n            if (eq(p[pos(l)],p[pos(k)])) ans=std::min(ans,d(l+1,k)+d(k,r));\n\
    \        d(l,r)=ans;\n    }\n\n    // After t kept items, x erased items mean\
    \ that exactly t+x input items were consumed.\n    U last=0;\n    std::vector<C>\
    \ prev_choice;\n    if (m) {\n        if constexpr (plan) prev_choice.resize(cells(m,stride));\n\
    \        std::vector<C> old(stride,inf), next(stride,inf); old[0]=0;\n       \
    \ for (U t=0;t<m;++t) {\n            std::fill(next.begin(),next.end(),inf);\n\
    \            for (U y=0;y<=R;++y) if (eq(p[t+y],q[t])) {\n                for\
    \ (U x=0;x<=y;++x) if (old[x]!=inf) {\n                    const C cost=old[x]+d(t+x,t+y);\n\
    \                    if (cost<next[y]) {\n                        next[y]=cost;\n\
    \                        if constexpr (plan) prev_choice[t*stride+y]=static_cast<C>(x);\n\
    \                    }\n                }\n            }\n            old.swap(next);\n\
    \        }\n        C best=inf;\n        for (U y=0;y<=R;++y) if (old[y]!=inf)\
    \ {\n            const C cost=old[y]+d(m+y,n);\n            if (cost<best) { best=cost;\
    \ last=y; }\n        }\n        out.minimum=best;\n    } else out.minimum=d(0,n);\n\
    \n    if constexpr (plan) {\n        out.kept.resize(m);\n        for (U t=m;t>0;--t)\
    \ {\n            out.kept[t-1]=(t-1)+last;\n            last=prev_choice[(t-1)*stride+last];\n\
    \        }\n        struct Task { U l,r,head; }; // surviving positions from head\
    \ through l merge at l's erasure\n        std::vector<Task> stack;\n        auto\
    \ gap=[&](U l,U r) {\n            if (l<r) stack.push_back({l,r,l});\n       \
    \     while (!stack.empty()) {\n                const auto [a,b,head]=stack.back();\
    \ stack.pop_back();\n                if (d(a,b)==1+d(a+1,b)) {\n             \
    \       out.moves.push_back({pos(head),pos(a+1)});\n                    if (a+1<b)\
    \ stack.push_back({a+1,b,a+1});\n                } else {\n                  \
    \  U k=a+1;\n                    while (k<b && (!eq(p[pos(a)],p[pos(k)]) || d(a+1,k)+d(k,b)!=d(a,b)))\
    \ ++k;\n                    if (k==b) throw std::logic_error(\"equal-run erasure\
    \ reconstruction\");\n                    stack.push_back({k,b,head}); // prefix\
    \ joins k after its separating gap is gone\n                    if (a+1<k) stack.push_back({a+1,k,a+1});\n\
    \                }\n            }\n        };\n        U left=0;\n        for\
    \ (U keep:out.kept) { gap(left,keep); left=keep+1; }\n        gap(left,n);\n \
    \   }\n    return out;\n}\n} // namespace equal_run_erasure_detail\n\n// A move\
    \ erases any nonempty equal-valued consecutive block (not necessarily a maximal\
    \ run).\n// nullopt iff q is not a subsequence of p. Eq must be an equivalence\
    \ relation.\ntemplate<class P,class Q,class Eq=std::equal_to<>>\nstd::optional<std::size_t>\
    \ minimum_equal_run_erasures(const P& p,const Q& q,Eq eq={}) {\n    const auto\
    \ x=equal_run_erasure_detail::solve<false>(p,q,eq);\n    if (!x) return std::nullopt;\n\
    \    return x->minimum;\n}\ntemplate<class P,class Q,class Eq=std::equal_to<>>\n\
    std::optional<EqualRunErasurePlan> equal_run_erasure_plan(const P& p,const Q&\
    \ q,Eq eq={}) {\n    return equal_run_erasure_detail::solve<true>(p,q,eq);\n}\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualRunErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualRunErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct EqualRunErasureMove { std::size_t\
    \ l, r; }; // erase all still-live original positions in [l,r)\nstruct EqualRunErasurePlan\
    \ {\n    std::size_t minimum = 0;\n    std::vector<std::size_t> kept; // original\
    \ positions spelling the target, in order\n    std::vector<EqualRunErasureMove>\
    \ moves;\n};\n\nnamespace equal_run_erasure_detail {\nusing U = std::size_t;\n\
    using C = std::uint32_t;\ninline constexpr C inf = std::numeric_limits<C>::max();\n\
    inline U cells(U rows, U stride) {\n    if (rows > std::vector<C>{}.max_size()/stride)\
    \ throw std::length_error(\"equal-run erasure DP\");\n    return rows*stride;\n\
    }\ntemplate<bool plan, class P, class Q, class Eq>\nstd::optional<EqualRunErasurePlan>\
    \ solve(const P& p, const Q& q, Eq& eq) {\n    const U original=p.size(), m=q.size();\n\
    \    if (m>original) return std::nullopt;\n    if (original>=inf) throw std::length_error(\"\
    equal-run erasure sequence\");\n    U matched=0;\n    for (U i=0;i<original &&\
    \ matched<m;++i) if (eq(p[i],q[matched])) ++matched;\n    if (matched!=m) return\
    \ std::nullopt; // survivors must be a subsequence\n    EqualRunErasurePlan out;\n\
    \    if (original==m) {\n        if constexpr (plan) { out.kept.resize(m); std::iota(out.kept.begin(),out.kept.end(),U{0});\
    \ }\n        return out;\n    }\n\n    // With an empty target and one or two\
    \ equivalence classes, the remaining\n    // runs alternate. Erase odd-indexed\
    \ runs, then all of the first class.\n    if (!m) {\n        U runs=1, second=0;\n\
    \        bool binary=true;\n        for (U i=1;i<original;++i) if (!eq(p[i-1],p[i]))\
    \ {\n            ++runs;\n            if (runs==2) second=i;\n            else\
    \ if (!eq(p[i],p[(runs&1)?0:second])) { binary=false; break; }\n        }\n  \
    \      if (binary) {\n            out.minimum=runs/2+1;\n            if constexpr\
    \ (plan) {\n                out.moves.reserve(out.minimum);\n                U\
    \ start=0;\n                bool erase=false;\n                for (U i=1;i<=original;++i)\
    \ if (i==original || !eq(p[i-1],p[i])) {\n                    if (erase) out.moves.push_back({start,i});\n\
    \                    start=i; erase=!erase;\n                }\n             \
    \   out.moves.push_back({0,original});\n            }\n            return out;\n\
    \        }\n    }\n\n    // For empty targets only: adjacent equivalent copies\
    \ may be erased together without loss.\n    std::vector<U> run;\n    if (!m) for\
    \ (U i=0;i<original;++i)\n        if (!i || !eq(p[i-1],p[i])) run.push_back(i);\n\
    \    const U n=m?original:run.size(), R=n-m, stride=R+1;\n    auto pos=[&](U i)->U\
    \ { return m?i:(i==n?original:run[i]); };\n    std::vector<C> clear(cells(n+1,stride));\n\
    \    auto d=[&](U l,U r)->C& { return clear[l*stride+(r-l)]; };\n    for (U len=1;len<=R;++len)\
    \ for (U l=0;l<=n-len;++l) {\n        const U r=l+len;\n        C ans=1+d(l+1,r);\n\
    \        for (U k=l+1;k<r;++k)\n            if (eq(p[pos(l)],p[pos(k)])) ans=std::min(ans,d(l+1,k)+d(k,r));\n\
    \        d(l,r)=ans;\n    }\n\n    // After t kept items, x erased items mean\
    \ that exactly t+x input items were consumed.\n    U last=0;\n    std::vector<C>\
    \ prev_choice;\n    if (m) {\n        if constexpr (plan) prev_choice.resize(cells(m,stride));\n\
    \        std::vector<C> old(stride,inf), next(stride,inf); old[0]=0;\n       \
    \ for (U t=0;t<m;++t) {\n            std::fill(next.begin(),next.end(),inf);\n\
    \            for (U y=0;y<=R;++y) if (eq(p[t+y],q[t])) {\n                for\
    \ (U x=0;x<=y;++x) if (old[x]!=inf) {\n                    const C cost=old[x]+d(t+x,t+y);\n\
    \                    if (cost<next[y]) {\n                        next[y]=cost;\n\
    \                        if constexpr (plan) prev_choice[t*stride+y]=static_cast<C>(x);\n\
    \                    }\n                }\n            }\n            old.swap(next);\n\
    \        }\n        C best=inf;\n        for (U y=0;y<=R;++y) if (old[y]!=inf)\
    \ {\n            const C cost=old[y]+d(m+y,n);\n            if (cost<best) { best=cost;\
    \ last=y; }\n        }\n        out.minimum=best;\n    } else out.minimum=d(0,n);\n\
    \n    if constexpr (plan) {\n        out.kept.resize(m);\n        for (U t=m;t>0;--t)\
    \ {\n            out.kept[t-1]=(t-1)+last;\n            last=prev_choice[(t-1)*stride+last];\n\
    \        }\n        struct Task { U l,r,head; }; // surviving positions from head\
    \ through l merge at l's erasure\n        std::vector<Task> stack;\n        auto\
    \ gap=[&](U l,U r) {\n            if (l<r) stack.push_back({l,r,l});\n       \
    \     while (!stack.empty()) {\n                const auto [a,b,head]=stack.back();\
    \ stack.pop_back();\n                if (d(a,b)==1+d(a+1,b)) {\n             \
    \       out.moves.push_back({pos(head),pos(a+1)});\n                    if (a+1<b)\
    \ stack.push_back({a+1,b,a+1});\n                } else {\n                  \
    \  U k=a+1;\n                    while (k<b && (!eq(p[pos(a)],p[pos(k)]) || d(a+1,k)+d(k,b)!=d(a,b)))\
    \ ++k;\n                    if (k==b) throw std::logic_error(\"equal-run erasure\
    \ reconstruction\");\n                    stack.push_back({k,b,head}); // prefix\
    \ joins k after its separating gap is gone\n                    if (a+1<k) stack.push_back({a+1,k,a+1});\n\
    \                }\n            }\n        };\n        U left=0;\n        for\
    \ (U keep:out.kept) { gap(left,keep); left=keep+1; }\n        gap(left,n);\n \
    \   }\n    return out;\n}\n} // namespace equal_run_erasure_detail\n\n// A move\
    \ erases any nonempty equal-valued consecutive block (not necessarily a maximal\
    \ run).\n// nullopt iff q is not a subsequence of p. Eq must be an equivalence\
    \ relation.\ntemplate<class P,class Q,class Eq=std::equal_to<>>\nstd::optional<std::size_t>\
    \ minimum_equal_run_erasures(const P& p,const Q& q,Eq eq={}) {\n    const auto\
    \ x=equal_run_erasure_detail::solve<false>(p,q,eq);\n    if (!x) return std::nullopt;\n\
    \    return x->minimum;\n}\ntemplate<class P,class Q,class Eq=std::equal_to<>>\n\
    std::optional<EqualRunErasurePlan> equal_run_erasure_plan(const P& p,const Q&\
    \ q,Eq eq={}) {\n    return equal_run_erasure_detail::solve<true>(p,q,eq);\n}\n\
    \n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualRunErasure.hpp
  requiredBy:
  - tests/daily_equal_run_erasure.cpp
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualRunErasure.hpp
layout: document
title: "\u540C\u3058\u5024\u306E\u9023\u7D9A\u533A\u9593\u3092\u6D88\u3057\u3066\u76EE\
  \u6A19\u5217\u306B\u3059\u308B\u6700\u5C0F\u624B\u6570"
---

列 $P,Q$ が与えられる。一手で、**現在の列で**同じ値だけが連続する空でない区間を一つ選び、その区間を削除する。$P$ から $Q$ に到達できるか、可能なら最小手数とその手順を求める。区間は極大でなくてよい。例えば `aaaa → aa` は 1 手で、`abbba → aa` も 1 手。

`abab → b` の最短列は `abab → aab → b` の **2 手**。最初の `b` を残すように決め打つと 3 手かかるため、目標をどの添字に対応させるかも最適化する。$Q$ を空にした場合は [Codeforces 1132F: Clear the String](https://codeforces.com/problemset/problem/1132/F) に対応する。

## API

名前空間は `eez::daily`。両入力には `size()` と 0 始まりの添字アクセスが必要。値は比較できればよく、大小比較やハッシュは不要。オプションの `eq(a,b)` は同値関係で、$P$ 同士・$P,Q$ 間に共通に適用する。既定は `==`。

- `minimum_equal_run_erasures(p,q[,eq])`：最小手数を `std::optional<std::size_t>` で返す。
- `equal_run_erasure_plan(p,q[,eq])`：`minimum`、残す元添字 `kept`、最短手順 `moves` を返す。各手 `{l,r}` の意味は「**元の**半開区間 $[l,r)$ に、今なお残っている全要素を削除する」。前の手で消えた要素は数えない。動的に振り直した添字ではない。
- $Q$ が $P$ の部分列でなければ両方とも `std::nullopt`。空列どうしは 0 手。要素数 $N$ は $2^{32}-1$ 未満。内部表のセル数が表現できないときは `std::length_error`。サイズが大きく削除数も多い入力には適さない。

~~~cpp
#include "daily/algorithm/EqualRunErasure.hpp"
#include <cassert>
#include <string>
int main() {
    const std::string p="abab", q="b";
    auto plan=eez::daily::equal_run_erasure_plan(p,q);
    assert(plan && plan->minimum==2 && plan->kept.front()==3);
    // [1,2) の b、次に [0,3) に残っている二つの a を消す。
    assert(plan->moves[0].l==1 && plan->moves[0].r==2);
    assert(plan->moves[1].l==0 && plan->moves[1].r==3);
}
~~~

## 考え方

**一区間を全消去する。** 元の半開区間 $[l,r)$ を空にする最小手数を $E(l,r)$ とし、$E(l,l)=0$。位置 $l$ の要素を単独で消すなら $1+E(l+1,r)$ 手でよい。別の要素とともに消すなら、その手で $l$ の次に消える元位置を $k$ とする。$P_l=P_k$ であり、その手まで $l,k$ はどちらも残るから、間の $[l+1,k)$ は外と混ぜずに全消去している。残りの操作を $[k,r)$ に制限しても、その区間を消す手順である。

逆に、間を先に消してから $[k,r)$ の最短手順を使い、$k$ を消すときだけ $l$ も同時に消せばよい。したがって $1+E(l+1,r)$ と、$l<k<r,\ P_l=P_k$ を満たす全 $k$ に対する $E(l+1,k)+E(k,r)$ の最小値が答えである。

**目標を残す。** 残す添字を固定すると、間にある各隙間は独立：生き残る要素をまたいで削除することはできない。$Q$ を先頭から $t$ 個残して既に $x$ 個消したとき、消費済みの入力長は $t+x$。次に $P_{t+y}=Q_t$ を残す遷移では、$[t+x,t+y)$ を $E(t+x,t+y)$ 手で消す。最後の末尾の隙間も忘れずに足す。全削除数 $R=N-\lvert Q\rvert$ を超える隙間は出ないので、区間表は長さ $R$ までで足りる。

**空の目標だけはラン圧縮する。** 元の各極大ランから代表を一つだけ残して手順を射影すると、必要な操作数は増えない。逆に圧縮列の各手は元のラン全体に対して実行できるので最適値は等しい。空でない目標で同じ圧縮をすると、「ランの一部を残す」という選択を失うため行わない。

**空目標かつ 2 値以下なら区間 DP は不要。** 空でない入力が $S$ ランに分かれるとき、最小手数は $\lfloor S/2\rfloor+1$。一手で消えるラン数は、選んだランと左右の合体を合わせて高々 2 で、最後の一手は 1 ランだけを消す。この下界は、第 2・第 4・…のランを順に消し、残った単一値をまとめて消せば達成する。異なる値の個数は同値比較だけで判定する。3 値以上に同じ公式は使えない（例えば `abc` の全消去は 3 手）。

## 計算量・検証

- $Q$ が空でなく $R>0$ のとき、時間 $O(NR^2)$、追加空間 $O(NR)$。削除数が少なければ長い列にも使える。最悪は三次時間・二次空間。$R=0$ なら同値比較だけで $O(N)$ 時間、出力を除く追加空間 $O(1)$。
- $Q$ が空で、入力が 2 値以下なら $O(N)$ 時間・出力を除く追加 $O(1)$ 空間。3 値以上では $P$ の極大ラン数を $S$ として、時間 $O(N+S^3)$、追加空間 $O(S^2)$。部分列でない入力は表を作らず $O(N)$ 時間以内に判定する。
- 入力の各添字アクセス・同値比較は定数時間を仮定。明示的な操作列は高々 $N$ 手で、再帰呼び出しは使わない。

短い二・三種類の列で、実際の列から合法な連続区間だけを消す BFS と全 197,521 組を照合し、到達可能な 11,982 組の最短手順を再生した。公式例 2 件、長さ 200,004 から 4 要素を消す例、30 万要素を 3 ランに圧縮できる全消去でも確認する。

空目標の 2 値専用経路は長さ 12 以下の 8,191 列を非圧縮の区間 DP と比較し、長さ 20 万の交互列からの 100,001 手も線形時間で全再生した。
