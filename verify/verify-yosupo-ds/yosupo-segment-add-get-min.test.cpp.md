---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RollbackLiChao.hpp
    title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u4ED8\u304D Li Chao \u6728 (RollbackLiChao)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/segment_add_get_min
    links:
    - https://judge.yosupo.jp/problem/segment_add_get_min
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/segment_add_get_min\"\n#line\
    \ 2 \"daily/data-structure/RollbackLiChao.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLiChao.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Lines over a fixed discrete domain. Ties prefer the smallest line ID.\n\
    class RollbackLiChao {\npublic:\n    using Coord=std::int64_t;\n    using Wide=__int128_t;\n\
    \    struct Line { Coord slope,intercept,id; };\n    struct Answer { Wide value;\
    \ Coord id; };\n\nprivate:\n    using Index=std::size_t;\n    struct Edit { Index\
    \ node; std::optional<Line> old; };\n    std::vector<Coord> x;\n    std::vector<std::optional<Line>>\
    \ tree;\n    std::vector<Edit> history;\n    bool maximize;\n\n    static Answer\
    \ evaluate(Line line,Coord x) {\n        return {Wide(line.slope)*x+line.intercept,line.id};\n\
    \    }\n    bool better(Answer a,Answer b) const {\n        if(a.value==b.value)\
    \ return a.id<b.id;\n        return maximize ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,Coord at) const {\n        return better(evaluate(a,at),evaluate(b,at));\n\
    \    }\n    void write(Index node,Line line) {\n        history.push_back({node,tree[node]});\n\
    \        tree[node]=line;\n    }\n    void insert(Index node,Index l,Index r,Line\
    \ line) {\n        if(!tree[node]) { write(node,line); return; }\n        const\
    \ Index m=l+(r-l)/2;\n        Line current=*tree[node];\n        if(better(line,current,x[m]))\
    \ {\n            write(node,line);\n            std::swap(line,current);\n   \
    \     }\n        if(r-l==1) return;\n        // The midpoint loser can only improve\
    \ on one side.\n        if(better(line,current,x[l])) insert(2*node,l,m,line);\n\
    \        else if(better(line,current,x[r-1])) insert(2*node+1,m,r,line);\n   \
    \ }\n    void segment(Index node,Index l,Index r,Index ql,Index qr,Line line)\
    \ {\n        if(qr<=l || r<=ql) return;\n        if(ql<=l && r<=qr) { insert(node,l,r,line);\
    \ return; }\n        const Index m=l+(r-l)/2;\n        segment(2*node,l,m,ql,qr,line);\n\
    \        segment(2*node+1,m,r,ql,qr,line);\n    }\n    Index rank(Coord v) const\
    \ {\n        return Index(std::lower_bound(x.begin(),x.end(),v)-x.begin());\n\
    \    }\n\npublic:\n    explicit RollbackLiChao(std::vector<Coord> coordinates,bool\
    \ maximum=false)\n        : x(std::move(coordinates)),maximize(maximum) {\n  \
    \      std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        std::vector<Coord>(x).swap(x);\n        if(x.size()>tree.max_size()/4)\
    \ throw std::length_error(\"Li Chao coordinate count\");\n        tree.resize(4*x.size());\n\
    \    }\n    std::size_t snapshot() const { return history.size(); }\n\n    void\
    \ rollback(std::size_t token) {\n        if(token>history.size()) throw std::out_of_range(\"\
    invalid Li Chao rollback depth\");\n        while(history.size()>token) {\n  \
    \          auto [node,old]=history.back();\n            tree[node]=old;\n    \
    \        history.pop_back();\n        }\n    }\n    void commit() { history.clear();\
    \ }\n\n    void add_line(Line line) { if(!x.empty()) insert(1,0,x.size(),line);\
    \ }\n    void add_segment(Coord l,Coord r,Line line) {\n        if(l>r) throw\
    \ std::invalid_argument(\"inverted Li Chao segment\");\n        const auto ql=rank(l),qr=rank(r);\n\
    \        if(ql<qr) segment(1,0,x.size(),ql,qr,line);\n    }\n\n    std::optional<Answer>\
    \ query(Coord at) const {\n        const Index i=rank(at);\n        if(i==x.size()\
    \ || x[i]!=at) throw std::out_of_range(\"unregistered Li Chao coordinate\");\n\
    \        std::optional<Answer> best;\n        for(Index node=1,l=0,r=x.size();;)\
    \ {\n            if(tree[node]) {\n                Answer a=evaluate(*tree[node],at);\n\
    \                if(!best || better(a,*best)) best=a;\n            }\n       \
    \     if(r-l==1) break;\n            const Index m=l+(r-l)/2;\n            if(i<m)\
    \ {node*=2;r=m;}\n            else {node=2*node+1;l=m;}\n        }\n        return\
    \ best;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp\"\
    \n\n#include <iostream>\n\nusing Tree=eez::daily::RollbackLiChao;\nstruct Query\
    \ { bool add; Tree::Coord l,r; Tree::Line line; };\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n\
    \    std::vector<Query> queries;\n    std::vector<Tree::Coord> points;\n    queries.reserve(std::size_t(n)+q);\n\
    \    points.reserve(q);\n    auto read_line=[&] {\n        Query z{true,0,0,{}};\n\
    \        std::cin>>z.l>>z.r>>z.line.slope>>z.line.intercept;\n        z.line.id=Tree::Coord(queries.size());\n\
    \        queries.push_back(z);\n    };\n    for(int i=0;i<n;++i) read_line();\n\
    \    for(int i=0;i<q;++i) {\n        int type;\n        std::cin>>type;\n    \
    \    if(type==0) read_line();\n        else {\n            Tree::Coord x;\n  \
    \          std::cin>>x;\n            points.push_back(x);\n            queries.push_back({false,x,0,{}});\n\
    \        }\n    }\n    Tree tree(std::move(points));\n    for(auto z:queries)\
    \ {\n        if(z.add) {\n            tree.add_segment(z.l,z.r,z.line);\n    \
    \        tree.commit();\n        } else if(auto a=tree.query(z.l)) {\n       \
    \     // Library Checker's |a*x+b| is at most 2*10^18.\n            std::cout<<static_cast<Tree::Coord>(a->value)<<'\\\
    n';\n        } else std::cout<<\"INFINITY\\n\";\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/segment_add_get_min\"\n\
    #include \"../../daily/data-structure/RollbackLiChao.hpp\"\n\n#include <iostream>\n\
    \nusing Tree=eez::daily::RollbackLiChao;\nstruct Query { bool add; Tree::Coord\
    \ l,r; Tree::Line line; };\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n\
    \    std::vector<Query> queries;\n    std::vector<Tree::Coord> points;\n    queries.reserve(std::size_t(n)+q);\n\
    \    points.reserve(q);\n    auto read_line=[&] {\n        Query z{true,0,0,{}};\n\
    \        std::cin>>z.l>>z.r>>z.line.slope>>z.line.intercept;\n        z.line.id=Tree::Coord(queries.size());\n\
    \        queries.push_back(z);\n    };\n    for(int i=0;i<n;++i) read_line();\n\
    \    for(int i=0;i<q;++i) {\n        int type;\n        std::cin>>type;\n    \
    \    if(type==0) read_line();\n        else {\n            Tree::Coord x;\n  \
    \          std::cin>>x;\n            points.push_back(x);\n            queries.push_back({false,x,0,{}});\n\
    \        }\n    }\n    Tree tree(std::move(points));\n    for(auto z:queries)\
    \ {\n        if(z.add) {\n            tree.add_segment(z.l,z.r,z.line);\n    \
    \        tree.commit();\n        } else if(auto a=tree.query(z.l)) {\n       \
    \     // Library Checker's |a*x+b| is at most 2*10^18.\n            std::cout<<static_cast<Tree::Coord>(a->value)<<'\\\
    n';\n        } else std::cout<<\"INFINITY\\n\";\n    }\n}\n"
  dependsOn:
  - daily/data-structure/RollbackLiChao.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-segment-add-get-min.test.cpp
---
