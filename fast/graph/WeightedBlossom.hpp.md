---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/weighted_blossom.cpp
    title: tests/weighted_blossom.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-general-weighted-matching.test.cpp
    title: verify/verify-yosupo-graph/yosupo-general-weighted-matching.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/WeightedBlossom.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/WeightedBlossom.hpp
  bundledCode: "#line 2 \"fast/graph/WeightedBlossom.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/WeightedBlossom.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::weighted_blossom\
    \ {\n\nusing Wide = __int128_t;\nstruct Edge { int u,v; long long weight; };\n\
    struct OddSet { std::vector<int> vertices; Wide price; };\nstruct Result {\n \
    \   std::vector<int> ids;\n    Wide weight = 0;\n    std::vector<Wide> frontier,\
    \ vertex_price;\n    std::vector<OddSet> odd_sets;\n    Wide cardinality_price\
    \ = 0;\n};\n\nnamespace detail {\n\nclass Search {\n    struct Arc {\n       \
    \ int u = -1, v = -1;\n        Arc reversed() const { return {v,u}; }\n    };\n\
    \    // Children form an odd cycle. Child 0 owns the base, cycle[i] points\n \
    \   // from child i to i+1; odd-indexed arcs belong to the matching.\n    struct\
    \ Block {\n        int parent = -1, base = -1, state = 0; // +1 outer, -1 inner\n\
    \        Wide price = 0;\n        Arc previous, crossing;\n        std::vector<int>\
    \ children, leaves;\n        std::vector<Arc> cycle;\n    };\n\n    int n_;\n\
    \    const std::vector<Edge>& edges_;\n    Wide bonus_ = 0;\n    std::vector<std::vector<int>>\
    \ id_, from_;\n    std::vector<int> owner_, mate_;\n    std::vector<Wide> y_;\n\
    \    std::vector<Block> node_;\n    std::vector<Arc> entry_;\n\n    bool top(int\
    \ b) const { return node_[b].base >= 0 && node_[b].parent < 0; }\n    Wide slack(Arc\
    \ e) const {\n        // Only for distinct top-level blocks. No common odd-set\
    \ dual.\n        return y_[e.u]+y_[e.v]-2*(bonus_+edges_[id_[e.u][e.v]].weight);\n\
    \    }\n    void improve(Arc& best, Arc e) const {\n        if (best.u < 0 ||\
    \ slack(e) < slack(best)) best = e;\n    }\n\n    // from_[b][v] is the cheapest\
    \ edge from outer block b to vertex v.\n    // Future dual steps shift all those\
    \ slacks equally. On contraction\n    // combine the old outer rows and scan only\
    \ the newly outer vertices.\n    void activate(int b, Arc parent, bool contraction=false)\
    \ {\n        auto& q = node_[b];\n        q.state = 1;\n        q.previous = parent;\n\
    \        q.crossing = {};\n        auto& row = from_[b];\n        row.assign(n_,-1);\n\
    \        auto relax = [&](int u,int v) {\n            if (u < 0 || owner_[v] ==\
    \ b) return;\n            int& best = row[v];\n            if (best < 0 || slack({u,v})\
    \ < slack({best,v})) best = u;\n        };\n        auto scan = [&](int u) {\n\
    \            for (int v=0; v<n_; ++v) if (id_[u][v] >= 0) relax(u,v);\n      \
    \  };\n        if (!contraction) {\n            for (int u : q.leaves) scan(u);\n\
    \        } else {\n            for (int c : q.children) {\n                if\
    \ (node_[c].state == 1) {\n                    for (int v=0; v<n_; ++v) relax(from_[c][v],v);\n\
    \                } else for (int u : node_[c].leaves) scan(u);\n            }\n\
    \        }\n        for (int v=0; v<n_; ++v) if (row[v] >= 0) {\n            Arc\
    \ e{row[v],v};\n            auto& other = node_[owner_[v]];\n            if (other.state\
    \ == 1) {\n                improve(q.crossing,e);\n                improve(other.crossing,e.reversed());\n\
    \            } else improve(entry_[v],e);\n        }\n    }\n\n    // Rotate the\
    \ near-perfect internal matching to expose leaf v as base.\n    void rebase(int\
    \ b, int v) {\n        auto& q = node_[b];\n        if (q.base == v) return;\n\
    \        int c = v;\n        while (node_[c].parent != b) c = node_[c].parent;\n\
    \        int i = int(std::find(q.children.begin(),q.children.end(),c)-q.children.begin());\n\
    \        std::rotate(q.children.begin(),q.children.begin()+i,q.children.end());\n\
    \        std::rotate(q.cycle.begin(),q.cycle.begin()+i,q.cycle.end());\n     \
    \   q.base = v;\n        rebase(c,v);\n        for (int j=1; j<int(q.children.size());\
    \ j+=2) {\n            auto [u,w] = q.cycle[j];\n            rebase(q.children[j],u);\n\
    \            rebase(q.children[j+1],w);\n            mate_[u] = w;\n         \
    \   mate_[w] = u;\n        }\n    }\n    void match(Arc e) {\n        rebase(owner_[e.u],e.u);\n\
    \        rebase(owner_[e.v],e.v);\n        mate_[e.u] = e.v;\n        mate_[e.v]\
    \ = e.u;\n    }\n    std::vector<int> ancestors(int x) const {\n        std::vector<int>\
    \ p;\n        for (;;) {\n            p.push_back(x);\n            int u = node_[x].previous.u;\n\
    \            if (u < 0) return p;\n            x = owner_[u];\n        }\n   \
    \ }\n    int fresh() {\n        for (int b=n_; b<2*n_; ++b) if (node_[b].base\
    \ < 0) return b;\n        throw std::logic_error(\"weighted_blossom block capacity\"\
    );\n    }\n    // A tight outer-outer edge either joins two trees or closes an\
    \ odd cycle.\n    bool connect(Arc e) {\n        auto a = ancestors(owner_[e.u]),\
    \ b = ancestors(owner_[e.v]);\n        if (a.back() != b.back()) {\n         \
    \   match(e);\n            for (const auto* path : {&a,&b})\n                for\
    \ (int i=1; i<int(path->size()); i+=2)\n                    match(node_[(*path)[i]].previous);\n\
    \            return true;\n        }\n        int root = a.back();\n        while\
    \ (!a.empty() && !b.empty() && a.back() == b.back()) {\n            root = a.back();\n\
    \            a.pop_back();\n            b.pop_back();\n        }\n        int\
    \ x = fresh();\n        auto& q = node_[x];\n        q.base = node_[root].base;\n\
    \        q.children.push_back(root);\n        for (auto i=a.rbegin(); i!=a.rend();\
    \ ++i) {\n            q.children.push_back(*i);\n            q.cycle.push_back(node_[*i].previous);\n\
    \        }\n        q.cycle.push_back(e);\n        for (int c : b) {\n       \
    \     q.children.push_back(c);\n            q.cycle.push_back(node_[c].previous.reversed());\n\
    \        }\n        for (int c : q.children) {\n            node_[c].parent =\
    \ x;\n            for (int u : node_[c].leaves) {\n                owner_[u] =\
    \ x;\n                q.leaves.push_back(u);\n            }\n        }\n     \
    \   activate(x,node_[root].previous,true);\n        return false;\n    }\n\n \
    \   // Recover the even alternating path inside a zero-price inner blossom.\n\
    \    // Children off that route are matched in pairs but become unlabelled.\n\
    \    void expand(int b) {\n        auto& q = node_[b];\n        const int k =\
    \ int(q.children.size());\n        for (int c : q.children) {\n            auto&\
    \ child = node_[c];\n            child.parent = -1;\n            child.state =\
    \ 0;\n            child.previous = child.crossing = {};\n            for (int\
    \ u : child.leaves) owner_[u] = c;\n        }\n        Arc enter = q.previous;\n\
    \        const int first = owner_[enter.v];\n        int i = int(std::find(q.children.begin(),q.children.end(),first)-q.children.begin());\n\
    \        const int step = i%2 ? 1 : -1;\n        for (int h=0;;++h) {\n      \
    \      const int c = q.children[i];\n            if (h%2) activate(c,enter);\n\
    \            else {\n                node_[c].state = -1;\n                node_[c].previous\
    \ = enter;\n            }\n            if (i == 0) break;\n            int j =\
    \ (i+step+k)%k;\n            enter = step>0 ? q.cycle[i] : q.cycle[j].reversed();\n\
    \            i = j;\n        }\n        q = Block{};\n    }\n\n    bool stage()\
    \ {\n        std::fill(entry_.begin(),entry_.end(),Arc{});\n        for (auto&\
    \ q : node_) {\n            q.state = 0;\n            q.previous = q.crossing\
    \ = {};\n        }\n        int free = -1;\n        for (int b=0; b<2*n_; ++b)\
    \ if (top(b) && mate_[node_[b].base] < 0) {\n            free = node_[b].base;\n\
    \            activate(b,{});\n        }\n        if (free < 0) return false;\n\
    \        for (;;) {\n            // All unmatched vertices have an equal, minimum\
    \ vertex price.\n            enum { stop, grow, join, split } event = stop;\n\
    \            Wide delta = y_[free];\n            Arc e;\n            int blossom\
    \ = -1;\n            for (int v=0; v<n_; ++v) if (!node_[owner_[v]].state && entry_[v].u\
    \ >= 0) {\n                Wide d = slack(entry_[v]);\n                if (d <\
    \ delta) { delta = d; event = grow; e = entry_[v]; }\n            }\n        \
    \    for (int b=0; b<2*n_; ++b) if (top(b)) {\n                const auto& q =\
    \ node_[b];\n                if (q.state == 1 && q.crossing.u >= 0) {\n      \
    \              Wide d = slack(q.crossing)/2;\n                    if (d < delta)\
    \ { delta = d; event = join; e = q.crossing; }\n                } else if (b >=\
    \ n_ && q.state == -1 && q.price/2 < delta) {\n                    delta = q.price/2;\n\
    \                    event = split;\n                    blossom = b;\n      \
    \          }\n            }\n            for (int v=0; v<n_; ++v) y_[v] -= delta*node_[owner_[v]].state;\n\
    \            for (int b=n_; b<2*n_; ++b)\n                if (top(b)) node_[b].price\
    \ += 2*delta*node_[b].state;\n            if (event == stop) return false;\n \
    \           if (event == grow) {\n                auto& q = node_[owner_[e.v]];\n\
    \                q.state = -1;\n                q.previous = e;\n            \
    \    int v = mate_[q.base];\n                activate(owner_[v],{q.base,v});\n\
    \            } else if (event == join) {\n                if (connect(e)) return\
    \ true;\n            } else expand(blossom);\n        }\n    }\n\npublic:\n  \
    \  Search(int n, const std::vector<Edge>& edges, bool capped)\n        : n_(n),\
    \ edges_(edges), id_(n,std::vector<int>(n,-1)), from_(2*n),\n          owner_(n),\
    \ mate_(n,-1), y_(n), node_(2*n), entry_(n) {\n        Wide norm = 0;\n      \
    \  for (auto [u,v,w] : edges) {\n            if (u < 0 || v < 0 || u >= n || v\
    \ >= n)\n                throw std::out_of_range(\"weighted_blossom endpoint\"\
    );\n            norm = std::max(norm,w < 0 ? -Wide(w) : Wide(w));\n        }\n\
    \        if (capped) bonus_ = (n+1)*norm + 1;\n        Wide initial = 0;\n   \
    \     for (int i=0; i<int(edges.size()); ++i) {\n            auto [u,v,w] = edges[i];\n\
    \            if (u == v || w+bonus_ <= 0) continue;\n            int old = id_[u][v];\n\
    \            if (old < 0 || edges[old].weight < w) id_[u][v] = id_[v][u] = i;\n\
    \            initial = std::max(initial,w+bonus_);\n        }\n        for (int\
    \ i=0; i<n; ++i) {\n            y_[i] = initial;\n            owner_[i] = node_[i].base\
    \ = i;\n            node_[i].leaves.push_back(i);\n        }\n    }\n\n    Result\
    \ run(int cap) {\n        Result ans;\n        ans.frontier.push_back(0);\n  \
    \      while ((cap < 0 || int(ans.frontier.size())-1 < cap) && stage()) {\n  \
    \          Wide w = 0;\n            for (int u=0; u<n_; ++u) if (mate_[u] > u)\n\
    \                w += edges_[id_[u][mate_[u]]].weight;\n            ans.frontier.push_back(w);\n\
    \        }\n        for (int u=0; u<n_; ++u) if (mate_[u] > u)\n            ans.ids.push_back(id_[u][mate_[u]]);\n\
    \        ans.weight = ans.frontier.back();\n        // Remove the temporary cardinality\
    \ bonus. In fixed-size mode an\n        // equal shift of both endpoints can be\
    \ absorbed by a free dual.\n        Wide shift = n_ && cap >= 0 && int(ans.ids.size())\
    \ == cap\n            ? *std::min_element(y_.begin(),y_.end()) : 0;\n        ans.cardinality_price\
    \ = 2*(shift-bonus_);\n        for (Wide x : y_) ans.vertex_price.push_back(x-shift);\n\
    \        for (int b=n_; b<2*n_; ++b) if (node_[b].price > 0) {\n            auto&\
    \ q = node_[b];\n            std::sort(q.leaves.begin(),q.leaves.end());\n   \
    \         ans.odd_sets.push_back({std::move(q.leaves),q.price});\n        }\n\
    \        return ans;\n    }\n};\n\n} // namespace detail\n\n// cap = -1: maximum\
    \ weight, allowing the empty matching.\n// cap >= 0: attain as many pairs as possible\
    \ up to cap, then maximize weight.\ninline Result solve(int n, const std::vector<Edge>&\
    \ edges, int cap=-1) {\n    if (n < 0 || cap < -1) throw std::invalid_argument(\"\
    weighted_blossom size\");\n    if (n > 4096 || edges.size() > INT_MAX) throw std::length_error(\"\
    weighted_blossom size\");\n    return detail::Search(n,edges,cap >= 0).run(cap);\n\
    }\n\n} // namespace eez::fast::weighted_blossom\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/WeightedBlossom.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/WeightedBlossom.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::weighted_blossom\
    \ {\n\nusing Wide = __int128_t;\nstruct Edge { int u,v; long long weight; };\n\
    struct OddSet { std::vector<int> vertices; Wide price; };\nstruct Result {\n \
    \   std::vector<int> ids;\n    Wide weight = 0;\n    std::vector<Wide> frontier,\
    \ vertex_price;\n    std::vector<OddSet> odd_sets;\n    Wide cardinality_price\
    \ = 0;\n};\n\nnamespace detail {\n\nclass Search {\n    struct Arc {\n       \
    \ int u = -1, v = -1;\n        Arc reversed() const { return {v,u}; }\n    };\n\
    \    // Children form an odd cycle. Child 0 owns the base, cycle[i] points\n \
    \   // from child i to i+1; odd-indexed arcs belong to the matching.\n    struct\
    \ Block {\n        int parent = -1, base = -1, state = 0; // +1 outer, -1 inner\n\
    \        Wide price = 0;\n        Arc previous, crossing;\n        std::vector<int>\
    \ children, leaves;\n        std::vector<Arc> cycle;\n    };\n\n    int n_;\n\
    \    const std::vector<Edge>& edges_;\n    Wide bonus_ = 0;\n    std::vector<std::vector<int>>\
    \ id_, from_;\n    std::vector<int> owner_, mate_;\n    std::vector<Wide> y_;\n\
    \    std::vector<Block> node_;\n    std::vector<Arc> entry_;\n\n    bool top(int\
    \ b) const { return node_[b].base >= 0 && node_[b].parent < 0; }\n    Wide slack(Arc\
    \ e) const {\n        // Only for distinct top-level blocks. No common odd-set\
    \ dual.\n        return y_[e.u]+y_[e.v]-2*(bonus_+edges_[id_[e.u][e.v]].weight);\n\
    \    }\n    void improve(Arc& best, Arc e) const {\n        if (best.u < 0 ||\
    \ slack(e) < slack(best)) best = e;\n    }\n\n    // from_[b][v] is the cheapest\
    \ edge from outer block b to vertex v.\n    // Future dual steps shift all those\
    \ slacks equally. On contraction\n    // combine the old outer rows and scan only\
    \ the newly outer vertices.\n    void activate(int b, Arc parent, bool contraction=false)\
    \ {\n        auto& q = node_[b];\n        q.state = 1;\n        q.previous = parent;\n\
    \        q.crossing = {};\n        auto& row = from_[b];\n        row.assign(n_,-1);\n\
    \        auto relax = [&](int u,int v) {\n            if (u < 0 || owner_[v] ==\
    \ b) return;\n            int& best = row[v];\n            if (best < 0 || slack({u,v})\
    \ < slack({best,v})) best = u;\n        };\n        auto scan = [&](int u) {\n\
    \            for (int v=0; v<n_; ++v) if (id_[u][v] >= 0) relax(u,v);\n      \
    \  };\n        if (!contraction) {\n            for (int u : q.leaves) scan(u);\n\
    \        } else {\n            for (int c : q.children) {\n                if\
    \ (node_[c].state == 1) {\n                    for (int v=0; v<n_; ++v) relax(from_[c][v],v);\n\
    \                } else for (int u : node_[c].leaves) scan(u);\n            }\n\
    \        }\n        for (int v=0; v<n_; ++v) if (row[v] >= 0) {\n            Arc\
    \ e{row[v],v};\n            auto& other = node_[owner_[v]];\n            if (other.state\
    \ == 1) {\n                improve(q.crossing,e);\n                improve(other.crossing,e.reversed());\n\
    \            } else improve(entry_[v],e);\n        }\n    }\n\n    // Rotate the\
    \ near-perfect internal matching to expose leaf v as base.\n    void rebase(int\
    \ b, int v) {\n        auto& q = node_[b];\n        if (q.base == v) return;\n\
    \        int c = v;\n        while (node_[c].parent != b) c = node_[c].parent;\n\
    \        int i = int(std::find(q.children.begin(),q.children.end(),c)-q.children.begin());\n\
    \        std::rotate(q.children.begin(),q.children.begin()+i,q.children.end());\n\
    \        std::rotate(q.cycle.begin(),q.cycle.begin()+i,q.cycle.end());\n     \
    \   q.base = v;\n        rebase(c,v);\n        for (int j=1; j<int(q.children.size());\
    \ j+=2) {\n            auto [u,w] = q.cycle[j];\n            rebase(q.children[j],u);\n\
    \            rebase(q.children[j+1],w);\n            mate_[u] = w;\n         \
    \   mate_[w] = u;\n        }\n    }\n    void match(Arc e) {\n        rebase(owner_[e.u],e.u);\n\
    \        rebase(owner_[e.v],e.v);\n        mate_[e.u] = e.v;\n        mate_[e.v]\
    \ = e.u;\n    }\n    std::vector<int> ancestors(int x) const {\n        std::vector<int>\
    \ p;\n        for (;;) {\n            p.push_back(x);\n            int u = node_[x].previous.u;\n\
    \            if (u < 0) return p;\n            x = owner_[u];\n        }\n   \
    \ }\n    int fresh() {\n        for (int b=n_; b<2*n_; ++b) if (node_[b].base\
    \ < 0) return b;\n        throw std::logic_error(\"weighted_blossom block capacity\"\
    );\n    }\n    // A tight outer-outer edge either joins two trees or closes an\
    \ odd cycle.\n    bool connect(Arc e) {\n        auto a = ancestors(owner_[e.u]),\
    \ b = ancestors(owner_[e.v]);\n        if (a.back() != b.back()) {\n         \
    \   match(e);\n            for (const auto* path : {&a,&b})\n                for\
    \ (int i=1; i<int(path->size()); i+=2)\n                    match(node_[(*path)[i]].previous);\n\
    \            return true;\n        }\n        int root = a.back();\n        while\
    \ (!a.empty() && !b.empty() && a.back() == b.back()) {\n            root = a.back();\n\
    \            a.pop_back();\n            b.pop_back();\n        }\n        int\
    \ x = fresh();\n        auto& q = node_[x];\n        q.base = node_[root].base;\n\
    \        q.children.push_back(root);\n        for (auto i=a.rbegin(); i!=a.rend();\
    \ ++i) {\n            q.children.push_back(*i);\n            q.cycle.push_back(node_[*i].previous);\n\
    \        }\n        q.cycle.push_back(e);\n        for (int c : b) {\n       \
    \     q.children.push_back(c);\n            q.cycle.push_back(node_[c].previous.reversed());\n\
    \        }\n        for (int c : q.children) {\n            node_[c].parent =\
    \ x;\n            for (int u : node_[c].leaves) {\n                owner_[u] =\
    \ x;\n                q.leaves.push_back(u);\n            }\n        }\n     \
    \   activate(x,node_[root].previous,true);\n        return false;\n    }\n\n \
    \   // Recover the even alternating path inside a zero-price inner blossom.\n\
    \    // Children off that route are matched in pairs but become unlabelled.\n\
    \    void expand(int b) {\n        auto& q = node_[b];\n        const int k =\
    \ int(q.children.size());\n        for (int c : q.children) {\n            auto&\
    \ child = node_[c];\n            child.parent = -1;\n            child.state =\
    \ 0;\n            child.previous = child.crossing = {};\n            for (int\
    \ u : child.leaves) owner_[u] = c;\n        }\n        Arc enter = q.previous;\n\
    \        const int first = owner_[enter.v];\n        int i = int(std::find(q.children.begin(),q.children.end(),first)-q.children.begin());\n\
    \        const int step = i%2 ? 1 : -1;\n        for (int h=0;;++h) {\n      \
    \      const int c = q.children[i];\n            if (h%2) activate(c,enter);\n\
    \            else {\n                node_[c].state = -1;\n                node_[c].previous\
    \ = enter;\n            }\n            if (i == 0) break;\n            int j =\
    \ (i+step+k)%k;\n            enter = step>0 ? q.cycle[i] : q.cycle[j].reversed();\n\
    \            i = j;\n        }\n        q = Block{};\n    }\n\n    bool stage()\
    \ {\n        std::fill(entry_.begin(),entry_.end(),Arc{});\n        for (auto&\
    \ q : node_) {\n            q.state = 0;\n            q.previous = q.crossing\
    \ = {};\n        }\n        int free = -1;\n        for (int b=0; b<2*n_; ++b)\
    \ if (top(b) && mate_[node_[b].base] < 0) {\n            free = node_[b].base;\n\
    \            activate(b,{});\n        }\n        if (free < 0) return false;\n\
    \        for (;;) {\n            // All unmatched vertices have an equal, minimum\
    \ vertex price.\n            enum { stop, grow, join, split } event = stop;\n\
    \            Wide delta = y_[free];\n            Arc e;\n            int blossom\
    \ = -1;\n            for (int v=0; v<n_; ++v) if (!node_[owner_[v]].state && entry_[v].u\
    \ >= 0) {\n                Wide d = slack(entry_[v]);\n                if (d <\
    \ delta) { delta = d; event = grow; e = entry_[v]; }\n            }\n        \
    \    for (int b=0; b<2*n_; ++b) if (top(b)) {\n                const auto& q =\
    \ node_[b];\n                if (q.state == 1 && q.crossing.u >= 0) {\n      \
    \              Wide d = slack(q.crossing)/2;\n                    if (d < delta)\
    \ { delta = d; event = join; e = q.crossing; }\n                } else if (b >=\
    \ n_ && q.state == -1 && q.price/2 < delta) {\n                    delta = q.price/2;\n\
    \                    event = split;\n                    blossom = b;\n      \
    \          }\n            }\n            for (int v=0; v<n_; ++v) y_[v] -= delta*node_[owner_[v]].state;\n\
    \            for (int b=n_; b<2*n_; ++b)\n                if (top(b)) node_[b].price\
    \ += 2*delta*node_[b].state;\n            if (event == stop) return false;\n \
    \           if (event == grow) {\n                auto& q = node_[owner_[e.v]];\n\
    \                q.state = -1;\n                q.previous = e;\n            \
    \    int v = mate_[q.base];\n                activate(owner_[v],{q.base,v});\n\
    \            } else if (event == join) {\n                if (connect(e)) return\
    \ true;\n            } else expand(blossom);\n        }\n    }\n\npublic:\n  \
    \  Search(int n, const std::vector<Edge>& edges, bool capped)\n        : n_(n),\
    \ edges_(edges), id_(n,std::vector<int>(n,-1)), from_(2*n),\n          owner_(n),\
    \ mate_(n,-1), y_(n), node_(2*n), entry_(n) {\n        Wide norm = 0;\n      \
    \  for (auto [u,v,w] : edges) {\n            if (u < 0 || v < 0 || u >= n || v\
    \ >= n)\n                throw std::out_of_range(\"weighted_blossom endpoint\"\
    );\n            norm = std::max(norm,w < 0 ? -Wide(w) : Wide(w));\n        }\n\
    \        if (capped) bonus_ = (n+1)*norm + 1;\n        Wide initial = 0;\n   \
    \     for (int i=0; i<int(edges.size()); ++i) {\n            auto [u,v,w] = edges[i];\n\
    \            if (u == v || w+bonus_ <= 0) continue;\n            int old = id_[u][v];\n\
    \            if (old < 0 || edges[old].weight < w) id_[u][v] = id_[v][u] = i;\n\
    \            initial = std::max(initial,w+bonus_);\n        }\n        for (int\
    \ i=0; i<n; ++i) {\n            y_[i] = initial;\n            owner_[i] = node_[i].base\
    \ = i;\n            node_[i].leaves.push_back(i);\n        }\n    }\n\n    Result\
    \ run(int cap) {\n        Result ans;\n        ans.frontier.push_back(0);\n  \
    \      while ((cap < 0 || int(ans.frontier.size())-1 < cap) && stage()) {\n  \
    \          Wide w = 0;\n            for (int u=0; u<n_; ++u) if (mate_[u] > u)\n\
    \                w += edges_[id_[u][mate_[u]]].weight;\n            ans.frontier.push_back(w);\n\
    \        }\n        for (int u=0; u<n_; ++u) if (mate_[u] > u)\n            ans.ids.push_back(id_[u][mate_[u]]);\n\
    \        ans.weight = ans.frontier.back();\n        // Remove the temporary cardinality\
    \ bonus. In fixed-size mode an\n        // equal shift of both endpoints can be\
    \ absorbed by a free dual.\n        Wide shift = n_ && cap >= 0 && int(ans.ids.size())\
    \ == cap\n            ? *std::min_element(y_.begin(),y_.end()) : 0;\n        ans.cardinality_price\
    \ = 2*(shift-bonus_);\n        for (Wide x : y_) ans.vertex_price.push_back(x-shift);\n\
    \        for (int b=n_; b<2*n_; ++b) if (node_[b].price > 0) {\n            auto&\
    \ q = node_[b];\n            std::sort(q.leaves.begin(),q.leaves.end());\n   \
    \         ans.odd_sets.push_back({std::move(q.leaves),q.price});\n        }\n\
    \        return ans;\n    }\n};\n\n} // namespace detail\n\n// cap = -1: maximum\
    \ weight, allowing the empty matching.\n// cap >= 0: attain as many pairs as possible\
    \ up to cap, then maximize weight.\ninline Result solve(int n, const std::vector<Edge>&\
    \ edges, int cap=-1) {\n    if (n < 0 || cap < -1) throw std::invalid_argument(\"\
    weighted_blossom size\");\n    if (n > 4096 || edges.size() > INT_MAX) throw std::length_error(\"\
    weighted_blossom size\");\n    return detail::Search(n,edges,cap >= 0).run(cap);\n\
    }\n\n} // namespace eez::fast::weighted_blossom\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/WeightedBlossom.hpp
  requiredBy:
  - tests/weighted_blossom.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-general-weighted-matching.test.cpp
