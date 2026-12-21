---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_pareto_and_moments.cpp
    title: tests/daily_graph_pareto_and_moments.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/OfflineSubtreeColorStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineSubtreeColorStatistics.hpp
  bundledCode: "#line 2 \"daily/tree/OfflineSubtreeColorStatistics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineSubtreeColorStatistics.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SubtreeColorQuery { int vertex,threshold; };\n\
    struct SubtreeColorStatistics { int at_least_threshold,distinct,max_frequency;\
    \ };\n\ntemplate<class Key,class Less=std::less<Key>>\nstd::vector<SubtreeColorStatistics>\
    \ offline_subtree_color_statistics(\n    std::span<const int> parent,const std::vector<Key>&\
    \ colors,\n    std::span<const SubtreeColorQuery> queries,Less less={}) {\n  \
    \  using Size=std::size_t;\n    if (parent.size()!=colors.size()) throw std::invalid_argument(\"\
    subtree color array size\");\n    if (parent.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"subtree color vertices\");\n    const int n=static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> child(n);\n    std::vector<int> roots,order;\n\
    \    for (int v=0;v<n;++v) {\n        const int p=parent[v];\n        if (p< -1\
    \ || p>=n) throw std::out_of_range(\"subtree parent\");\n        if (p==-1) roots.push_back(v);\
    \ else child[p].push_back(v);\n    }\n    std::vector<std::vector<Size>> at(n);\n\
    \    for (Size i=0;i<queries.size();++i) {\n        auto [v,k]=queries[i];\n \
    \       if (v<0 || v>=n || k<=0) throw std::out_of_range(\"subtree color query\"\
    );\n        at[v].push_back(i);\n    }\n    std::vector<Size> in(n),out(n);\n\
    \    std::vector<int> heavy(n,-1);\n    struct Frame { int v; Size i; };\n   \
    \ std::vector<Frame> walk;\n    auto push=[&](int v) { in[v]=order.size(); order.push_back(v);\
    \ walk.push_back({v,0}); };\n    for (int r:roots) {\n        push(r);\n     \
    \   while (!walk.empty()) {\n            auto& [v,i]=walk.back();\n          \
    \  if (i<child[v].size()) { push(child[v][i++]); continue; }\n            out[v]=order.size();\n\
    \            for (int w:child[v])\n                if (heavy[v]==-1 || out[w]-in[w]>out[heavy[v]]-in[heavy[v]])\
    \ heavy[v]=w;\n            walk.pop_back();\n        }\n    }\n    if (order.size()!=parent.size())\
    \ throw std::invalid_argument(\"cyclic subtree parents\");\n    auto keys=colors;\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ Key& a,const Key& b){\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n\
    \    std::vector<Size> id(n);\n    for (int v=0;v<n;++v)\n        id[v]=static_cast<Size>(std::lower_bound(keys.begin(),keys.end(),colors[v],less)-keys.begin());\n\
    \    std::vector<int> frequency(keys.size()),at_least(static_cast<Size>(n)+1);\n\
    \    int max_frequency=0;\n    auto update=[&](int v,bool add) {\n        int&\
    \ f=frequency[id[v]];\n        if (add) { ++at_least[++f]; max_frequency=std::max(max_frequency,f);\
    \ }\n        else {\n            --at_least[f--];\n            if (max_frequency\
    \ && !at_least[max_frequency]) --max_frequency;\n        }\n    };\n    std::vector<SubtreeColorStatistics>\
    \ result(queries.size());\n    struct Visit { int v; Size next; bool keep,heavy_done;\
    \ };\n    std::vector<Visit> stack;\n    for (int r:roots) {\n        stack.push_back({r,0,false,false});\n\
    \        while (!stack.empty()) {\n            auto& f=stack.back();\n       \
    \     const int v=f.v,h=heavy[v];\n            while (f.next<child[v].size() &&\
    \ child[v][f.next]==h) ++f.next;\n            if (f.next<child[v].size()) {\n\
    \                const int w=child[v][f.next++];\n                stack.push_back({w,0,false,false});\n\
    \                continue;\n            }\n            if (!f.heavy_done && h!=-1)\
    \ {\n                f.heavy_done=true; stack.push_back({h,0,true,false}); continue;\n\
    \            }\n            for (int w:child[v]) if (w!=h)\n                for\
    \ (Size i=in[w];i<out[w];++i) update(order[i],true);\n            update(v,true);\n\
    \            for (Size i:at[v]) {\n                const int k=queries[i].threshold;\n\
    \                result[i]={k<=n ? at_least[k] : 0,at_least[1],max_frequency};\n\
    \            }\n            if (!f.keep) for (Size i=in[v];i<out[v];++i) update(order[i],false);\n\
    \            stack.pop_back();\n        }\n    }\n    return result;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineSubtreeColorStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/OfflineSubtreeColorStatistics.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct SubtreeColorQuery { int vertex,threshold; };\n\
    struct SubtreeColorStatistics { int at_least_threshold,distinct,max_frequency;\
    \ };\n\ntemplate<class Key,class Less=std::less<Key>>\nstd::vector<SubtreeColorStatistics>\
    \ offline_subtree_color_statistics(\n    std::span<const int> parent,const std::vector<Key>&\
    \ colors,\n    std::span<const SubtreeColorQuery> queries,Less less={}) {\n  \
    \  using Size=std::size_t;\n    if (parent.size()!=colors.size()) throw std::invalid_argument(\"\
    subtree color array size\");\n    if (parent.size()>static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"subtree color vertices\");\n    const int n=static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> child(n);\n    std::vector<int> roots,order;\n\
    \    for (int v=0;v<n;++v) {\n        const int p=parent[v];\n        if (p< -1\
    \ || p>=n) throw std::out_of_range(\"subtree parent\");\n        if (p==-1) roots.push_back(v);\
    \ else child[p].push_back(v);\n    }\n    std::vector<std::vector<Size>> at(n);\n\
    \    for (Size i=0;i<queries.size();++i) {\n        auto [v,k]=queries[i];\n \
    \       if (v<0 || v>=n || k<=0) throw std::out_of_range(\"subtree color query\"\
    );\n        at[v].push_back(i);\n    }\n    std::vector<Size> in(n),out(n);\n\
    \    std::vector<int> heavy(n,-1);\n    struct Frame { int v; Size i; };\n   \
    \ std::vector<Frame> walk;\n    auto push=[&](int v) { in[v]=order.size(); order.push_back(v);\
    \ walk.push_back({v,0}); };\n    for (int r:roots) {\n        push(r);\n     \
    \   while (!walk.empty()) {\n            auto& [v,i]=walk.back();\n          \
    \  if (i<child[v].size()) { push(child[v][i++]); continue; }\n            out[v]=order.size();\n\
    \            for (int w:child[v])\n                if (heavy[v]==-1 || out[w]-in[w]>out[heavy[v]]-in[heavy[v]])\
    \ heavy[v]=w;\n            walk.pop_back();\n        }\n    }\n    if (order.size()!=parent.size())\
    \ throw std::invalid_argument(\"cyclic subtree parents\");\n    auto keys=colors;\n\
    \    std::sort(keys.begin(),keys.end(),less);\n    keys.erase(std::unique(keys.begin(),keys.end(),[&](const\
    \ Key& a,const Key& b){\n        return !less(a,b) && !less(b,a);\n    }),keys.end());\n\
    \    std::vector<Size> id(n);\n    for (int v=0;v<n;++v)\n        id[v]=static_cast<Size>(std::lower_bound(keys.begin(),keys.end(),colors[v],less)-keys.begin());\n\
    \    std::vector<int> frequency(keys.size()),at_least(static_cast<Size>(n)+1);\n\
    \    int max_frequency=0;\n    auto update=[&](int v,bool add) {\n        int&\
    \ f=frequency[id[v]];\n        if (add) { ++at_least[++f]; max_frequency=std::max(max_frequency,f);\
    \ }\n        else {\n            --at_least[f--];\n            if (max_frequency\
    \ && !at_least[max_frequency]) --max_frequency;\n        }\n    };\n    std::vector<SubtreeColorStatistics>\
    \ result(queries.size());\n    struct Visit { int v; Size next; bool keep,heavy_done;\
    \ };\n    std::vector<Visit> stack;\n    for (int r:roots) {\n        stack.push_back({r,0,false,false});\n\
    \        while (!stack.empty()) {\n            auto& f=stack.back();\n       \
    \     const int v=f.v,h=heavy[v];\n            while (f.next<child[v].size() &&\
    \ child[v][f.next]==h) ++f.next;\n            if (f.next<child[v].size()) {\n\
    \                const int w=child[v][f.next++];\n                stack.push_back({w,0,false,false});\n\
    \                continue;\n            }\n            if (!f.heavy_done && h!=-1)\
    \ {\n                f.heavy_done=true; stack.push_back({h,0,true,false}); continue;\n\
    \            }\n            for (int w:child[v]) if (w!=h)\n                for\
    \ (Size i=in[w];i<out[w];++i) update(order[i],true);\n            update(v,true);\n\
    \            for (Size i:at[v]) {\n                const int k=queries[i].threshold;\n\
    \                result[i]={k<=n ? at_least[k] : 0,at_least[1],max_frequency};\n\
    \            }\n            if (!f.keep) for (Size i=in[v];i<out[v];++i) update(order[i],false);\n\
    \            stack.pop_back();\n        }\n    }\n    return result;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/OfflineSubtreeColorStatistics.hpp
  requiredBy:
  - tests/daily_graph_pareto_and_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/OfflineSubtreeColorStatistics.hpp
