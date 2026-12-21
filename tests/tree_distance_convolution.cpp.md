---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDistanceConvolution.hpp
    title: "\u6728\u4E0A\u306E\u91CD\u307F\u4ED8\u304D\u8DDD\u96E2\u7573\u307F\u8FBC\
      \u307F (TreeDistanceConvolution)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/TreeDistanceConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceConvolution.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Coefficient d is the sum of a[u]*b[v] over ordered\
    \ pairs at distance d.\n// The callback computes the ordered bilinear convolution\
    \ of its spans.\ntemplate<class T,class Convolution,class Add=std::plus<T>,class\
    \ Sub=std::minus<T>>\nstd::vector<T> tree_distance_convolution(\n    std::span<const\
    \ std::pair<int,int>> edges,std::span<const T> a,\n    std::span<const T> b,T\
    \ zero,Convolution convolution,Add add={},Sub sub={}) {\n    if(a.size()!=b.size()\
    \ || edges.size()!=(a.empty()?0:a.size()-1))\n        throw std::invalid_argument(\"\
    invalid tree distance convolution sizes\");\n    if(a.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree distance convolution too large\");\n \
    \   const int n=int(a.size());\n    if(!n) return {};\n\n    std::vector<std::vector<int>>\
    \ graph(n);\n    for(auto [u,v]:edges) {\n        if(u<0 || u>=n || v<0 || v>=n\
    \ || u==v)\n            throw std::invalid_argument(\"invalid tree edge\");\n\
    \        graph[u].push_back(v); graph[v].push_back(u);\n    }\n    {\n       \
    \ std::vector<bool> seen(n);\n        std::vector<int> queue{0};\n        seen[0]=true;\n\
    \        for(std::size_t i=0;i<queue.size();++i) for(int v:graph[queue[i]])\n\
    \            if(!seen[v]) {seen[v]=true;queue.push_back(v);}\n        if(int(queue.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n    }\n\n    std::vector<T>\
    \ answer(n,zero);\n    std::vector<bool> removed(n);\n    std::vector<int> todo{0},order,parent(n),size(n);\n\
    \    struct Visit { int v,parent,depth; };\n    std::vector<Visit> stack;\n  \
    \  std::vector<T> all_a,all_b,branch_a,branch_b;\n    auto append=[&](std::vector<T>&\
    \ x,std::vector<T>& y,int d,int v) {\n        if(int(x.size())<=d) {x.resize(d+1,zero);\
    \ y.resize(d+1,zero);}\n        x[d]=add(x[d],a[v]); y[d]=add(y[d],b[v]);\n  \
    \  };\n    auto fold=[&](const std::vector<T>& x,const std::vector<T>& y,\n  \
    \                std::size_t offset,bool subtract) {\n        auto c=convolution(std::span<const\
    \ T>(x),std::span<const T>(y));\n        if(c.size()!=x.size()+y.size()-1)\n \
    \           throw std::length_error(\"invalid distance convolution length\");\n\
    \        for(std::size_t i=0;i<c.size() && i+offset<answer.size();++i) {\n   \
    \         auto& cell=answer[i+offset];\n            cell=subtract?sub(cell,c[i]):add(cell,c[i]);\n\
    \        }\n    };\n    while(!todo.empty()) {\n        int root=todo.back();\n\
    \        todo.pop_back();\n        parent[root]=-1;\n        order.clear(); order.push_back(root);\n\
    \        for(std::size_t i=0;i<order.size();++i) {\n            int u=order[i];\n\
    \            for(int v:graph[u]) if(!removed[v] && v!=parent[u]) {\n         \
    \       parent[v]=u;\n                order.push_back(v);\n            }\n   \
    \     }\n        const int total=int(order.size());\n        int c=root;\n   \
    \     for(int i=total;i-- > 0;) {\n            int u=order[i], largest=0;\n  \
    \          size[u]=1;\n            for(int v:graph[u]) if(!removed[v] && v!=parent[u])\
    \ {\n                size[u]+=size[v];\n                largest=std::max(largest,size[v]);\n\
    \            }\n            if(std::max(largest,total-size[u])<=total/2) c=u;\n\
    \        }\n        removed[c]=true;\n        all_a.assign(1,a[c]); all_b.assign(1,b[c]);\n\
    \        for(int v:graph[c]) if(!removed[v]) {\n            todo.push_back(v);\n\
    \            branch_a.clear(); branch_b.clear();\n            stack.clear(); stack.push_back({v,c,1});\n\
    \            while(!stack.empty()) {\n                auto [u,p,d]=stack.back();\
    \ stack.pop_back();\n                append(all_a,all_b,d,u);\n              \
    \  append(branch_a,branch_b,d-1,u);\n                for(int w:graph[u]) if(!removed[w]\
    \ && w!=p) stack.push_back({w,u,d+1});\n            }\n            fold(branch_a,branch_b,2,true);\n\
    \        }\n        fold(all_a,all_b,0,false);\n    }\n    return answer;\n}\n\
    \n} // namespace eez::daily\n#line 2 \"tests/tree_distance_convolution.cpp\"\n\
    \n#include <array>\n#include <cassert>\n#include <queue>\n#include <random>\n\n\
    using Edges=std::vector<std::pair<int,int>>;\nusing eez::daily::tree_distance_convolution;\n\
    template<class T> static std::vector<T> slow(std::span<const T> a,std::span<const\
    \ T> b) {\n    std::vector<T> c(a.size()+b.size()-1);\n    for(std::size_t i=0;i<a.size();++i)\
    \ for(std::size_t j=0;j<b.size();++j)\n        c[i+j]=c[i+j]+a[i]*b[j];\n    return\
    \ c;\n}\nstruct Mat {\n    std::array<long long,4> x{};\n    friend Mat operator+(Mat\
    \ a,Mat b) {\n        for(int i=0;i<4;++i) a.x[i]+=b.x[i];\n        return a;\n\
    \    }\n    friend Mat operator-(Mat a,Mat b) {\n        for(int i=0;i<4;++i)\
    \ a.x[i]-=b.x[i];\n        return a;\n    }\n    friend Mat operator*(Mat a,Mat\
    \ b) {\n        Mat c;\n        for(int i=0;i<2;++i) for(int j=0;j<2;++j) for(int\
    \ k=0;k<2;++k)\n            c.x[2*i+j]+=a.x[2*i+k]*b.x[2*k+j];\n        return\
    \ c;\n    }\n    friend bool operator==(Mat,Mat)=default;\n};\ntemplate<class\
    \ T> static void test(const Edges& edges,const std::vector<T>& a,const std::vector<T>&\
    \ b) {\n    int n=int(a.size());\n    auto got=tree_distance_convolution<T>(edges,a,b,T{},slow<T>);\n\
    \    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges) {g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<T> expect(n);\n    for(int u=0;u<n;++u) {\n        std::vector<int>\
    \ d(n,-1);\n        std::queue<int> q;\n        q.push(u);d[u]=0;\n        while(!q.empty())\
    \ {\n            int v=q.front();q.pop();\n            expect[d[v]]=expect[d[v]]+a[u]*b[v];\n\
    \            for(int w:g[v]) if(d[w]<0) {d[w]=d[v]+1;q.push(w);}\n        }\n\
    \    }\n    assert(got==expect);\n}\nint main() {\n    std::mt19937 rng(396117);\n\
    \    for(int t=0;t<2700;++t) {\n        const int n=rng()%100;\n        Edges\
    \ e;\n        for(int v=1;v<n;++v) e.emplace_back(rng()%v,v);\n        std::vector<long\
    \ long> a(n),b(n);\n        for(auto& x:a) x=int(rng()%101)-50;\n        for(auto&\
    \ x:b) x=int(rng()%121)-60;\n        test(e,a,b);\n        if(t%12==0) {\n   \
    \         std::vector<Mat> x(n),y(n);\n            for(auto& m:x) for(auto& z:m.x)\
    \ z=int(rng()%9)-4;\n            for(auto& m:y) for(auto& z:m.x) z=int(rng()%13)-6;\n\
    \            test(e,x,y);\n        }\n    }\n    {\n        Edges path;\n    \
    \    for(int i=1;i<400;++i) path.emplace_back(i-1,i);\n        std::vector<long\
    \ long> a(400),b(400);\n        a[0]=900000000000LL; a[1]=-700000000000LL;\n \
    \       b[398]=-3; b[399]=2;\n        test(path,a,b);\n    }\n    const int n=200000;\n\
    \    Edges star;\n    for(int i=1;i<n;++i) star.emplace_back(0,i);\n    std::vector<long\
    \ long> a(n,1),b(n,1);\n    auto c=tree_distance_convolution<long long>(star,a,b,0,slow<long\
    \ long>);\n    assert(c[0]==n && c[1]==2LL*(n-1) && c[2]==1LL*(n-1)*(n-2));\n\
    \    assert(std::all_of(c.begin()+3,c.end(),[](long long x){return x==0;}));\n\
    \    bool rejected=false;\n    try { tree_distance_convolution<long long>(Edges{{0,1},{0,1}},std::vector<long\
    \ long>(3),\n            std::vector<long long>(3),0,slow<long long>); }\n   \
    \ catch(const std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n\
    \    rejected=false;\n    try { tree_distance_convolution<long long>({},std::vector<long\
    \ long>(1),\n            std::vector<long long>(2),0,slow<long long>); }\n   \
    \ catch(const std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n\
    }\n"
  code: "#include \"../daily/tree/TreeDistanceConvolution.hpp\"\n\n#include <array>\n\
    #include <cassert>\n#include <queue>\n#include <random>\n\nusing Edges=std::vector<std::pair<int,int>>;\n\
    using eez::daily::tree_distance_convolution;\ntemplate<class T> static std::vector<T>\
    \ slow(std::span<const T> a,std::span<const T> b) {\n    std::vector<T> c(a.size()+b.size()-1);\n\
    \    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)\n\
    \        c[i+j]=c[i+j]+a[i]*b[j];\n    return c;\n}\nstruct Mat {\n    std::array<long\
    \ long,4> x{};\n    friend Mat operator+(Mat a,Mat b) {\n        for(int i=0;i<4;++i)\
    \ a.x[i]+=b.x[i];\n        return a;\n    }\n    friend Mat operator-(Mat a,Mat\
    \ b) {\n        for(int i=0;i<4;++i) a.x[i]-=b.x[i];\n        return a;\n    }\n\
    \    friend Mat operator*(Mat a,Mat b) {\n        Mat c;\n        for(int i=0;i<2;++i)\
    \ for(int j=0;j<2;++j) for(int k=0;k<2;++k)\n            c.x[2*i+j]+=a.x[2*i+k]*b.x[2*k+j];\n\
    \        return c;\n    }\n    friend bool operator==(Mat,Mat)=default;\n};\n\
    template<class T> static void test(const Edges& edges,const std::vector<T>& a,const\
    \ std::vector<T>& b) {\n    int n=int(a.size());\n    auto got=tree_distance_convolution<T>(edges,a,b,T{},slow<T>);\n\
    \    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges) {g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<T> expect(n);\n    for(int u=0;u<n;++u) {\n        std::vector<int>\
    \ d(n,-1);\n        std::queue<int> q;\n        q.push(u);d[u]=0;\n        while(!q.empty())\
    \ {\n            int v=q.front();q.pop();\n            expect[d[v]]=expect[d[v]]+a[u]*b[v];\n\
    \            for(int w:g[v]) if(d[w]<0) {d[w]=d[v]+1;q.push(w);}\n        }\n\
    \    }\n    assert(got==expect);\n}\nint main() {\n    std::mt19937 rng(396117);\n\
    \    for(int t=0;t<2700;++t) {\n        const int n=rng()%100;\n        Edges\
    \ e;\n        for(int v=1;v<n;++v) e.emplace_back(rng()%v,v);\n        std::vector<long\
    \ long> a(n),b(n);\n        for(auto& x:a) x=int(rng()%101)-50;\n        for(auto&\
    \ x:b) x=int(rng()%121)-60;\n        test(e,a,b);\n        if(t%12==0) {\n   \
    \         std::vector<Mat> x(n),y(n);\n            for(auto& m:x) for(auto& z:m.x)\
    \ z=int(rng()%9)-4;\n            for(auto& m:y) for(auto& z:m.x) z=int(rng()%13)-6;\n\
    \            test(e,x,y);\n        }\n    }\n    {\n        Edges path;\n    \
    \    for(int i=1;i<400;++i) path.emplace_back(i-1,i);\n        std::vector<long\
    \ long> a(400),b(400);\n        a[0]=900000000000LL; a[1]=-700000000000LL;\n \
    \       b[398]=-3; b[399]=2;\n        test(path,a,b);\n    }\n    const int n=200000;\n\
    \    Edges star;\n    for(int i=1;i<n;++i) star.emplace_back(0,i);\n    std::vector<long\
    \ long> a(n,1),b(n,1);\n    auto c=tree_distance_convolution<long long>(star,a,b,0,slow<long\
    \ long>);\n    assert(c[0]==n && c[1]==2LL*(n-1) && c[2]==1LL*(n-1)*(n-2));\n\
    \    assert(std::all_of(c.begin()+3,c.end(),[](long long x){return x==0;}));\n\
    \    bool rejected=false;\n    try { tree_distance_convolution<long long>(Edges{{0,1},{0,1}},std::vector<long\
    \ long>(3),\n            std::vector<long long>(3),0,slow<long long>); }\n   \
    \ catch(const std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n\
    \    rejected=false;\n    try { tree_distance_convolution<long long>({},std::vector<long\
    \ long>(1),\n            std::vector<long long>(2),0,slow<long long>); }\n   \
    \ catch(const std::invalid_argument&) {rejected=true;}\n    assert(rejected);\n\
    }\n"
  dependsOn:
  - daily/tree/TreeDistanceConvolution.hpp
  isVerificationFile: false
  path: tests/tree_distance_convolution.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/tree_distance_convolution.cpp
layout: document
redirect_from:
- /library/tests/tree_distance_convolution.cpp
- /library/tests/tree_distance_convolution.cpp.html
title: tests/tree_distance_convolution.cpp
---
