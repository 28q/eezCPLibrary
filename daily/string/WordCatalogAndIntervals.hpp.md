---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DAGMaximumWeightAntichain.hpp
    title: "DAG \u5230\u9054\u9806\u5E8F\u306E\u6700\u5927\u91CD\u307F\u53CD\u9396\
      \ (DAGMaximumWeightAntichain)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_12.cpp
    title: tests/sequence_text2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_text2_12_samples.cpp
    title: tests/sequence_text2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordCatalogAndIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCatalogAndIntervals.hpp
  bundledCode: "#line 2 \"daily/string/WordCatalogAndIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordCatalogAndIntervals.hpp.html\n\
    #line 2 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGMaximumWeightAntichain.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#line 8 \"\
    daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct TopologicalOrder\
    \ {\n    std::vector<int> order, cycle; // cycle omits the repeated closing vertex\n\
    \    bool unique; // false if the graph is cyclic\n    bool acyclic() const {\
    \ return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n\
    #include <span>\n#line 10 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n#include\
    \ <utility>\n#line 12 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct DAGMaximumWeightAntichain { std::int64_t weight; std::vector<int>\
    \ vertices; };\n\n// Comparability is strict reachability in the input DAG, not\
    \ just adjacency.\ninline DAGMaximumWeightAntichain maximum_weight_dag_antichain(\n\
    \    std::span<const std::int64_t> weight,std::span<const std::pair<int,int>>\
    \ edges) {\n    using I=std::int64_t;\n    if(weight.size()>static_cast<std::size_t>((std::numeric_limits<int>::max()-2)/2))\n\
    \        throw std::length_error(\"weighted antichain graph size\");\n    const\
    \ int n=static_cast<int>(weight.size()),s=2*n,t=s+1;\n    I total=0;\n    for(I\
    \ w:weight) if(w>0) {\n        if(w>std::numeric_limits<I>::max()-total) throw\
    \ std::overflow_error(\"positive antichain weight sum\");\n        total+=w;\n\
    \    }\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges) {\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"weighted antichain\
    \ edge endpoint\");\n        g[u].push_back(v);\n    }\n    if(!topological_sort(g).acyclic())\
    \ throw std::invalid_argument(\"weighted antichain requires a DAG\");\n    if(!total)\
    \ return {0,{}};\n    MaxFlow flow(t+1);\n    for(int v=0;v<n;++v) if(weight[v]>0)\
    \ {\n        flow.add_edge(s,v,weight[v]);flow.add_edge(n+v,t,weight[v]);\n  \
    \  }\n    // R vertices also act as transit states, so L(u)->R(v) paths represent\n\
    \    // transitive comparability without explicitly storing the closure.\n   \
    \ for(auto [u,v]:edges) {\n        flow.add_edge(u,n+v,total);\n        flow.add_edge(n+u,n+v,total);\n\
    \    }\n    const auto cut=flow.flow(s,t,total);\n    const auto from_source=flow.min_cut(s);\n\
    \    DAGMaximumWeightAntichain result{0,{}};\n    for(int v=0;v<n;++v) if(weight[v]>0\
    \ && from_source[v] && !from_source[n+v]) {\n        result.vertices.push_back(v);result.weight+=weight[v];\n\
    \    }\n    if(result.weight!=total-cut) throw std::logic_error(\"weighted antichain\
    \ cut invariant\");\n    return result;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #line 4 \"daily/string/PrefixFunction.hpp\"\n#include <numeric>\n#line 6 \"daily/string/PrefixFunction.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const\
    \ Seq& s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t>\
    \ pi(n);\n    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n\
    \        while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k])\
    \ ++k;\n        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class\
    \ Pattern>\nstd::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern&\
    \ pattern) {\n    const std::size_t n = text.size(), m = pattern.size();\n   \
    \ if (!m) {\n        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/string/ZAlgorithm.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html\n\
    #line 6 \"daily/string/ZAlgorithm.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Seq>\nstd::vector<std::size_t> z_algorithm(const Seq& s) {\n    const std::size_t\
    \ n = s.size();\n    std::vector<std::size_t> z(n);\n    if (!n) return z;\n \
    \   z[0] = n;\n    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {\n     \
    \   if (i < r) z[i] = std::min(r - i, z[i - l]);\n        while (z[i] < n - i\
    \ && s[z[i]] == s[i + z[i]]) ++z[i];\n        if (i + z[i] > r) {\n          \
    \  l = i;\n            r = i + z[i];\n        }\n    }\n    return z;\n}\n\n}\
    \ // namespace eez::daily\n#line 7 \"daily/string/WordCatalogAndIntervals.hpp\"\
    \n#include <array>\n#line 12 \"daily/string/WordCatalogAndIntervals.hpp\"\n#include\
    \ <map>\n#include <optional>\n#line 15 \"daily/string/WordCatalogAndIntervals.hpp\"\
    \n#include <set>\n#line 17 \"daily/string/WordCatalogAndIntervals.hpp\"\n#include\
    \ <string>\n#include <string_view>\n#include <tuple>\n#line 22 \"daily/string/WordCatalogAndIntervals.hpp\"\
    \n\nnamespace eez::daily {\ninline std::optional<std::uint64_t> cheapest_palindrome_block_concatenation(const\
    \ std::vector<std::string>& blocks,\n                                        \
    \      const std::vector<std::uint64_t>& price,std::size_t total_cap=5000) {\n\
    \    if(blocks.size()!=price.size())throw std::invalid_argument(\"cost length\"\
    );\n    std::size_t total=0;std::vector<std::string> rev;for(auto& w:blocks){\n\
    \        if(w.empty())throw std::invalid_argument(\"empty dictionary entry\");\n\
    \        if(w.size()>total_cap-total)throw std::length_error(\"dictionary budget\"\
    );\n        total+=w.size();rev.emplace_back(w.rbegin(),w.rend());}\n    using\
    \ U=std::uint64_t;auto max=std::numeric_limits<U>::max();\n    if(total>(max-2)/2)throw\
    \ std::length_error(\"state count\");\n    for(auto c:price)if(c>max/(2*U(total)+2))throw\
    \ std::length_error(\"bounded path cost would overflow\");\n    using State=std::pair<bool,std::string>;using\
    \ Item=std::pair<U,State>;\n    std::map<State,U> best;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ pq;\n    auto relax=[&](bool right,std::string s,U d){State k{right,std::move(s)};auto\
    \ it=best.find(k);\n        if(it==best.end()||d<it->second){best[k]=d;pq.emplace(d,std::move(k));}};\n\
    \    for(std::size_t i=0;i<blocks.size();++i)relax(false,blocks[i],price[i]);\n\
    \    while(!pq.empty()){auto [d,k]=pq.top();pq.pop();if(best[k]!=d)continue;auto&\
    \ [right,s]=k;\n        if(std::equal(s.begin(),s.end(),s.rbegin()))return d;\n\
    \        for(std::size_t i=0;i<blocks.size();++i){const auto& t=right?blocks[i]:rev[i];\n\
    \            if(s.starts_with(t))relax(right,s.substr(t.size()),d+price[i]);\n\
    \            else if(t.starts_with(s))relax(!right,t.substr(s.size()),d+price[i]);}}\n\
    \    return {};\n}\n\nstruct IncomparableWordSelection {std::int64_t weight;std::vector<std::size_t>\
    \ selected;};\ninline IncomparableWordSelection max_weight_substring_incomparable_set(const\
    \ std::vector<std::string>& words,const std::vector<std::int64_t>& weight){\n\
    \    if(words.size()!=weight.size())throw std::invalid_argument(\"weight length\"\
    );\n    std::map<std::string,std::size_t> ids;for(std::size_t i=0;i<words.size();++i){auto\
    \ [it,ins]=ids.try_emplace(words[i],i);if(!ins&&weight[i]>weight[it->second])it->second=i;}\n\
    \    if(ids.size()>std::size_t((std::numeric_limits<int>::max()-2)/2))throw std::length_error(\"\
    word graph cap\");\n    std::vector<std::size_t> original;std::vector<std::int64_t>\
    \ w;\n    for(auto& [_,i]:ids){original.push_back(i);w.push_back(weight[i]);}\n\
    \    std::vector<std::pair<int,int>> edges;for(int i=0;i<int(original.size());++i){auto&\
    \ p=words[original[i]];auto pi=prefix_function(p);\n        for(int j=0;j<int(original.size());++j){auto&\
    \ t=words[original[j]];if(p.size()>=t.size())continue;bool good=p.empty();\n \
    \           if(!good){std::size_t q=0;for(char c:t){while(q&&p[q]!=c)q=pi[q-1];if(p[q]==c&&++q==p.size()){good=true;break;}}}\n\
    \            if(good)edges.emplace_back(i,j);}}\n    auto sol=maximum_weight_dag_antichain(w,edges);IncomparableWordSelection\
    \ ans{sol.weight,{}};\n    for(auto i:sol.vertices)ans.selected.push_back(original[i]);\n\
    \    return ans;\n}\n\nstruct LocalFactorBeauty {bool unbounded;std::int64_t value;};\n\
    // Maximize sum of listed length-1..3 occurrence scores over all nonempty words.\n\
    inline LocalFactorBeauty maximum_trigram_word_beauty(const std::vector<std::pair<std::string,std::int64_t>>&\
    \ rules,\n                                                   std::string_view\
    \ alphabet=\"abcdefghijklmnopqrstuvwxyz\"){\n    using I=std::int64_t;if(alphabet.empty()||alphabet.size()>26)throw\
    \ std::invalid_argument(\"alphabet size must be 1..26\");\n    std::array<int,256>\
    \ rank;rank.fill(-1);int a=int(alphabet.size());for(int i=0;i<a;++i){auto c=static_cast<unsigned\
    \ char>(alphabet[i]);\n        if(rank[c]>=0)throw std::invalid_argument(\"repeated\
    \ alphabet symbol\");\n        rank[c]=i;}\n    const int states=a+a*a;I bound=std::numeric_limits<I>::max()/(states+2),magnitude=0;std::map<std::string,I>\
    \ cost;\n    for(auto& [p,v]:rules){if(p.empty()||p.size()>3)throw std::invalid_argument(\"\
    rule length must be 1..3\");\n        for(unsigned char c:p)if(rank[c]<0)throw\
    \ std::invalid_argument(\"unknown rule symbol\");\n        if(v>bound-magnitude||v<-(bound-magnitude))throw\
    \ std::length_error(\"score budget\");\n        magnitude+=v<0?-v:v;cost[p]+=v;}\n\
    \    std::vector<std::vector<std::pair<int,I>>> edges(states);auto node=[&](int\
    \ x,int y){return a+x*a+y;};\n    auto gain=[&](const std::string& p){auto it=cost.find(p);return\
    \ it==cost.end()?I(0):it->second;};\n    const I neg=std::numeric_limits<I>::min();std::vector<I>d(states,neg),nx;\n\
    \    for(int state=0;state<states;++state){bool single=state<a;int last=single?state:(state-a)%a;if(single)d[state]=gain(std::string(1,alphabet[last]));\n\
    \        for(int c=0;c<a;++c){auto y=alphabet[c];std::string pair{alphabet[last],y};\n\
    \            I add=gain(std::string(1,y))+gain(pair);if(!single)add+=gain(alphabet[(state-a)/a]+pair);\n\
    \            edges[state].emplace_back(node(last,c),add);}}\n    for(int step=0;step<states;++step){nx=d;bool\
    \ changed=false;\n        for(int i=0;i<states;++i)if(d[i]!=neg)for(auto [j,w]:edges[i])if(d[i]+w>nx[j]){nx[j]=d[i]+w;changed=true;}\n\
    \        if(!changed)return {false,*std::max_element(d.begin(),d.end())};\n  \
    \      d.swap(nx);}\n    return {true,0};\n}\n\ninline std::vector<std::size_t>\
    \ increasing_two_factor_cuts(std::string_view s){\n    auto z=z_algorithm(s);std::vector<std::size_t>\
    \ cuts;\n    for(std::size_t l=1;l<s.size();++l){auto common=std::min({l,s.size()-l,z[l]});bool\
    \ less=common==l?l<s.size()-l:\n        common<s.size()-l&&static_cast<unsigned\
    \ char>(s[common])<static_cast<unsigned char>(s[l+common]);if(less)cuts.push_back(l);}\n\
    \    return cuts;\n}\n\nclass ShiftedNoPalindromeIndex {\n    std::vector<int>\
    \ delta_;std::array<std::set<std::size_t>,2> equal_;\n    void refresh(std::size_t\
    \ p){auto n=delta_.size();if(p>=n)return;\n        for(unsigned w=0;w<2;++w){if(n-p<=w+1)continue;bool\
    \ same=w?(delta_[p+1]+delta_[p+2])%26==0:delta_[p+1]==0;\n            if(same)equal_[w].insert(p);else\
    \ equal_[w].erase(p);}}\n    void range(std::size_t l,std::size_t r)const{if(l>r||r>delta_.size())throw\
    \ std::out_of_range(\"substring\");}\npublic:\n    explicit ShiftedNoPalindromeIndex(std::string_view\
    \ s):delta_(s.size()){\n        int prev=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw\
    \ std::invalid_argument(\"lowercase required\");\n            int x=s[i]-'a';delta_[i]=(x-prev+26)%26;prev=x;}for(std::size_t\
    \ i=0;i<s.size();++i)refresh(i);}\n    void shift(std::size_t l,std::size_t r,std::int64_t\
    \ k){range(l,r);if(l==r)return;int d=int((k%26+26)%26);\n        delta_[l]=(delta_[l]+d)%26;if(r<delta_.size())delta_[r]=(delta_[r]+26-d)%26;\n\
    \        for(auto b:{l,r})for(std::size_t step=1;step<=2;++step)if(b>=step)refresh(b-step);}\n\
    \    bool no_nontrivial_palindrome(std::size_t l,std::size_t r)const{range(l,r);for(std::size_t\
    \ w=0;w<2;++w){auto p=equal_[w].lower_bound(l);\n            if(p!=equal_[w].end()&&*p<r&&r-*p>w+1)return\
    \ false;}return true;}\n};\n\ninline std::uint64_t divisible_ordered_decimal_joins(const\
    \ std::vector<std::string>& tokens,std::uint32_t mod){\n    if(!mod)throw std::invalid_argument(\"\
    zero modulus\");\n    using U=std::uint64_t;std::map<std::size_t,std::map<U,U>>\
    \ dict;std::vector<U> values;\n    std::size_t longest=0;for(auto& t:tokens){if(t.empty())throw\
    \ std::invalid_argument(\"empty digit token\");U v=0;\n        for(char c:t){if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"decimal required\");v=(10*v+unsigned(c-'0'))%mod;}\n\
    \        values.push_back(v);++dict[t.size()][v];longest=std::max(longest,t.size());}\n\
    \    std::vector<U> power(longest+1,1%mod);for(std::size_t i=1;i<=longest;++i)power[i]=power[i-1]*10%mod;\n\
    \    U ans=0;for(std::size_t i=0;i<tokens.size();++i)for(auto& [n,counts]:dict){U\
    \ x=values[i]*power[n]%mod,req=x?mod-x:0;\n        if(auto it=counts.find(req);it!=counts.end()){auto\
    \ t=it->second-(n==tokens[i].size()&&req==values[i]);\n            if(t>std::numeric_limits<U>::max()-ans)throw\
    \ std::overflow_error(\"pair count\");\n            ans+=t;}}\n    return ans;\n\
    }\n\nstruct AnagramPalindromeFix {std::size_t substitutions;std::string palindrome;};\n\
    inline AnagramPalindromeFix minimum_changes_then_smallest_palindrome(std::string_view\
    \ s){\n    std::array<std::size_t,256> count{};for(unsigned char c:s)++count[c];std::vector<unsigned>\
    \ odd;\n    for(unsigned i=0;i<256;++i)if(count[i]%2)odd.push_back(i);\n    for(std::size_t\
    \ i=0;i<odd.size()/2;++i){++count[odd[i]];--count[odd[odd.size()-1-i]];}\n   \
    \ std::string half,mid;for(unsigned i=0;i<256;++i){half.append(count[i]/2,char(i));if(count[i]%2)mid+=char(i);}\n\
    \    return {odd.size()/2,half+mid+std::string(half.rbegin(),half.rend())};\n\
    }\n\ninline std::vector<std::size_t> longest_palindrome_of_fixed_blocks(const\
    \ std::vector<std::string>& words){\n    if(words.empty())return {};\n    auto\
    \ n=words[0].size();if(!n)throw std::invalid_argument(\"positive block length\
    \ required\");\n    std::map<std::string,std::vector<std::size_t>> positions;for(std::size_t\
    \ i=0;i<words.size();++i){\n        if(words[i].size()!=n)throw std::invalid_argument(\"\
    block length mismatch\");\n        positions[words[i]].push_back(i);}\n    std::vector<std::size_t>\
    \ left,right;std::optional<std::size_t> mid;\n    for(auto&[w,p]:positions){std::string\
    \ rev(w.rbegin(),w.rend());\n        if(w==rev){for(std::size_t i=1;i<p.size();i+=2){left.push_back(p[i-1]);right.push_back(p[i]);}if(p.size()%2&&!mid)mid=p.back();}\n\
    \        else if(w<rev)if(auto t=positions.find(rev);t!=positions.end())for(std::size_t\
    \ i=0;i<std::min(p.size(),t->second.size());++i){\n            left.push_back(p[i]);right.push_back(t->second[i]);}}\n\
    \    if(mid)left.push_back(*mid);\n    left.insert(left.end(),right.rbegin(),right.rend());return\
    \ left;\n}\n\nstruct ReversibleBracketColors {int colors;std::vector<int> assigned;};\n\
    inline std::optional<ReversibleBracketColors> fewest_forward_or_reverse_balanced_groups(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::length_error(\"balance cap\");\n    std::int64_t depth=0;ReversibleBracketColors\
    \ ans{0,{}};std::array<bool,2> used{};\n    for(char c:s){if(c!='('&&c!=')')throw\
    \ std::invalid_argument(\"parenthesis required\");auto next=depth+(c=='('?1:-1);\n\
    \        int key=std::min(depth,next)<0;used[key]=true;ans.assigned.push_back(key);depth=next;}\n\
    \    if(depth)return {};\n    ans.colors=used[0]+used[1];if(!used[0])std::fill(ans.assigned.begin(),ans.assigned.end(),0);return\
    \ ans;\n}\n\n// Ordered pairs, including the same ticket twice, whose concatenation\
    \ has equal half-digit sums.\ninline std::uint64_t balanced_half_digit_joins(const\
    \ std::vector<std::string>& tickets){\n    using I=std::int64_t;using U=std::uint64_t;std::map<std::size_t,std::map<I,U>>\
    \ data;std::vector<std::vector<I>> pref;\n    for(auto& t:tickets){if(t.size()>std::size_t(std::numeric_limits<I>::max()/18))throw\
    \ std::length_error(\"digit sum cap\");\n        pref.push_back({0});for(char\
    \ c:t){if(c<'0'||c>'9')throw std::invalid_argument(\"decimal ticket required\"\
    );pref.back().push_back(pref.back().back()+(c-'0'));}\n        ++data[t.size()][pref.back().back()];}\n\
    \    U ans=0;auto add=[&](const auto& cnt,I key){auto it=cnt.find(key);if(it==cnt.end())return;\n\
    \        if(it->second>std::numeric_limits<U>::max()-ans)throw std::overflow_error(\"\
    ticket count\");\n        ans+=it->second;};\n    for(auto& p:pref){auto n=p.size()-1;for(auto&\
    \ [len,cnt]:data){if(len>n)break;\n        if((n-len)%2)continue;\n        auto\
    \ half=len+(n-len)/2;add(cnt,2*p[half]-p.back());if(len<n)add(cnt,p.back()-2*p[n-half]);}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordCatalogAndIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordCatalogAndIntervals.hpp.html\n\
    #include \"../graph/DAGMaximumWeightAntichain.hpp\"\n#include \"PrefixFunction.hpp\"\
    \n#include \"ZAlgorithm.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ cheapest_palindrome_block_concatenation(const std::vector<std::string>& blocks,\n\
    \                                              const std::vector<std::uint64_t>&\
    \ price,std::size_t total_cap=5000) {\n    if(blocks.size()!=price.size())throw\
    \ std::invalid_argument(\"cost length\");\n    std::size_t total=0;std::vector<std::string>\
    \ rev;for(auto& w:blocks){\n        if(w.empty())throw std::invalid_argument(\"\
    empty dictionary entry\");\n        if(w.size()>total_cap-total)throw std::length_error(\"\
    dictionary budget\");\n        total+=w.size();rev.emplace_back(w.rbegin(),w.rend());}\n\
    \    using U=std::uint64_t;auto max=std::numeric_limits<U>::max();\n    if(total>(max-2)/2)throw\
    \ std::length_error(\"state count\");\n    for(auto c:price)if(c>max/(2*U(total)+2))throw\
    \ std::length_error(\"bounded path cost would overflow\");\n    using State=std::pair<bool,std::string>;using\
    \ Item=std::pair<U,State>;\n    std::map<State,U> best;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ pq;\n    auto relax=[&](bool right,std::string s,U d){State k{right,std::move(s)};auto\
    \ it=best.find(k);\n        if(it==best.end()||d<it->second){best[k]=d;pq.emplace(d,std::move(k));}};\n\
    \    for(std::size_t i=0;i<blocks.size();++i)relax(false,blocks[i],price[i]);\n\
    \    while(!pq.empty()){auto [d,k]=pq.top();pq.pop();if(best[k]!=d)continue;auto&\
    \ [right,s]=k;\n        if(std::equal(s.begin(),s.end(),s.rbegin()))return d;\n\
    \        for(std::size_t i=0;i<blocks.size();++i){const auto& t=right?blocks[i]:rev[i];\n\
    \            if(s.starts_with(t))relax(right,s.substr(t.size()),d+price[i]);\n\
    \            else if(t.starts_with(s))relax(!right,t.substr(s.size()),d+price[i]);}}\n\
    \    return {};\n}\n\nstruct IncomparableWordSelection {std::int64_t weight;std::vector<std::size_t>\
    \ selected;};\ninline IncomparableWordSelection max_weight_substring_incomparable_set(const\
    \ std::vector<std::string>& words,const std::vector<std::int64_t>& weight){\n\
    \    if(words.size()!=weight.size())throw std::invalid_argument(\"weight length\"\
    );\n    std::map<std::string,std::size_t> ids;for(std::size_t i=0;i<words.size();++i){auto\
    \ [it,ins]=ids.try_emplace(words[i],i);if(!ins&&weight[i]>weight[it->second])it->second=i;}\n\
    \    if(ids.size()>std::size_t((std::numeric_limits<int>::max()-2)/2))throw std::length_error(\"\
    word graph cap\");\n    std::vector<std::size_t> original;std::vector<std::int64_t>\
    \ w;\n    for(auto& [_,i]:ids){original.push_back(i);w.push_back(weight[i]);}\n\
    \    std::vector<std::pair<int,int>> edges;for(int i=0;i<int(original.size());++i){auto&\
    \ p=words[original[i]];auto pi=prefix_function(p);\n        for(int j=0;j<int(original.size());++j){auto&\
    \ t=words[original[j]];if(p.size()>=t.size())continue;bool good=p.empty();\n \
    \           if(!good){std::size_t q=0;for(char c:t){while(q&&p[q]!=c)q=pi[q-1];if(p[q]==c&&++q==p.size()){good=true;break;}}}\n\
    \            if(good)edges.emplace_back(i,j);}}\n    auto sol=maximum_weight_dag_antichain(w,edges);IncomparableWordSelection\
    \ ans{sol.weight,{}};\n    for(auto i:sol.vertices)ans.selected.push_back(original[i]);\n\
    \    return ans;\n}\n\nstruct LocalFactorBeauty {bool unbounded;std::int64_t value;};\n\
    // Maximize sum of listed length-1..3 occurrence scores over all nonempty words.\n\
    inline LocalFactorBeauty maximum_trigram_word_beauty(const std::vector<std::pair<std::string,std::int64_t>>&\
    \ rules,\n                                                   std::string_view\
    \ alphabet=\"abcdefghijklmnopqrstuvwxyz\"){\n    using I=std::int64_t;if(alphabet.empty()||alphabet.size()>26)throw\
    \ std::invalid_argument(\"alphabet size must be 1..26\");\n    std::array<int,256>\
    \ rank;rank.fill(-1);int a=int(alphabet.size());for(int i=0;i<a;++i){auto c=static_cast<unsigned\
    \ char>(alphabet[i]);\n        if(rank[c]>=0)throw std::invalid_argument(\"repeated\
    \ alphabet symbol\");\n        rank[c]=i;}\n    const int states=a+a*a;I bound=std::numeric_limits<I>::max()/(states+2),magnitude=0;std::map<std::string,I>\
    \ cost;\n    for(auto& [p,v]:rules){if(p.empty()||p.size()>3)throw std::invalid_argument(\"\
    rule length must be 1..3\");\n        for(unsigned char c:p)if(rank[c]<0)throw\
    \ std::invalid_argument(\"unknown rule symbol\");\n        if(v>bound-magnitude||v<-(bound-magnitude))throw\
    \ std::length_error(\"score budget\");\n        magnitude+=v<0?-v:v;cost[p]+=v;}\n\
    \    std::vector<std::vector<std::pair<int,I>>> edges(states);auto node=[&](int\
    \ x,int y){return a+x*a+y;};\n    auto gain=[&](const std::string& p){auto it=cost.find(p);return\
    \ it==cost.end()?I(0):it->second;};\n    const I neg=std::numeric_limits<I>::min();std::vector<I>d(states,neg),nx;\n\
    \    for(int state=0;state<states;++state){bool single=state<a;int last=single?state:(state-a)%a;if(single)d[state]=gain(std::string(1,alphabet[last]));\n\
    \        for(int c=0;c<a;++c){auto y=alphabet[c];std::string pair{alphabet[last],y};\n\
    \            I add=gain(std::string(1,y))+gain(pair);if(!single)add+=gain(alphabet[(state-a)/a]+pair);\n\
    \            edges[state].emplace_back(node(last,c),add);}}\n    for(int step=0;step<states;++step){nx=d;bool\
    \ changed=false;\n        for(int i=0;i<states;++i)if(d[i]!=neg)for(auto [j,w]:edges[i])if(d[i]+w>nx[j]){nx[j]=d[i]+w;changed=true;}\n\
    \        if(!changed)return {false,*std::max_element(d.begin(),d.end())};\n  \
    \      d.swap(nx);}\n    return {true,0};\n}\n\ninline std::vector<std::size_t>\
    \ increasing_two_factor_cuts(std::string_view s){\n    auto z=z_algorithm(s);std::vector<std::size_t>\
    \ cuts;\n    for(std::size_t l=1;l<s.size();++l){auto common=std::min({l,s.size()-l,z[l]});bool\
    \ less=common==l?l<s.size()-l:\n        common<s.size()-l&&static_cast<unsigned\
    \ char>(s[common])<static_cast<unsigned char>(s[l+common]);if(less)cuts.push_back(l);}\n\
    \    return cuts;\n}\n\nclass ShiftedNoPalindromeIndex {\n    std::vector<int>\
    \ delta_;std::array<std::set<std::size_t>,2> equal_;\n    void refresh(std::size_t\
    \ p){auto n=delta_.size();if(p>=n)return;\n        for(unsigned w=0;w<2;++w){if(n-p<=w+1)continue;bool\
    \ same=w?(delta_[p+1]+delta_[p+2])%26==0:delta_[p+1]==0;\n            if(same)equal_[w].insert(p);else\
    \ equal_[w].erase(p);}}\n    void range(std::size_t l,std::size_t r)const{if(l>r||r>delta_.size())throw\
    \ std::out_of_range(\"substring\");}\npublic:\n    explicit ShiftedNoPalindromeIndex(std::string_view\
    \ s):delta_(s.size()){\n        int prev=0;for(std::size_t i=0;i<s.size();++i){if(s[i]<'a'||s[i]>'z')throw\
    \ std::invalid_argument(\"lowercase required\");\n            int x=s[i]-'a';delta_[i]=(x-prev+26)%26;prev=x;}for(std::size_t\
    \ i=0;i<s.size();++i)refresh(i);}\n    void shift(std::size_t l,std::size_t r,std::int64_t\
    \ k){range(l,r);if(l==r)return;int d=int((k%26+26)%26);\n        delta_[l]=(delta_[l]+d)%26;if(r<delta_.size())delta_[r]=(delta_[r]+26-d)%26;\n\
    \        for(auto b:{l,r})for(std::size_t step=1;step<=2;++step)if(b>=step)refresh(b-step);}\n\
    \    bool no_nontrivial_palindrome(std::size_t l,std::size_t r)const{range(l,r);for(std::size_t\
    \ w=0;w<2;++w){auto p=equal_[w].lower_bound(l);\n            if(p!=equal_[w].end()&&*p<r&&r-*p>w+1)return\
    \ false;}return true;}\n};\n\ninline std::uint64_t divisible_ordered_decimal_joins(const\
    \ std::vector<std::string>& tokens,std::uint32_t mod){\n    if(!mod)throw std::invalid_argument(\"\
    zero modulus\");\n    using U=std::uint64_t;std::map<std::size_t,std::map<U,U>>\
    \ dict;std::vector<U> values;\n    std::size_t longest=0;for(auto& t:tokens){if(t.empty())throw\
    \ std::invalid_argument(\"empty digit token\");U v=0;\n        for(char c:t){if(c<'0'||c>'9')throw\
    \ std::invalid_argument(\"decimal required\");v=(10*v+unsigned(c-'0'))%mod;}\n\
    \        values.push_back(v);++dict[t.size()][v];longest=std::max(longest,t.size());}\n\
    \    std::vector<U> power(longest+1,1%mod);for(std::size_t i=1;i<=longest;++i)power[i]=power[i-1]*10%mod;\n\
    \    U ans=0;for(std::size_t i=0;i<tokens.size();++i)for(auto& [n,counts]:dict){U\
    \ x=values[i]*power[n]%mod,req=x?mod-x:0;\n        if(auto it=counts.find(req);it!=counts.end()){auto\
    \ t=it->second-(n==tokens[i].size()&&req==values[i]);\n            if(t>std::numeric_limits<U>::max()-ans)throw\
    \ std::overflow_error(\"pair count\");\n            ans+=t;}}\n    return ans;\n\
    }\n\nstruct AnagramPalindromeFix {std::size_t substitutions;std::string palindrome;};\n\
    inline AnagramPalindromeFix minimum_changes_then_smallest_palindrome(std::string_view\
    \ s){\n    std::array<std::size_t,256> count{};for(unsigned char c:s)++count[c];std::vector<unsigned>\
    \ odd;\n    for(unsigned i=0;i<256;++i)if(count[i]%2)odd.push_back(i);\n    for(std::size_t\
    \ i=0;i<odd.size()/2;++i){++count[odd[i]];--count[odd[odd.size()-1-i]];}\n   \
    \ std::string half,mid;for(unsigned i=0;i<256;++i){half.append(count[i]/2,char(i));if(count[i]%2)mid+=char(i);}\n\
    \    return {odd.size()/2,half+mid+std::string(half.rbegin(),half.rend())};\n\
    }\n\ninline std::vector<std::size_t> longest_palindrome_of_fixed_blocks(const\
    \ std::vector<std::string>& words){\n    if(words.empty())return {};\n    auto\
    \ n=words[0].size();if(!n)throw std::invalid_argument(\"positive block length\
    \ required\");\n    std::map<std::string,std::vector<std::size_t>> positions;for(std::size_t\
    \ i=0;i<words.size();++i){\n        if(words[i].size()!=n)throw std::invalid_argument(\"\
    block length mismatch\");\n        positions[words[i]].push_back(i);}\n    std::vector<std::size_t>\
    \ left,right;std::optional<std::size_t> mid;\n    for(auto&[w,p]:positions){std::string\
    \ rev(w.rbegin(),w.rend());\n        if(w==rev){for(std::size_t i=1;i<p.size();i+=2){left.push_back(p[i-1]);right.push_back(p[i]);}if(p.size()%2&&!mid)mid=p.back();}\n\
    \        else if(w<rev)if(auto t=positions.find(rev);t!=positions.end())for(std::size_t\
    \ i=0;i<std::min(p.size(),t->second.size());++i){\n            left.push_back(p[i]);right.push_back(t->second[i]);}}\n\
    \    if(mid)left.push_back(*mid);\n    left.insert(left.end(),right.rbegin(),right.rend());return\
    \ left;\n}\n\nstruct ReversibleBracketColors {int colors;std::vector<int> assigned;};\n\
    inline std::optional<ReversibleBracketColors> fewest_forward_or_reverse_balanced_groups(std::string_view\
    \ s){\n    if(s.size()>std::size_t(std::numeric_limits<std::int64_t>::max()))throw\
    \ std::length_error(\"balance cap\");\n    std::int64_t depth=0;ReversibleBracketColors\
    \ ans{0,{}};std::array<bool,2> used{};\n    for(char c:s){if(c!='('&&c!=')')throw\
    \ std::invalid_argument(\"parenthesis required\");auto next=depth+(c=='('?1:-1);\n\
    \        int key=std::min(depth,next)<0;used[key]=true;ans.assigned.push_back(key);depth=next;}\n\
    \    if(depth)return {};\n    ans.colors=used[0]+used[1];if(!used[0])std::fill(ans.assigned.begin(),ans.assigned.end(),0);return\
    \ ans;\n}\n\n// Ordered pairs, including the same ticket twice, whose concatenation\
    \ has equal half-digit sums.\ninline std::uint64_t balanced_half_digit_joins(const\
    \ std::vector<std::string>& tickets){\n    using I=std::int64_t;using U=std::uint64_t;std::map<std::size_t,std::map<I,U>>\
    \ data;std::vector<std::vector<I>> pref;\n    for(auto& t:tickets){if(t.size()>std::size_t(std::numeric_limits<I>::max()/18))throw\
    \ std::length_error(\"digit sum cap\");\n        pref.push_back({0});for(char\
    \ c:t){if(c<'0'||c>'9')throw std::invalid_argument(\"decimal ticket required\"\
    );pref.back().push_back(pref.back().back()+(c-'0'));}\n        ++data[t.size()][pref.back().back()];}\n\
    \    U ans=0;auto add=[&](const auto& cnt,I key){auto it=cnt.find(key);if(it==cnt.end())return;\n\
    \        if(it->second>std::numeric_limits<U>::max()-ans)throw std::overflow_error(\"\
    ticket count\");\n        ans+=it->second;};\n    for(auto& p:pref){auto n=p.size()-1;for(auto&\
    \ [len,cnt]:data){if(len>n)break;\n        if((n-len)%2)continue;\n        auto\
    \ half=len+(n-len)/2;add(cnt,2*p[half]-p.back());if(len<n)add(cnt,p.back()-2*p[n-half]);}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/DAGMaximumWeightAntichain.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: daily/string/WordCatalogAndIntervals.hpp
  requiredBy:
  - tests/sequence_text2_12_samples.cpp
  - tests/sequence_text2_12.cpp
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordCatalogAndIntervals.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u6587\u5B57\u5217\u9078\u629E\u3068\u7DE8\u96C6\u30FB\
  \u533A\u9593\u5224\u5B9A"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-least-cost-palindrome-from-dictionary"></a>