documentation_of: fast/graph/WeightedBlossom.hpp
layout: document
title: "\u4E00\u822C\u30B0\u30E9\u30D5\u306E\u6700\u5927\u91CD\u307F\u30DE\u30C3\u30C1\
  \u30F3\u30B0\uFF08Blossom\u30FB\u6700\u9069\u6027\u8A3C\u660E\uFF09"
---

二部とは限らない無向多重グラフで、端点を共有しない辺集合を重み付きで最適化する。最終解に加え、到達した辺数までの最適値と、最終解の双対証明書を返す。

## API

名前空間は `eez::fast::weighted_blossom`。
`solve(n, edges, cap=-1)` の `Edge{u,v,weight}` は 0-index の端点と符号付き 64 bit の重み。ループは無視する。同じ無向端点の平行辺からは最大重みの辺（同値なら先に入力した ID）を使う。

- `cap=-1`: 重みの和を最大化。空マッチング可、最適解中の辺数最大は保証しない。
- `cap>=0`: `cap` を超えない範囲で辺数を最大化し、その**辺数で**重み和を最大化。負辺を使うこともあり、希望した辺数が不可能なら達成可能な最大辺数を返す。
- `Result::ids`: 選んだ入力辺 ID。`weight`: 元の重みでの和。`frontier[k]`: **ちょうど** $$k$$ 辺の最大重み。取得できるのは $$0\le k\le\texttt{ids.size()}$$ だけで、`frontier[0]=0`。途中の辺集合・証明書は返さない。
- `vertex_price`, `odd_sets`（奇数頂点集合と価格）, `cardinality_price`: 最終解専用の双対証明書。重み・証明書の算術は `Wide=__int128_t`。
- $$0\le n\le4096$$、辺数は `INT_MAX` 以下。上限超過は `std::length_error`、負の頂点数・`cap<-1` は `std::invalid_argument`、端点範囲外は `std::out_of_range`。4096 は実用時間を保証する上限ではない。

