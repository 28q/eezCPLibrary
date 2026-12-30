---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/dp/BandTransfer.hpp
    title: "\u5358\u8ABF\u5883\u754C\u306B\u631F\u307E\u308C\u305F\u683C\u5B50\u7D4C\
      \u8DEF\u6570\u30FB\u70B9\u4F5C\u7528\u4ED8\u304D DP"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/BandTransfer.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/BandTransfer.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::band {\n\ntemplate<class F>\nstruct Touch { int x,y; F\
    \ scale,bias; };\n\ntemplate<class F>\nstruct Result { std::vector<F> right,top,values;\
    \ };\n\nnamespace detail {\n\ntemplate<class F, class Conv>\nclass Sweep {\n \
    \   using Vec = std::vector<F>;\n    const std::vector<int>& lo_;\n    const std::vector<int>&\
    \ hi_;\n    const std::vector<Touch<F>>& touch_;\n    Conv& conv_;\n    Result<F>\
    \ out_;\n    std::vector<int> ids_;\n    Vec fact_, inv_;\n\n    bool precedes(int\
    \ i,int j) const {\n        const auto& a = touch_[i];\n        const auto& b\
    \ = touch_[j];\n        return a.x != b.x ? a.x < b.x : a.y < b.y;\n    }\n  \
    \  Vec mul(const Vec& a, const Vec& b) {\n        Vec c = conv_(a,b);\n      \
    \  if (c.size() != a.size()+b.size()-1)\n            throw std::invalid_argument(\"\
    band convolution length\");\n        return c;\n    }\n\n    // Input at offset\
    \ i along one side reaches offset j on the opposite\n    // side via C(d-1+j-i,d-1)\
    \ walks, and offset j on the adjacent output\n    // side via C(j+k-1-i,j), where\
    \ k is the input side length.\n    void side(const Vec& a, Vec& opposite, Vec&\
    \ adjacent) {\n        const int k = int(a.size()), d = int(adjacent.size());\n\
    \        if (std::all_of(a.begin(),a.end(),[](const F& x){ return x == F(0); }))\
    \ return;\n        Vec kernel;\n        kernel.reserve(k+d-1);\n        for (int\
    \ i=0; i<k; ++i) kernel.push_back(fact_[d-1+i]*inv_[d-1]*inv_[i]);\n        auto\
    \ c = mul(a,kernel);\n        for (int j=0; j<k; ++j) opposite[j] = opposite[j]+c[j];\n\
    \        Vec scaled;\n        scaled.reserve(k);\n        for (int i=0; i<k; ++i)\
    \ scaled.push_back(a[i]*inv_[k-1-i]);\n        kernel.assign(fact_.begin(),fact_.begin()+k+d-1);\n\
    \        c = mul(scaled,kernel);\n        for (int j=0; j<d; ++j) adjacent[j]\
    \ = adjacent[j]+c[k-1+j]*inv_[j];\n    }\n\n    void plain(int l,int r,int b,int\
    \ t,int a,int z) {\n        std::sort(ids_.begin()+a,ids_.begin()+z,[&](int i,int\
    \ j){ return precedes(i,j); });\n        for (int x=l; x<r; ++x) {\n         \
    \   F s = out_.top[x];\n            for (int y=b; y<t; ++y) {\n              \
    \  bool active = lo_[x] <= y && y < hi_[x];\n                s = active ? s+out_.right[y]\
    \ : F(0);\n                if (a<z) {\n                    int id = ids_[a];\n\
    \                    const auto& p = touch_[id];\n                    if (p.x\
    \ == x && p.y == y) {\n                        if (active) s = p.scale*s+p.bias;\n\
    \                        out_.values[id] = s;\n                        ++a;\n\
    \                    }\n                }\n                out_.right[y] = s;\n\
    \            }\n            out_.top[x] = s;\n        }\n    }\n\n    // The two\
    \ boundary slices are overwritten in place. Process the\n    // southwest corner\
    \ first and the northeast corner last.\n    void visit(int l,int r,int b,int t,int\
    \ a,int z) {\n        auto left = out_.right.begin()+b, bottom = out_.top.begin()+l;\n\
    \        int w = r-l, h = t-b;\n        if (hi_[r-1] <= b || lo_[l] >= t) {\n\
    \            std::fill(left,left+h,F(0));\n            std::fill(bottom,bottom+w,F(0));\n\
    \            return;\n        }\n        if (std::min(w,h) <= 80) {\n        \
    \    plain(l,r,b,t,a,z);\n            return;\n        }\n        if (a == z &&\
    \ lo_[r-1] <= b && hi_[l] >= t) {\n            Vec right(h,F(0)), top(w,F(0));\n\
    \            side(Vec(left,left+h),right,top);\n            side(Vec(bottom,bottom+w),top,right);\n\
    \            std::copy(right.begin(),right.end(),left);\n            std::copy(top.begin(),top.end(),bottom);\n\
    \            return;\n        }\n        int x = l+w/2, y = b+h/2;\n        auto\
    \ split = [&](int i,int j,auto pred) {\n            return int(std::partition(ids_.begin()+i,ids_.begin()+j,pred)-ids_.begin());\n\
    \        };\n        auto below = [&](int i){ return touch_[i].y < y; };\n   \
    \     int c = split(a,z,[&](int i){ return touch_[i].x < x; });\n        int u\
    \ = split(a,c,below), v = split(c,z,below);\n        visit(l,x,b,y,a,u);\n   \
    \     visit(x,r,b,y,c,v);\n        visit(l,x,y,t,u,c);\n        visit(x,r,y,t,v,z);\n\
    \    }\n\npublic:\n    Sweep(const std::vector<int>& lo,const std::vector<int>&\
    \ hi,\n          const std::vector<Touch<F>>& touch,Conv& conv)\n        : lo_(lo),\
    \ hi_(hi), touch_(touch), conv_(conv) {}\n\n    Result<F> run(Vec left,Vec bottom)\
    \ {\n        static_assert(!std::is_same_v<F,bool>, \"use an exact field type\"\
    );\n        if (left.empty() || bottom.empty() || lo_.size()!=bottom.size() ||\
    \ hi_.size()!=bottom.size())\n            throw std::invalid_argument(\"band shape\"\
    );\n        if (left.size()>INT_MAX/4 || bottom.size()>INT_MAX/4 || touch_.size()>INT_MAX/4)\n\
    \            throw std::length_error(\"band size\");\n        int w = int(bottom.size()),\
    \ h = int(left.size());\n        for (int i=0; i<w; ++i)\n            if (lo_[i]<0\
    \ || lo_[i]>hi_[i] || hi_[i]>h ||\n                (i && (lo_[i]<lo_[i-1] || hi_[i]<hi_[i-1])))\n\
    \                throw std::invalid_argument(\"band boundaries\");\n        for\
    \ (const auto& p : touch_)\n            if (p.x<0 || p.x>=w || p.y<0 || p.y>=h)\n\
    \                throw std::out_of_range(\"band touch\");\n        ids_.resize(touch_.size());\n\
    \        std::iota(ids_.begin(),ids_.end(),0);\n        std::sort(ids_.begin(),ids_.end(),[&](int\
    \ i,int j){ return precedes(i,j); });\n        for (int j=1; j<int(ids_.size());\
    \ ++j)\n            if (!precedes(ids_[j-1],ids_[j])) throw std::invalid_argument(\"\
    band duplicate\");\n\n        int n = w+h-2;\n        fact_.reserve(n+1);\n  \
    \      fact_.push_back(F(1));\n        for (int i=1; i<=n; ++i) fact_.push_back(fact_.back()*F(i));\n\
    \        if (fact_[n] == F(0)) throw std::domain_error(\"band factorial\");\n\
    \        inv_.assign(n+1,F(0));\n        inv_[n] = fact_[n].inv();\n        for\
    \ (int i=n; i>0; --i) inv_[i-1] = inv_[i]*F(i);\n        out_ = {std::move(left),std::move(bottom),Vec(ids_.size(),F(0))};\n\
    \        visit(0,w,0,h,0,int(ids_.size()));\n        return std::move(out_);\n\
    \    }\n};\n\n} // namespace detail\n\n// x grows right, y grows up. An active\
    \ cell sums the incoming values;\n// an optional point rule then replaces that\
    \ sum s by scale*s + bias.\ntemplate<class F,class Conv>\nResult<F> transfer(const\
    \ std::vector<int>& lower, const std::vector<int>& upper,\n                  \
    \ std::vector<F> left, std::vector<F> bottom,\n                   const std::vector<Touch<F>>&\
    \ touches, Conv convolution) {\n    return detail::Sweep<F,Conv>(lower,upper,touches,convolution)\n\
    \        .run(std::move(left),std::move(bottom));\n}\n\n// Count weakly increasing\
    \ sequences with lower[i] <= x[i] < upper[i].\ntemplate<class F,class Conv>\n\
    F count(int m, std::vector<int> lower, std::vector<int> upper, Conv convolution)\
    \ {\n    if (m<=0 || lower.size()!=upper.size()) throw std::invalid_argument(\"\
    band count\");\n    if (m>INT_MAX/4 || lower.size()>=INT_MAX/4) throw std::length_error(\"\
    band size\");\n    int n = int(lower.size());\n    if (!n) return F(1);\n    for\
    \ (int i=0; i<n; ++i)\n        if (lower[i]<0 || lower[i]>upper[i] || upper[i]>m)\n\
    \            throw std::invalid_argument(\"band bounds\");\n    for (int i=1;\
    \ i<n; ++i) lower[i] = std::max(lower[i],lower[i-1]);\n    for (int i=n-1; i>0;\
    \ --i) upper[i-1] = std::min(upper[i-1],upper[i]);\n    for (int i=0; i<n; ++i)\
    \ if (lower[i]>=upper[i]) return F(0);\n    // The chosen value x[i] is the height\
    \ where a path crosses from\n    // column i to i+1. The overlap of these columns\
    \ is [lo[i],hi[i]).\n    lower.insert(lower.begin(),0);\n    upper.push_back(m);\n\
    \    std::vector<F> left(m,F(0));\n    left[0] = F(1);\n    return transfer(lower,upper,std::move(left),std::vector<F>(n+1,F(0)),\n\
    \                    {},std::move(convolution)).right.back();\n}\n\n} // namespace\
    \ eez::fast::band\n#line 2 \"tests/band_transfer.cpp\"\n#include <cassert>\n#include\
    \ <random>\n#line 5 \"tests/band_transfer.cpp\"\nusing namespace eez::fast::band;\n\
    template<int M>\nstruct Field {\n    int v;\n    explicit Field(int a):v(a%M){}\n\
    \    Field operator+(Field b)const{return Field(v+b.v);}\n    Field operator*(Field\
    \ b)const{return Field(v*b.v);}\n    bool operator==(const Field&)const=default;\n\
    \    Field inv()const{\n        for(int i=1;i<M;++i)if((v*i)%M==1)return Field(i);\n\
    \        throw std::domain_error(\"cannot invert zero\");\n    }\n};\nusing F=Field<1009>;using\
    \ V=std::vector<F>;\nconst auto naive=[](const auto& a,const auto& b){\n    using\
    \ T=typename std::decay_t<decltype(a)>::value_type;\n    std::vector<T> c(a.size()+b.size()-1,T(0));\n\
    \    for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \    return c;\n};\nint main(){\n    std::mt19937 rng(30293);\n    for(int tc=0;tc<750;++tc){\n\
    \        int n=1+rng()%35,m=1+rng()%30;\n        if(tc%7==0){n=81+rng()%115;m=81+rng()%115;}\n\
    \        std::vector<int> lo(n),hi(n,m);\n        if(tc%4){\n            int a=0,b=0;\n\
    \            for(int i=0;i<n;++i){\n                a=std::min(m,a+int(rng()%4==0));\n\
    \                b=std::min(m,std::max(a,b+int(rng()%2)));\n                lo[i]=a;hi[i]=b;\n\
    \            }\n        }\n        V left(m,F(0)),bottom(n,F(0));\n        for(auto&\
    \ x:left)x=F(rng()%100);\n        for(auto& x:bottom)x=F(rng()%100);\n       \
    \ struct Location{int x,y;};\n        std::vector<Location> order;\n        for(int\
    \ x=0;x<n;++x)for(int y=0;y<m;++y)order.push_back({x,y});\n        std::shuffle(order.begin(),order.end(),rng);\n\
    \        std::vector<Touch<F>> p;\n        for(int j=0;j<std::min(n*m,int(rng()%16));++j){\n\
    \            auto [x,y]=order[j];p.push_back({x,y,F(rng()%9),F(rng()%30)});\n\
    \        }\n        if(tc%7==0&&tc%4==0)p.clear(); // exercise a large full rectangle's\
    \ convolution\n        auto z=transfer(lo,hi,left,bottom,p,naive);\n        std::vector<V>\
    \ dp(n,V(m,F(0)));\n        V obs(p.size(),F(0));\n        for(int y=0;y<m;++y)for(int\
    \ x=0;x<n;++x){\n            if(lo[x]<=y&&y<hi[x]){\n                dp[x][y]=(x?dp[x-1][y]:left[y])+(y?dp[x][y-1]:bottom[x]);\n\
    \                for(size_t j=0;j<p.size();++j)if(p[j].x==x&&p[j].y==y){\n   \
    \                 dp[x][y]=p[j].scale*dp[x][y]+p[j].bias;obs[j]=dp[x][y];\n  \
    \              }\n            }\n        }\n        assert(z.right==dp.back()&&z.values==obs);\n\
    \        for(int i=0;i<n;++i)assert(z.top[i]==dp[i].back());\n    }\n    for(int\
    \ tc=0;tc<500;++tc){\n        int n=rng()%10,m=1+rng()%11;\n        std::vector<int>\
    \ a(n),b(n);\n        for(int i=0;i<n;++i){a[i]=rng()%(m+1);b[i]=a[i]+rng()%(m+1-a[i]);}\n\
    \        V dp(m,F(1));\n        for(int i=0;i<n;++i){\n            V next(m,F(0));\n\
    \            for(int j=0;j<m;++j)if(a[i]<=j&&j<b[i]){\n                if(i==0)next[j]=F(1);else\
    \ for(int k=0;k<=j;++k)next[j]=next[j]+dp[k];\n            }\n            dp.swap(next);\n\
    \        }\n        F expected(n==0);if(n)for(auto x:dp)expected=expected+x;\n\
    \        assert(count<F>(m,a,b,naive)==expected);\n    }\n    int bad=0;\n   \
    \ try{(void)transfer({0},{1},V{F(0)},V{},std::vector<Touch<F>>{},naive);}\n  \
    \  catch(const std::invalid_argument&){++bad;}\n    try{(void)transfer({1,0},{1,1},V{F(0)},V(2,F(0)),std::vector<Touch<F>>{},naive);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    try{(void)transfer({0},{1},V{F(0)},V{F(0)},std::vector<Touch<F>>{{1,0,F(1),F(0)}},naive);}\n\
    \    catch(const std::out_of_range&){++bad;}\n    try{(void)transfer({0},{1},V{F(0)},V{F(0)},std::vector<Touch<F>>(2,{0,0,F(1),F(0)}),naive);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    try{\n        using T=Field<5>;\n\
    \        (void)transfer({0,0,0},{4,4,4},std::vector<T>(4,T(0)),std::vector<T>(3,T(0)),std::vector<Touch<T>>{},naive);\n\
    \    }catch(const std::domain_error&){++bad;}\n    try{\n        (void)transfer(std::vector<int>(81,0),std::vector<int>(81,81),V(81,F(1)),V(81,F(0)),\n\
    \                       std::vector<Touch<F>>{},[](const V&,const V&){return V{};});\n\
    \    }catch(const std::invalid_argument&){++bad;}\n    assert(bad==6);\n}\n"
  code: "#include \"../fast/dp/BandTransfer.hpp\"\n#include <cassert>\n#include <random>\n\
    #include <vector>\nusing namespace eez::fast::band;\ntemplate<int M>\nstruct Field\
    \ {\n    int v;\n    explicit Field(int a):v(a%M){}\n    Field operator+(Field\
    \ b)const{return Field(v+b.v);}\n    Field operator*(Field b)const{return Field(v*b.v);}\n\
    \    bool operator==(const Field&)const=default;\n    Field inv()const{\n    \
    \    for(int i=1;i<M;++i)if((v*i)%M==1)return Field(i);\n        throw std::domain_error(\"\
    cannot invert zero\");\n    }\n};\nusing F=Field<1009>;using V=std::vector<F>;\n\
    const auto naive=[](const auto& a,const auto& b){\n    using T=typename std::decay_t<decltype(a)>::value_type;\n\
    \    std::vector<T> c(a.size()+b.size()-1,T(0));\n    for(size_t i=0;i<a.size();++i)for(size_t\
    \ j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];\n    return c;\n};\nint main(){\n\
    \    std::mt19937 rng(30293);\n    for(int tc=0;tc<750;++tc){\n        int n=1+rng()%35,m=1+rng()%30;\n\
    \        if(tc%7==0){n=81+rng()%115;m=81+rng()%115;}\n        std::vector<int>\
    \ lo(n),hi(n,m);\n        if(tc%4){\n            int a=0,b=0;\n            for(int\
    \ i=0;i<n;++i){\n                a=std::min(m,a+int(rng()%4==0));\n          \
    \      b=std::min(m,std::max(a,b+int(rng()%2)));\n                lo[i]=a;hi[i]=b;\n\
    \            }\n        }\n        V left(m,F(0)),bottom(n,F(0));\n        for(auto&\
    \ x:left)x=F(rng()%100);\n        for(auto& x:bottom)x=F(rng()%100);\n       \
    \ struct Location{int x,y;};\n        std::vector<Location> order;\n        for(int\
    \ x=0;x<n;++x)for(int y=0;y<m;++y)order.push_back({x,y});\n        std::shuffle(order.begin(),order.end(),rng);\n\
    \        std::vector<Touch<F>> p;\n        for(int j=0;j<std::min(n*m,int(rng()%16));++j){\n\
    \            auto [x,y]=order[j];p.push_back({x,y,F(rng()%9),F(rng()%30)});\n\
    \        }\n        if(tc%7==0&&tc%4==0)p.clear(); // exercise a large full rectangle's\
    \ convolution\n        auto z=transfer(lo,hi,left,bottom,p,naive);\n        std::vector<V>\
    \ dp(n,V(m,F(0)));\n        V obs(p.size(),F(0));\n        for(int y=0;y<m;++y)for(int\
    \ x=0;x<n;++x){\n            if(lo[x]<=y&&y<hi[x]){\n                dp[x][y]=(x?dp[x-1][y]:left[y])+(y?dp[x][y-1]:bottom[x]);\n\
    \                for(size_t j=0;j<p.size();++j)if(p[j].x==x&&p[j].y==y){\n   \
    \                 dp[x][y]=p[j].scale*dp[x][y]+p[j].bias;obs[j]=dp[x][y];\n  \
    \              }\n            }\n        }\n        assert(z.right==dp.back()&&z.values==obs);\n\
    \        for(int i=0;i<n;++i)assert(z.top[i]==dp[i].back());\n    }\n    for(int\
    \ tc=0;tc<500;++tc){\n        int n=rng()%10,m=1+rng()%11;\n        std::vector<int>\
    \ a(n),b(n);\n        for(int i=0;i<n;++i){a[i]=rng()%(m+1);b[i]=a[i]+rng()%(m+1-a[i]);}\n\
    \        V dp(m,F(1));\n        for(int i=0;i<n;++i){\n            V next(m,F(0));\n\
    \            for(int j=0;j<m;++j)if(a[i]<=j&&j<b[i]){\n                if(i==0)next[j]=F(1);else\
    \ for(int k=0;k<=j;++k)next[j]=next[j]+dp[k];\n            }\n            dp.swap(next);\n\
    \        }\n        F expected(n==0);if(n)for(auto x:dp)expected=expected+x;\n\
    \        assert(count<F>(m,a,b,naive)==expected);\n    }\n    int bad=0;\n   \
    \ try{(void)transfer({0},{1},V{F(0)},V{},std::vector<Touch<F>>{},naive);}\n  \
    \  catch(const std::invalid_argument&){++bad;}\n    try{(void)transfer({1,0},{1,1},V{F(0)},V(2,F(0)),std::vector<Touch<F>>{},naive);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    try{(void)transfer({0},{1},V{F(0)},V{F(0)},std::vector<Touch<F>>{{1,0,F(1),F(0)}},naive);}\n\
    \    catch(const std::out_of_range&){++bad;}\n    try{(void)transfer({0},{1},V{F(0)},V{F(0)},std::vector<Touch<F>>(2,{0,0,F(1),F(0)}),naive);}\n\
    \    catch(const std::invalid_argument&){++bad;}\n    try{\n        using T=Field<5>;\n\
    \        (void)transfer({0,0,0},{4,4,4},std::vector<T>(4,T(0)),std::vector<T>(3,T(0)),std::vector<Touch<T>>{},naive);\n\
    \    }catch(const std::domain_error&){++bad;}\n    try{\n        (void)transfer(std::vector<int>(81,0),std::vector<int>(81,81),V(81,F(1)),V(81,F(0)),\n\
    \                       std::vector<Touch<F>>{},[](const V&,const V&){return V{};});\n\
    \    }catch(const std::invalid_argument&){++bad;}\n    assert(bad==6);\n}\n"
  dependsOn:
  - fast/dp/BandTransfer.hpp
  isVerificationFile: false
  path: tests/band_transfer.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/band_transfer.cpp
layout: document
redirect_from:
- /library/tests/band_transfer.cpp
- /library/tests/band_transfer.cpp.html
title: tests/band_transfer.cpp
---