## 費用付き辞書文字列の任意回連結による最小非空回文費用

非空文字列辞書と各要素の使用費用が与えられる。各要素を任意回使用できるとき、1要素以上の連結が回文になる最小費用を求める。

- **API:** `cheapest_palindrome_block_concatenation(blocks,price,total_cap=5000)`。料金は非負。辞書総長は上限以内、最大単価と状態数から有限単純路の料金をuint64に収める。空の辞書に解はない。
- **根拠:** 左右外側から文字を相殺し、どちら側にどんな不一致未検査の残りがあるかを状態とする。短い側へ次の語を足し、比較可能な部分が全一致したときだけ遷移する。残りが回文なら中央が閉じる。残りは語またはその逆語の接尾辞なので有限状態、非負料金の最短路でよい。
- **計算量:** 総長 $T$、語数 $M$、最大長 $L$ で保守的に $O(TM(L+1)\log(TM+2))$ 時間、優先キューの陳腐項を含め $O(TM(L+1))$ 空間。

<a id="text-weighted-incomparable-substrings"></a>

## 互いの部分文字列にならない語を最大重みで選ぶ

重みつきの語列に対し、選んだ異なる添字の語が互いに連続部分文字列とならない部分集合の最大重みを求める。

- **API:** `max_weight_substring_incomparable_set(words,weight)`。空選択可。同一の綴りは異なる添字でも同時選択不可。最大流の容量条件は既存のDAGMaximumWeightAntichainと同じ。
- **根拠:** 等しい語では最大重みの代表だけ残す。KMPで真の包含を判定して短い語から長い語へ辺を張ると、ちょうど包含順序のDAGができる。既存の重み付き最大反鎖から元添字を復元する。
- **計算量:** 相異なる語数 $D$、辺数 $E$、入力語数 $M$、最大長 $L$、総長 $T$ で $O(T\log(M+2)+D^2(L+1)+D^2(D+E)+M\log(M+2))$ 時間、$O(T+D+E)$ 空間。

