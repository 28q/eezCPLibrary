---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/WeightedMatroidIntersection.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u30DE\u30C8\u30ED\u30A4\u30C9\u4EA4\u5DEE\u306E\
      \u8981\u7D20\u6570\u5225\u6700\u5927\u91CD\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/WeightedMatroidIntersection.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/optimization/WeightedMatroidIntersection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::matroid\
    \ {\nstruct Exchange {\n    bool addable = false;\n    std::vector<int> remove;\n\
    };\nstruct WeightedSet {\n    __int128_t weight;\n    std::vector<int> ids;\n\
    };\n\n// Each oracle returns n rows for a common independent set I. For x outside\
    \ I,\n// addable indicates I+x independent, else remove lists y in I with I-y+x\n\
    // independent. All exchanges are implicit when addable is true.\ntemplate<class\
    \ Oracle1, class Oracle2>\nstd::vector<WeightedSet> weighted_intersection(\n \
    \   const std::vector<long long>& weight, Oracle1 oracle1, Oracle2 oracle2,\n\
    \    int cap = std::numeric_limits<int>::max()) {\n    if (cap < 0) throw std::invalid_argument(\"\
    negative cardinality cap\");\n    if (weight.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many matroid elements\");\n    using Wide\
    \ = __int128_t;\n    constexpr Wide inf = Wide(1) << 120;\n    const int n = static_cast<int>(weight.size());\n\
    \    std::vector<WeightedSet> history(1, WeightedSet{0, {}});\n    if (!cap ||\
    \ !n) return history;\n    std::vector<unsigned char> chosen(n), sink(n);\n  \
    \  std::vector<Wide> cost(n), dist(n);\n    std::vector<std::int64_t> steps(n);\n\
    \    std::vector<int> pred(n);\n    using Arc = std::pair<int, int>;\n    std::vector<Arc>\
    \ to_in, to_out;\n    for (int rank = 0; rank < std::min(cap, n); ++rank) {\n\
    \        const auto& current = history.back().ids;\n        to_in.clear();\n \
    \       to_out.clear();\n        for (int i = 0; i < n; ++i) cost[i] = chosen[i]\
    \ ? Wide(weight[i]) : -Wide(weight[i]);\n        std::fill(dist.begin(), dist.end(),\
    \ inf);\n        std::fill(pred.begin(), pred.end(), -1);\n        std::fill(sink.begin(),\
    \ sink.end(), 0);\n        bool source_exists = false, sink_exists = false;\n\
    \        auto load = [&](const std::vector<Exchange>& table, bool first) {\n \
    \           if (table.size() != weight.size()) throw std::invalid_argument(\"\
    wrong exchange table size\");\n            for (int x = 0; x < n; ++x) if (!chosen[x])\
    \ {\n                const auto& row = table[x];\n                if (row.addable)\
    \ {\n                    if (first) {\n                        source_exists =\
    \ true;\n                        dist[x] = cost[x];\n                        steps[x]\
    \ = 0;\n                    } else {\n                        sink_exists = true;\n\
    \                        sink[x] = 1;\n                    }\n               \
    \     // A proper prefix before a second source closes a circuit\n           \
    \         // via the first source, since that exchange is always\n           \
    \         // allowed. Its cost is nonnegative and dropping it improves\n     \
    \               // the lexicographic path. Symmetrically skip leaving sinks.\n\
    \                    continue;\n                }\n                for (int y\
    \ : row.remove) {\n                    if (y < 0 || y >= n || !chosen[y]) throw\
    \ std::invalid_argument(\"invalid exchange removal\");\n                    if\
    \ (first) to_out.emplace_back(y, x);\n                    else to_in.emplace_back(x,\
    \ y);\n                }\n            }\n        };\n        load(oracle1(current,\
    \ n), true);\n        if (!source_exists) break;\n        load(oracle2(current,\
    \ n), false);\n        if (!sink_exists) break;\n\n        // Vertex length counts\
    \ removed weights positively, added weights\n        // negatively. Initialize\
    \ the length of a single-vertex path.\n        auto relax = [&](const std::vector<Arc>&\
    \ arcs) {\n            bool changed = false;\n            for (auto [u, v] : arcs)\
    \ if (dist[u] != inf) {\n                const Wide d = dist[u] + cost[v];\n \
    \               const auto s = steps[u] + 1;\n                if (d < dist[v]\
    \ || (d == dist[v] && s < steps[v])) {\n                    dist[v] = d;\n   \
    \                 steps[v] = s;\n                    pred[v] = u;\n          \
    \          changed = true;\n                }\n            }\n            return\
    \ changed;\n        };\n        // Every simple path from an excluded vertex uses\
    \ at most rank selected\n        // vertices. A sweep propagates two edges (excluded->selected->excluded).\n\
    \        for (int pass = 0; pass < rank; ++pass) {\n            const bool a =\
    \ relax(to_in);\n            const bool b = relax(to_out);\n            if (!a\
    \ && !b) break;\n        }\n\n        int target = -1;\n        for (int i = 0;\
    \ i < n; ++i) if (sink[i] && dist[i] != inf &&\n            (target < 0 || dist[i]\
    \ < dist[target] ||\n             (dist[i] == dist[target] && steps[i] < steps[target])))\
    \ target = i;\n        if (target < 0) break;\n\n        // Schrijver, Combinatorial\
    \ Optimization, \xA741.3 Theorems 41.5\u201341.7:\n        // the current set\
    \ is extreme; a lexicographically shortest path\n        // (length, number of\
    \ arcs) augments to another extreme set.\n        for (int v = target; v >= 0;\
    \ v = pred[v]) {\n            const int u = pred[v];\n            if (u >= 0 &&\
    \ (steps[u] + 1 != steps[v] || dist[u] + cost[v] != dist[v]))\n              \
    \  throw std::logic_error(\"inconsistent matroid exchange table\");\n        \
    \    chosen[v] ^= 1;\n        }\n        WeightedSet next{0, {}};\n        next.ids.reserve(static_cast<std::size_t>(rank)\
    \ + 1);\n        for (int i = 0; i < n; ++i) if (chosen[i]) {\n            next.weight\
    \ += weight[i];\n            next.ids.push_back(i);\n        }\n        if (next.ids.size()\
    \ != static_cast<std::size_t>(rank) + 1)\n            throw std::logic_error(\"\
    invalid matroid augmenting path\");\n        history.push_back(std::move(next));\n\
    \    }\n    return history;\n}\n\ntemplate<class Predicate>\nauto from_independent(Predicate\
    \ predicate) {\n    return [predicate = std::move(predicate)](const std::vector<int>&\
    \ chosen, int n) mutable {\n        if (n < 0) throw std::invalid_argument(\"\
    negative ground-set size\");\n        std::vector<Exchange> result(n);\n     \
    \   std::vector<unsigned char> used(n);\n        for (int y : chosen) {\n    \
    \        if (y < 0 || y >= n || used[y]) throw std::invalid_argument(\"invalid\
    \ chosen element\");\n            used[y] = 1;\n        }\n        auto test =\
    \ chosen;\n        test.push_back(-1);\n        for (int x = 0; x < n; ++x) if\
    \ (!used[x]) {\n            test.back() = x;\n            auto& row = result[x];\n\
    \            row.addable = predicate(std::as_const(test));\n            if (row.addable)\
    \ continue;\n            test.pop_back();\n            for (std::size_t i = 0;\
    \ i < chosen.size(); ++i) {\n                test[i] = x;\n                if\
    \ (predicate(std::as_const(test))) row.remove.push_back(chosen[i]);\n        \
    \        test[i] = chosen[i];\n            }\n            test.push_back(-1);\n\
    \        }\n        return result;\n    };\n}\n} // namespace eez::fast::matroid\n\
    #line 2 \"tests/weighted_matroid_intersection.cpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#include <random>\n\nusing namespace eez::fast::matroid;\nusing Wide=__int128_t;\n\
    using Edges=std::vector<std::pair<int,int>>;\n\nstruct Partition {\n    const\
    \ std::vector<int>& class_of;\n    const std::vector<int>& limit;\n    bool independent(const\
    \ std::vector<int>& set)const {\n        auto rem=limit;\n        for(int x:set)if(--rem[class_of[x]]<0)return\
    \ false;\n        return true;\n    }\n    std::vector<Exchange> operator()(const\
    \ std::vector<int>& set,int n)const{\n        auto rem=limit;\n        std::vector<std::vector<int>>\
    \ group(limit.size());\n        std::vector<unsigned char> used(n);\n        for(int\
    \ x:set){--rem[class_of[x]];used[x]=1;group[class_of[x]].push_back(x);}\n    \
    \    std::vector<Exchange> table(n);\n        for(int x=0;x<n;++x)if(!used[x]){\n\
    \            const int c=class_of[x];\n            if(rem[c])table[x].addable=true;\n\
    \            else table[x].remove=group[c];\n        }\n        return table;\n\
    \    }\n};\n\nstruct Graphic {\n    int vertices;\n    const Edges& edges;\n \
    \   bool independent(const std::vector<int>& set)const{\n        std::vector<int>\
    \ link(vertices);\n        std::iota(link.begin(),link.end(),0);\n        auto\
    \ root=[&](int x){while(link[x]!=x)x=link[x];return x;};\n        for(int e:set){\n\
    \            auto [a,b]=edges[e];\n            a=root(a); b=root(b);\n       \
    \     if(a==b)return false;\n            link[a]=b;\n        }\n        return\
    \ true;\n    }\n    std::vector<Exchange> operator()(const std::vector<int>& set,int\
    \ n)const{\n        std::vector<unsigned char> used(n);\n        std::vector<std::vector<std::pair<int,int>>>\
    \ adj(vertices);\n        for(int e:set){auto [a,b]=edges[e];adj[a].emplace_back(b,e);adj[b].emplace_back(a,e);used[e]=1;}\n\
    \        std::vector<int> comp(vertices,-1),parent(vertices,-1),depth(vertices),edge(vertices);\n\
    \        for(int i=0;i<vertices;++i)if(comp[i]<0){\n            std::vector<int>\
    \ stack{i};\n            comp[i]=i;\n            while(!stack.empty()){\n    \
    \            int u=stack.back();stack.pop_back();\n                for(auto [v,e]:adj[u])if(comp[v]<0){\n\
    \                    comp[v]=i;parent[v]=u;depth[v]=depth[u]+1;edge[v]=e;stack.push_back(v);\n\
    \                }\n            }\n        }\n        std::vector<Exchange> table(n);\n\
    \        for(int x=0;x<n;++x)if(!used[x]){\n            auto [a,b]=edges[x];\n\
    \            auto& row=table[x];\n            if(comp[a]!=comp[b])row.addable=true;\n\
    \            else while(a!=b){\n                if(depth[a]<depth[b])std::swap(a,b);\n\
    \                row.remove.push_back(edge[a]);\n                a=parent[a];\n\
    \            }\n        }\n        return table;\n    }\n};\n\ntemplate<class\
    \ A,class B>\nvoid validate(const std::vector<long long>& w,A a,B b,int cap,bool\
    \ do_adapter){\n    const int n=w.size();\n    const Wide bad=-(Wide(1)<<120);\n\
    \    std::vector<Wide> expect(std::min(n,cap)+1,bad);\n    for(int mask=0;mask<(1<<n);++mask){\n\
    \        std::vector<int> set;\n        Wide value=0;\n        for(int i=0;i<n;++i)if((mask>>i)&1){set.push_back(i);value+=w[i];}\n\
    \        if(set.size()<expect.size()&&a.independent(set)&&b.independent(set))\n\
    \            expect[set.size()]=std::max(expect[set.size()],value);\n    }\n \
    \   while(expect.back()==bad)expect.pop_back();\n    auto compare=[&](const auto&\
    \ got){\n        assert(got.size()==expect.size());\n        for(std::size_t i=0;i<got.size();++i){\n\
    \            const auto& [value,set]=got[i];\n            assert(set.size()==i&&value==expect[i]);\n\
    \            assert(std::is_sorted(set.begin(),set.end())&&std::adjacent_find(set.begin(),set.end())==set.end());\n\
    \            Wide score=0;\n            for(int j:set){assert(0<=j&&j<n);score+=w[j];}\n\
    \            assert(score==value&&a.independent(set)&&b.independent(set));\n \
    \       }\n    };\n    compare(weighted_intersection(w,a,b,cap));\n    compare(weighted_intersection(w,b,a,cap));\n\
    \    if(do_adapter)compare(weighted_intersection(w,from_independent([&](const\
    \ auto& p){return a.independent(p);}),\n                                     \
    \               from_independent([&](const auto& p){return b.independent(p);}),cap));\n\
    }\n\nvoid test(){\n    const std::vector<int> a{0,1,1},b{0,0,1},c{1,1};\n    for(int\
    \ i=0;i<10;++i)validate({0,0,0},Partition{a,c},Partition{b,c},i,true);\n    const\
    \ long long low=std::numeric_limits<long long>::min(),high=std::numeric_limits<long\
    \ long>::max();\n    const Edges edges{{0,1},{0,1},{1,2},{2,2},{2,3},{1,3}};\n\
    \    const std::vector<int> cls{0,1,1,0,2,2},lim{3,2,1};\n    validate({low,low,high,high,high,high},Partition{cls,lim},Graphic{4,edges},8,true);\n\
    \    validate({low,low,low,low,low,low},Partition{cls,lim},Graphic{4,edges},8,true);\n\
    \n    std::mt19937 rng(884105);\n    for(int i=0;i<2100;++i){\n        const int\
    \ n=rng()%12,vertices=1+rng()%7;\n        std::vector<long long> w(n);\n     \
    \   std::vector<int> x(n),y(n),px(1+rng()%6),py(1+rng()%6);\n        Edges g(n),h(n);\n\
    \        for(int& q:px)q=rng()%4;\n        for(int& q:py)q=rng()%4;\n        for(int\
    \ j=0;j<n;++j){\n            w[j]=i%5?static_cast<long long>(rng()%21)-10:0;\n\
    \            if(i%11==0)w[j]=(rng()%2)?low:high;\n            x[j]=rng()%px.size();y[j]=rng()%py.size();\n\
    \            g[j]={rng()%vertices,rng()%vertices};h[j]={rng()%vertices,rng()%vertices};\n\
    \        }\n        const int cap=(i%3==0)?rng()%(n+1):n;\n        if(i%3==0)validate(w,Partition{x,px},Partition{y,py},cap,i%2==0);\n\
    \        if(i%3==1)validate(w,Partition{x,px},Graphic{vertices,g},cap,i%2==0);\n\
    \        if(i%3==2)validate(w,Graphic{vertices,g},Graphic{vertices,h},cap,i%2==0);\n\
    \    }\n    auto bad=[](const auto&,int n){return std::vector<Exchange>(n?0:1);};\n\
    \    auto good=from_independent([](const auto&){return true;});\n    try{weighted_intersection({0},bad,good);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{weighted_intersection({0},good,good,-1);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    assert(weighted_intersection({},bad,bad).size()==1);\n\
    \    assert(weighted_intersection({0},bad,bad,0).size()==1);\n    try{good({0,0},1);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{good({},-1);assert(false);}catch(const std::invalid_argument&){}\n\
    \    auto wrong=[](const std::vector<int>& set,int n){\n        std::vector<Exchange>\
    \ table(n);\n        if(set.empty())table[0].addable=true;\n        else table[1].remove.push_back(1);\n\
    \        return table;\n    };\n    try{weighted_intersection({0,-1},wrong,good);assert(false);}catch(const\
    \ std::invalid_argument&){}\n}\n\nint main() { test(); }\n"
  code: "#include \"../fast/optimization/WeightedMatroidIntersection.hpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n\nusing namespace eez::fast::matroid;\n\
    using Wide=__int128_t;\nusing Edges=std::vector<std::pair<int,int>>;\n\nstruct\
    \ Partition {\n    const std::vector<int>& class_of;\n    const std::vector<int>&\
    \ limit;\n    bool independent(const std::vector<int>& set)const {\n        auto\
    \ rem=limit;\n        for(int x:set)if(--rem[class_of[x]]<0)return false;\n  \
    \      return true;\n    }\n    std::vector<Exchange> operator()(const std::vector<int>&\
    \ set,int n)const{\n        auto rem=limit;\n        std::vector<std::vector<int>>\
    \ group(limit.size());\n        std::vector<unsigned char> used(n);\n        for(int\
    \ x:set){--rem[class_of[x]];used[x]=1;group[class_of[x]].push_back(x);}\n    \
    \    std::vector<Exchange> table(n);\n        for(int x=0;x<n;++x)if(!used[x]){\n\
    \            const int c=class_of[x];\n            if(rem[c])table[x].addable=true;\n\
    \            else table[x].remove=group[c];\n        }\n        return table;\n\
    \    }\n};\n\nstruct Graphic {\n    int vertices;\n    const Edges& edges;\n \
    \   bool independent(const std::vector<int>& set)const{\n        std::vector<int>\
    \ link(vertices);\n        std::iota(link.begin(),link.end(),0);\n        auto\
    \ root=[&](int x){while(link[x]!=x)x=link[x];return x;};\n        for(int e:set){\n\
    \            auto [a,b]=edges[e];\n            a=root(a); b=root(b);\n       \
    \     if(a==b)return false;\n            link[a]=b;\n        }\n        return\
    \ true;\n    }\n    std::vector<Exchange> operator()(const std::vector<int>& set,int\
    \ n)const{\n        std::vector<unsigned char> used(n);\n        std::vector<std::vector<std::pair<int,int>>>\
    \ adj(vertices);\n        for(int e:set){auto [a,b]=edges[e];adj[a].emplace_back(b,e);adj[b].emplace_back(a,e);used[e]=1;}\n\
    \        std::vector<int> comp(vertices,-1),parent(vertices,-1),depth(vertices),edge(vertices);\n\
    \        for(int i=0;i<vertices;++i)if(comp[i]<0){\n            std::vector<int>\
    \ stack{i};\n            comp[i]=i;\n            while(!stack.empty()){\n    \
    \            int u=stack.back();stack.pop_back();\n                for(auto [v,e]:adj[u])if(comp[v]<0){\n\
    \                    comp[v]=i;parent[v]=u;depth[v]=depth[u]+1;edge[v]=e;stack.push_back(v);\n\
    \                }\n            }\n        }\n        std::vector<Exchange> table(n);\n\
    \        for(int x=0;x<n;++x)if(!used[x]){\n            auto [a,b]=edges[x];\n\
    \            auto& row=table[x];\n            if(comp[a]!=comp[b])row.addable=true;\n\
    \            else while(a!=b){\n                if(depth[a]<depth[b])std::swap(a,b);\n\
    \                row.remove.push_back(edge[a]);\n                a=parent[a];\n\
    \            }\n        }\n        return table;\n    }\n};\n\ntemplate<class\
    \ A,class B>\nvoid validate(const std::vector<long long>& w,A a,B b,int cap,bool\
    \ do_adapter){\n    const int n=w.size();\n    const Wide bad=-(Wide(1)<<120);\n\
    \    std::vector<Wide> expect(std::min(n,cap)+1,bad);\n    for(int mask=0;mask<(1<<n);++mask){\n\
    \        std::vector<int> set;\n        Wide value=0;\n        for(int i=0;i<n;++i)if((mask>>i)&1){set.push_back(i);value+=w[i];}\n\
    \        if(set.size()<expect.size()&&a.independent(set)&&b.independent(set))\n\
    \            expect[set.size()]=std::max(expect[set.size()],value);\n    }\n \
    \   while(expect.back()==bad)expect.pop_back();\n    auto compare=[&](const auto&\
    \ got){\n        assert(got.size()==expect.size());\n        for(std::size_t i=0;i<got.size();++i){\n\
    \            const auto& [value,set]=got[i];\n            assert(set.size()==i&&value==expect[i]);\n\
    \            assert(std::is_sorted(set.begin(),set.end())&&std::adjacent_find(set.begin(),set.end())==set.end());\n\
    \            Wide score=0;\n            for(int j:set){assert(0<=j&&j<n);score+=w[j];}\n\
    \            assert(score==value&&a.independent(set)&&b.independent(set));\n \
    \       }\n    };\n    compare(weighted_intersection(w,a,b,cap));\n    compare(weighted_intersection(w,b,a,cap));\n\
    \    if(do_adapter)compare(weighted_intersection(w,from_independent([&](const\
    \ auto& p){return a.independent(p);}),\n                                     \
    \               from_independent([&](const auto& p){return b.independent(p);}),cap));\n\
    }\n\nvoid test(){\n    const std::vector<int> a{0,1,1},b{0,0,1},c{1,1};\n    for(int\
    \ i=0;i<10;++i)validate({0,0,0},Partition{a,c},Partition{b,c},i,true);\n    const\
    \ long long low=std::numeric_limits<long long>::min(),high=std::numeric_limits<long\
    \ long>::max();\n    const Edges edges{{0,1},{0,1},{1,2},{2,2},{2,3},{1,3}};\n\
    \    const std::vector<int> cls{0,1,1,0,2,2},lim{3,2,1};\n    validate({low,low,high,high,high,high},Partition{cls,lim},Graphic{4,edges},8,true);\n\
    \    validate({low,low,low,low,low,low},Partition{cls,lim},Graphic{4,edges},8,true);\n\
    \n    std::mt19937 rng(884105);\n    for(int i=0;i<2100;++i){\n        const int\
    \ n=rng()%12,vertices=1+rng()%7;\n        std::vector<long long> w(n);\n     \
    \   std::vector<int> x(n),y(n),px(1+rng()%6),py(1+rng()%6);\n        Edges g(n),h(n);\n\
    \        for(int& q:px)q=rng()%4;\n        for(int& q:py)q=rng()%4;\n        for(int\
    \ j=0;j<n;++j){\n            w[j]=i%5?static_cast<long long>(rng()%21)-10:0;\n\
    \            if(i%11==0)w[j]=(rng()%2)?low:high;\n            x[j]=rng()%px.size();y[j]=rng()%py.size();\n\
    \            g[j]={rng()%vertices,rng()%vertices};h[j]={rng()%vertices,rng()%vertices};\n\
    \        }\n        const int cap=(i%3==0)?rng()%(n+1):n;\n        if(i%3==0)validate(w,Partition{x,px},Partition{y,py},cap,i%2==0);\n\
    \        if(i%3==1)validate(w,Partition{x,px},Graphic{vertices,g},cap,i%2==0);\n\
    \        if(i%3==2)validate(w,Graphic{vertices,g},Graphic{vertices,h},cap,i%2==0);\n\
    \    }\n    auto bad=[](const auto&,int n){return std::vector<Exchange>(n?0:1);};\n\
    \    auto good=from_independent([](const auto&){return true;});\n    try{weighted_intersection({0},bad,good);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{weighted_intersection({0},good,good,-1);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    assert(weighted_intersection({},bad,bad).size()==1);\n\
    \    assert(weighted_intersection({0},bad,bad,0).size()==1);\n    try{good({0,0},1);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    try{good({},-1);assert(false);}catch(const std::invalid_argument&){}\n\
    \    auto wrong=[](const std::vector<int>& set,int n){\n        std::vector<Exchange>\
    \ table(n);\n        if(set.empty())table[0].addable=true;\n        else table[1].remove.push_back(1);\n\
    \        return table;\n    };\n    try{weighted_intersection({0,-1},wrong,good);assert(false);}catch(const\
    \ std::invalid_argument&){}\n}\n\nint main() { test(); }\n"
  dependsOn:
  - fast/optimization/WeightedMatroidIntersection.hpp
  isVerificationFile: false
  path: tests/weighted_matroid_intersection.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/weighted_matroid_intersection.cpp
layout: document
redirect_from:
- /library/tests/weighted_matroid_intersection.cpp
- /library/tests/weighted_matroid_intersection.cpp.html
title: tests/weighted_matroid_intersection.cpp
---
