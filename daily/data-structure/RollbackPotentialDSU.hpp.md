---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/rollback_potential_dsu.cpp
    title: tests/rollback_potential_dsu.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
    title: verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackPotentialDSU.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackPotentialDSU.hpp
  bundledCode: "#line 2 \"daily/data-structure/RollbackPotentialDSU.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackPotentialDSU.hpp.html\n\
    \n#include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Constraints\
    \ A_u = A_v * x in an arbitrary group, not necessarily abelian.\ntemplate<class\
    \ T,class Op,class Inv,class Eq=std::equal_to<T>>\nclass RollbackPotentialDSU\
    \ {\n    struct Change {\n        int winner, loser, parent_winner, parent_loser,\
    \ bad_count;\n        bool bad_winner;\n    };\n    T id;\n    [[no_unique_address]]\
    \ Op op;\n    [[no_unique_address]] Inv inv;\n    [[no_unique_address]] Eq eq;\n\
    \    std::vector<int> parent;\n    std::vector<T> link;\n    std::vector<bool>\
    \ bad;\n    std::vector<Change> history;\n    int bad_count=0;\n\n    static std::size_t\
    \ valid_size(int n) {\n        if (n<0) throw std::invalid_argument(\"negative\
    \ DSU size\");\n        return std::size_t(n);\n    }\n    // link[v] = inverse(A_parent[v])\
    \ * A_v. Prepend while climbing.\n    std::pair<int,T> locate(int v) const {\n\
    \        T p=id;\n        while (parent.at(v)>=0) {\n            p=op(link[v],p);\n\
    \            v=parent[v];\n        }\n        return {v,std::move(p)};\n    }\n\
    \    void remember(int a,int b) {\n        history.push_back({a,b,parent[a],b<0?0:parent[b],bad_count,bad[a]});\n\
    \    }\n\npublic:\n    RollbackPotentialDSU(int n,T identity,Op multiply,Inv inverse,Eq\
    \ equal={})\n        : id(std::move(identity)),op(std::move(multiply)),inv(std::move(inverse)),\n\
    \          eq(std::move(equal)),parent(valid_size(n),-1),link(parent.size(),id),\n\
    \          bad(parent.size(),false) {}\n\n    std::size_t snapshot() const { return\
    \ history.size(); }\n    void rollback(std::size_t token) {\n        if (token>history.size())\
    \ throw std::out_of_range(\"invalid rollback depth\");\n        while (history.size()>token)\
    \ {\n            auto [a,b,pa,pb,count,old_bad]=history.back();\n            history.pop_back();\n\
    \            bad_count=count;\n            bad[a]=old_bad;\n            parent[a]=pa;\n\
    \            if (b>=0) { parent[b]=pb; link[b]=id; }\n        }\n    }\n    bool\
    \ connected(int u,int v) const { return locate(u).first==locate(v).first; }\n\
    \    bool consistent() const { return bad_count==0; }\n    bool component_consistent(int\
    \ v) const { return !bad[locate(v).first]; }\n\n    // Retain the constraint even\
    \ when contradictory. Return whether the\n    // resulting component is consistent.\
    \ Roll back to reject a constraint.\n    bool impose(int u,int v,const T& x) {\n\
    \        auto [ru,U]=locate(u);\n        auto [rv,V]=locate(v);\n        if (ru==rv)\
    \ {\n            if (!bad[ru] && !eq(U,op(V,x))) {\n                remember(ru,-1);\n\
    \                bad[ru]=true;\n                ++bad_count;\n            }\n\
    \            return !bad[ru];\n        }\n        T rel=op(op(V,x),inv(U)); //\
    \ A_rv^-1 * A_ru\n        if (parent[rv]>parent[ru]) {\n            std::swap(ru,rv);\n\
    \            rel=inv(rel);\n        }\n        remember(rv,ru);\n        bad_count-=int(bad[ru])+int(bad[rv]);\n\
    \        bad[rv]=bad[rv] || bad[ru];\n        bad_count+=int(bad[rv]);\n     \
    \   parent[rv]+=parent[ru];\n        parent[ru]=rv;\n        link[ru]=std::move(rel);\n\
    \        return !bad[rv];\n    }\n    // A_v^-1 * A_u, or no answer when disconnected/inconsistent.\n\
    \    std::optional<T> relation(int u,int v) const {\n        auto [ru,U]=locate(u);\n\
    \        auto [rv,V]=locate(v);\n        if (ru!=rv || bad[ru]) return std::nullopt;\n\
    \        return op(inv(V),U);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackPotentialDSU.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackPotentialDSU.hpp.html\n\
    \n#include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Constraints\
    \ A_u = A_v * x in an arbitrary group, not necessarily abelian.\ntemplate<class\
    \ T,class Op,class Inv,class Eq=std::equal_to<T>>\nclass RollbackPotentialDSU\
    \ {\n    struct Change {\n        int winner, loser, parent_winner, parent_loser,\
    \ bad_count;\n        bool bad_winner;\n    };\n    T id;\n    [[no_unique_address]]\
    \ Op op;\n    [[no_unique_address]] Inv inv;\n    [[no_unique_address]] Eq eq;\n\
    \    std::vector<int> parent;\n    std::vector<T> link;\n    std::vector<bool>\
    \ bad;\n    std::vector<Change> history;\n    int bad_count=0;\n\n    static std::size_t\
    \ valid_size(int n) {\n        if (n<0) throw std::invalid_argument(\"negative\
    \ DSU size\");\n        return std::size_t(n);\n    }\n    // link[v] = inverse(A_parent[v])\
    \ * A_v. Prepend while climbing.\n    std::pair<int,T> locate(int v) const {\n\
    \        T p=id;\n        while (parent.at(v)>=0) {\n            p=op(link[v],p);\n\
    \            v=parent[v];\n        }\n        return {v,std::move(p)};\n    }\n\
    \    void remember(int a,int b) {\n        history.push_back({a,b,parent[a],b<0?0:parent[b],bad_count,bad[a]});\n\
    \    }\n\npublic:\n    RollbackPotentialDSU(int n,T identity,Op multiply,Inv inverse,Eq\
    \ equal={})\n        : id(std::move(identity)),op(std::move(multiply)),inv(std::move(inverse)),\n\
    \          eq(std::move(equal)),parent(valid_size(n),-1),link(parent.size(),id),\n\
    \          bad(parent.size(),false) {}\n\n    std::size_t snapshot() const { return\
    \ history.size(); }\n    void rollback(std::size_t token) {\n        if (token>history.size())\
    \ throw std::out_of_range(\"invalid rollback depth\");\n        while (history.size()>token)\
    \ {\n            auto [a,b,pa,pb,count,old_bad]=history.back();\n            history.pop_back();\n\
    \            bad_count=count;\n            bad[a]=old_bad;\n            parent[a]=pa;\n\
    \            if (b>=0) { parent[b]=pb; link[b]=id; }\n        }\n    }\n    bool\
    \ connected(int u,int v) const { return locate(u).first==locate(v).first; }\n\
    \    bool consistent() const { return bad_count==0; }\n    bool component_consistent(int\
    \ v) const { return !bad[locate(v).first]; }\n\n    // Retain the constraint even\
    \ when contradictory. Return whether the\n    // resulting component is consistent.\
    \ Roll back to reject a constraint.\n    bool impose(int u,int v,const T& x) {\n\
    \        auto [ru,U]=locate(u);\n        auto [rv,V]=locate(v);\n        if (ru==rv)\
    \ {\n            if (!bad[ru] && !eq(U,op(V,x))) {\n                remember(ru,-1);\n\
    \                bad[ru]=true;\n                ++bad_count;\n            }\n\
    \            return !bad[ru];\n        }\n        T rel=op(op(V,x),inv(U)); //\
    \ A_rv^-1 * A_ru\n        if (parent[rv]>parent[ru]) {\n            std::swap(ru,rv);\n\
    \            rel=inv(rel);\n        }\n        remember(rv,ru);\n        bad_count-=int(bad[ru])+int(bad[rv]);\n\
    \        bad[rv]=bad[rv] || bad[ru];\n        bad_count+=int(bad[rv]);\n     \
    \   parent[rv]+=parent[ru];\n        parent[ru]=rv;\n        link[ru]=std::move(rel);\n\
    \        return !bad[rv];\n    }\n    // A_v^-1 * A_u, or no answer when disconnected/inconsistent.\n\
    \    std::optional<T> relation(int u,int v) const {\n        auto [ru,U]=locate(u);\n\
    \        auto [rv,V]=locate(v);\n        if (ru!=rv || bad[ru]) return std::nullopt;\n\
    \        return op(inv(V),U);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RollbackPotentialDSU.hpp
  requiredBy:
  - tests/rollback_potential_dsu.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-unionfind-with-potential-non-commutative-group.test.cpp