<a id="text-optimize-local-word-scores"></a>

## 長さ1〜3の部分文字列の出現重み和の最大値と非有界判定

アルファベットと長さ1〜3の各語片の整数点数に対し、作る非空語の全ての語片出現点数の和が有限最大か上限なしかを求める。

- **API:** `maximum_trigram_word_beauty(rules,alphabet)`。異なる1〜26文字、既定は英小文字。同じ語片の採点は加算。点数絶対値の和に上限があり、状態数倍がint64に入らなければ length_error。
- **根拠:** 次に1文字を足す得点は直前2文字で決まる。末尾1字・末尾2字を頂点にしたグラフで、先頭文字を必ず1つ選んでから最長路を緩和する。頂点数回目でも改善するなら到達可能な正閉路があり上限なし。
- **計算量:** 文字種数 $A$、状態数 $V=A+A^2$、規則数 $R$ として $O(AV^2+(R+AV)\log(R+2))$ 時間、$O(AV+R)$ 空間。

<a id="text-increasing-two-factor-cuts"></a>

## 左が右より辞書順で小さい全切断位置

語を二つの非空連続片に切ったとき、左片が右片より辞書順で小さい全ての切れ目を求める。

- **API:** `increasing_two_factor_cuts(s)`。辞書順は符号なしバイト。2個以上の片の狭義増加分割が存在するかも、結果が空かで判定できる。
- **根拠:** Z配列の位置値を両片長で切り詰めれば共通接頭辞長。どちらかが尽きたか、次の異字の大小を比較する。多片分割の第1片は第2片より小さいので、第2片以降を結合しても大小は変わらない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shift-range-no-palindrome-query"></a>

