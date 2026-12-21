---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/BinaryQuadraticCut.hpp
    title: "0/1 \u4E8C\u6B21\u76EE\u7684\u95A2\u6570\u306E\u6700\u5C0F\u30AB\u30C3\
      \u30C8\u3068\u4E0B\u754C"
  - icon: ':warning:'
    path: verify/custom/binary_quadratic_cut.cpp
    title: verify/custom/binary_quadratic_cut.cpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/binary_quadratic_cut.cpp\"\n#include <cassert>\n#include\
    \ <random>\n#define EEZ_BINARY_CUT_TEST\n#line 1 \"verify/custom/binary_quadratic_cut.cpp\"\
    \n#include <algorithm>\n#include <iostream>\n#include <string>\n#line 2 \"daily/optimization/BinaryQuadraticCut.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/BinaryQuadraticCut.hpp.html\n\
    #line 4 \"daily/optimization/BinaryQuadraticCut.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    class BinaryQuadraticCut {\npublic:\n    using Wide=__int128_t;\n    struct Term\
    \ {int u,v; std::int64_t coefficient;};\n    struct Arc {int from,to; Wide capacity;};\n\
    \    struct Result {\n        Wide twice_lower_bound;\n        std::vector<int>\
    \ labels; // -1 means unknown.\n        std::optional<Wide> exact_value;\n   \
    \ };\nprivate:\n    int n_,s_,t_;\n    bool lifted_=false;\n    Wide offset_;\n\
    \    std::vector<Arc> arcs_;\n\npublic:\n    BinaryQuadraticCut(std::span<const\
    \ std::int64_t> unary,std::span<const Term> terms,\n                       std::int64_t\
    \ constant=0):offset_(constant) {\n        constexpr auto lim=std::size_t(std::numeric_limits<int>::max());\n\
    \        if(unary.size()>(lim-2)/2 || terms.size()>lim)\n            throw std::length_error(\"\
    binary quadratic cut size\");\n        n_=int(unary.size());\n        std::vector<Wide>\
    \ a(unary.begin(),unary.end());\n        std::vector<Term> pairs;\n        for(auto\
    \ e:terms){\n            if(e.u<0 || e.v<0 || e.u>=n_ || e.v>=n_)\n          \
    \      throw std::out_of_range(\"binary quadratic variable\");\n            if(e.u==e.v){a[e.u]+=e.coefficient;continue;}\n\
    \            if(e.u>e.v)std::swap(e.u,e.v);\n            pairs.push_back(e);\n\
    \        }\n        std::sort(pairs.begin(),pairs.end(),[](auto x,auto y){\n \
    \           return std::tie(x.u,x.v)<std::tie(y.u,y.v);\n        });\n       \
    \ struct Pair {int u,v;Wide b;};\n        std::vector<Pair> unique;\n        for(auto\
    \ [u,v,b]:pairs){\n            if(!unique.empty() && unique.back().u==u && unique.back().v==v)unique.back().b+=b;\n\
    \            else unique.push_back({u,v,b});\n        }\n        for(auto e:unique)if(e.b>0)lifted_=true;\n\
    \        s_=lifted_?2*n_:n_;t_=s_+1;\n        std::vector<Wide> linear(s_);\n\
    \        const auto term=[&](int u,int v,Wide b){\n            // b*x*y = b*x\
    \ + (-b)*x*(1-y), for b<=0.\n            if(b){linear[u]+=b;arcs_.push_back({u,v,-b});}\n\
    \        };\n        if(lifted_){\n            offset_*=2;\n            for(int\
    \ i=0;i<n_;++i){offset_+=a[i];linear[i]+=a[i];linear[i+n_]-=a[i];}\n         \
    \   for(auto [u,v,b]:unique){\n                if(b<0){\n                    offset_+=b;linear[u+n_]-=b;linear[v+n_]-=b;\n\
    \                    term(u,v,b);term(u+n_,v+n_,b);\n                }else if(b>0){\n\
    \                    linear[u]+=b;linear[v]+=b;\n                    term(u,v+n_,-b);term(u+n_,v,-b);\n\
    \                }\n            }\n        }else{\n            linear=std::move(a);\n\
    \            for(auto [u,v,b]:unique)term(u,v,b);\n        }\n        for(int\
    \ i=0;i<s_;++i){\n            if(linear[i]>0)arcs_.push_back({i,t_,linear[i]});\n\
    \            if(linear[i]<0){offset_+=linear[i];arcs_.push_back({s_,i,-linear[i]});}\n\
    \        }\n    }\n    int source() const {return s_;}\n    int sink() const {return\
    \ t_;}\n    int vertex_count() const {return t_+1;}\n    bool lifted() const {return\
    \ lifted_;}\n    Wide offset() const {return offset_;}\n    std::span<const Arc>\
    \ arcs() const {return arcs_;}\n\n    // flow follows arcs() order. Equal flow\
    \ and cut values certify optimality.\n    Result decode(std::span<const std::uint8_t>\
    \ side,std::span<const Wide> flow) const {\n        if(side.size()!=std::size_t(vertex_count())\
    \ || flow.size()!=arcs_.size() || side[s_]!=1 || side[t_]!=0)\n            throw\
    \ std::invalid_argument(\"binary quadratic cut certificate shape\");\n       \
    \ for(auto x:side)if(x>1)throw std::invalid_argument(\"nonbinary cut mask\");\n\
    \        std::vector<Wide> balance(vertex_count());\n        Wide cut=0;\n   \
    \     for(std::size_t i=0;i<arcs_.size();++i){\n            const auto [u,v,cap]=arcs_[i];\n\
    \            if(flow[i]<0 || flow[i]>cap)throw std::invalid_argument(\"invalid\
    \ cut flow\");\n            balance[u]+=flow[i];balance[v]-=flow[i];\n       \
    \     if(side[u] && !side[v])cut+=cap;\n        }\n        for(int i=0;i<s_;++i)if(balance[i])throw\
    \ std::invalid_argument(\"cut flow not conserved\");\n        if(balance[s_]!=cut\
    \ || balance[t_]!=-cut)\n            throw std::invalid_argument(\"cut not certified\
    \ minimum\");\n        Result result{(offset_+cut)*(lifted_?1:2),{},std::nullopt};\n\
    \        bool complete=true;\n        for(int i=0;i<n_;++i){\n            const\
    \ bool known=!lifted_ || side[i]!=side[i+n_];\n            result.labels.push_back(known?int(side[i]):-1);\n\
    \            complete=complete&&known;\n        }\n        if(complete)result.exact_value=result.twice_lower_bound/2;\n\
    \        return result;\n    }\n};\n} // namespace eez::daily\n#line 5 \"verify/custom/binary_quadratic_cut.cpp\"\
    \nusing Q=eez::daily::BinaryQuadraticCut;\nusing W=Q::Wide;\n\nQ::Result solve(const\
    \ Q& graph){\n    const int n=graph.vertex_count(),s=graph.source(),t=graph.sink();\n\
    \    std::vector<std::vector<std::pair<std::size_t,bool>>> adjacent(n);\n    auto\
    \ es=graph.arcs();\n    std::vector<W> f(es.size());\n    for(std::size_t j=0;j<es.size();++j){\n\
    \        adjacent[es[j].from].emplace_back(j,true);\n        adjacent[es[j].to].emplace_back(j,false);\n\
    \    }\n    for(;;){\n        std::vector<int> previous(n,-1),todo{s};\n     \
    \   std::vector<std::size_t> edge(n);\n        std::vector<bool> forwards(n);\n\
    \        std::vector<std::uint8_t> mask(n);\n        previous[s]=s;mask[s]=1;\n\
    \        const auto residual=[&](std::size_t j,bool dir){return dir?es[j].capacity-f[j]:f[j];};\n\
    \        for(std::size_t i=0;i<todo.size() && !mask[t];++i)\n            for(auto\
    \ [j,dir]:adjacent[todo[i]]){\n                const int v=dir?es[j].to:es[j].from;\n\
    \                if(!mask[v] && residual(j,dir)>0){\n                    mask[v]=1;previous[v]=todo[i];edge[v]=j;forwards[v]=dir;todo.push_back(v);\n\
    \                }\n            }\n        if(!mask[t])return graph.decode(mask,f);\n\
    \        W delta=W(1)<<120;\n        for(int v=t;v!=s;v=previous[v])delta=std::min(delta,residual(edge[v],forwards[v]));\n\
    \        for(int v=t;v!=s;v=previous[v])f[edge[v]]+=forwards[v]?delta:-delta;\n\
    \    }\n}\n#ifndef EEZ_BINARY_CUT_TEST\nstd::string decimal(W x){\n    const bool\
    \ neg=x<0;\n    if(neg)x=-x;\n    std::string s;\n    do{s+=char('0'+x%10);x/=10;}while(x);\n\
    \    if(neg)s+='-';\n    std::reverse(s.begin(),s.end());return s;\n}\nint main(){\n\
    \    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n    int n,m;\n \
    \   std::int64_t c;\n    while(std::cin>>n>>m>>c){\n        if(n<0 || m<0)return\
    \ 1;\n        std::vector<std::int64_t> a(n);\n        std::vector<Q::Term> b(m);\n\
    \        for(auto& x:a)if(!(std::cin>>x))return 1;\n        for(auto& [u,v,w]:b)if(!(std::cin>>u>>v>>w))return\
    \ 1;\n        const auto r=solve(Q(a,b,c));\n        std::cout<<decimal(r.twice_lower_bound)<<'\
    \ '<<(r.exact_value?decimal(*r.exact_value):\"?\");\n        for(int v:r.labels)std::cout<<'\
    \ '<<v;\n        std::cout<<'\\n';\n    }\n}\n#endif\n#line 5 \"tests/binary_quadratic_cut.cpp\"\
    \nint main(){\n    std::mt19937 rng(417);\n    int gaps=0;\n    for(int k=0;k<3500;++k){\n\
    \        const int n=1+rng()%5,m=rng()%18,c=int(rng()%11)-5;\n        std::vector<std::int64_t>\
    \ a(n);\n        for(auto& x:a)x=int(rng()%17)-8;\n        std::vector<Q::Term>\
    \ es(m);\n        for(auto& x:es)x={int(rng()%n),int(rng()%n),int(rng()%19)-9};\n\
    \        const Q graph(a,es,c);\n        const auto r=solve(graph);\n        auto\
    \ energy=[&](int mask){\n            W z=c;\n            for(int i=0;i<n;++i)if(mask>>i&1)z+=a[i];\n\
    \            for(auto [u,v,b]:es)if((mask>>u&1)&&(mask>>v&1))z+=b;\n         \
    \   return z;\n        };\n        W best=W(1)<<120;\n        for(int x=0;x<(1<<n);++x){\n\
    \            best=std::min(best,energy(x));\n            int y=x;\n          \
    \  for(int i=0;i<n;++i)if(r.labels[i]>=0)y=(y&~(1<<i))|(r.labels[i]<<i);\n   \
    \         assert(energy(y)<=energy(x));\n            const int mask=graph.lifted()?x|(((1<<n)-1-x)<<n):x;\n\
    \            W z=graph.offset();\n            for(auto [u,v,cap]:graph.arcs())\n\
    \                if((u==graph.source()||(mask>>u&1)) && !(mask>>v&1))z+=cap;\n\
    \            assert(z==energy(x)*(graph.lifted()?2:1));\n        }\n        assert(r.twice_lower_bound<=2*best);\n\
    \        if(r.twice_lower_bound<2*best)++gaps;\n        if(!graph.lifted())assert(r.exact_value==best);\n\
    \        if(r.exact_value)assert(*r.exact_value==best);\n        W mincut=W(1)<<120;\n\
    \        for(int mask=0;mask<(1<<graph.source());++mask){\n            W z=graph.offset();\n\
    \            for(auto [u,v,cap]:graph.arcs())\n                if((u==graph.source()||(mask>>u&1))\
    \ && !(mask>>v&1))z+=cap;\n            mincut=std::min(mincut,z);\n        }\n\
    \        assert(r.twice_lower_bound==mincut*(graph.lifted()?1:2));\n    }\n  \
    \  const std::int64_t a[]={-2,-2,-2};\n    const Q::Term b[]={{0,1,2},{1,2,2},{0,2,2}};\n\
    \    const auto gap=solve(Q(a,b));\n    assert(gap.twice_lower_bound==-6 && !gap.exact_value);\n\
    \    const std::int64_t wide[]={INT64_MIN,INT64_MAX};\n    const Q::Term cancel[]={{0,1,INT64_MAX},{1,0,-INT64_MAX},{0,0,INT64_MIN}};\n\
    \    const Q graph(wide,cancel);\n    assert(!graph.lifted() && solve(graph).exact_value==W(INT64_MIN)*2);\n\
    \    std::vector<std::uint8_t> bad(graph.vertex_count(),1);\n    std::vector<W>\
    \ flow(graph.arcs().size());\n    try{(void)graph.decode(bad,flow);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    std::cout<<gaps<<\" genuine random gaps\\n\"\
    ;\n}\n"
  code: "#include <cassert>\n#include <random>\n#define EEZ_BINARY_CUT_TEST\n#include\
    \ \"../verify/custom/binary_quadratic_cut.cpp\"\nint main(){\n    std::mt19937\
    \ rng(417);\n    int gaps=0;\n    for(int k=0;k<3500;++k){\n        const int\
    \ n=1+rng()%5,m=rng()%18,c=int(rng()%11)-5;\n        std::vector<std::int64_t>\
    \ a(n);\n        for(auto& x:a)x=int(rng()%17)-8;\n        std::vector<Q::Term>\
    \ es(m);\n        for(auto& x:es)x={int(rng()%n),int(rng()%n),int(rng()%19)-9};\n\
    \        const Q graph(a,es,c);\n        const auto r=solve(graph);\n        auto\
    \ energy=[&](int mask){\n            W z=c;\n            for(int i=0;i<n;++i)if(mask>>i&1)z+=a[i];\n\
    \            for(auto [u,v,b]:es)if((mask>>u&1)&&(mask>>v&1))z+=b;\n         \
    \   return z;\n        };\n        W best=W(1)<<120;\n        for(int x=0;x<(1<<n);++x){\n\
    \            best=std::min(best,energy(x));\n            int y=x;\n          \
    \  for(int i=0;i<n;++i)if(r.labels[i]>=0)y=(y&~(1<<i))|(r.labels[i]<<i);\n   \
    \         assert(energy(y)<=energy(x));\n            const int mask=graph.lifted()?x|(((1<<n)-1-x)<<n):x;\n\
    \            W z=graph.offset();\n            for(auto [u,v,cap]:graph.arcs())\n\
    \                if((u==graph.source()||(mask>>u&1)) && !(mask>>v&1))z+=cap;\n\
    \            assert(z==energy(x)*(graph.lifted()?2:1));\n        }\n        assert(r.twice_lower_bound<=2*best);\n\
    \        if(r.twice_lower_bound<2*best)++gaps;\n        if(!graph.lifted())assert(r.exact_value==best);\n\
    \        if(r.exact_value)assert(*r.exact_value==best);\n        W mincut=W(1)<<120;\n\
    \        for(int mask=0;mask<(1<<graph.source());++mask){\n            W z=graph.offset();\n\
    \            for(auto [u,v,cap]:graph.arcs())\n                if((u==graph.source()||(mask>>u&1))\
    \ && !(mask>>v&1))z+=cap;\n            mincut=std::min(mincut,z);\n        }\n\
    \        assert(r.twice_lower_bound==mincut*(graph.lifted()?1:2));\n    }\n  \
    \  const std::int64_t a[]={-2,-2,-2};\n    const Q::Term b[]={{0,1,2},{1,2,2},{0,2,2}};\n\
    \    const auto gap=solve(Q(a,b));\n    assert(gap.twice_lower_bound==-6 && !gap.exact_value);\n\
    \    const std::int64_t wide[]={INT64_MIN,INT64_MAX};\n    const Q::Term cancel[]={{0,1,INT64_MAX},{1,0,-INT64_MAX},{0,0,INT64_MIN}};\n\
    \    const Q graph(wide,cancel);\n    assert(!graph.lifted() && solve(graph).exact_value==W(INT64_MIN)*2);\n\
    \    std::vector<std::uint8_t> bad(graph.vertex_count(),1);\n    std::vector<W>\
    \ flow(graph.arcs().size());\n    try{(void)graph.decode(bad,flow);assert(false);}catch(const\
    \ std::invalid_argument&){}\n    std::cout<<gaps<<\" genuine random gaps\\n\"\
    ;\n}\n"
  dependsOn:
  - verify/custom/binary_quadratic_cut.cpp
  - daily/optimization/BinaryQuadraticCut.hpp
  isVerificationFile: false
  path: tests/binary_quadratic_cut.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/binary_quadratic_cut.cpp
layout: document
redirect_from:
- /library/tests/binary_quadratic_cut.cpp
- /library/tests/binary_quadratic_cut.cpp.html
title: tests/binary_quadratic_cut.cpp
---