documentation_of: daily/data-structure/RollbackPotentialDSU.hpp
layout: document
title: "\u975E\u53EF\u63DB\u30DD\u30C6\u30F3\u30B7\u30E3\u30EB\u5236\u7D04\u306E\u30ED\
  \u30FC\u30EB\u30D0\u30C3\u30AF Union-Find (RollbackPotentialDSU)"
---

群の元 A を頂点に割り当てる制約 `A_u = A_v * x` を追加し、
相対値・連結・矛盾を調べます。行列や置換のように、
掛ける順序を交換できない群にも対応します。

```cpp
#include "daily/data-structure/RollbackPotentialDSU.hpp"

int main() {
    auto add = [](long long a, long long b) { return a + b; };
    auto inv = [](long long a) { return -a; };
    eez::daily::RollbackPotentialDSU d(2, 0LL, add, inv);
    if (!d.impose(0, 1, 7)) return 1; // A_0 = A_1 + 7
    auto saved = d.snapshot();
    if (d.impose(0, 1, 8) || d.consistent()) return 1;
    d.rollback(saved);
    return d.relation(0, 1) != 7;
}
```

## API

型名は `eez::daily::RollbackPotentialDSU<T, Op, Inv, Eq>`。
初期化に `(int n, T identity, Op multiply, Inv inverse, Eq equal={})`
を渡します。等値判定の既定は `std::equal_to<T>` です。
乗算・逆元・等値判定は群の演算。`relation` が `const` で呼べるよう、乗算と逆元も `const` 呼び出し可能にする。
頂点は $0$ 始まりで、範囲外は `std::out_of_range`、負の頂点数は `std::invalid_argument`。