## 区間の一斉文字シフト後に回文を含まないか調べる

英小文字列に対し、半開区間の全字を循環シフトする更新と、指定区間に長さ2以上の回文部分文字列がないかの照会を処理する。

- **API:** `ShiftedNoPalindromeIndex(s); shift(l,r,k); no_nontrivial_palindrome(l,r)`。負のシフト可。範囲違反は out_of_range。幅0または1なら必ず真。
- **根拠:** どんな非自明回文も中心部に長さ2か3の回文を持つ。これらの開始点を順序集合に保存する。区間シフトは隣接文字の差分の両境界だけを変えるので、長さ2・3の判定を定数個更新すればよい。
- **計算量:** 構築 $O(N\log(N+2))$、更新・照会 $O(\log(N+2))$ 時間、$O(N)$ 空間。

<a id="text-ordered-divisible-decimal-concatenations"></a>

## 連結した十進整数が法で割り切れる相異なる添字対数

十進表記の列と法に対し、二つの相異なる添字を順に連結した数が法で割り切れる順序対の数を求める。

- **API:** `divisible_ordered_decimal_joins(tokens,mod)`。各語は非空。先頭0は表記長として保存する。法は正のuint32。答えがuint64を超えれば overflow_error。
- **根拠:** 第2語の桁数 $d$ を固定すると、その必要剰余は $-x\,10^d$ と一意。桁数と剰余別の頻度を引き、同じ添字を数えた場合だけ1引く。
- **計算量:** 語数 $M$、桁数の異種数 $D$、総長 $T$ に対し $O(T+MD\log(M+2))$ 時間、$O(T+M)$ 空間。

