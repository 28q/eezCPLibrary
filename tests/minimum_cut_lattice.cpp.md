---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinimumCutLattice.hpp
    title: "\u6700\u5C0F\u30AB\u30C3\u30C8\u306E\u675F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/minimum_cut_lattice.cpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <limits>\n#include <random>\n#line\
    \ 2 \"daily/graph/MinimumCutLattice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCutLattice.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#line 6 \"daily/graph/MinimumCutLattice.hpp\"\
    \n#include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass MinimumCutLattice {\npublic:\n\
    \    using Wide=__int128_t;\n    struct Edge { int u,v; std::uint64_t capacity,flow;\
    \ };\n    enum class Side { always_source, always_sink, free };\n    enum class\
    \ Crossing { never, always, maybe };\n    struct Extremes { std::vector<std::uint8_t>\
    \ minimum,maximum; };\nprivate:\n    int s_,t_;\n    Wide value_=0;\n    std::vector<int>\
    \ component_;\n    std::vector<std::vector<int>> dag_, reverse_;\n    std::vector<std::uint8_t>\
    \ source_,sink_;\n    std::vector<std::optional<Crossing>> crossing_;\n\n    void\
    \ check(int v) const {\n        if(v<0 || std::size_t(v)>=component_.size()) throw\
    \ std::out_of_range(\"cut vertex\");\n    }\n    static void close(const std::vector<std::vector<int>>&\
    \ g,std::vector<std::uint8_t>& seen,\n                      std::vector<int> todo)\
    \ {\n        while(!todo.empty()) {\n            const int u=todo.back();todo.pop_back();\n\
    \            for(int v:g[u]) if(!seen[v]) {seen[v]=true;todo.push_back(v);}\n\
    \        }\n    }\npublic:\n    MinimumCutLattice(int n,int s,int t,std::span<const\
    \ Edge> edges):s_(s),t_(t) {\n        if(n<2 || s<0 || s>=n || t<0 || t>=n ||\
    \ s==t)\n            throw std::invalid_argument(\"invalid cut terminals\");\n\
    \        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))\n     \
    \       throw std::length_error(\"too many cut edges\");\n        component_.assign(n,-1);\n\
    \        std::vector<std::vector<int>> g(n),rg(n);\n        std::vector<Wide>\
    \ balance(n);\n        const auto arc=[&](int u,int v){g[u].push_back(v);rg[v].push_back(u);};\n\
    \        for(auto e:edges) {\n            check(e.u);check(e.v);\n           \
    \ if(e.flow>e.capacity) throw std::invalid_argument(\"flow exceeds capacity\"\
    );\n            balance[e.u]+=Wide(e.flow);balance[e.v]-=Wide(e.flow);\n     \
    \       if(e.flow<e.capacity) arc(e.u,e.v);\n            if(e.flow) arc(e.v,e.u);\n\
    \        }\n        value_=balance[s];\n        if(value_<0 || balance[t]!=-value_)\
    \ throw std::invalid_argument(\"invalid flow value\");\n        for(int v=0;v<n;++v)\n\
    \            if(v!=s && v!=t && balance[v]!=0) throw std::invalid_argument(\"\
    flow not conserved\");\n\n        std::vector<std::uint8_t> seen(n);\n       \
    \ std::vector<int> finish, stack;\n        std::vector<std::pair<int,std::size_t>>\
    \ dfs;\n        finish.reserve(n);\n        for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n            seen[v]=true;dfs.emplace_back(v,0);\n            while(!dfs.empty())\
    \ {\n                auto& [u,k]=dfs.back();\n                if(k==g[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n                const int w=g[u][k++];\n\
    \                if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        \
    \    }\n        }\n        int count=0;\n        for(auto i=finish.rbegin();i!=finish.rend();++i)\
    \ if(component_[*i]<0) {\n            component_[*i]=count;stack.push_back(*i);\n\
    \            while(!stack.empty()) {\n                const int u=stack.back();stack.pop_back();\n\
    \                for(int v:rg[u]) if(component_[v]<0) {\n                    component_[v]=count;stack.push_back(v);\n\
    \                }\n            }\n            ++count;\n        }\n        dag_.resize(count);reverse_.resize(count);\n\
    \        for(int u=0;u<n;++u) for(int v:g[u]) if(component_[u]!=component_[v])\
    \ {\n            dag_[component_[u]].push_back(component_[v]);\n            reverse_[component_[v]].push_back(component_[u]);\n\
    \        }\n        source_.resize(count);sink_.resize(count);\n        source_[component_[s]]=true;sink_[component_[t]]=true;\n\
    \        close(dag_,source_,{component_[s]});\n        close(reverse_,sink_,{component_[t]});\n\
    \        if(source_[component_[t]]) throw std::invalid_argument(\"flow is not\
    \ maximum\");\n        crossing_.reserve(edges.size());\n        for(auto e:edges)\
    \ {\n            const int u=component_[e.u],v=component_[e.v];\n            if(!e.capacity)\
    \ crossing_.push_back(std::nullopt);\n            else if(e.flow<e.capacity ||\
    \ u==v || sink_[u] || source_[v])\n                crossing_.push_back(Crossing::never);\n\
    \            else if(source_[u] && sink_[v]) crossing_.push_back(Crossing::always);\n\
    \            else crossing_.push_back(Crossing::maybe);\n        }\n    }\n  \
    \  Wide value() const {return value_;}\n    int component(int v) const {check(v);return\
    \ component_[v];}\n    Side side(int v) const {\n        const int c=component(v);\n\
    \        return source_[c]?Side::always_source:sink_[c]?Side::always_sink:Side::free;\n\
    \    }\n    std::optional<Crossing> crossing(std::size_t edge) const {return crossing_.at(edge);}\n\
    \    std::optional<Extremes> pinned_extremes(std::span<const int> in={},std::span<const\
    \ int> out={}) const {\n        auto lo=source_, forced_out=sink_;\n        const\
    \ auto expand=[&](auto pins,const auto& g,auto& mark) {\n            std::vector<int>\
    \ todo;\n            for(int v:pins) {\n                const int c=component(v);\n\
    \                if(!mark[c]){mark[c]=true;todo.push_back(c);}\n            }\n\
    \            close(g,mark,std::move(todo));\n        };\n        expand(in,dag_,lo);expand(out,reverse_,forced_out);\n\
    \        for(std::size_t i=0;i<lo.size();++i) if(lo[i] && forced_out[i]) return\
    \ std::nullopt;\n        Extremes ans;\n        ans.minimum.reserve(component_.size());ans.maximum.reserve(component_.size());\n\
    \        for(int c:component_) {ans.minimum.push_back(lo[c]);ans.maximum.push_back(!forced_out[c]);}\n\
    \        return ans;\n    }\n    bool is_minimum_cut(std::span<const std::uint8_t>\
    \ mask) const {\n        if(mask.size()!=component_.size()) throw std::invalid_argument(\"\
    wrong cut mask size\");\n        if(!mask[s_] || mask[t_]) return false;\n   \
    \     std::vector<int> state(dag_.size(),-1);\n        for(std::size_t v=0;v<mask.size();++v)\
    \ {\n            int& x=state[component_[v]];\n            const int y=bool(mask[v]);\n\
    \            if(x>=0 && x!=y) return false;\n            x=y;\n        }\n   \
    \     for(std::size_t u=0;u<dag_.size();++u) if(state[u])\n            for(int\
    \ v:dag_[u]) if(!state[v]) return false;\n        return true;\n    }\n};\n} //\
    \ namespace eez::daily\n#line 7 \"tests/minimum_cut_lattice.cpp\"\nusing L=eez::daily::MinimumCutLattice;\n\
    using U=std::uint64_t;\nusing W=L::Wide;\nint main(){\n    std::mt19937 rng(6172);\n\
    \    for(int rep=0;rep<5000;++rep){\n        const int n=2+rng()%7,s=0,t=n-1;\n\
    \        std::vector<L::Edge> es;\n        for(unsigned j=0,m=rng()%24;j<m;++j)\
    \ es.push_back({int(rng()%n),int(rng()%n),rng()%19,0});\n        for(;;){\n  \
    \          std::vector<int> p(n,-1),id(n),todo{s};\n            std::vector<bool>\
    \ forward(n);\n            p[s]=s;\n            for(std::size_t i=0;i<todo.size();++i){\n\
    \                const int u=todo[i];\n                for(int j=0;j<int(es.size());++j){\n\
    \                    const auto& e=es[j];\n                    if(e.u==u && p[e.v]<0\
    \ && e.flow<e.capacity){\n                        p[e.v]=u;id[e.v]=j;forward[e.v]=true;todo.push_back(e.v);\n\
    \                    }\n                    if(e.v==u && p[e.u]<0 && e.flow){\n\
    \                        p[e.u]=u;id[e.u]=j;forward[e.u]=false;todo.push_back(e.u);\n\
    \                    }\n                }\n            }\n            if(p[t]<0)break;\n\
    \            U d=std::numeric_limits<U>::max();\n            for(int v=t;v!=s;v=p[v]){\n\
    \                const auto& e=es[id[v]];\n                d=std::min(d,forward[v]?e.capacity-e.flow:e.flow);\n\
    \            }\n            for(int v=t;v!=s;v=p[v]){\n                auto& e=es[id[v]];\n\
    \                if(forward[v])e.flow+=d;else e.flow-=d;\n            }\n    \
    \    }\n        const L l(n,s,t,es);\n        const auto cross=[](unsigned mask,L::Edge\
    \ e){return (mask>>e.u&1U) && !(mask>>e.v&1U);};\n        const auto as_mask=[](const\
    \ auto& v){\n            unsigned r=0;\n            for(std::size_t i=0;i<v.size();++i)\
    \ if(v[i])r|=1U<<i;\n            return r;\n        };\n        W min=-1;\n  \
    \      std::vector<unsigned> opt;\n        std::vector<W> vals(1U<<n,-1);\n  \
    \      for(unsigned mask=0;mask<(1U<<n);++mask) if((mask&1) && !(mask>>t&1)){\n\
    \            W z=0;\n            for(auto e:es)if(cross(mask,e))z+=e.capacity;\n\
    \            vals[mask]=z;\n            if(min<0 || z<min){min=z;opt.clear();}\n\
    \            if(z==min)opt.push_back(mask);\n        }\n        assert(l.value()==min);\n\
    \        for(unsigned mask=0;mask<(1U<<n);++mask){\n            std::vector<std::uint8_t>\
    \ a(n);\n            for(int v=0;v<n;++v)a[v]=(mask>>v)&1U;\n            assert(l.is_minimum_cut(a)==(vals[mask]==min));\n\
    \        }\n        for(std::size_t i=0;i<es.size();++i){\n            int k=0;\n\
    \            for(auto mask:opt) k+=cross(mask,es[i]);\n            if(!es[i].capacity)\
    \ assert(!l.crossing(i));\n            else assert(l.crossing(i)==(!k?L::Crossing::never:k==int(opt.size())?L::Crossing::always:L::Crossing::maybe));\n\
    \        }\n        for(int j=0;j<21;++j){\n            const unsigned a=j?rng()%(1U<<n):0,b=j?rng()%(1U<<n):0;\n\
    \            std::vector<int> in,out;\n            for(int v=0;v<n;++v){if(a>>v&1)in.push_back(v);if(b>>v&1)out.push_back(v);}\n\
    \            unsigned lo=(1U<<n)-1,hi=0;\n            for(auto mask:opt) if((mask&a)==a\
    \ && !(mask&b)){lo&=mask;hi|=mask;}\n            const auto got=l.pinned_extremes(in,out);\n\
    \            assert(bool(got)==bool(hi));\n            if(got){assert(as_mask(got->minimum)==lo\
    \ && as_mask(got->maximum)==hi);}\n            if(!j)for(int v=0;v<n;++v)\n  \
    \              assert(l.side(v)==(lo>>v&1?L::Side::always_source:hi>>v&1?L::Side::free:L::Side::always_sink));\n\
    \        }\n    }\n    constexpr U max=std::numeric_limits<U>::max();\n    const\
    \ L::Edge wide[]={{0,1,max,max},{0,1,max,max}};\n    assert(L(2,0,1,wide).value()==W(max)*2);\n\
    \    for(auto bad:std::vector<std::vector<L::Edge>>{\n        {{0,2,2,3}},{{0,1,1,1}},{{0,2,2,1}},{{2,0,1,1}}\n\
    \    }) {\n        try{(void)L(3,0,2,bad);assert(false);}catch(const std::invalid_argument&){}\n\
    \    }\n    constexpr int n=510000;\n    std::vector<L::Edge> es;\n    for(int\
    \ i=1;i<n;++i)es.push_back({i-1,i,1,1});\n    for(int i=2;i<n-1;++i)es.push_back({i-1,i,1,0});\n\
    \    const L l(n,0,n-1,es);\n    assert(l.value()==1 && l.component(1)==l.component(n-2));\n\
    \    const std::array<int,1> a{1},b{n-2};\n    assert(!l.pinned_extremes(a,b));\n\
    }\n"
  code: "#include <algorithm>\n#include <array>\n#include <cassert>\n#include <limits>\n\
    #include <random>\n#include \"../daily/graph/MinimumCutLattice.hpp\"\nusing L=eez::daily::MinimumCutLattice;\n\
    using U=std::uint64_t;\nusing W=L::Wide;\nint main(){\n    std::mt19937 rng(6172);\n\
    \    for(int rep=0;rep<5000;++rep){\n        const int n=2+rng()%7,s=0,t=n-1;\n\
    \        std::vector<L::Edge> es;\n        for(unsigned j=0,m=rng()%24;j<m;++j)\
    \ es.push_back({int(rng()%n),int(rng()%n),rng()%19,0});\n        for(;;){\n  \
    \          std::vector<int> p(n,-1),id(n),todo{s};\n            std::vector<bool>\
    \ forward(n);\n            p[s]=s;\n            for(std::size_t i=0;i<todo.size();++i){\n\
    \                const int u=todo[i];\n                for(int j=0;j<int(es.size());++j){\n\
    \                    const auto& e=es[j];\n                    if(e.u==u && p[e.v]<0\
    \ && e.flow<e.capacity){\n                        p[e.v]=u;id[e.v]=j;forward[e.v]=true;todo.push_back(e.v);\n\
    \                    }\n                    if(e.v==u && p[e.u]<0 && e.flow){\n\
    \                        p[e.u]=u;id[e.u]=j;forward[e.u]=false;todo.push_back(e.u);\n\
    \                    }\n                }\n            }\n            if(p[t]<0)break;\n\
    \            U d=std::numeric_limits<U>::max();\n            for(int v=t;v!=s;v=p[v]){\n\
    \                const auto& e=es[id[v]];\n                d=std::min(d,forward[v]?e.capacity-e.flow:e.flow);\n\
    \            }\n            for(int v=t;v!=s;v=p[v]){\n                auto& e=es[id[v]];\n\
    \                if(forward[v])e.flow+=d;else e.flow-=d;\n            }\n    \
    \    }\n        const L l(n,s,t,es);\n        const auto cross=[](unsigned mask,L::Edge\
    \ e){return (mask>>e.u&1U) && !(mask>>e.v&1U);};\n        const auto as_mask=[](const\
    \ auto& v){\n            unsigned r=0;\n            for(std::size_t i=0;i<v.size();++i)\
    \ if(v[i])r|=1U<<i;\n            return r;\n        };\n        W min=-1;\n  \
    \      std::vector<unsigned> opt;\n        std::vector<W> vals(1U<<n,-1);\n  \
    \      for(unsigned mask=0;mask<(1U<<n);++mask) if((mask&1) && !(mask>>t&1)){\n\
    \            W z=0;\n            for(auto e:es)if(cross(mask,e))z+=e.capacity;\n\
    \            vals[mask]=z;\n            if(min<0 || z<min){min=z;opt.clear();}\n\
    \            if(z==min)opt.push_back(mask);\n        }\n        assert(l.value()==min);\n\
    \        for(unsigned mask=0;mask<(1U<<n);++mask){\n            std::vector<std::uint8_t>\
    \ a(n);\n            for(int v=0;v<n;++v)a[v]=(mask>>v)&1U;\n            assert(l.is_minimum_cut(a)==(vals[mask]==min));\n\
    \        }\n        for(std::size_t i=0;i<es.size();++i){\n            int k=0;\n\
    \            for(auto mask:opt) k+=cross(mask,es[i]);\n            if(!es[i].capacity)\
    \ assert(!l.crossing(i));\n            else assert(l.crossing(i)==(!k?L::Crossing::never:k==int(opt.size())?L::Crossing::always:L::Crossing::maybe));\n\
    \        }\n        for(int j=0;j<21;++j){\n            const unsigned a=j?rng()%(1U<<n):0,b=j?rng()%(1U<<n):0;\n\
    \            std::vector<int> in,out;\n            for(int v=0;v<n;++v){if(a>>v&1)in.push_back(v);if(b>>v&1)out.push_back(v);}\n\
    \            unsigned lo=(1U<<n)-1,hi=0;\n            for(auto mask:opt) if((mask&a)==a\
    \ && !(mask&b)){lo&=mask;hi|=mask;}\n            const auto got=l.pinned_extremes(in,out);\n\
    \            assert(bool(got)==bool(hi));\n            if(got){assert(as_mask(got->minimum)==lo\
    \ && as_mask(got->maximum)==hi);}\n            if(!j)for(int v=0;v<n;++v)\n  \
    \              assert(l.side(v)==(lo>>v&1?L::Side::always_source:hi>>v&1?L::Side::free:L::Side::always_sink));\n\
    \        }\n    }\n    constexpr U max=std::numeric_limits<U>::max();\n    const\
    \ L::Edge wide[]={{0,1,max,max},{0,1,max,max}};\n    assert(L(2,0,1,wide).value()==W(max)*2);\n\
    \    for(auto bad:std::vector<std::vector<L::Edge>>{\n        {{0,2,2,3}},{{0,1,1,1}},{{0,2,2,1}},{{2,0,1,1}}\n\
    \    }) {\n        try{(void)L(3,0,2,bad);assert(false);}catch(const std::invalid_argument&){}\n\
    \    }\n    constexpr int n=510000;\n    std::vector<L::Edge> es;\n    for(int\
    \ i=1;i<n;++i)es.push_back({i-1,i,1,1});\n    for(int i=2;i<n-1;++i)es.push_back({i-1,i,1,0});\n\
    \    const L l(n,0,n-1,es);\n    assert(l.value()==1 && l.component(1)==l.component(n-2));\n\
    \    const std::array<int,1> a{1},b{n-2};\n    assert(!l.pinned_extremes(a,b));\n\
    }\n"
  dependsOn:
  - daily/graph/MinimumCutLattice.hpp
  isVerificationFile: false
  path: tests/minimum_cut_lattice.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/minimum_cut_lattice.cpp
layout: document
redirect_from:
- /library/tests/minimum_cut_lattice.cpp
- /library/tests/minimum_cut_lattice.cpp.html
title: tests/minimum_cut_lattice.cpp
---