- `bool impose(u,v,x)`: 制約を追加し、追加後の成分が無矛盾なら true を返します。
  矛盾は拒否せず成分に反映する。既に満たされる制約や同じ矛盾済み成分の内部制約は、新しい履歴記録を作らない。一方、別成分を結ぶ制約は、片方が矛盾済みでも併合して履歴を残す。
  追加を拒否したければ、直前のスナップショットまで戻します。
- `std::optional<T> relation(u,v) const`: `inverse(A_v) * A_u`。
  非連結または成分が矛盾していれば `std::nullopt` を返します。
- `bool connected(u,v) const`: 同じ成分に属するかどうか。
  矛盾があっても連結関係は保持します。
- `bool component_consistent(v) const` / `bool consistent() const`:
  v の成分 / 全成分に矛盾がないかを返します。
- `std::size_t snapshot() const`: 現在の変更履歴の深さ（追加した制約の件数ではない）。
- `void rollback(token)`: 現在の履歴に残っている深さまで戻します。
  トークンは数値の深さだけを記録し、分岐の識別はしない。
  破棄した分岐と同じ深さまで別の変更が進むと、古いトークンでもその新しい分岐を指すため、再利用しない。
  現在より深いトークンには `std::out_of_range` を送出します。

各辺に「親の値の逆元 × 子の値」を保持し、根へ向かう各段で
積の左側に掛けます。根での相対値を U, V とすると、
u 側の根を v 側の根の下につなぐ辺の値は `V * x * inverse(U)` です。

経路圧縮はせず、サイズで併合します。制約追加・相対値取得・連結判定・
成分の矛盾判定は、有効な頂点に対し $$O(\log N)$$ 回以下の群演算（$N=1$ では定数回）。履歴配列の拡張を含む制約追加の時間は償却上界。
全体の矛盾判定とスナップショットは $$O(1)$$、ロールバックは
戻す変更が $K$ 件なら $$O(K)$$（値の代入は定数時間と仮定）。取り消しなしは定数時間。$N\ge1$ なら真の併合は最大 $N-1$ 回で、
矛盾の記録は新たに矛盾成分に入る頂点へ割り当てられるため、
現在の履歴も含め、領域は $$O(N)$$ です。
`OfflineLifetimes` と組み合わせると、追加・削除を含む制約の
整合性判定にも使えます。