layout: document
title: "\u90E8\u5206\u6728\u306E\u8272\u306E\u51FA\u73FE\u983B\u5EA6\u3092\u4E00\u62EC\
  \u96C6\u8A08"
---

頂点に色を持つ根付き森と、頂点・出現回数のしきい値を指定する質問列に対し、各部分木でしきい値以上現れる色の種類数を求める。

根の親は `-1`、他は $0$ 始まりの頂点番号。親配列と色列の長さは同じで、部分木には指定頂点自身を含めます。
しきい値は正整数。色は狭義弱順序の比較で同値なら同じとみなします。

## 問題例

分類木の各項目に色がある。指定した分類以下に二度以上現れる色の種類数や、最多の出現回数を求める。

## API

`offline_subtree_color_statistics(parent, colors, queries, less)`。質問型は `SubtreeColorQuery{vertex,threshold}`。結果は入力順で、`at_least_threshold`（しきい値以上の色数）、`distinct`（全色数）、`max_frequency`（最頻出回数。色自体は返しません）。
しきい値が部分木の大きさを超えても有効で、`at_least_threshold` だけが $0$ になる。循環する親配列や色との長さ不一致は `std::invalid_argument`、範囲外の親・照会頂点や正でないしきい値は `std::out_of_range`。

## 計算量

頂点数を $N$、照会数を $Q$ とすると、非空の森では時間 $O(N\log N+Q)$、領域 $O(N+Q)$。照会がなくても森と色を前処理する。$N=1$ の前処理は定数。空の森には有効な照会がなく、照会も空なら定数時間。DSU on tree で重い子の頻度表を残す。色の頻度を 1 増減しても変化するしきい値は一つだけなので、更新と回答は定数時間。

```cpp
#include "daily/tree/OfflineSubtreeColorStatistics.hpp"
int main() {
    std::vector<int> p={-1,0,0},c={1,2,1};
    std::vector<eez::daily::SubtreeColorQuery> q={ {0,2},{1,2} };
    auto a=eez::daily::offline_subtree_color_statistics(p,c,q);
    return !(a[0].at_least_threshold==1 && a[0].distinct==2 && a[1].at_least_threshold==0);
}
```
