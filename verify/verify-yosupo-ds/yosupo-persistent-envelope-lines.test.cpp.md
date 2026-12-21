---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentLiChao.hpp
    title: "\u904E\u53BB\u306E\u7248\u304B\u3089\u5206\u5C90\u3067\u304D\u308B\u76F4\
      \u7DDA\u30FB\u7DDA\u5206\u6700\u5C0F\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/line_add_get_min
    links:
    - https://judge.yosupo.jp/problem/line_add_get_min
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/line_add_get_min\"\n#line\
    \ 2 \"daily/data-structure/PersistentLiChao.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentLiChao.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentLiChao {\npublic:\n    using I=std::int64_t;\n\
    \    using Version=std::size_t;\n    struct Line {I a,b,id;};\n    struct Result{I\
    \ value,id;};\n\nprivate:\n    using S=std::size_t;\n    struct Node {S left=0,right=0;std::optional<Line>\
    \ line;};\n    std::vector<I> x_;\n    std::vector<Node> nodes_{Node{}};\n   \
    \ std::vector<S> roots_{0};\n    bool max_;\n\n    static Result eval(Line f,I\
    \ x) {\n        constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \        if((x>0&&(f.a<lo/x||f.a>hi/x))||\n           (x<0&&((f.a>0&&x<lo/f.a)||(f.a<0&&f.a<hi/x))))\n\
    \            throw std::overflow_error(\"PersistentLiChao product overflow\");\n\
    \        const I p=f.a*x;\n        if((f.b>0&&p>hi-f.b)||(f.b<0&&p<lo-f.b))\n\
    \            throw std::overflow_error(\"PersistentLiChao add overflow\");\n \
    \       return {p+f.b,f.id};\n    }\n    bool better(Result a,Result b) const\
    \ {\n        return a.value==b.value ? a.id<b.id : max_ ? a.value>b.value : a.value<b.value;\n\
    \    }\n    bool better(Line a,Line b,S i) const {return better(eval(a,x_[i]),eval(b,x_[i]));}\n\
    \    S save(Node a){nodes_.push_back(a);return nodes_.size()-1;}\n    S insert(S\
    \ p,S l,S r,Line f) {\n        Node a=nodes_[p];\n        if(!a.line){a.line=f;return\
    \ save(a);}\n        const S m=l+(r-l)/2;\n        if(better(f,*a.line,m))std::swap(f,*a.line);\n\
    \        if(r-l>1){\n            if(better(f,*a.line,l))a.left=insert(a.left,l,m,f);\n\
    \            else if(better(f,*a.line,r-1))a.right=insert(a.right,m,r,f);\n  \
    \      }\n        return save(a);\n    }\n    S segment(S p,S l,S r,S a,S b,Line\
    \ f){\n        if(r<=a||b<=l)return p;\n        if(a<=l&&r<=b)return insert(p,l,r,f);\n\
    \        const S m=l+(r-l)/2;\n        Node next=nodes_[p];\n        next.left=segment(next.left,l,m,a,b,f);next.right=segment(next.right,m,r,a,b,f);\n\
    \        return save(next);\n    }\n    S rank(I x) const{return static_cast<S>(std::lower_bound(x_.begin(),x_.end(),x)-x_.begin());}\n\
    \npublic:\n    explicit PersistentLiChao(std::vector<I> xs,bool maximize=false):x_(std::move(xs)),max_(maximize){\n\
    \        std::sort(x_.begin(),x_.end());x_.erase(std::unique(x_.begin(),x_.end()),x_.end());\n\
    \    }\n    S coordinates() const{return x_.size();}\n    S versions() const{return\
    \ roots_.size();}\n    Version add_index_segment(Version v,S l,S r,Line f){\n\
    \        if(l>r||r>x_.size())throw std::out_of_range(\"PersistentLiChao index\
    \ range\");\n        S p=roots_.at(v);\n        if(l<r){\n            eval(f,x_[l]);eval(f,x_[r-1]);\n\
    \            p=segment(p,0,x_.size(),l,r,f);\n        }\n        roots_.push_back(p);return\
    \ roots_.size()-1;\n    }\n    Version add_line(Version v,Line f){return add_index_segment(v,0,x_.size(),f);}\n\
    \    Version add_segment(Version v,I l,I r,Line f){\n        if(l>r)throw std::out_of_range(\"\
    PersistentLiChao coordinate range\");\n        return add_index_segment(v,rank(l),rank(r),f);\n\
    \    }\n    std::optional<Result> query(Version v,I x) const {\n        S i=rank(x);\n\
    \        if(i==x_.size()||x_[i]!=x)throw std::out_of_range(\"PersistentLiChao\
    \ coordinate\");\n        std::optional<Result> ans;\n        for(S p=roots_.at(v),l=0,r=x_.size();p;){\n\
    \            const auto& a=nodes_[p];\n            if(a.line){\n             \
    \   const auto z=eval(*a.line,x);\n                if(!ans||better(z,*ans))ans=z;\n\
    \            }\n            if(r-l==1)break;\n            const S m=l+(r-l)/2;\n\
    \            if(i<m){r=m;p=a.left;}else{l=m;p=a.right;}\n        }\n        return\
    \ ans;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp\"\
    \nint main(){\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    using P=eez::daily::PersistentLiChao;\n    int n,q;if(!(std::cin>>n>>q))return\
    \ 0;\n    std::vector<P::Line> initial(n);\n    for(int i=0;i<n;++i){std::cin>>initial[i].a>>initial[i].b;initial[i].id=i;}\n\
    \    struct Op{int type;P::I x,y;};\n    std::vector<Op> ops(q);std::vector<P::I>\
    \ xx;\n    for(auto& v:ops){\n        std::cin>>v.type>>v.x;\n        if(v.type==0)std::cin>>v.y;else\
    \ xx.push_back(v.x);\n    }\n    P env(std::move(xx));P::Version v=0;\n    for(auto\
    \ f:initial)v=env.add_line(v,f);\n    for(int i=0;i<q;++i){\n        auto [t,x,y]=ops[i];\n\
    \        if(!t)v=env.add_line(v,{x,y,n+i});\n        else std::cout<<env.query(v,x)->value<<'\\\
    n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/line_add_get_min\"\n#include\
    \ \"../../daily/data-structure/PersistentLiChao.hpp\"\n#include <iostream>\n#include\
    \ <utility>\n#include <vector>\nint main(){\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    using P=eez::daily::PersistentLiChao;\n    int\
    \ n,q;if(!(std::cin>>n>>q))return 0;\n    std::vector<P::Line> initial(n);\n \
    \   for(int i=0;i<n;++i){std::cin>>initial[i].a>>initial[i].b;initial[i].id=i;}\n\
    \    struct Op{int type;P::I x,y;};\n    std::vector<Op> ops(q);std::vector<P::I>\
    \ xx;\n    for(auto& v:ops){\n        std::cin>>v.type>>v.x;\n        if(v.type==0)std::cin>>v.y;else\
    \ xx.push_back(v.x);\n    }\n    P env(std::move(xx));P::Version v=0;\n    for(auto\
    \ f:initial)v=env.add_line(v,f);\n    for(int i=0;i<q;++i){\n        auto [t,x,y]=ops[i];\n\
    \        if(!t)v=env.add_line(v,{x,y,n+i});\n        else std::cout<<env.query(v,x)->value<<'\\\
    n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PersistentLiChao.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-persistent-envelope-lines.test.cpp
---
