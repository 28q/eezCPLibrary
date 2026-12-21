---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/tree_contour_index.cpp
    title: tests/tree_contour_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
    title: verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeContourIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeContourIndex.hpp
  bundledCode: "#line 2 \"daily/tree/TreeContourIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeContourIndex.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Flatten a unit-weight tree into\
    \ slots supporting distance-annulus queries\n// with any commutative monoid. Each\
    \ vertex update must update all its slots.\nclass TreeContourIndex {\n    struct\
    \ Record { int slot, begin, end, base; };\n    struct Arc { int to, id, length;\
    \ };\n    struct Adj { std::array<Arc,3> arcs{}; int degree=0; };\n    using Point=std::pair<int,int>;\
    \ // distance from cut endpoint, vertex\n    std::vector<int> slots_, distances;\n\
    \    std::vector<std::vector<Record>> records;\n\npublic:\n    TreeContourIndex(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if (n<0 || (n==0 ? !edges.empty()\
    \ : edges.size()!=std::size_t(n-1)))\n            throw std::invalid_argument(\"\
    tree size\");\n        if (n>std::numeric_limits<int>::max()/4)\n            throw\
    \ std::length_error(\"tree too large\");\n        if (!n) return;\n        std::vector<int>\
    \ degree(n),offset(n),used(n);\n        for (auto [u,v] : edges) {\n         \
    \   if (u<0 || u>=n || v<0 || v>=n || u==v)\n                throw std::invalid_argument(\"\
    invalid tree edge\");\n            ++degree[u]; ++degree[v];\n        }\n    \
    \    int size=n;\n        for (int u=0;u<n;++u) {\n            offset[u]=size;\n\
    \            size+=std::max(0,degree[u]-3);\n        }\n        std::vector<Adj>\
    \ graph(size);\n        std::vector<bool> cut;\n        auto edge=[&](int u,int\
    \ v,int length) {\n            const int id=int(cut.size());\n            cut.push_back(false);\n\
    \            graph[u].arcs[graph[u].degree++]={v,id,length};\n            graph[v].arcs[graph[v].degree++]={u,id,length};\n\
    \        };\n        for (int u=0;u<n;++u) {\n            int p=u;\n         \
    \   for (int j=0;j<degree[u]-3;++j) { edge(p,offset[u]+j,0); p=offset[u]+j; }\n\
    \        }\n        auto port=[&](int u) {\n            int j=used[u]++;\n   \
    \         int k=std::min(j-1,degree[u]-3);\n            return k<=0 ? u : offset[u]+k-1;\n\
    \        };\n        for (auto [u,v] : edges) edge(port(u),port(v),1);\n\n   \
    \     // Guarantee connectedness before traversing components by parent alone.\n\
    \        {\n            std::vector<bool> seen(size);\n            std::vector<int>\
    \ visit{0};\n            seen[0]=true;\n            for (std::size_t i=0;i<visit.size();++i)\
    \ {\n                int u=visit[i];\n                for(int j=0;j<graph[u].degree;++j)\
    \ {\n                    int v=graph[u].arcs[j].to;\n                    if (!seen[v])\
    \ { seen[v]=true; visit.push_back(v); }\n                }\n            }\n  \
    \          if (int(visit.size())!=size) throw std::invalid_argument(\"tree disconnected\"\
    );\n        }\n\n        slots_.resize(n);\n        std::iota(slots_.begin(),slots_.end(),0);\n\
    \        distances.resize(n);\n        records.resize(n);\n        std::vector<int>\
    \ parent(size), count(size), depth(size), order, pending{0};\n        auto walk=[&](int\
    \ start) {\n            order.clear(); order.push_back(start);\n            parent[start]=-1;\
    \ depth[start]=0;\n            for (std::size_t i=0;i<order.size();++i) {\n  \
    \              int u=order[i];\n                for (int j=0;j<graph[u].degree;++j)\
    \ {\n                    auto [v,id,w]=graph[u].arcs[j];\n                   \
    \ if (cut[id] || v==parent[u]) continue;\n                    parent[v]=u; depth[v]=depth[u]+w;\
    \ order.push_back(v);\n                }\n            }\n        };\n        std::vector<Point>\
    \ a,b;\n        auto collect=[&](int endpoint,std::vector<Point>& out) {\n   \
    \         walk(endpoint);\n            out.clear();\n            for (int u :\
    \ order) if (u<n) out.emplace_back(depth[u],u);\n        };\n        while (!pending.empty())\
    \ {\n            int start=pending.back();\n            pending.pop_back();\n\
    \            walk(start);\n            const int m=int(order.size());\n      \
    \      if (m==1) continue;\n            int centroid=start;\n            for(int\
    \ i=m;i-- > 0;) {\n                int u=order[i];\n                count[u]=1;\n\
    \                int big=0;\n                for(int j=0;j<graph[u].degree;++j)\
    \ {\n                    auto [v,id,w]=graph[u].arcs[j];\n                   \
    \ if(!cut[id] && v!=parent[u]) {\n                        count[u]+=count[v];\
    \ big=std::max(big,count[v]);\n                    }\n                }\n    \
    \            if(std::max(big,m-count[u])<=m/2) centroid=u;\n            }\n  \
    \          Arc best{};\n            int branch=0;\n            for (int j=0;j<graph[centroid].degree;++j)\
    \ {\n                auto arc=graph[centroid].arcs[j];\n                if (cut[arc.id])\
    \ continue;\n                int s=arc.to==parent[centroid] ? m-count[centroid]\
    \ : count[arc.to];\n                if (s>branch) { best=arc; branch=s; }\n  \
    \          }\n            cut[best.id]=true;\n            collect(centroid,a);\n\
    \            collect(best.to,b);\n            if (!a.empty() && !b.empty()) {\n\
    \                if (slots_.size()+a.size()+b.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \                    throw std::length_error(\"too many contour slots\");\n  \
    \              std::sort(a.begin(),a.end());\n                std::sort(b.begin(),b.end());\n\
    \                const int al=int(slots_.size()), bl=al+int(a.size()), br=bl+int(b.size());\n\
    \                auto append=[&](const std::vector<Point>& side,int l,int r) {\n\
    \                    for (auto [d,u] : side) {\n                        records[u].push_back({int(slots_.size()),l,r,d+best.length});\n\
    \                        slots_.push_back(u);\n                        distances.push_back(d);\n\
    \                    }\n                };\n                append(a,bl,br);\n\
    \                append(b,al,bl);\n            }\n            if (a.size()>1)\
    \ pending.push_back(centroid);\n            if (b.size()>1) pending.push_back(best.to);\n\
    \        }\n    }\n\n    std::span<const int> slots() const { return slots_; }\n\
    \n    template<class Emit>\n    void for_each_position(int v,Emit emit) const\
    \ {\n        const auto& row=records.at(v);\n        emit(v);\n        for (auto\
    \ [slot,begin,end,base] : row) emit(slot);\n    }\n\n    template<class Emit>\n\
    \    void for_each_range(int v,long long l,long long r,Emit emit) const {\n  \
    \      const auto& row=records.at(v);\n        if (r<=0 || l>=r) return;\n   \
    \     if (l<=0) emit(v,v+1);\n        for (auto [slot,begin,end,base] : row) {\n\
    \            if (r<=base) continue;\n            auto first=distances.begin()+begin,\
    \ last=distances.begin()+end;\n            auto lo=l<=base ? first : std::lower_bound(first,last,l-base);\n\
    \            auto hi=std::lower_bound(lo,last,r-base);\n            if (lo!=hi)\
    \ emit(int(lo-distances.begin()),int(hi-distances.begin()));\n        }\n    }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeContourIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeContourIndex.hpp.html\n\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Flatten a unit-weight tree into\
    \ slots supporting distance-annulus queries\n// with any commutative monoid. Each\
    \ vertex update must update all its slots.\nclass TreeContourIndex {\n    struct\
    \ Record { int slot, begin, end, base; };\n    struct Arc { int to, id, length;\
    \ };\n    struct Adj { std::array<Arc,3> arcs{}; int degree=0; };\n    using Point=std::pair<int,int>;\
    \ // distance from cut endpoint, vertex\n    std::vector<int> slots_, distances;\n\
    \    std::vector<std::vector<Record>> records;\n\npublic:\n    TreeContourIndex(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if (n<0 || (n==0 ? !edges.empty()\
    \ : edges.size()!=std::size_t(n-1)))\n            throw std::invalid_argument(\"\
    tree size\");\n        if (n>std::numeric_limits<int>::max()/4)\n            throw\
    \ std::length_error(\"tree too large\");\n        if (!n) return;\n        std::vector<int>\
    \ degree(n),offset(n),used(n);\n        for (auto [u,v] : edges) {\n         \
    \   if (u<0 || u>=n || v<0 || v>=n || u==v)\n                throw std::invalid_argument(\"\
    invalid tree edge\");\n            ++degree[u]; ++degree[v];\n        }\n    \
    \    int size=n;\n        for (int u=0;u<n;++u) {\n            offset[u]=size;\n\
    \            size+=std::max(0,degree[u]-3);\n        }\n        std::vector<Adj>\
    \ graph(size);\n        std::vector<bool> cut;\n        auto edge=[&](int u,int\
    \ v,int length) {\n            const int id=int(cut.size());\n            cut.push_back(false);\n\
    \            graph[u].arcs[graph[u].degree++]={v,id,length};\n            graph[v].arcs[graph[v].degree++]={u,id,length};\n\
    \        };\n        for (int u=0;u<n;++u) {\n            int p=u;\n         \
    \   for (int j=0;j<degree[u]-3;++j) { edge(p,offset[u]+j,0); p=offset[u]+j; }\n\
    \        }\n        auto port=[&](int u) {\n            int j=used[u]++;\n   \
    \         int k=std::min(j-1,degree[u]-3);\n            return k<=0 ? u : offset[u]+k-1;\n\
    \        };\n        for (auto [u,v] : edges) edge(port(u),port(v),1);\n\n   \
    \     // Guarantee connectedness before traversing components by parent alone.\n\
    \        {\n            std::vector<bool> seen(size);\n            std::vector<int>\
    \ visit{0};\n            seen[0]=true;\n            for (std::size_t i=0;i<visit.size();++i)\
    \ {\n                int u=visit[i];\n                for(int j=0;j<graph[u].degree;++j)\
    \ {\n                    int v=graph[u].arcs[j].to;\n                    if (!seen[v])\
    \ { seen[v]=true; visit.push_back(v); }\n                }\n            }\n  \
    \          if (int(visit.size())!=size) throw std::invalid_argument(\"tree disconnected\"\
    );\n        }\n\n        slots_.resize(n);\n        std::iota(slots_.begin(),slots_.end(),0);\n\
    \        distances.resize(n);\n        records.resize(n);\n        std::vector<int>\
    \ parent(size), count(size), depth(size), order, pending{0};\n        auto walk=[&](int\
    \ start) {\n            order.clear(); order.push_back(start);\n            parent[start]=-1;\
    \ depth[start]=0;\n            for (std::size_t i=0;i<order.size();++i) {\n  \
    \              int u=order[i];\n                for (int j=0;j<graph[u].degree;++j)\
    \ {\n                    auto [v,id,w]=graph[u].arcs[j];\n                   \
    \ if (cut[id] || v==parent[u]) continue;\n                    parent[v]=u; depth[v]=depth[u]+w;\
    \ order.push_back(v);\n                }\n            }\n        };\n        std::vector<Point>\
    \ a,b;\n        auto collect=[&](int endpoint,std::vector<Point>& out) {\n   \
    \         walk(endpoint);\n            out.clear();\n            for (int u :\
    \ order) if (u<n) out.emplace_back(depth[u],u);\n        };\n        while (!pending.empty())\
    \ {\n            int start=pending.back();\n            pending.pop_back();\n\
    \            walk(start);\n            const int m=int(order.size());\n      \
    \      if (m==1) continue;\n            int centroid=start;\n            for(int\
    \ i=m;i-- > 0;) {\n                int u=order[i];\n                count[u]=1;\n\
    \                int big=0;\n                for(int j=0;j<graph[u].degree;++j)\
    \ {\n                    auto [v,id,w]=graph[u].arcs[j];\n                   \
    \ if(!cut[id] && v!=parent[u]) {\n                        count[u]+=count[v];\
    \ big=std::max(big,count[v]);\n                    }\n                }\n    \
    \            if(std::max(big,m-count[u])<=m/2) centroid=u;\n            }\n  \
    \          Arc best{};\n            int branch=0;\n            for (int j=0;j<graph[centroid].degree;++j)\
    \ {\n                auto arc=graph[centroid].arcs[j];\n                if (cut[arc.id])\
    \ continue;\n                int s=arc.to==parent[centroid] ? m-count[centroid]\
    \ : count[arc.to];\n                if (s>branch) { best=arc; branch=s; }\n  \
    \          }\n            cut[best.id]=true;\n            collect(centroid,a);\n\
    \            collect(best.to,b);\n            if (!a.empty() && !b.empty()) {\n\
    \                if (slots_.size()+a.size()+b.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \                    throw std::length_error(\"too many contour slots\");\n  \
    \              std::sort(a.begin(),a.end());\n                std::sort(b.begin(),b.end());\n\
    \                const int al=int(slots_.size()), bl=al+int(a.size()), br=bl+int(b.size());\n\
    \                auto append=[&](const std::vector<Point>& side,int l,int r) {\n\
    \                    for (auto [d,u] : side) {\n                        records[u].push_back({int(slots_.size()),l,r,d+best.length});\n\
    \                        slots_.push_back(u);\n                        distances.push_back(d);\n\
    \                    }\n                };\n                append(a,bl,br);\n\
    \                append(b,al,bl);\n            }\n            if (a.size()>1)\
    \ pending.push_back(centroid);\n            if (b.size()>1) pending.push_back(best.to);\n\
    \        }\n    }\n\n    std::span<const int> slots() const { return slots_; }\n\
    \n    template<class Emit>\n    void for_each_position(int v,Emit emit) const\
    \ {\n        const auto& row=records.at(v);\n        emit(v);\n        for (auto\
    \ [slot,begin,end,base] : row) emit(slot);\n    }\n\n    template<class Emit>\n\
    \    void for_each_range(int v,long long l,long long r,Emit emit) const {\n  \
    \      const auto& row=records.at(v);\n        if (r<=0 || l>=r) return;\n   \
    \     if (l<=0) emit(v,v+1);\n        for (auto [slot,begin,end,base] : row) {\n\
    \            if (r<=base) continue;\n            auto first=distances.begin()+begin,\
    \ last=distances.begin()+end;\n            auto lo=l<=base ? first : std::lower_bound(first,last,l-base);\n\
    \            auto hi=std::lower_bound(lo,last,r-base);\n            if (lo!=hi)\
    \ emit(int(lo-distances.begin()),int(hi-distances.begin()));\n        }\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeContourIndex.hpp
  requiredBy:
  - tests/tree_contour_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-vertex-add-range-contour-sum.test.cpp
