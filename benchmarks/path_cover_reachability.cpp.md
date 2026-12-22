---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DAGReachability.hpp
    title: "DAG \u306E\u5230\u9054\u53EF\u80FD\u6027\u3068\u63A8\u79FB\u7C21\u7D04"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':warning:'
    path: fast/graph/PathCoverReachability.hpp
    title: "\u5C11\u6570\u306E\u30D1\u30B9\u306B\u5206\u304B\u308C\u305F DAG \u306E\
      \u5230\u9054\u5224\u5B9A\u30FB\u63A8\u79FB\u7C21\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/PathCoverReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/PathCoverReachability.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"fast/graph/PathCoverReachability.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #line 11 \"fast/graph/PathCoverReachability.hpp\"\n\nnamespace eez::fast {\n\n\
    // Reflexive reachability in a DAG partitioned into supplied directed paths.\n\
    // For each (source,path) store the first reachable position on that path.\nclass\
    \ PathCoverReachability {\n    int k_=0;\n    std::vector<int> path_, pos_, start_,\
    \ vertices_, first_, count_;\n    std::vector<std::pair<int,int>> reduction_;\n\
    \    static constexpr int none=std::numeric_limits<int>::max();\n    void vertex(int\
    \ u) const {\n        if (u<0 || static_cast<std::size_t>(u)>=path_.size())\n\
    \            throw std::out_of_range(\"path reachability vertex\");\n    }\n \
    \   std::size_t row(int u) const { return static_cast<std::size_t>(u)*k_; }\n\n\
    public:\n    PathCoverReachability(int n,std::span<const std::pair<int,int>> edges,\n\
    \                          std::span<const std::vector<int>> paths,\n        \
    \                  std::size_t max_table_bytes=std::numeric_limits<std::size_t>::max())\
    \ {\n        if (n<0 || paths.size()>static_cast<std::size_t>(n))\n          \
    \  throw std::invalid_argument(\"invalid DAG size or path count\");\n        k_=static_cast<int>(paths.size());\
    \ path_.assign(n,-1); pos_.resize(n);\n        std::vector<int> successor(n,-1);\n\
    \        start_.push_back(0);\n        for (int c=0;c<k_;++c) {\n            if\
    \ (paths[c].empty()) throw std::invalid_argument(\"empty cover path\");\n    \
    \        int previous=-1;\n            for (int v:paths[c]) {\n              \
    \  vertex(v);\n                if (path_[v]!=-1) throw std::invalid_argument(\"\
    duplicate cover vertex\");\n                path_[v]=c; pos_[v]=static_cast<int>(vertices_.size())-start_.back();\n\
    \                if (previous!=-1) successor[previous]=v;\n                vertices_.push_back(v);\
    \ previous=v;\n            }\n            start_.push_back(static_cast<int>(vertices_.size()));\n\
    \        }\n        if (vertices_.size()!=static_cast<std::size_t>(n))\n     \
    \       throw std::invalid_argument(\"incomplete path partition\");\n\n      \
    \  std::vector<std::vector<int>> out(n);\n        std::vector<int> backwards;\n\
    \        {\n            std::vector<std::vector<int>> incoming(n);\n         \
    \   for (auto [u,v]:edges) {\n                vertex(u); vertex(v); incoming[v].push_back(u);\n\
    \                if (successor[u]==v) successor[u]=-1;\n            }\n      \
    \      if (std::any_of(successor.begin(),successor.end(),[](int x){return x!=-1;}))\n\
    \                throw std::invalid_argument(\"missing cover path arc\");\n  \
    \          auto topo=eez::daily::topological_sort(incoming);\n            if (!topo.acyclic())\
    \ throw std::invalid_argument(\"cyclic path reachability input\");\n         \
    \   backwards=std::move(topo.order);\n            // Append destinations in topological\
    \ order, deduplicating equal arcs.\n            for (auto i=backwards.rbegin();i!=backwards.rend();++i)\
    \ for(int u:incoming[*i])\n                if (out[u].empty() || out[u].back()!=*i)\
    \ out[u].push_back(*i);\n        }\n        const std::size_t limit=std::min(first_.max_size(),max_table_bytes/sizeof(int));\n\
    \        if (k_ && static_cast<std::size_t>(n)>limit/static_cast<std::size_t>(k_))\n\
    \            throw std::length_error(\"path reachability table exceeds budget\"\
    );\n        first_.assign(static_cast<std::size_t>(n)*k_,none);\n        count_.resize(n);\n\
    \        for (int u:backwards) {\n            int* dest=first_.data()+row(u);\n\
    \            for (int v:out[u]) {\n                if (dest[path_[v]]<=pos_[v])\
    \ continue; // reached via earlier neighbor\n                reduction_.emplace_back(u,v);\n\
    \                const int* source=first_.data()+row(v);\n                for(int\
    \ c=0;c<k_;++c) dest[c]=std::min(dest[c],source[c]);\n            }\n        \
    \    // Adding the self-position too early would skip an essential own-path arc.\n\
    \            dest[path_[u]]=pos_[u];\n            for (int c=0;c<k_;++c) if (dest[c]!=none)\n\
    \                count_[u]+=start_[c+1]-start_[c]-dest[c];\n        }\n    }\n\
    \n    int path_count() const noexcept { return k_; }\n    bool reachable(int u,int\
    \ v) const {\n        vertex(u); vertex(v);\n        return first_[row(u)+path_[v]]<=pos_[v];\n\
    \    }\n    int reachable_count(int u) const { vertex(u); return count_[u]; }\n\
    \    std::span<const int> reachable_suffix(int u,int c) const {\n        vertex(u);\n\
    \        if (c<0 || c>=k_) throw std::out_of_range(\"cover path\");\n        const\
    \ int p=first_[row(u)+c];\n        if (p==none) return {};\n        return std::span<const\
    \ int>(vertices_).subspan(\n            static_cast<std::size_t>(start_[c]+p),static_cast<std::size_t>(start_[c+1]-start_[c]-p));\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const noexcept\
    \ { return reduction_; }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/graph/DAGReachability.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html\n\
    #line 5 \"daily/graph/DAGReachability.hpp\"\n#include <bit>\n#line 7 \"daily/graph/DAGReachability.hpp\"\
    \n#include <cstdint>\n#line 12 \"daily/graph/DAGReachability.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass DAGReachability {\n    using Word=std::uint64_t;\n   \
    \ std::vector<std::vector<Word>> reach_;\n    std::vector<std::pair<int,int>>\
    \ reduction_;\n    void check(int u) const {\n        if (u<0 || std::size_t(u)>=reach_.size())\
    \ throw std::out_of_range(\"DAG reachability vertex\");\n    }\n    bool test(int\
    \ u,int v) const { return (reach_[u][v/64]>>(v%64)&Word(1))!=0; }\n\npublic:\n\
    \    DAGReachability(int n,std::span<const std::pair<int,int>> edges) {\n    \
    \    if (n<0) throw std::invalid_argument(\"negative DAG size\");\n        const\
    \ std::size_t blocks=(std::size_t(n)+63)/64;\n        reach_.resize(n);\n    \
    \    std::vector<std::vector<int>> g(n);\n        for (auto [u,v]:edges) { check(u);\
    \ check(v); g[u].push_back(v); }\n        auto t=topological_sort(g);\n      \
    \  if (!t.acyclic()) throw std::invalid_argument(\"reachability input is not a\
    \ DAG\");\n        std::vector<int> rank(n);\n        for (int i=0;i<n;++i) rank[t.order[i]]=i;\n\
    \        for (auto i=t.order.rbegin();i!=t.order.rend();++i) {\n            int\
    \ u=*i;\n            auto& row=reach_[u];\n            row.assign(blocks,0);\n\
    \            row[u/64] |= Word(1)<<(u%64);\n            // Earlier outgoing neighbors\
    \ are the only ones that can reach a\n            // later neighbor. Skip an edge\
    \ when an alternate path is known.\n            std::sort(g[u].begin(),g[u].end(),[&](int\
    \ a,int b) { return rank[a]<rank[b]; });\n            for (int v:g[u]) if (!test(u,v))\
    \ {\n                reduction_.emplace_back(u,v);\n                for (std::size_t\
    \ j=0;j<blocks;++j) row[j]|=reach_[v][j];\n            }\n        }\n    }\n\n\
    \    bool reachable(int u,int v) const { check(u); check(v); return test(u,v);\
    \ }\n    int reachable_count(int u) const {\n        check(u);\n        int count=0;\n\
    \        for (Word w:reach_[u]) count+=std::popcount(w);\n        return count;\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const { return\
    \ reduction_; }\n};\n\n} // namespace eez::daily\n#line 4 \"benchmarks/path_cover_reachability.cpp\"\
    \n#include <chrono>\n#line 6 \"benchmarks/path_cover_reachability.cpp\"\n#include\
    \ <cstdlib>\n#include <iostream>\n#include <numeric>\n#include <random>\n#include\
    \ <string_view>\n#line 13 \"benchmarks/path_cover_reachability.cpp\"\n#include\
    \ <sys/resource.h>\nusing F=eez::fast::PathCoverReachability;\nusing D=eez::daily::DAGReachability;\n\
    using Edge=std::pair<int,int>;\nusing Clock=std::chrono::steady_clock;\nstruct\
    \ Fixture {\n    int n;\n    std::vector<Edge> e;\n    std::vector<std::vector<int>>\
    \ cover;\n    std::vector<Edge> q;\n};\nstatic Fixture make(int n,int k,bool balanced,int\
    \ q) {\n    std::mt19937 rng(173923);\n    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::shuffle(order.begin(),order.end(),rng);\n    Fixture d{n,{},std::vector<std::vector<int>>(k),{}};\n\
    \    for(int i=0;i<n;++i) {\n        const int r=i<k ? i : balanced ? i%k : int(rng()%2\
    \ ? rng()%k : 0);\n        auto& p=d.cover[r];\n        if(!p.empty()) d.e.emplace_back(p.back(),order[i]);\n\
    \        p.push_back(order[i]);\n        if(i+1<n) for(int j=0;j<3;++j) {\n  \
    \          const int f=std::min(n-i-1,7*k);\n            d.e.emplace_back(order[i],order[i+1+rng()%f]);\n\
    \        }\n    }\n    std::shuffle(d.e.begin(),d.e.end(),rng);\n    for(int i=0;i<q;++i)\
    \ d.q.emplace_back(rng()%n,rng()%n);\n    return d;\n}\nstatic std::uint64_t checksum(const\
    \ auto& s,const Fixture& d) {\n    std::uint64_t x=0;\n    for(auto [a,b]:d.q)\
    \ x=x*1099511628211ULL+s.reachable(a,b);\n    for(int i=0;i<d.n;++i) x=x*1099511628211ULL+s.reachable_count(i);\n\
    \    return x;\n}\nstatic double ms(Clock::time_point a, Clock::time_point b)\
    \ {\n    return std::chrono::duration<double,std::milli>(b-a).count();\n}\nstatic\
    \ double median(std::vector<double> t) {\n    std::sort(t.begin(),t.end());return\
    \ t[t.size()/2];\n}\nstatic void bench(int n,int k,bool bal,int q) {\n    const\
    \ auto d=make(n,k,bal,q);\n    {\n        F f(n,d.e,d.cover);\n        D g(n,d.e);\n\
    \        for(auto [a,b]:d.q) if(f.reachable(a,b)!=g.reachable(a,b)) std::abort();\n\
    \        for(int i=0;i<n;++i) if(f.reachable_count(i)!=g.reachable_count(i)) std::abort();\n\
    \        auto a=f.reduction_edges(),b=g.reduction_edges();\n        std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());\n\
    \        if(a!=b) std::abort();\n    }\n    std::vector<double> bb,qb,tb,bf,qf,tf;\n\
    \    std::uint64_t a=0,b=0;\n    for(int trial=0;trial<5;++trial) {\n        auto\
    \ chain=[&]{\n            auto s=Clock::now();const F f(n,d.e,d.cover);const auto\
    \ built=Clock::now();\n            a=checksum(f,d);const auto solved=Clock::now();\n\
    \            bf.push_back(ms(s,built));qf.push_back(ms(built,solved));tf.push_back(ms(s,solved));\n\
    \        };\n        auto dense=[&]{\n            auto s=Clock::now();const D\
    \ g(n,d.e);const auto built=Clock::now();\n            b=checksum(g,d);const auto\
    \ solved=Clock::now();\n            bb.push_back(ms(s,built));qb.push_back(ms(built,solved));tb.push_back(ms(s,solved));\n\
    \        };\n        if(trial&1) { chain();dense(); } else { dense();chain();\
    \ }\n        if(a!=b) std::abort();\n    }\n    std::cout<<\"n=\"<<n<<\" k=\"\
    <<k<<\" m=\"<<d.e.size()<<\" q=\"<<q<<\" balanced=\"<<bal\n        <<\" preproc\
    \ \"<<median(bb)<<\" -> \"<<median(bf)<<\", query \"<<median(qb)<<\" -> \"<<median(qf)\n\
    \        <<\" total \"<<median(tb)<<\" -> \"<<median(tf)<<\" ms, \"<<median(tb)/median(tf)\n\
    \        <<\"x checksum \"<<a<<'\\n';\n}\nint main(int argc,char** argv) {\n \
    \   if(argc==3) {\n        bool wide=std::string_view(argv[1])==\"wide\";\n  \
    \      int n=wide?2400:18000, k=wide?300:8;\n        const auto d=make(n,k,true,50000);\n\
    \        std::uint64_t a=0;\n        if(std::string_view(argv[2])==\"fast\") {\
    \ const F f(n,d.e,d.cover);a=checksum(f,d); }\n        else { const D f(n,d.e);a=checksum(f,d);\
    \ }\n        rusage ru{};getrusage(RUSAGE_SELF,&ru);\n        std::cout<<argv[1]<<'\
    \ '<<argv[2]<<\" max RSS \"<<ru.ru_maxrss<<\" KiB check \"<<a<<'\\n';\n      \
    \  return 0;\n    }\n    bench(32,2,true,20);\n    bench(2400,8,true,50000);\n\
    \    bench(18000,8,true,50000);\n    bench(18000,8,false,50000);\n    bench(2400,300,true,50000);\n\
    }\n"
  code: "#include \"../fast/graph/PathCoverReachability.hpp\"\n#include \"../daily/graph/DAGReachability.hpp\"\
    \n#include <algorithm>\n#include <chrono>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n#include <sys/resource.h>\nusing F=eez::fast::PathCoverReachability;\n\
    using D=eez::daily::DAGReachability;\nusing Edge=std::pair<int,int>;\nusing Clock=std::chrono::steady_clock;\n\
    struct Fixture {\n    int n;\n    std::vector<Edge> e;\n    std::vector<std::vector<int>>\
    \ cover;\n    std::vector<Edge> q;\n};\nstatic Fixture make(int n,int k,bool balanced,int\
    \ q) {\n    std::mt19937 rng(173923);\n    std::vector<int> order(n);std::iota(order.begin(),order.end(),0);\n\
    \    std::shuffle(order.begin(),order.end(),rng);\n    Fixture d{n,{},std::vector<std::vector<int>>(k),{}};\n\
    \    for(int i=0;i<n;++i) {\n        const int r=i<k ? i : balanced ? i%k : int(rng()%2\
    \ ? rng()%k : 0);\n        auto& p=d.cover[r];\n        if(!p.empty()) d.e.emplace_back(p.back(),order[i]);\n\
    \        p.push_back(order[i]);\n        if(i+1<n) for(int j=0;j<3;++j) {\n  \
    \          const int f=std::min(n-i-1,7*k);\n            d.e.emplace_back(order[i],order[i+1+rng()%f]);\n\
    \        }\n    }\n    std::shuffle(d.e.begin(),d.e.end(),rng);\n    for(int i=0;i<q;++i)\
    \ d.q.emplace_back(rng()%n,rng()%n);\n    return d;\n}\nstatic std::uint64_t checksum(const\
    \ auto& s,const Fixture& d) {\n    std::uint64_t x=0;\n    for(auto [a,b]:d.q)\
    \ x=x*1099511628211ULL+s.reachable(a,b);\n    for(int i=0;i<d.n;++i) x=x*1099511628211ULL+s.reachable_count(i);\n\
    \    return x;\n}\nstatic double ms(Clock::time_point a, Clock::time_point b)\
    \ {\n    return std::chrono::duration<double,std::milli>(b-a).count();\n}\nstatic\
    \ double median(std::vector<double> t) {\n    std::sort(t.begin(),t.end());return\
    \ t[t.size()/2];\n}\nstatic void bench(int n,int k,bool bal,int q) {\n    const\
    \ auto d=make(n,k,bal,q);\n    {\n        F f(n,d.e,d.cover);\n        D g(n,d.e);\n\
    \        for(auto [a,b]:d.q) if(f.reachable(a,b)!=g.reachable(a,b)) std::abort();\n\
    \        for(int i=0;i<n;++i) if(f.reachable_count(i)!=g.reachable_count(i)) std::abort();\n\
    \        auto a=f.reduction_edges(),b=g.reduction_edges();\n        std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());\n\
    \        if(a!=b) std::abort();\n    }\n    std::vector<double> bb,qb,tb,bf,qf,tf;\n\
    \    std::uint64_t a=0,b=0;\n    for(int trial=0;trial<5;++trial) {\n        auto\
    \ chain=[&]{\n            auto s=Clock::now();const F f(n,d.e,d.cover);const auto\
    \ built=Clock::now();\n            a=checksum(f,d);const auto solved=Clock::now();\n\
    \            bf.push_back(ms(s,built));qf.push_back(ms(built,solved));tf.push_back(ms(s,solved));\n\
    \        };\n        auto dense=[&]{\n            auto s=Clock::now();const D\
    \ g(n,d.e);const auto built=Clock::now();\n            b=checksum(g,d);const auto\
    \ solved=Clock::now();\n            bb.push_back(ms(s,built));qb.push_back(ms(built,solved));tb.push_back(ms(s,solved));\n\
    \        };\n        if(trial&1) { chain();dense(); } else { dense();chain();\
    \ }\n        if(a!=b) std::abort();\n    }\n    std::cout<<\"n=\"<<n<<\" k=\"\
    <<k<<\" m=\"<<d.e.size()<<\" q=\"<<q<<\" balanced=\"<<bal\n        <<\" preproc\
    \ \"<<median(bb)<<\" -> \"<<median(bf)<<\", query \"<<median(qb)<<\" -> \"<<median(qf)\n\
    \        <<\" total \"<<median(tb)<<\" -> \"<<median(tf)<<\" ms, \"<<median(tb)/median(tf)\n\
    \        <<\"x checksum \"<<a<<'\\n';\n}\nint main(int argc,char** argv) {\n \
    \   if(argc==3) {\n        bool wide=std::string_view(argv[1])==\"wide\";\n  \
    \      int n=wide?2400:18000, k=wide?300:8;\n        const auto d=make(n,k,true,50000);\n\
    \        std::uint64_t a=0;\n        if(std::string_view(argv[2])==\"fast\") {\
    \ const F f(n,d.e,d.cover);a=checksum(f,d); }\n        else { const D f(n,d.e);a=checksum(f,d);\
    \ }\n        rusage ru{};getrusage(RUSAGE_SELF,&ru);\n        std::cout<<argv[1]<<'\
    \ '<<argv[2]<<\" max RSS \"<<ru.ru_maxrss<<\" KiB check \"<<a<<'\\n';\n      \
    \  return 0;\n    }\n    bench(32,2,true,20);\n    bench(2400,8,true,50000);\n\
    \    bench(18000,8,true,50000);\n    bench(18000,8,false,50000);\n    bench(2400,300,true,50000);\n\
    }\n"
  dependsOn:
  - fast/graph/PathCoverReachability.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/graph/DAGReachability.hpp
  isVerificationFile: false
  path: benchmarks/path_cover_reachability.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/path_cover_reachability.cpp
layout: document
redirect_from:
- /library/benchmarks/path_cover_reachability.cpp
- /library/benchmarks/path_cover_reachability.cpp.html
title: benchmarks/path_cover_reachability.cpp
---