<a id="text-anagram-palindrome-substitution-optimum"></a>

## 自由な並び替えを許し最少置換で最小回文を作る

バイト列に対し、文字の並べ替えは無料として、最少の1文字置換で作れる辞書順最小の回文を求める。

- **API:** `minimum_changes_then_smallest_palindrome(s)`。元と同じ長さ・バイト順。
- **根拠:** 奇数頻度が $H$ 個なら、1置換で2個まで偶数化できるので $\lfloor H/2\rfloor$ が下界。大きい側の奇数を小さい側の奇数へ移すと同じ最少手数で左半分が辞書順最小になり、余る奇数を中央に置ける。
- **計算量:** $O(N+256)$ 時間、出力を含め $O(N+256)$ 空間。

<a id="text-longest-palindrome-by-equal-width-blocks"></a>

## 等幅語片を一度ずつ使い最長回文を構成

等長の非空語片の列に対し、一部を選んで好きな順に連結して得られる回文の最長構成を求める。

- **API:** `longest_palindrome_of_fixed_blocks(words)`。同一綴りの別添字を許す。使わない語があってよい。
- **根拠:** 語片幅が揃うので、左右対称の位置は必ず互いの逆語。非自己回文は相手との少ない方の個数まで、自己回文は同種の2個ずつを使う。残る自己回文1個だけを中央に置ける。
- **計算量:** 片数 $M$、共通長 $L$ で $O(M L\log(M+2))$ 時間・$O(ML+M)$ 空間。

