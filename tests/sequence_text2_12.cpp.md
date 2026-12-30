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
  - icon: ':warning:'
    path: daily/string/WordCatalogAndIntervals.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u6587\u5B57\u5217\u9078\u629E\u3068\u7DE8\u96C6\
      \u30FB\u533A\u9593\u5224\u5B9A"
  - icon: ':heavy_check_mark:'
    path: daily/string/ZAlgorithm.hpp
    title: "\u5404\u4F4D\u7F6E\u3068\u63A5\u982D\u8F9E\u306E\u6700\u9577\u4E00\u81F4\
      \uFF08Z \u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"tests/sequence_text2_12.cpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static\
    \ std::size_t tests;\ntemplate<class F>static void words(const S&a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool pal(const S&s){return\
    \ std::equal(s.begin(),s.end(),s.rbegin());}\nstatic bool bracket(const S&s){int\
    \ h=0;for(char c:s){h+=(c=='(')?1:-1;if(h<0)return false;}return h==0;}\nstatic\
    \ void dictionaries(){\n    W pool{\"a\",\"ab\",\"abb\",\"aa\",\"bb\",\"ba\",\"\
    bba\",\"cc\",\"ac\",\"bbca\",\"caab\",\"bbab\"};std::mt19937 g(7196);\n    for(int\
    \ z=0;z<2500;++z){W w;std::vector<U>p;std::vector<std::int64_t> wt;for(unsigned\
    \ n=g()%6,i=0;i<n;++i){w.push_back(pool[g()%pool.size()]);p.push_back(1+g()%4);wt.push_back(int(g()%14)-3);}\n\
    \        std::optional<U> best;\n        auto dfs=[&](auto&&self,const S&s,U cost)->void{if(!s.empty()&&pal(s)){if(!best||cost<*best)best=cost;return;}\n\
    \            for(std::size_t j=0;j<w.size();++j)if(cost+p[j]<=8)self(self,s+w[j],cost+p[j]);};dfs(dfs,\"\
    \",0);\n        auto got=cheapest_palindrome_block_concatenation(w,p);if(got&&*got>8)got.reset();assert(best==got);++tests;\n\
    \        std::int64_t optimum=0;auto ok=[&](const auto& selected){for(auto i:selected)for(auto\
    \ j:selected)if(i!=j&&w[i].find(w[j])!=w[i].npos)return false;return true;};\n\
    \        for(unsigned m=0;m<(1u<<w.size());++m){std::vector<std::size_t> chosen;std::int64_t\
    \ value=0;for(std::size_t i=0;i<w.size();++i)if(m>>i&1){chosen.push_back(i);value+=wt[i];}\n\
    \            if(ok(chosen))optimum=std::max(optimum,value);}\n        auto select=max_weight_substring_incomparable_set(w,wt);assert(select.weight==optimum&&ok(select.selected));\n\
    \        std::int64_t actual=0;std::set<std::size_t> seen;for(auto i:select.selected){assert(i<w.size()&&seen.insert(i).second);actual+=wt[i];}assert(actual==optimum);++tests;\n\
    \    }\n    assert(!cheapest_palindrome_block_concatenation({\"ab\",\"ac\",\"\
    abc\"},{0,1,2}));\n    assert(cheapest_palindrome_block_concatenation({\"ab\"\
    ,\"ba\"},{~U(0)/200,0})==~U(0)/200);\n    for(unsigned mode=0;mode<1200;++mode){std::vector<std::pair<S,std::int64_t>>\
    \ rules;\n        words(\"ab\",3,[&](const S&s){if(!s.empty()&&g()%3)rules.emplace_back(s,int(g()%8)-4);});\n\
    \        auto score=[&](const S&s){std::int64_t val=0;for(auto&[pat,p]:rules)for(std::size_t\
    \ i=0;i+pat.size()<=s.size();++i)if(s.compare(i,pat.size(),pat)==0)val+=p;return\
    \ val;};\n        bool unbounded=false;words(\"ab\",4,[&](const S&s){if(s.empty())return;S\
    \ three=s+s+s;unbounded|=score(three+s)>score(three);});\n        auto sol=maximum_trigram_word_beauty(rules,\"\
    ab\");assert(sol.unbounded==unbounded);\n        if(!unbounded){std::optional<std::int64_t>\
    \ bound;words(\"ab\",6,[&](const S&s){if(!s.empty()){auto v=score(s);if(!bound||v>*bound)bound=v;}});assert(sol.value==bound);}\n\
    \        ++tests;\n    }\n}\nstatic void windows(){\n    words(\"abc\",7,[](const\
    \ S&s){std::vector<std::size_t> want;for(std::size_t i=1;i<s.size();++i)if(s.substr(0,i)<s.substr(i))want.push_back(i);\n\
    \        assert(increasing_two_factor_cuts(s)==want);++tests;\n        std::array<int,256>\
    \ have{};for(unsigned char c:s)++have[c];auto got=minimum_changes_then_smallest_palindrome(s);std::optional<std::pair<std::size_t,S>>\
    \ best;\n        words(\"abc\",int((s.size()+1)/2),[&](const S&half){if(half.size()!=(s.size()+1)/2)return;\n\
    \            auto start=half.substr(0,s.size()/2);S w=half+S(start.rbegin(),start.rend());std::array<int,256>\
    \ count{};for(unsigned char c:w)++count[c];std::size_t diff=0;\n            for(int\
    \ c='a';c<='c';++c)diff+=std::max(0,count[c]-have[c]);\n            auto v=std::pair{diff,w};if(!best||v<*best)best=v;});\n\
    \        assert(got.substitutions==best->first&&got.palindrome==best->second);++tests;\n\
    \    });\n    std::mt19937 g(73192);for(int trial=0;trial<1300;++trial){S s(g()%20,'a');for(auto&\
    \ c:s)c+=g()%7;ShiftedNoPalindromeIndex index(s);\n        for(unsigned j=0;j<35;++j){std::size_t\
    \ l=g()%(s.size()+1),r=g()%(s.size()+1);if(l>r)std::swap(l,r);int k=int(g()%101)-50;index.shift(l,r,k);\n\
    \            for(std::size_t p=l;p<r;++p)s[p]=char('a'+(s[p]-'a'+k+52)%26);\n\
    \            l=g()%(s.size()+1);r=g()%(s.size()+1);if(l>r)std::swap(l,r);bool\
    \ ok=true;\n            for(std::size_t a=l;a<r;++a)for(auto b=a+2;b<=r;++b)if(pal(s.substr(a,b-a)))ok=false;\n\
    \            assert(index.no_nontrivial_palindrome(l,r)==ok);++tests;}\n    }\n\
    }\nstatic void supply(){\n    std::mt19937 g(99821);for(int z=0;z<4200;++z){W\
    \ t;for(unsigned n=g()%9,i=0;i<n;++i){S w(1+g()%8,'0');for(auto& c:w)c+=g()%10;t.push_back(w);}\n\
    \        U divisor=static_cast<unsigned>(1+g()%60);if(z%4==0)divisor=4294967295u;\n\
    \        U match=0,lucky=0;for(std::size_t i=0;i<t.size();++i)for(std::size_t\
    \ j=0;j<t.size();++j){auto w=t[i]+t[j];U v=0;int sum=0;for(std::size_t p=0;p<w.size();++p){\n\
    \            v=(10*v+(w[p]-'0'))%divisor;sum+=(p<w.size()/2?1:-1)*(w[p]-'0');}\n\
    \            match+=i!=j&&!v;lucky+=w.size()%2==0&&!sum;}\n        assert(match==divisible_ordered_decimal_joins(t,std::uint32_t(divisor))&&lucky==balanced_half_digit_joins(t));tests+=2;\n\
    \    }\n    W words4{\"aa\",\"ab\",\"ba\",\"bb\"};for(int z=0;z<520;++z){W w(g()%8);for(auto&\
    \ t:w)t=words4[g()%4];\n        std::size_t best=0;auto brute=[&](auto&& f,unsigned\
    \ used,const S&s)->void{if(pal(s))best=std::max(best,s.size()/2);\n          \
    \  for(unsigned j=0;j<w.size();++j)if(!(used>>j&1))f(f,used|(1u<<j),s+w[j]);};brute(brute,0,\"\
    \");\n        auto out=longest_palindrome_of_fixed_blocks(w);S joined;std::set<std::size_t>\
    \ seen;\n        for(auto i:out){assert(i<w.size()&&seen.insert(i).second);joined+=w[i];}assert(out.size()==best&&pal(joined));++tests;\n\
    \    }\n    words(\"()\",9,[](const S&s){auto good=[](const S&t){return bracket(t)||bracket(S(t.rbegin(),t.rend()));};int\
    \ best=3;if(s.empty())best=0;else if(good(s))best=1;else{\n        for(unsigned\
    \ m=1;m<(1u<<s.size())-1;++m){S a,b;for(std::size_t i=0;i<s.size();++i)(m>>i&1?a:b)+=s[i];if(good(a)&&good(b))best=2;}}\n\
    \        auto out=fewest_forward_or_reverse_balanced_groups(s);assert(bool(out)==(best<3));if(out){assert(out->colors==best&&out->assigned.size()==s.size());W\
    \ parts(best);\n            for(std::size_t i=0;i<s.size();++i)parts.at(out->assigned[i])+=s[i];\n\
    \            for(auto& p:parts)assert(!p.empty()&&good(p));}++tests;});\n}\nint\
    \ main(){dictionaries();windows();supply();std::cout<<tests<<\" independent checks\\\
    n\";}\n"
  code: "#include \"../daily/string/WordCatalogAndIntervals.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily;using S=std::string;using\
    \ W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;\ntemplate<class\
    \ F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}\n\
    static bool bracket(const S&s){int h=0;for(char c:s){h+=(c=='(')?1:-1;if(h<0)return\
    \ false;}return h==0;}\nstatic void dictionaries(){\n    W pool{\"a\",\"ab\",\"\
    abb\",\"aa\",\"bb\",\"ba\",\"bba\",\"cc\",\"ac\",\"bbca\",\"caab\",\"bbab\"};std::mt19937\
    \ g(7196);\n    for(int z=0;z<2500;++z){W w;std::vector<U>p;std::vector<std::int64_t>\
    \ wt;for(unsigned n=g()%6,i=0;i<n;++i){w.push_back(pool[g()%pool.size()]);p.push_back(1+g()%4);wt.push_back(int(g()%14)-3);}\n\
    \        std::optional<U> best;\n        auto dfs=[&](auto&&self,const S&s,U cost)->void{if(!s.empty()&&pal(s)){if(!best||cost<*best)best=cost;return;}\n\
    \            for(std::size_t j=0;j<w.size();++j)if(cost+p[j]<=8)self(self,s+w[j],cost+p[j]);};dfs(dfs,\"\
    \",0);\n        auto got=cheapest_palindrome_block_concatenation(w,p);if(got&&*got>8)got.reset();assert(best==got);++tests;\n\
    \        std::int64_t optimum=0;auto ok=[&](const auto& selected){for(auto i:selected)for(auto\
    \ j:selected)if(i!=j&&w[i].find(w[j])!=w[i].npos)return false;return true;};\n\
    \        for(unsigned m=0;m<(1u<<w.size());++m){std::vector<std::size_t> chosen;std::int64_t\
    \ value=0;for(std::size_t i=0;i<w.size();++i)if(m>>i&1){chosen.push_back(i);value+=wt[i];}\n\
    \            if(ok(chosen))optimum=std::max(optimum,value);}\n        auto select=max_weight_substring_incomparable_set(w,wt);assert(select.weight==optimum&&ok(select.selected));\n\
    \        std::int64_t actual=0;std::set<std::size_t> seen;for(auto i:select.selected){assert(i<w.size()&&seen.insert(i).second);actual+=wt[i];}assert(actual==optimum);++tests;\n\
    \    }\n    assert(!cheapest_palindrome_block_concatenation({\"ab\",\"ac\",\"\
    abc\"},{0,1,2}));\n    assert(cheapest_palindrome_block_concatenation({\"ab\"\
    ,\"ba\"},{~U(0)/200,0})==~U(0)/200);\n    for(unsigned mode=0;mode<1200;++mode){std::vector<std::pair<S,std::int64_t>>\
    \ rules;\n        words(\"ab\",3,[&](const S&s){if(!s.empty()&&g()%3)rules.emplace_back(s,int(g()%8)-4);});\n\
    \        auto score=[&](const S&s){std::int64_t val=0;for(auto&[pat,p]:rules)for(std::size_t\
    \ i=0;i+pat.size()<=s.size();++i)if(s.compare(i,pat.size(),pat)==0)val+=p;return\
    \ val;};\n        bool unbounded=false;words(\"ab\",4,[&](const S&s){if(s.empty())return;S\
    \ three=s+s+s;unbounded|=score(three+s)>score(three);});\n        auto sol=maximum_trigram_word_beauty(rules,\"\
    ab\");assert(sol.unbounded==unbounded);\n        if(!unbounded){std::optional<std::int64_t>\
    \ bound;words(\"ab\",6,[&](const S&s){if(!s.empty()){auto v=score(s);if(!bound||v>*bound)bound=v;}});assert(sol.value==bound);}\n\
    \        ++tests;\n    }\n}\nstatic void windows(){\n    words(\"abc\",7,[](const\
    \ S&s){std::vector<std::size_t> want;for(std::size_t i=1;i<s.size();++i)if(s.substr(0,i)<s.substr(i))want.push_back(i);\n\
    \        assert(increasing_two_factor_cuts(s)==want);++tests;\n        std::array<int,256>\
    \ have{};for(unsigned char c:s)++have[c];auto got=minimum_changes_then_smallest_palindrome(s);std::optional<std::pair<std::size_t,S>>\
    \ best;\n        words(\"abc\",int((s.size()+1)/2),[&](const S&half){if(half.size()!=(s.size()+1)/2)return;\n\
    \            auto start=half.substr(0,s.size()/2);S w=half+S(start.rbegin(),start.rend());std::array<int,256>\
    \ count{};for(unsigned char c:w)++count[c];std::size_t diff=0;\n            for(int\
    \ c='a';c<='c';++c)diff+=std::max(0,count[c]-have[c]);\n            auto v=std::pair{diff,w};if(!best||v<*best)best=v;});\n\
    \        assert(got.substitutions==best->first&&got.palindrome==best->second);++tests;\n\
    \    });\n    std::mt19937 g(73192);for(int trial=0;trial<1300;++trial){S s(g()%20,'a');for(auto&\
    \ c:s)c+=g()%7;ShiftedNoPalindromeIndex index(s);\n        for(unsigned j=0;j<35;++j){std::size_t\
    \ l=g()%(s.size()+1),r=g()%(s.size()+1);if(l>r)std::swap(l,r);int k=int(g()%101)-50;index.shift(l,r,k);\n\
    \            for(std::size_t p=l;p<r;++p)s[p]=char('a'+(s[p]-'a'+k+52)%26);\n\
    \            l=g()%(s.size()+1);r=g()%(s.size()+1);if(l>r)std::swap(l,r);bool\
    \ ok=true;\n            for(std::size_t a=l;a<r;++a)for(auto b=a+2;b<=r;++b)if(pal(s.substr(a,b-a)))ok=false;\n\
    \            assert(index.no_nontrivial_palindrome(l,r)==ok);++tests;}\n    }\n\
    }\nstatic void supply(){\n    std::mt19937 g(99821);for(int z=0;z<4200;++z){W\
    \ t;for(unsigned n=g()%9,i=0;i<n;++i){S w(1+g()%8,'0');for(auto& c:w)c+=g()%10;t.push_back(w);}\n\
    \        U divisor=static_cast<unsigned>(1+g()%60);if(z%4==0)divisor=4294967295u;\n\
    \        U match=0,lucky=0;for(std::size_t i=0;i<t.size();++i)for(std::size_t\
    \ j=0;j<t.size();++j){auto w=t[i]+t[j];U v=0;int sum=0;for(std::size_t p=0;p<w.size();++p){\n\
    \            v=(10*v+(w[p]-'0'))%divisor;sum+=(p<w.size()/2?1:-1)*(w[p]-'0');}\n\
    \            match+=i!=j&&!v;lucky+=w.size()%2==0&&!sum;}\n        assert(match==divisible_ordered_decimal_joins(t,std::uint32_t(divisor))&&lucky==balanced_half_digit_joins(t));tests+=2;\n\
    \    }\n    W words4{\"aa\",\"ab\",\"ba\",\"bb\"};for(int z=0;z<520;++z){W w(g()%8);for(auto&\
    \ t:w)t=words4[g()%4];\n        std::size_t best=0;auto brute=[&](auto&& f,unsigned\
    \ used,const S&s)->void{if(pal(s))best=std::max(best,s.size()/2);\n          \
    \  for(unsigned j=0;j<w.size();++j)if(!(used>>j&1))f(f,used|(1u<<j),s+w[j]);};brute(brute,0,\"\
    \");\n        auto out=longest_palindrome_of_fixed_blocks(w);S joined;std::set<std::size_t>\
    \ seen;\n        for(auto i:out){assert(i<w.size()&&seen.insert(i).second);joined+=w[i];}assert(out.size()==best&&pal(joined));++tests;\n\
    \    }\n    words(\"()\",9,[](const S&s){auto good=[](const S&t){return bracket(t)||bracket(S(t.rbegin(),t.rend()));};int\
    \ best=3;if(s.empty())best=0;else if(good(s))best=1;else{\n        for(unsigned\
    \ m=1;m<(1u<<s.size())-1;++m){S a,b;for(std::size_t i=0;i<s.size();++i)(m>>i&1?a:b)+=s[i];if(good(a)&&good(b))best=2;}}\n\
    \        auto out=fewest_forward_or_reverse_balanced_groups(s);assert(bool(out)==(best<3));if(out){assert(out->colors==best&&out->assigned.size()==s.size());W\
    \ parts(best);\n            for(std::size_t i=0;i<s.size();++i)parts.at(out->assigned[i])+=s[i];\n\
    \            for(auto& p:parts)assert(!p.empty()&&good(p));}++tests;});\n}\nint\
    \ main(){dictionaries();windows();supply();std::cout<<tests<<\" independent checks\\\
    n\";}\n"
  dependsOn:
  - daily/string/WordCatalogAndIntervals.hpp
  - daily/graph/DAGMaximumWeightAntichain.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/string/PrefixFunction.hpp
  - daily/string/ZAlgorithm.hpp
  isVerificationFile: false
  path: tests/sequence_text2_12.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_12.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_12.cpp
- /library/tests/sequence_text2_12.cpp.html
title: tests/sequence_text2_12.cpp
---