```cpp
#include "fast/graph/WeightedBlossom.hpp"
#include <cassert>
int main(){
    using namespace eez::fast::weighted_blossom;
    std::vector<Edge> edges = { {0,1,8}, {1,2,7}, {2,0,6}, {2,3,-5} };
    auto free = solve(4,edges);
    assert(free.weight == 8 && free.ids.size() == 1);
    auto two = solve(4,edges,2);
    assert(two.weight == 3 && two.ids.size() == 2);
    assert(two.frontier[0] == 0 && two.frontier[1] == 8);
}
```

## 証明書の読み方

頂点価格を $$y_v$$、奇数集合価格を $$z_S$$、辺数価格を $$\lambda$$ とする。$$y_v,z_S\ge0$$、$$\lambda$$ は符号自由で、辺数を固定していない最大重みモードでは $$\lambda=0$$。全ての非ループの入力辺 $$uv$$（支配された平行辺も含む）に対し
$$
 y_u+y_v+\sum_{S\ni u,v}z_S+\lambda\ \ge\ 2w_{uv}.
$$
マッチングは各頂点を一度まで、奇数集合 $$S$$ の内部辺を $$\lfloor \lvert S\rvert/2\rfloor$$ 本まで使う。したがって、返却辺数 $$k$$ について
$$\sum_v y_v+\sum_S z_S\lfloor\lvert S\rvert/2\rfloor+\lambda k$$
は全候補の重みの 2 倍の上界。この値が返却解の重みの 2 倍に一致する。固定辺数用のこの式自体は最大辺数の証明ではない。

