---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/TreeMatchingProfile.hpp
    title: "\u68EE\u306E\u8FBA\u6570\u5225\uFF08\u500B\u6570\u5225\uFF09\u6700\u5C0F\
      \u30FB\u6700\u5927\u91CD\u307F\u30DE\u30C3\u30C1\u30F3\u30B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/tree_matching_profile.cpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#line 2 \"daily/tree/TreeMatchingProfile.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeMatchingProfile.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TreeMatchingEdge {int u,v;std::int64_t\
    \ weight;};\nenum class TreeMatchingObjective { maximum, minimum };\n\nnamespace\
    \ tree_matching_profile_detail {\nusing W=__int128_t;\nusing S=std::size_t;\n\
    using Poly=std::vector<W>;\nstruct Rake { Poly free,blocked; };\nusing Chain=std::array<Poly,4>;\n\
    \ninline Poly convolve(const Poly& a,const Poly& b){\n    Poly r;\n    r.reserve(a.size()+b.size()-1);\n\
    \    r.push_back(a[0]+b[0]);\n    S i=1,j=1;\n    while(i<a.size()||j<b.size()){\n\
    \        if(j==b.size()||(i<a.size()&&a[i]-a[i-1]>=b[j]-b[j-1])){\n          \
    \  r.push_back(r.back()+a[i]-a[i-1]);++i;\n        }else{r.push_back(r.back()+b[j]-b[j-1]);++j;}\n\
    \    }\n    return r;\n}\ninline Poly best(Poly a,const Poly& b){\n    for(S j=0;j<std::min(a.size(),b.size());++j)a[j]=std::max(a[j],b[j]);\n\
    \    if(a.size()<b.size())a.insert(a.end(),b.begin()+a.size(),b.end());\n    return\
    \ a;\n}\ninline Poly add_edge(Poly free,const Poly& blocked,W w){\n    for(S j=0;j<blocked.size();++j){\n\
    \        const W x=blocked[j]+w;\n        if(j+1==free.size())free.push_back(x);\n\
    \        else free[j+1]=std::max(free[j+1],x);\n    }\n    return free;\n}\ninline\
    \ Rake rake(const Rake& a,const Rake& b){\n    return {best(convolve(a.free,b.blocked),convolve(a.blocked,b.free)),\n\
    \            convolve(a.blocked,b.blocked)};\n}\ninline Chain compress(const Chain&\
    \ a,const Chain& b){\n    Chain c;\n    for(unsigned mask=0;mask<4;++mask){\n\
    \        const unsigned l=mask&1,r=mask&2;\n        c[mask]=best(convolve(a[l|2],b[r]),convolve(a[l],b[r|1]));\n\
    \    }\n    return c;\n}\n\ntemplate<class Make,class Join>\nauto weighted_merge(const\
    \ std::vector<S>& prefix,Make make,Join join){\n    const auto f=[&](auto&& self,S\
    \ l,S r)->decltype(make(l)){\n        if(r-l==1)return make(l);\n        const\
    \ S half=prefix[l]+(prefix[r]-prefix[l]-1)/2;\n        const S pivot=std::upper_bound(prefix.begin()+l,prefix.begin()+r+1,half)-prefix.begin()-1;\n\
    \        auto middle=make(pivot);\n        if(l<pivot)middle=join(self(self,l,pivot),middle);\n\
    \        if(pivot+1<r)middle=join(middle,self(self,pivot+1,r));\n        return\
    \ middle;\n    };\n    return f(f,0,prefix.size()-1);\n}\n\nclass Solver {\n \
    \   std::vector<std::vector<int>> children_;\n    std::vector<int> heavy_;\n \
    \   std::vector<S> size_;\n    std::vector<W> incoming_;\n    std::vector<int>\
    \ roots_;\n\n    Rake solve_chain(int root)const{\n        std::vector<int> vertices;\n\
    \        std::vector<S> prefix{0};\n        for(int v=root;v>=0;v=heavy_[v]){\n\
    \            vertices.push_back(v);\n            prefix.push_back(prefix.back()+size_[v]-(heavy_[v]>=0?size_[heavy_[v]]:0));\n\
    \        }\n        const auto make=[&](S i){\n            const int v=vertices[i],h=heavy_[v];\n\
    \            std::vector<int> branches;\n            std::vector<S> weights{0};\n\
    \            for(int x:children_[v])if(x!=h){\n                branches.push_back(x);weights.push_back(weights.back()+size_[x]);\n\
    \            }\n            Rake at{{0},{0}};\n            if(!branches.empty())at=weighted_merge(weights,[&](S\
    \ j){\n                const int x=branches[j];\n                auto out=solve_chain(x);\n\
    \                auto free=add_edge(out.free,out.blocked,incoming_[x]);\n    \
    \            return Rake{std::move(free),std::move(out.free)};\n            },rake);\n\
    \            if(h<0)return Chain{at.free,at.blocked,at.free,at.blocked};\n   \
    \         auto free=add_edge(at.free,at.blocked,incoming_[h]);\n            return\
    \ Chain{std::move(free),at.blocked,std::move(at.free),std::move(at.blocked)};\n\
    \        };\n        auto ans=weighted_merge(prefix,make,compress);\n        return\
    \ {std::move(ans[0]),std::move(ans[1])};\n    }\npublic:\n    Solver(int n,std::span<const\
    \ TreeMatchingEdge> edges,TreeMatchingObjective mode)\n        :children_(n),heavy_(n,-1),size_(n,1),incoming_(n){\n\
    \        std::vector<std::vector<std::pair<int,S>>> g(n);\n        for(S i=0;i<edges.size();++i){\n\
    \            const auto [u,v,w]=edges[i];\n            if(u<0||v<0||u>=n||v>=n)throw\
    \ std::out_of_range(\"tree matching endpoint\");\n            if(u==v)throw std::invalid_argument(\"\
    tree matching loop\");\n            g[u].emplace_back(v,i);g[v].emplace_back(u,i);\n\
    \        }\n        std::vector<int> parent(n,-1),order;\n        std::vector<S>\
    \ previous(n,edges.size());\n        order.reserve(n);\n        for(int r=0;r<n;++r)if(parent[r]<0){\n\
    \            roots_.push_back(r);parent[r]=r;\n            auto j=order.size();order.push_back(r);\n\
    \            for(;j<order.size();++j){\n                const int u=order[j];\n\
    \                for(auto [v,e]:g[u])if(e!=previous[u]){\n                   \
    \ if(parent[v]>=0)throw std::invalid_argument(\"tree matching graph has cycle\"\
    );\n                    parent[v]=u;previous[v]=e;\n                    const\
    \ W w=edges[e].weight;\n                    incoming_[v]=mode==TreeMatchingObjective::minimum?-w:w;\n\
    \                    children_[u].push_back(v);order.push_back(v);\n         \
    \       }\n            }\n        }\n        for(auto j=order.rbegin();j!=order.rend();++j){\n\
    \            const int u=*j,p=parent[u];\n            if(p==u)continue;\n    \
    \        size_[p]+=size_[u];\n            if(heavy_[p]<0 || size_[heavy_[p]]<size_[u])heavy_[p]=u;\n\
    \        }\n    }\n\n    Poly solve()const{\n        if(roots_.empty())return\
    \ {0};\n        std::vector<S> prefix{0};\n        for(int r:roots_)prefix.push_back(prefix.back()+size_[r]);\n\
    \        return weighted_merge(prefix,[&](S i){return solve_chain(roots_[i]).free;},convolve);\n\
    \    }\n};\n} // namespace tree_matching_profile_detail\n\ninline std::vector<__int128_t>\
    \ tree_matching_profile(int n,std::span<const TreeMatchingEdge> edges,\n     \
    \   TreeMatchingObjective mode=TreeMatchingObjective::maximum){\n    if(n<0)throw\
    \ std::invalid_argument(\"negative tree matching size\");\n    auto result=tree_matching_profile_detail::Solver(n,edges,mode).solve();\n\
    \    if(mode==TreeMatchingObjective::minimum)for(auto& x:result)x=-x;\n    return\
    \ result;\n}\n} // namespace eez::daily\n#line 5 \"tests/tree_matching_profile.cpp\"\
    \nusing namespace eez::daily;\nusing W=__int128_t;\n\nint main(){\n    std::mt19937\
    \ rng(81431);\n    std::uint64_t subsets=0;\n    for(int i=0;i<4500;++i){\n  \
    \      const int n=rng()%14;\n        std::vector<TreeMatchingEdge> es;\n    \
    \    for(int v=1;v<n;++v)\n            if(rng()%4)es.push_back({v,int(rng()%v),int(rng()%51)-25});\n\
    \        std::shuffle(es.begin(),es.end(),rng);\n        std::vector<W> hi(1,0),lo(1,0);\n\
    \        const auto dfs=[&](auto&& self,std::size_t j,unsigned used,std::size_t\
    \ k,W w)->void{\n            if(j==es.size()){\n                ++subsets;\n \
    \               if(k>=hi.size()){hi.resize(k+1,-(W(1)<<100));lo.resize(k+1,W(1)<<100);}\n\
    \                hi[k]=std::max(hi[k],w);lo[k]=std::min(lo[k],w);\n          \
    \      return;\n            }\n            const auto [u,v,a]=es[j];\n       \
    \     const unsigned mask=(1U<<u)|(1U<<v);\n            self(self,j+1,used,k,w);\n\
    \            if(!(used&mask))self(self,j+1,used|mask,k+1,w+a);\n        };\n \
    \       dfs(dfs,0,0,0,0);\n        assert(tree_matching_profile(n,es)==hi);\n\
    \        assert(tree_matching_profile(n,es,TreeMatchingObjective::minimum)==lo);\n\
    \    }\n    std::cout<<subsets<<\" literal matching subsets\\n\";\n    const TreeMatchingEdge\
    \ wide[]={{0,1,INT64_MIN},{1,2,0},{2,3,INT64_MIN}};\n    assert(tree_matching_profile(4,wide,TreeMatchingObjective::minimum).back()==W(INT64_MIN)*2);\n\
    \    assert(tree_matching_profile(4,wide).back()==W(INT64_MIN)*2);\n    for(const\
    \ auto& es:std::vector<std::vector<TreeMatchingEdge>>{\n        {{0,0,1}},{{0,1,1},{1,0,2}},{{0,1,1},{1,2,2},{2,0,3}}\n\
    \    })try{(void)tree_matching_profile(3,es);assert(false);}catch(const std::invalid_argument&){}\n\
    \    const TreeMatchingEdge outside[]={{0,3,0}};\n    try{(void)tree_matching_profile(3,outside);assert(false);}catch(const\
    \ std::out_of_range&){}\n    constexpr int n=24000;\n    for(int shape=0;shape<3;++shape){\n\
    \        std::vector<TreeMatchingEdge> es;\n        for(int i=1;i<n;++i)es.push_back({i,shape==0?i-1:shape==1?0:(i-1)/2,1});\n\
    \        const auto p=tree_matching_profile(n,es);\n        if(shape<2)assert(p.size()==std::size_t(shape==0?n/2+1:2));\n\
    \        for(std::size_t i=0;i<p.size();++i)assert(p[i]==W(i));\n    }\n}\n"
  code: "#include <cassert>\n#include <iostream>\n#include <random>\n#include \"../daily/tree/TreeMatchingProfile.hpp\"\
    \nusing namespace eez::daily;\nusing W=__int128_t;\n\nint main(){\n    std::mt19937\
    \ rng(81431);\n    std::uint64_t subsets=0;\n    for(int i=0;i<4500;++i){\n  \
    \      const int n=rng()%14;\n        std::vector<TreeMatchingEdge> es;\n    \
    \    for(int v=1;v<n;++v)\n            if(rng()%4)es.push_back({v,int(rng()%v),int(rng()%51)-25});\n\
    \        std::shuffle(es.begin(),es.end(),rng);\n        std::vector<W> hi(1,0),lo(1,0);\n\
    \        const auto dfs=[&](auto&& self,std::size_t j,unsigned used,std::size_t\
    \ k,W w)->void{\n            if(j==es.size()){\n                ++subsets;\n \
    \               if(k>=hi.size()){hi.resize(k+1,-(W(1)<<100));lo.resize(k+1,W(1)<<100);}\n\
    \                hi[k]=std::max(hi[k],w);lo[k]=std::min(lo[k],w);\n          \
    \      return;\n            }\n            const auto [u,v,a]=es[j];\n       \
    \     const unsigned mask=(1U<<u)|(1U<<v);\n            self(self,j+1,used,k,w);\n\
    \            if(!(used&mask))self(self,j+1,used|mask,k+1,w+a);\n        };\n \
    \       dfs(dfs,0,0,0,0);\n        assert(tree_matching_profile(n,es)==hi);\n\
    \        assert(tree_matching_profile(n,es,TreeMatchingObjective::minimum)==lo);\n\
    \    }\n    std::cout<<subsets<<\" literal matching subsets\\n\";\n    const TreeMatchingEdge\
    \ wide[]={{0,1,INT64_MIN},{1,2,0},{2,3,INT64_MIN}};\n    assert(tree_matching_profile(4,wide,TreeMatchingObjective::minimum).back()==W(INT64_MIN)*2);\n\
    \    assert(tree_matching_profile(4,wide).back()==W(INT64_MIN)*2);\n    for(const\
    \ auto& es:std::vector<std::vector<TreeMatchingEdge>>{\n        {{0,0,1}},{{0,1,1},{1,0,2}},{{0,1,1},{1,2,2},{2,0,3}}\n\
    \    })try{(void)tree_matching_profile(3,es);assert(false);}catch(const std::invalid_argument&){}\n\
    \    const TreeMatchingEdge outside[]={{0,3,0}};\n    try{(void)tree_matching_profile(3,outside);assert(false);}catch(const\
    \ std::out_of_range&){}\n    constexpr int n=24000;\n    for(int shape=0;shape<3;++shape){\n\
    \        std::vector<TreeMatchingEdge> es;\n        for(int i=1;i<n;++i)es.push_back({i,shape==0?i-1:shape==1?0:(i-1)/2,1});\n\
    \        const auto p=tree_matching_profile(n,es);\n        if(shape<2)assert(p.size()==std::size_t(shape==0?n/2+1:2));\n\
    \        for(std::size_t i=0;i<p.size();++i)assert(p[i]==W(i));\n    }\n}\n"
  dependsOn:
  - daily/tree/TreeMatchingProfile.hpp
  isVerificationFile: false
  path: tests/tree_matching_profile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/tree_matching_profile.cpp
layout: document
redirect_from:
- /library/tests/tree_matching_profile.cpp
- /library/tests/tree_matching_profile.cpp.html
title: tests/tree_matching_profile.cpp
---