<a id="text-forward-or-reverse-bracket-coloring"></a>

## 正方向または逆方向で正則となる括弧部分列への最小彩色数

括弧列に対し、各色の部分列が順方向か逆方向の少なくとも一方で均衡するように最少色数で彩色する。

- **API:** `fewest_forward_or_reverse_balanced_groups(s)`。色番号は0始まり。空語は0色。逆読みでは記号自体は入れ替えない。
- **根拠:** 総収支が0でなければ不可能。高さ0以上にある辺を一色、0以下にある辺を他色にすると、各色は同じ符号の閉じた行程の連結なので順・逆で正しくなる。両符号に入る語は元も逆も正しくなく1色では不可能。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-equal-half-sum-ticket-concatenations"></a>

## 連結すると偶数長かつ前半・後半の桁和が等しい順序付き添字対数

十進表記の列に対し、2つの表記を順に連結すると偶数長となり、前半と後半の桁和が等しくなる順序対の個数を求める。

- **API:** `balanced_half_digit_joins(tickets)`。同じ添字を2回選べる。先頭0・空の切符可。uint64を超える答えは overflow_error。
- **根拠:** 長い方を固定し、短い方の長さを同じ偶奇に限る。長い切符の前半または後半の必要部分の桁和から、相手の全桁和が一意に決まる。両向きを長さ別頻度で数え、等長時は片方向だけで重複を避ける。
- **計算量:** 語数 $M$、長さの異種数 $D$、総長 $T$ に対し $O(T+MD\log(M+2))$ 時間、$O(T+M)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordCatalogAndIntervals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(cheapest_palindrome_block_concatenation({"ab","ba"},{2,5})==7);
    assert(max_weight_substring_incomparable_set({"a","ab","bc"},{2,4,3}).weight==7);
    assert(maximum_trigram_word_beauty({ {"aa",1} },"a").unbounded);
    assert(increasing_two_factor_cuts("aba")==std::vector<std::size_t>({1}));
    ShiftedNoPalindromeIndex idx("abc"); assert(idx.no_nontrivial_palindrome(0,3));
    idx.shift(1,2,-1); assert(!idx.no_nontrivial_palindrome(0,3));
    assert(divisible_ordered_decimal_joins({"1","2","3"},3)==2);
    assert(minimum_changes_then_smallest_palindrome("aabbcd").palindrome=="abccba");
    assert(longest_palindrome_of_fixed_blocks({"ab","ba","cc"}).size()==3);
    assert(fewest_forward_or_reverse_balanced_groups("())(")->colors==2);
    assert(balanced_half_digit_joins({"1","2","12"})==3);
}
~~~