## 仕組みと計算量

Edmonds の重み付き blossom 法。互いに素な最上位ブロックの上で、未マッチ頂点を根とする交互森を伸ばす。同じ根の外側同士を結ぶ tight 辺は奇閉路を作るため縮約し、別の根なら増加路を得る。各 blossom の露出頂点を base とし、復元時はその頂点まで偶長の交互経路を取る。内側の blossom の価格が 0 になれば展開でき、展開後も交互森と tight なマッチ辺を維持する。外側・内側の価格を逆方向に動かして、次に辺が tight になる、内側 blossom が展開可能になる、または未マッチ頂点の価格が 0 になるまで進める。外側 blossom 内に対する頂点価格の 2 頂点分の減少は、その奇数集合価格の増加で相殺される。正価格の集合は内部で許容量までマッチされ、常に入れ子または素である。

算術は整数のまま扱う。奇数集合価格は初期値 0 から 2 倍単位で動く。tight 辺の両端の頂点価格は、重みの 2 倍と偶数の集合価格から、同じ偶奇を持つ。外側の各葉は交互森の tight 辺と縮約した奇閉路の tight 辺だけを辿って、ある未マッチ頂点へ到達できる。未マッチ頂点の価格は共通なので、外側同士の辺のスラックは偶数。外側辺のスラックの半分、内側集合価格の半分とも整数である。