documentation_of: daily/tree/TreeContourIndex.hpp
layout: document
title: "\u6728\u306E\u8DDD\u96E2\u533A\u9593\u3092\u66F4\u65B0\u30FB\u96C6\u7D04\u7528\
  \u306E\u6DFB\u5B57\u5217\u306B\u5909\u63DB (TreeContourIndex)"
---

固定の単位辺木で、中心からの距離が区間に入る頂点を
平坦化した添字列の区間に変換します。
セグメント木と組み合わせれば、和だけでなく最小値・最大値も扱えます。
使う演算は可換モノイドであればよく、逆元は不要です。

```cpp
#include "daily/tree/TreeContourIndex.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    edges.emplace_back(1, 2);
    eez::daily::TreeContourIndex c(3, edges);
    std::vector<int> values(c.slots().size(), 1);
    c.for_each_position(2, [&](int i) { values[i] = 4; });
    int sum = 0;
    c.for_each_range(1, 1, 2, [&](int l, int r) {
        for (int i = l; i < r; ++i) sum += values[i];
    });
    return sum != 5; // 中心から距離 1 の頂点は 0 と 2
}
```

## API

型名は `eez::daily::TreeContourIndex` です。頂点番号は 0 始まりです。

- `TreeContourIndex(int n, std::span<const std::pair<int,int>> edges)`:
  無向の単位辺を渡します。空の木も構築できます。
  頂点番号や木の構造が正しくなければ `std::invalid_argument`、内部の頂点数・スロット数が上限を超えれば `std::length_error`。
