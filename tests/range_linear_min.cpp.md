---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/RangeLinearMin.hpp
    title: "\u533A\u9593\u4E00\u6B21\u5F0F\u52A0\u7B97\u30FB\u50BE\u304D\u4ED8\u304D\
      \u533A\u9593\u6700\u5C0F\u5024\u3068 argmin"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/RangeLinearMin.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/RangeLinearMin.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Add a*i+b to a half-open interval, or assign one position.\n// Find\
    \ the leftmost minimum of value[i]+slope*i in any interval.\nclass RangeLinearMin\
    \ {\npublic:\n    using Wide = __int128_t;\n    struct Answer { Wide value; int\
    \ index; };\n\nprivate:\n    // Every inner node stores only the endpoints of\
    \ the lower bridge\n    // between its two children. The left child follows it\
    \ in preorder.\n    struct Node {\n        Wide yl = 0, yr = 0, lazy_a = 0, lazy_b\
    \ = 0;\n        int xl = 0, xr = 0, right = -1;\n    };\n    struct Cursor { int\
    \ id; Wide a = 0, b = 0; };\n    struct Sample { Wide rise, height; int run; };\n\
    \    std::vector<Node> tree_;\n    int n_;\n    Wide budget_;\n\n    static Wide\
    \ magnitude(Wide x) { return x < 0 ? -x : x; }\n    void check(int l,int r) const\
    \ {\n        if (l < 0 || l > r || r > n_) throw std::out_of_range(\"interval\"\
    );\n    }\n    Cursor below(Cursor c,bool right) const {\n        const auto&\
    \ p = tree_[c.id];\n        return {right ? p.right : c.id+1,c.a+p.lazy_a,c.b+p.lazy_b};\n\
    \    }\n    Wide left_y(Cursor c) const {\n        const auto& p = tree_[c.id];\n\
    \        return p.yl+c.a*p.xl+c.b;\n    }\n    Sample sample(Cursor c,int split)\
    \ const {\n        const auto& p = tree_[c.id];\n        const int d = p.xr-p.xl;\n\
    \        const Wide h = p.yr-p.yl+c.a*d;\n        // At slope k=h/d its two endpoints\
    \ both minimize y-k*x.\n        // Height is d times the supporting line's value\
    \ at split.\n        return {h,left_y(c)*d+h*(split-p.xl),d};\n    }\n    Wide\
    \ at_leaf(Cursor c,const Sample& s,int split) const {\n        return left_y(c)*s.run+s.rise*(split-tree_[c.id].xl);\n\
    \    }\n    void bridge(int id,int split) {\n        auto& p = tree_[id];\n  \
    \      Cursor l{id+1}, r{p.right};\n        // At x=split, F(k)=min_j(y[j]+k*(split-j))\
    \ is strictly\n        // increasing on the left and nonincreasing on the right.\n\
    \        // Find their unique crossing, dropping one half at each step.\n    \
    \    for (;;) {\n            const bool a = tree_[l.id].right < 0, b = tree_[r.id].right\
    \ < 0;\n            if (a && b) break;\n            if (a) {\n               \
    \ auto y = sample(r,split);\n                r = below(r,at_leaf(l,y,split) <\
    \ y.height);\n            } else if (b) {\n                auto x = sample(l,split);\n\
    \                l = below(l,x.height < at_leaf(r,x,split));\n            } else\
    \ {\n                auto x = sample(l,split), y = sample(r,split);\n        \
    \        bool larger_slope = x.rise*y.run >= y.rise*x.run;\n                bool\
    \ lower_height = x.height*y.run < y.height*x.run;\n                if (larger_slope\
    \ != lower_height) l = below(l,lower_height);\n                else r = below(r,lower_height);\n\
    \            }\n        }\n        p.xl = tree_[l.id].xl;\n        p.xr = tree_[r.id].xl;\n\
    \        p.yl = left_y(l);\n        p.yr = left_y(r);\n    }\n    void build(int\
    \ id,int l,int r,const std::vector<long long>& a) {\n        auto& p = tree_[id];\n\
    \        if (r-l == 1) {\n            p.xl = p.xr = l;\n            p.yl = p.yr\
    \ = a[l];\n            return;\n        }\n        int m = l+(r-l)/2;\n      \
    \  p.right = id+2*(m-l);\n        build(id+1,l,m,a);\n        build(p.right,m,r,a);\n\
    \        bridge(id,m);\n    }\n    void apply(int id,Wide a,Wide b) {\n      \
    \  Node& p = tree_[id];\n        p.yl += a*p.xl+b;\n        p.yr += a*p.xr+b;\n\
    \        if (p.right >= 0) {\n            p.lazy_a += a;\n            p.lazy_b\
    \ += b;\n        }\n    }\n    void edit(int id,int l,int r,int lo,int hi,Wide\
    \ a,Wide b,bool overwrite) {\n        Node& p = tree_[id];\n        if (lo <=\
    \ l && r <= hi) {\n            if (overwrite) p.yl = p.yr = b;\n            else\
    \ apply(id,a,b);\n            return;\n        }\n        int m = l+(r-l)/2;\n\
    \        if (p.lazy_a || p.lazy_b) {\n            apply(id+1,p.lazy_a,p.lazy_b);\n\
    \            apply(p.right,p.lazy_a,p.lazy_b);\n            p.lazy_a = p.lazy_b\
    \ = 0;\n        }\n        if (lo < m) edit(id+1,l,m,lo,hi,a,b,overwrite);\n \
    \       if (hi > m) edit(p.right,m,r,lo,hi,a,b,overwrite);\n        bridge(id,m);\n\
    \    }\n    Answer query(Cursor c,int l,int r,int lo,int hi,Wide slope) const\
    \ {\n        if (lo <= l && r <= hi) {\n            while (tree_[c.id].right >=\
    \ 0) {\n                const auto& p = tree_[c.id];\n                c = below(c,p.yr-p.yl+(slope+c.a)*(p.xr-p.xl)\
    \ < 0);\n            }\n            int i = tree_[c.id].xl;\n            return\
    \ {left_y(c)+slope*i,i};\n        }\n        int m = l+(r-l)/2;\n        if (hi\
    \ <= m) return query(below(c,false),l,m,lo,hi,slope);\n        if (lo >= m) return\
    \ query(below(c,true),m,r,lo,hi,slope);\n        auto x = query(below(c,false),l,m,lo,hi,slope);\n\
    \        auto y = query(below(c,true),m,r,lo,hi,slope);\n        return x.value\
    \ <= y.value ? x : y;\n    }\n\npublic:\n    explicit RangeLinearMin(const std::vector<long\
    \ long>& values) {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()/4))\n\
    \            throw std::length_error(\"too many positions\");\n        n_ = int(values.size());\n\
    \        Wide d = std::max(1,n_);\n        budget_ = (Wide(1)<<124)/(d*d)-(Wide(1)<<63);\n\
    \        if (n_) {\n            tree_.resize(2*n_-1);\n            build(0,0,n_,values);\n\
    \        }\n    }\n    int size() const { return n_; }\n    Wide remaining_budget()\
    \ const { return budget_; }\n\n    void add(int l,int r,long long slope,long long\
    \ intercept) {\n        check(l,r);\n        if (l == r) return;\n        Wide\
    \ fee = std::max(magnitude(intercept),magnitude(Wide(slope)*(n_-1)+intercept));\n\
    \        if (fee > budget_) throw std::overflow_error(\"linear update budget exceeded\"\
    );\n        budget_ -= fee;\n        edit(0,0,n_,l,r,slope,intercept,false);\n\
    \    }\n    void set(int i,long long value) {\n        if (i < 0 || i >= n_) throw\
    \ std::out_of_range(\"position\");\n        edit(0,0,n_,i,i+1,0,value,true);\n\
    \    }\n    std::optional<Answer> minimum(int l,int r,long long slope = 0) const\
    \ {\n        check(l,r);\n        if (l == r) return std::nullopt;\n        return\
    \ query({0},0,n_,l,r,slope);\n    }\n};\n} // namespace eez::fast\n#line 2 \"\
    tests/range_linear_min.cpp\"\n#include <cassert>\n#include <climits>\n#include\
    \ <random>\n\nusing F=eez::fast::RangeLinearMin;\nusing W=F::Wide;\nstatic void\
    \ compare(const F& f,const std::vector<W>& x,int l,int r,long long s){\n    const\
    \ auto z=f.minimum(l,r,s);\n    if(l==r){assert(!z);return;}\n    std::pair<W,int>\
    \ best{x[l]+W(s)*l,l};\n    for(int i=l+1;i<r;++i)best=std::min(best,std::pair{x[i]+W(s)*i,i});\n\
    \    assert(z&&z->value==best.first&&z->index==best.second);\n}\nstatic W magnitude(W\
    \ x){return x<0?-x:x;}\nint main(){\n    std::mt19937 rng(7529);\n    for(int\
    \ t=0;t<520;++t){\n        const int n=1+int(rng()%83);\n        std::vector<long\
    \ long> raw(n);\n        for(int i=0;i<n;++i)raw[i]=t%5==0?i*i:t%5==1?-i*i:int(rng()%41)-20;\n\
    \        F f(raw);std::vector<W> x(raw.begin(),raw.end());\n        for(int q=0;q<280;++q){\n\
    \            int l=int(rng()%(n+1)),r=int(rng()%(n+1));if(l>r)std::swap(l,r);\n\
    \            if(q%11==0){l=0;r=n;}\n            long long a=int(rng()%31)-15,b=int(rng()%31)-15;\n\
    \            if(q%59==0)a=q%2?LLONG_MIN:LLONG_MAX;\n            if(q%67==0)b=q%2?LLONG_MAX:LLONG_MIN;\n\
    \            auto before=f.remaining_budget();\n            if(q%3==0){\n    \
    \            f.add(l,r,a,b);\n                if(l!=r)before-=std::max(magnitude(b),magnitude(W(a)*(n-1)+b));\n\
    \                for(int i=l;i<r;++i)x[i]+=W(a)*i+b;\n            }else if(q%5==0){\n\
    \                int i=int(rng()%n);f.set(i,b);x[i]=b;\n            }\n      \
    \      assert(f.remaining_budget()==before);\n            compare(f,x,l,r,a);\n\
    \            compare(f,x,0,n,0);\n        }\n    }\n    F unit({LLONG_MIN});\n\
    \    const W left=unit.remaining_budget();\n    unit.add(0,1,LLONG_MAX,0);\n \
    \   assert(unit.remaining_budget()==left && unit.minimum(0,1,LLONG_MIN)->value==LLONG_MIN);\n\
    \    F empty({});\n    assert(!empty.minimum(0,0));\n    const int n=140001;\n\
    \    std::vector<long long> y(n);\n    for(int i=0;i<n;++i)y[i]=1LL*i*i;\n   \
    \ F f(y);std::vector<W> z(y.begin(),y.end());\n    W fee=W(LLONG_MAX)*(n-1);\n\
    \    const auto initial=f.remaining_budget();\n    int steps=0;\n    while(f.remaining_budget()>=fee){\n\
    \        f.add(0,n,(steps%2?-1:1)*LLONG_MAX,0);\n        ++steps;\n    }\n   \
    \ assert(f.remaining_budget()==initial-fee*steps);\n    for(int i=0;i<n;++i)z[i]+=W(steps%2)*LLONG_MAX*i;\n\
    \    try{f.add(0,n,LLONG_MAX,0);assert(false);}catch(const std::overflow_error&){}\n\
    \    compare(f,z,0,n,LLONG_MIN);\n    try{f.set(-1,0);assert(false);}catch(const\
    \ std::out_of_range&){}\n    try{(void)f.minimum(7,0);assert(false);}catch(const\
    \ std::out_of_range&){}\n}\n"
  code: "#include \"../fast/data-structure/RangeLinearMin.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nusing F=eez::fast::RangeLinearMin;\n\
    using W=F::Wide;\nstatic void compare(const F& f,const std::vector<W>& x,int l,int\
    \ r,long long s){\n    const auto z=f.minimum(l,r,s);\n    if(l==r){assert(!z);return;}\n\
    \    std::pair<W,int> best{x[l]+W(s)*l,l};\n    for(int i=l+1;i<r;++i)best=std::min(best,std::pair{x[i]+W(s)*i,i});\n\
    \    assert(z&&z->value==best.first&&z->index==best.second);\n}\nstatic W magnitude(W\
    \ x){return x<0?-x:x;}\nint main(){\n    std::mt19937 rng(7529);\n    for(int\
    \ t=0;t<520;++t){\n        const int n=1+int(rng()%83);\n        std::vector<long\
    \ long> raw(n);\n        for(int i=0;i<n;++i)raw[i]=t%5==0?i*i:t%5==1?-i*i:int(rng()%41)-20;\n\
    \        F f(raw);std::vector<W> x(raw.begin(),raw.end());\n        for(int q=0;q<280;++q){\n\
    \            int l=int(rng()%(n+1)),r=int(rng()%(n+1));if(l>r)std::swap(l,r);\n\
    \            if(q%11==0){l=0;r=n;}\n            long long a=int(rng()%31)-15,b=int(rng()%31)-15;\n\
    \            if(q%59==0)a=q%2?LLONG_MIN:LLONG_MAX;\n            if(q%67==0)b=q%2?LLONG_MAX:LLONG_MIN;\n\
    \            auto before=f.remaining_budget();\n            if(q%3==0){\n    \
    \            f.add(l,r,a,b);\n                if(l!=r)before-=std::max(magnitude(b),magnitude(W(a)*(n-1)+b));\n\
    \                for(int i=l;i<r;++i)x[i]+=W(a)*i+b;\n            }else if(q%5==0){\n\
    \                int i=int(rng()%n);f.set(i,b);x[i]=b;\n            }\n      \
    \      assert(f.remaining_budget()==before);\n            compare(f,x,l,r,a);\n\
    \            compare(f,x,0,n,0);\n        }\n    }\n    F unit({LLONG_MIN});\n\
    \    const W left=unit.remaining_budget();\n    unit.add(0,1,LLONG_MAX,0);\n \
    \   assert(unit.remaining_budget()==left && unit.minimum(0,1,LLONG_MIN)->value==LLONG_MIN);\n\
    \    F empty({});\n    assert(!empty.minimum(0,0));\n    const int n=140001;\n\
    \    std::vector<long long> y(n);\n    for(int i=0;i<n;++i)y[i]=1LL*i*i;\n   \
    \ F f(y);std::vector<W> z(y.begin(),y.end());\n    W fee=W(LLONG_MAX)*(n-1);\n\
    \    const auto initial=f.remaining_budget();\n    int steps=0;\n    while(f.remaining_budget()>=fee){\n\
    \        f.add(0,n,(steps%2?-1:1)*LLONG_MAX,0);\n        ++steps;\n    }\n   \
    \ assert(f.remaining_budget()==initial-fee*steps);\n    for(int i=0;i<n;++i)z[i]+=W(steps%2)*LLONG_MAX*i;\n\
    \    try{f.add(0,n,LLONG_MAX,0);assert(false);}catch(const std::overflow_error&){}\n\
    \    compare(f,z,0,n,LLONG_MIN);\n    try{f.set(-1,0);assert(false);}catch(const\
    \ std::out_of_range&){}\n    try{(void)f.minimum(7,0);assert(false);}catch(const\
    \ std::out_of_range&){}\n}\n"
  dependsOn:
  - fast/data-structure/RangeLinearMin.hpp
  isVerificationFile: false
  path: tests/range_linear_min.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/range_linear_min.cpp
layout: document
redirect_from:
- /library/tests/range_linear_min.cpp
- /library/tests/range_linear_min.cpp.html
title: tests/range_linear_min.cpp
---
