---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/KCoreDecomposition.hpp
    title: "k-core \u3068\u9000\u5316\u9806\u5E8F"
  - icon: ':warning:'
    path: fast/graph/EdgeTrussness.hpp
    title: "k-truss \u5206\u89E3\uFF1A\u5404\u8FBA\u3092\u652F\u3048\u308B\u4E09\u89D2\
      \u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/EdgeTrussness.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeTrussness.hpp.html\n\
    #line 2 \"daily/graph/KCoreDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KCoreDecomposition\
    \ {\n    std::vector<int> core,order;\n    int degeneracy=0;\n};\n\ninline KCoreDecomposition\
    \ k_core_decomposition(\n    int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    if\
    \ (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))\n        throw\
    \ std::length_error(\"too many core decomposition edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"core decomposition vertex\");\n        if (u==v) throw\
    \ std::invalid_argument(\"core decomposition self-loop\");\n        adj[u].push_back(v);\
    \ adj[v].push_back(u);\n    }\n    KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};\n\
    \    auto& d=r.core; auto& order=r.order;\n    int max_deg=0;\n    for (int u=0;u<n;++u)\
    \ { d[u]=int(adj[u].size()); max_deg=std::max(max_deg,d[u]); }\n    std::vector<int>\
    \ first(std::size_t(max_deg)+1),pos(n);\n    for (int x:d) ++first[x];\n    for\
    \ (int x=0,i=0;x<=max_deg;++x) { int count=first[x]; first[x]=i; i+=count; }\n\
    \    auto next=first;\n    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++; order[pos[u]]=u;\
    \ }\n    for (int u:order) {\n        for (int v:adj[u]) if (d[v]>d[u]) {\n  \
    \          const int j=first[d[v]]++, w=order[j];\n            std::swap(order[pos[v]],order[j]);\
    \ std::swap(pos[v],pos[w]);\n            --d[v];\n        }\n        r.degeneracy=std::max(r.degeneracy,d[u]);\n\
    \    }\n    return r;\n}\n\n} // namespace eez::daily\n#line 5 \"fast/graph/EdgeTrussness.hpp\"\
    \n#include <cstddef>\n#line 10 \"fast/graph/EdgeTrussness.hpp\"\n\nnamespace eez::fast\
    \ {\n\n// Per input edge, the largest k such that it survives (k-2)-triangle-support\
    \ peeling.\ninline std::vector<int> edge_trussness(int n, std::span<const std::pair<int,int>>\
    \ edges) {\n    using Arc = std::pair<int,int>; // (vertex, original edge id)\n\
    \    std::vector<std::vector<Arc>> out;\n    {\n        const auto kcore = eez::daily::k_core_decomposition(n,edges);\
    \ // also validates endpoints\n        std::vector<int> rank(n);\n        for\
    \ (int i=0; i<n; ++i) rank[kcore.order[i]]=i;\n        out.resize(n);\n      \
    \  for (int i=0; i<static_cast<int>(edges.size()); ++i) {\n            auto [u,v]\
    \ = edges[i];\n            if (rank[u]>rank[v]) std::swap(u,v);\n            out[u].push_back({v,i});\n\
    \        }\n    }\n    std::vector<int> mark(n,-1);\n    for (int u=0; u<n; ++u)\
    \ for (auto [v,id] : out[u]) {\n        (void)id;\n        if (mark[v]==u) throw\
    \ std::invalid_argument(\"parallel truss edges\");\n        mark[v]=u;\n    }\n\
    \    std::fill(mark.begin(),mark.end(),-1);\n    // Every triangle has a unique\
    \ first, middle and last vertex in degeneracy order.\n    auto triangles = [&](auto\
    \ emit) {\n        for (const auto& a : out) if (a.size()>1) {\n            for\
    \ (auto [v,id] : a) mark[v]=id;\n            for (auto [v,uv] : a) for (auto [w,vw]\
    \ : out[v])\n                if (mark[w]!=-1) emit(uv,vw,mark[w]);\n         \
    \   for (auto [v,id] : a) { (void)id; mark[v]=-1; }\n        }\n    };\n    const\
    \ int m=static_cast<int>(edges.size());\n    std::vector<int> support(m);\n  \
    \  triangles([&](int a,int b,int c) { ++support[a]; ++support[b]; ++support[c];\
    \ });\n    const int high = m ? *std::max_element(support.begin(),support.end())\
    \ : 0;\n    if (!high) return std::vector<int>(m,2);\n\n    using Partners = std::pair<int,int>;\n\
    \    std::vector<Partners> partner;\n    std::vector<std::size_t> start(edges.size()+1);\n\
    \    for (int i=0;i<m;++i) {\n        if (static_cast<std::size_t>(support[i])>partner.max_size()-start[i])\n\
    \            throw std::length_error(\"too many triangle incidences\");\n    \
    \    start[i+1]=start[i]+static_cast<std::size_t>(support[i]);\n    }\n    partner.resize(start.back());\n\
    \    {\n        auto at=start;\n        triangles([&](int a,int b,int c) {\n \
    \           partner[at[a]++]={b,c}; partner[at[b]++]={a,c}; partner[at[c]++]={a,b};\n\
    \        });\n    }\n\n    // The array order consists of buckets of nondecreasing\
    \ (clamped) support.\n    std::vector<int> first(static_cast<std::size_t>(high)+1),pos(m),order(m);\n\
    \    for (int s : support) ++first[s];\n    int prefix=0;\n    for (int& count\
    \ : first) { int size=count; count=prefix; prefix+=size; }\n    {\n        auto\
    \ at=first;\n        for (int e=0; e<m; ++e) { pos[e]=at[support[e]]++; order[pos[e]]=e;\
    \ }\n    }\n    for (int i=0;i<m;++i) {\n        const int e=order[i], level=support[e];\n\
    \        pos[e]=-1;\n        auto drop = [&](int a) {\n            const int s=support[a];\n\
    \            if (s<=level) return;\n            const int dst=first[s]++, old=pos[a],\
    \ b=order[dst];\n            std::swap(order[old],order[dst]);\n            pos[a]=dst;\
    \ pos[b]=old;\n            --support[a];\n        };\n        for (auto j=start[e];\
    \ j<start[e+1]; ++j) {\n            const auto [a,b]=partner[j];\n           \
    \ if (pos[a]!=-1 && pos[b]!=-1) { drop(a); drop(b); }\n        }\n    }\n    for\
    \ (int& s:support) s+=2;\n    return support;\n}\n\n} // namespace eez::fast\n\
    #line 3 \"benchmarks/edge_trussness.cpp\"\n#include <array>\n#include <chrono>\n\
    #include <cstdint>\n#include <cstdlib>\n#include <iomanip>\n#include <iostream>\n\
    #line 10 \"benchmarks/edge_trussness.cpp\"\n#include <numeric>\n#include <random>\n\
    #include <set>\n#line 14 \"benchmarks/edge_trussness.cpp\"\n#include <string_view>\n\
    #line 17 \"benchmarks/edge_trussness.cpp\"\n#include <sys/resource.h>\n\nusing\
    \ Edge=std::pair<int,int>;\n\n// Orient by (degree, id), enumerate all triangles\
    \ once. Conventional indexed\n// min heap for supports instead of linear bucket\
    \ operations. Store incidences\n// as vectors per edge for the baseline (small\
    \ and simple).\nstatic std::vector<int> heap_truss(int n,std::span<const Edge>\
    \ edges) {\n    const int m=int(edges.size());\n    std::vector<int> deg(n), chosen(n,-1);\n\
    \    for (const auto& [a,b]:edges) { ++deg[a]; ++deg[b]; }\n    std::vector<std::vector<Edge>>\
    \ out(n);\n    for (int i=0;i<m;++i) {\n        auto [a,b]=edges[i];\n       \
    \ if (std::pair{deg[a],a}>std::pair{deg[b],b}) std::swap(a,b);\n        out[a].push_back({b,i});\n\
    \    }\n    std::vector<std::array<int,3>> triangles;\n    std::vector<std::vector<int>>\
    \ incident(m);\n    for (int a=0;a<n;++a) {\n        for (const auto& [b,u]:out[a])\
    \ chosen[b]=u;\n        for (const auto& [b,u]:out[a]) for (const auto& [c,v]:out[b])\
    \ {\n            if (chosen[c]<0) continue;\n            const int t=int(triangles.size()),\
    \ w=chosen[c];\n            triangles.push_back({u,v,w});\n            incident[u].push_back(t);\
    \ incident[v].push_back(t); incident[w].push_back(t);\n        }\n        for\
    \ (const auto& [b,u]:out[a]) chosen[b]=-1;\n    }\n    std::vector<int> support(m),\
    \ hp(m), pos(m), truss(m);\n    for (int i=0;i<m;++i) support[i]=int(incident[i].size());\n\
    \    std::iota(hp.begin(),hp.end(),0);\n    auto less=[&](int x,int y) { return\
    \ support[x]<support[y]; };\n    std::make_heap(hp.begin(),hp.end(),[&](int x,int\
    \ y){return less(y,x);});\n    for(int i=0;i<m;++i) pos[hp[i]]=i;\n    auto sw=[&](int\
    \ i,int j) {\n        std::swap(hp[i],hp[j]); pos[hp[i]]=i; pos[hp[j]]=j;\n  \
    \  };\n    std::vector<bool> dead(triangles.size());\n    for (int i=0;i<m;++i)\
    \ {\n        const int e=hp[0], s=support[e];\n        hp[0]=hp.back(); pos[hp[0]]=0;\
    \ hp.pop_back(); pos[e]=-1;\n        for (int p=0;2*p+1<int(hp.size());) {\n \
    \           int q=2*p+1;\n            if (q+1<int(hp.size()) && less(hp[q+1],hp[q]))\
    \ ++q;\n            if (!less(hp[q],hp[p])) break;\n            sw(p,q); p=q;\n\
    \        }\n        truss[e]=s+2;\n        for (int tt:incident[e]) if (!dead[tt])\
    \ {\n            dead[tt]=true;\n            for (int f:triangles[tt]) if (f!=e\
    \ && support[f]>s) {\n                --support[f];\n                for(int p=pos[f];p>0;)\
    \ {\n                    int q=(p-1)/2;\n                    if (!less(hp[p],hp[q]))\
    \ break;\n                    sw(p,q); p=q;\n                }\n            }\n\
    \        }\n    }\n    return truss;\n}\n\nstruct Data { int n; std::vector<Edge>\
    \ edges; };\nstatic Data make(std::string_view kind) {\n    std::set<Edge> s;\n\
    \    std::mt19937 rng(712615);\n    int n=0;\n    auto clique=[&](int a,int b)\
    \ {\n        for(int i=a;i<b;++i) for(int j=i+1;j<b;++j) s.insert({i,j});\n  \
    \  };\n    if (kind==\"tiny\") { n=7; clique(0,3); clique(1,5); s.insert({0,6});\
    \ }\n    else if (kind==\"dense\") { n=235; clique(0,180); clique(100,235); }\n\
    \    else if (kind==\"mixed\") {\n        n=6500;\n        for(int i=0;i<320;i+=40)\
    \ clique(i,i+72);\n        for(int i=0;i<80000;++i) {\n            int a=3*int(rng()%120),\
    \ b=360+int(rng()%(n-360));\n            s.insert({a,b});\n        }\n       \
    \ for(int i=0;i<45000;++i) {\n            int a=int(rng()%n), b=int(rng()%n);\n\
    \            if (a!=b) s.insert(std::minmax(a,b));\n        }\n    } else if (kind==\"\
    regular\") {\n        n=9000;\n        for(int i=0;i<n;++i) for(int j=1;j<=9;++j)\
    \ s.insert(std::minmax(i,(i+j)%n));\n    } else if (kind==\"bipartite\") {\n \
    \       n=15000;\n        for(int i=0;i<130000;++i) s.insert({int(rng()%(n/2)),n/2+int(rng()%(n/2))});\n\
    \    } else std::abort();\n    std::vector<Edge> edges(s.begin(),s.end());\n \
    \   std::shuffle(edges.begin(),edges.end(),rng);\n    return {n,std::move(edges)};\n\
    }\nusing Clock=std::chrono::steady_clock;\nstatic double micros(Clock::time_point\
    \ a, Clock::time_point b) {\n    return std::chrono::duration<double,std::micro>(b-a).count();\n\
    }\nstatic double median(std::vector<double> a) {\n    std::sort(a.begin(),a.end());return\
    \ a[a.size()/2];\n}\n\nstatic void bench(std::string_view kind) {\n    const auto\
    \ d=make(kind);\n    const auto ref=heap_truss(d.n,d.edges);\n    std::vector<double>\
    \ a,b;\n    std::int64_t sum=0;\n    for(int trial=0;trial<5;++trial) {\n    \
    \    auto measure=[&](bool fast) {\n            const auto t0=Clock::now();\n\
    \            const auto v=fast?eez::fast::edge_trussness(d.n,d.edges):heap_truss(d.n,d.edges);\n\
    \            const auto t1=Clock::now();\n            if(v!=ref) { std::cerr<<\"\
    mismatch \"<<kind<<'\\n'; std::abort(); }\n            sum+=std::accumulate(v.begin(),v.end(),std::int64_t(0));\n\
    \            (fast?a:b).push_back(micros(t0,t1));\n        };\n        measure(trial&1);measure(!(trial&1));\n\
    \    }\n    std::cout<<kind<<\" n=\"<<d.n<<\" m=\"<<d.edges.size()<<\" heap \"\
    <<median(b)\n        <<\" us index \"<<median(a)<<\" us ratio \"<<median(b)/median(a)<<\"\
    x check \"<<sum<<'\\n';\n}\nint main(int argc,char** argv) {\n    std::cout<<std::fixed<<std::setprecision(2);\n\
    \    if (argc==3) {\n        const auto d=make(argv[1]);\n        const auto t0=Clock::now();\n\
    \        const auto v=std::string_view(argv[2])==\"fast\" ? eez::fast::edge_trussness(d.n,d.edges)\n\
    \                                                      : heap_truss(d.n,d.edges);\n\
    \        const auto t1=Clock::now();\n        rusage ru{};\n        getrusage(RUSAGE_SELF,&ru);\n\
    \        std::cout<<argv[1]<<' '<<argv[2]<<' '<<micros(t0,t1)<<\" us max RSS \"\
    <<ru.ru_maxrss<<\" KiB \"\n            <<std::accumulate(v.begin(),v.end(),std::int64_t(0))<<'\\\
    n';\n    } else for(const auto kind:{\"tiny\",\"bipartite\",\"regular\",\"mixed\"\
    ,\"dense\"}) bench(kind);\n}\n"
  code: "#include \"../fast/graph/EdgeTrussness.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <chrono>\n#include <cstdint>\n#include <cstdlib>\n#include\
    \ <iomanip>\n#include <iostream>\n#include <limits>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\n#include <span>\n#include <string_view>\n#include\
    \ <utility>\n#include <vector>\n#include <sys/resource.h>\n\nusing Edge=std::pair<int,int>;\n\
    \n// Orient by (degree, id), enumerate all triangles once. Conventional indexed\n\
    // min heap for supports instead of linear bucket operations. Store incidences\n\
    // as vectors per edge for the baseline (small and simple).\nstatic std::vector<int>\
    \ heap_truss(int n,std::span<const Edge> edges) {\n    const int m=int(edges.size());\n\
    \    std::vector<int> deg(n), chosen(n,-1);\n    for (const auto& [a,b]:edges)\
    \ { ++deg[a]; ++deg[b]; }\n    std::vector<std::vector<Edge>> out(n);\n    for\
    \ (int i=0;i<m;++i) {\n        auto [a,b]=edges[i];\n        if (std::pair{deg[a],a}>std::pair{deg[b],b})\
    \ std::swap(a,b);\n        out[a].push_back({b,i});\n    }\n    std::vector<std::array<int,3>>\
    \ triangles;\n    std::vector<std::vector<int>> incident(m);\n    for (int a=0;a<n;++a)\
    \ {\n        for (const auto& [b,u]:out[a]) chosen[b]=u;\n        for (const auto&\
    \ [b,u]:out[a]) for (const auto& [c,v]:out[b]) {\n            if (chosen[c]<0)\
    \ continue;\n            const int t=int(triangles.size()), w=chosen[c];\n   \
    \         triangles.push_back({u,v,w});\n            incident[u].push_back(t);\
    \ incident[v].push_back(t); incident[w].push_back(t);\n        }\n        for\
    \ (const auto& [b,u]:out[a]) chosen[b]=-1;\n    }\n    std::vector<int> support(m),\
    \ hp(m), pos(m), truss(m);\n    for (int i=0;i<m;++i) support[i]=int(incident[i].size());\n\
    \    std::iota(hp.begin(),hp.end(),0);\n    auto less=[&](int x,int y) { return\
    \ support[x]<support[y]; };\n    std::make_heap(hp.begin(),hp.end(),[&](int x,int\
    \ y){return less(y,x);});\n    for(int i=0;i<m;++i) pos[hp[i]]=i;\n    auto sw=[&](int\
    \ i,int j) {\n        std::swap(hp[i],hp[j]); pos[hp[i]]=i; pos[hp[j]]=j;\n  \
    \  };\n    std::vector<bool> dead(triangles.size());\n    for (int i=0;i<m;++i)\
    \ {\n        const int e=hp[0], s=support[e];\n        hp[0]=hp.back(); pos[hp[0]]=0;\
    \ hp.pop_back(); pos[e]=-1;\n        for (int p=0;2*p+1<int(hp.size());) {\n \
    \           int q=2*p+1;\n            if (q+1<int(hp.size()) && less(hp[q+1],hp[q]))\
    \ ++q;\n            if (!less(hp[q],hp[p])) break;\n            sw(p,q); p=q;\n\
    \        }\n        truss[e]=s+2;\n        for (int tt:incident[e]) if (!dead[tt])\
    \ {\n            dead[tt]=true;\n            for (int f:triangles[tt]) if (f!=e\
    \ && support[f]>s) {\n                --support[f];\n                for(int p=pos[f];p>0;)\
    \ {\n                    int q=(p-1)/2;\n                    if (!less(hp[p],hp[q]))\
    \ break;\n                    sw(p,q); p=q;\n                }\n            }\n\
    \        }\n    }\n    return truss;\n}\n\nstruct Data { int n; std::vector<Edge>\
    \ edges; };\nstatic Data make(std::string_view kind) {\n    std::set<Edge> s;\n\
    \    std::mt19937 rng(712615);\n    int n=0;\n    auto clique=[&](int a,int b)\
    \ {\n        for(int i=a;i<b;++i) for(int j=i+1;j<b;++j) s.insert({i,j});\n  \
    \  };\n    if (kind==\"tiny\") { n=7; clique(0,3); clique(1,5); s.insert({0,6});\
    \ }\n    else if (kind==\"dense\") { n=235; clique(0,180); clique(100,235); }\n\
    \    else if (kind==\"mixed\") {\n        n=6500;\n        for(int i=0;i<320;i+=40)\
    \ clique(i,i+72);\n        for(int i=0;i<80000;++i) {\n            int a=3*int(rng()%120),\
    \ b=360+int(rng()%(n-360));\n            s.insert({a,b});\n        }\n       \
    \ for(int i=0;i<45000;++i) {\n            int a=int(rng()%n), b=int(rng()%n);\n\
    \            if (a!=b) s.insert(std::minmax(a,b));\n        }\n    } else if (kind==\"\
    regular\") {\n        n=9000;\n        for(int i=0;i<n;++i) for(int j=1;j<=9;++j)\
    \ s.insert(std::minmax(i,(i+j)%n));\n    } else if (kind==\"bipartite\") {\n \
    \       n=15000;\n        for(int i=0;i<130000;++i) s.insert({int(rng()%(n/2)),n/2+int(rng()%(n/2))});\n\
    \    } else std::abort();\n    std::vector<Edge> edges(s.begin(),s.end());\n \
    \   std::shuffle(edges.begin(),edges.end(),rng);\n    return {n,std::move(edges)};\n\
    }\nusing Clock=std::chrono::steady_clock;\nstatic double micros(Clock::time_point\
    \ a, Clock::time_point b) {\n    return std::chrono::duration<double,std::micro>(b-a).count();\n\
    }\nstatic double median(std::vector<double> a) {\n    std::sort(a.begin(),a.end());return\
    \ a[a.size()/2];\n}\n\nstatic void bench(std::string_view kind) {\n    const auto\
    \ d=make(kind);\n    const auto ref=heap_truss(d.n,d.edges);\n    std::vector<double>\
    \ a,b;\n    std::int64_t sum=0;\n    for(int trial=0;trial<5;++trial) {\n    \
    \    auto measure=[&](bool fast) {\n            const auto t0=Clock::now();\n\
    \            const auto v=fast?eez::fast::edge_trussness(d.n,d.edges):heap_truss(d.n,d.edges);\n\
    \            const auto t1=Clock::now();\n            if(v!=ref) { std::cerr<<\"\
    mismatch \"<<kind<<'\\n'; std::abort(); }\n            sum+=std::accumulate(v.begin(),v.end(),std::int64_t(0));\n\
    \            (fast?a:b).push_back(micros(t0,t1));\n        };\n        measure(trial&1);measure(!(trial&1));\n\
    \    }\n    std::cout<<kind<<\" n=\"<<d.n<<\" m=\"<<d.edges.size()<<\" heap \"\
    <<median(b)\n        <<\" us index \"<<median(a)<<\" us ratio \"<<median(b)/median(a)<<\"\
    x check \"<<sum<<'\\n';\n}\nint main(int argc,char** argv) {\n    std::cout<<std::fixed<<std::setprecision(2);\n\
    \    if (argc==3) {\n        const auto d=make(argv[1]);\n        const auto t0=Clock::now();\n\
    \        const auto v=std::string_view(argv[2])==\"fast\" ? eez::fast::edge_trussness(d.n,d.edges)\n\
    \                                                      : heap_truss(d.n,d.edges);\n\
    \        const auto t1=Clock::now();\n        rusage ru{};\n        getrusage(RUSAGE_SELF,&ru);\n\
    \        std::cout<<argv[1]<<' '<<argv[2]<<' '<<micros(t0,t1)<<\" us max RSS \"\
    <<ru.ru_maxrss<<\" KiB \"\n            <<std::accumulate(v.begin(),v.end(),std::int64_t(0))<<'\\\
    n';\n    } else for(const auto kind:{\"tiny\",\"bipartite\",\"regular\",\"mixed\"\
    ,\"dense\"}) bench(kind);\n}\n"
  dependsOn:
  - fast/graph/EdgeTrussness.hpp
  - daily/graph/KCoreDecomposition.hpp
  isVerificationFile: false
  path: benchmarks/edge_trussness.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/edge_trussness.cpp
layout: document
redirect_from:
- /library/benchmarks/edge_trussness.cpp
- /library/benchmarks/edge_trussness.cpp.html
title: benchmarks/edge_trussness.cpp
---
