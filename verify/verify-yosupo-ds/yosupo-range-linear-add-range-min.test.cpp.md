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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/range_linear_add_range_min
    links:
    - https://judge.yosupo.jp/problem/range_linear_add_range_min
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_linear_add_range_min\"\
    \n#line 2 \"fast/data-structure/RangeLinearMin.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/RangeLinearMin.hpp.html\n\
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
    \ query({0},0,n_,l,r,slope);\n    }\n};\n} // namespace eez::fast\n#line 3 \"\
    verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp\"\n#include\
    \ <iostream>\nvoid put(__int128_t x){if(x<0){std::cout<<'-';x=-x;}char b[48];int\
    \ k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\\\
    n';}\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n int n,q;if(!(std::cin>>n>>q))return\
    \ 0;std::vector<long long> a(n);for(auto& x:a)std::cin>>x;\n eez::fast::RangeLinearMin\
    \ h(a);\n for(int t,l,r;q--;){std::cin>>t>>l>>r;if(t==0){long long a,b;std::cin>>a>>b;h.add(l,r,a,b);}else\
    \ put(h.minimum(l,r)->value);}\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_linear_add_range_min\"\
    \n#include \"../../fast/data-structure/RangeLinearMin.hpp\"\n#include <iostream>\n\
    void put(__int128_t x){if(x<0){std::cout<<'-';x=-x;}char b[48];int k=0;do{b[k++]=char('0'+x%10);x/=10;}while(x);while(k)std::cout<<b[--k];std::cout<<'\\\
    n';}\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n int n,q;if(!(std::cin>>n>>q))return\
    \ 0;std::vector<long long> a(n);for(auto& x:a)std::cin>>x;\n eez::fast::RangeLinearMin\
    \ h(a);\n for(int t,l,r;q--;){std::cin>>t>>l>>r;if(t==0){long long a,b;std::cin>>a>>b;h.add(l,r,a,b);}else\
    \ put(h.minimum(l,r)->value);}\n}\n"
  dependsOn:
  - fast/data-structure/RangeLinearMin.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
---