- `slots() const`: 添字ごとに対応する元の頂点番号の `std::span<const int>`。参照先の寿命はインデックスに従います。
  呼び出し側の配列は各添字に対応する頂点の値で初期化します。
- `for_each_position(v, emit) const`: v の値を保持する全添字を
  `emit(i)` で列挙します。v を更新するときはこれらすべてを更新します。
- `for_each_range(v, l, r, emit) const`: v からの距離が半開区間
  `[l,r)` に入る頂点を、添字の半開区間 `emit(a,b)` で列挙します。
  対象の各頂点は、列挙された全区間でちょうど一度現れます。
  頂点の列挙順は保証しません。

l と r は `long long`。負の下限も指定でき、距離 0 を含む場合は中心自身を 1 回数える。
空区間や負距離しか含まない区間ではコールバックを呼ばないが、中心の妥当性は先に検査する。
空の木に有効な中心はなく、範囲外の頂点は `std::out_of_range`。
添字列の大きさと列挙される添字は `int` で表現できる範囲に限ります。
グラフ構造は固定で、値や集約のデータ構造は呼び出し側で管理する。
slots は同じ元頂点を複数含むため、全平坦化配列をそのまま集約すると二重に数え得る。

高次数の頂点を長さ 0 の補助辺でつなぎ、頂点間の距離を変えず次数を 3 以下にします。
成分の重心から最も大きい枝へ向かう辺で切ります。
次数が最大 3 なので、その枝には残りの頂点の少なくとも 3 分の 1 が含まれます。
切断後の両側で、端点からの距離順に元の頂点を並べます。
異なる 2 頂点を初めて分ける切断は一意で、両頂点間の距離は
端点までの距離と切断辺の長さから求まります。自分自身には別の添字を割り当てます。

頂点数 N に対し構築 O(N log² N)、領域 O(N log N) です。
更新先は O(log N) 個、距離区間の列挙は O(log² N) 時間で
O(log N) 個の区間を返します。集約側の演算時間は別です。