各増加直後にマッチ辺の tight 性と正価格集合の飽和が成立。未マッチ頂点の価格は共通で全頂点の最小なので、その値を全頂点から引き、引いた値の 2 倍を辺数価格に足すと、同じ辺数に対する相補性が満たされる。これで途中の各重みもその辺数で最適。最大重みモードでは非正重みを除いても重みの最大値は変わらない。未マッチ頂点の価格が 0 に達した時点（または完全マッチング）で、辺数を固定しない目的に対する相補性が成立する。

上限付きモードでは内部だけで $$B=(n+1)\max_e\lvert w_e\rvert+1$$ を各辺に足す。大きい辺数は小さい辺数より必ず重みが大きいので、探索が止まるまでに $$\min(\text{最大辺数},\texttt{cap})$$ に達する。同じ辺数では一律の加算なので元の最適解と順序は同じ。返却時には、上限に達した場合だけ最小頂点価格を $$s$$ として全頂点から引き（達しない場合は $$s=0$$）、$$\lambda=2(s-B)$$ として元の重みに戻す。各制約の左辺の変化は −$$2B$$ で、選んだ $$k$$ 辺に対する上界も −$$2Bk$$。

すべての変更量の累計は初期の共通未マッチ価格以下（増加で未マッチ集合が縮むだけで、新しい未マッチ頂点は生じない）。よって個々の頂点・奇数集合の価格は $$O(n\cdot 2^{63})$$。辺数を掛ける証明書の和を含めて 128 bit に収まる。一段階では外側になった葉は外側のままなので、新しく外側になった葉の辺だけを走査する。縮約では古い外側ブロックの最良スラック行を取り込み、消費した行は再利用しない。段階内で作った blossom は外側なのでその段階では展開せず、以前からある blossom は一度ずつしか展開しない。したがってイベントは段階あたり $$O(n)$$ 回で、各イベントの候補走査と全段階の行併合・葉走査を合わせ、各増加段階 $$O(n^2)$$、全体 $$O(n^3+m)$$。作業領域は $$O(n^2)$$（入力除く）。奇数集合の個数は $$O(n)$$、入れ子集合を頂点列として返すため証明書は最悪 $$O(n^2)$$。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行の中央値。6 頂点×3,000 件では本実装 11.3 ms 対、厳密な部分集合 DP 5.80 ms。18 頂点×5 件では 0.164 ms 対 0.266 秒（部分集合 DP は約 41.6 MiB）。到達した各辺数の最適値まで一致した。

500 頂点では、奇数サイクル群を含む 799 辺で 0.131 秒、独立な最適値を持つ密グラフで 0.431 秒、乱数の符号付き密グラフで 0.641 秒（約 7.3 MiB、全入力辺で証明書を検証）。同じ 500 頂点でも正重みの完全二部なら汎用 blossom 0.319 秒に対し、割当用 Hungarian 法 0.00309 秒。二部専用法が使える入力ではそちらが速い。

[Library Checker: General Weighted Matching](https://judge.yosupo.jp/problem/general_weighted_matching) の公式 24 ケースをローカルで照合。正重みの通常の最適マッチングだけが公式の検証対象。符号付き重み・上限・辺数別最適値・証明書は独立テストで確認する。
