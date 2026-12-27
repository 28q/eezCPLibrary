---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/rectangle_top_k_index.cpp
    title: benchmarks/rectangle_top_k_index.cpp
  - icon: ':warning:'
    path: tests/rectangle_top_k_index.cpp
    title: tests/rectangle_top_k_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/RectangleTopKIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RectangleTopKIndex.hpp
  bundledCode: "#line 2 \"fast/data-structure/RectangleTopKIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/RectangleTopKIndex.hpp.html\n\
    #line 2 \"daily/data-structure/RangeExtremumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html\n\
    // Owning O(1) static arg-extremum with stable ties.\n\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nenum class\
    \ ExtremumTie { earliest, latest };\n\ntemplate<class T, class Compare = std::less<T>,\
    \ ExtremumTie Tie = ExtremumTie::earliest>\nclass RangeExtremumIndex {\n    static_assert(!std::is_same_v<T,\
    \ bool>, \"use a byte type instead of vector<bool>\");\n    static constexpr int\
    \ block = 64;\n    std::vector<T> values_;\n    [[no_unique_address]] Compare\
    \ compare_;\n    std::vector<std::uint64_t> masks_;\n    std::vector<std::vector<int>>\
    \ top_;\n\n    // If equivalent, wins from the first/second range give the requested\
    \ stable tie,\n    // even when two sparse intervals overlap: the common part\
    \ selects identically.\n    int pick(int a, int b) const {\n        if constexpr\
    \ (Tie == ExtremumTie::earliest)\n            return compare_(values_[b],values_[a])\
    \ ? b : a;\n        else\n            return compare_(values_[a],values_[b]) ?\
    \ a : b;\n    }\n    int partial(int l, int r) const {\n        const auto mask\
    \ = masks_[r] & (~std::uint64_t(0) << (l % block));\n        return r-r%block+std::countr_zero(mask);\n\
    \    }\n\npublic:\n    explicit RangeExtremumIndex(std::vector<T> values = {},\
    \ Compare compare = Compare{})\n        : values_(std::move(values)), compare_(std::move(compare))\
    \ {\n        if (values_.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"range extremum index too large\");\n  \
    \      const int n = size();\n        masks_.resize(n);\n        if (n == 0) return;\n\
    \        std::vector<int> bottom;\n        bottom.reserve((n-1)/block+1);\n  \
    \      for (int l = 0; l < n;) {\n            const int end = l + std::min(block,n-l);\n\
    \            std::uint64_t stack = 0;\n            for (int i=l;i<end;++i) {\n\
    \                while (stack) {\n                    const int j = std::bit_width(stack)-1;\n\
    \                    if (pick(l+j,i) == l+j) break;\n                    stack\
    \ ^= std::uint64_t(1) << j;\n                }\n                stack |= std::uint64_t(1)\
    \ << (i-l);\n                masks_[i] = stack;\n            }\n            bottom.push_back(partial(l,end-1));\n\
    \            l=end;\n        }\n        const int blocks = int(bottom.size());\n\
    \        top_.push_back(std::move(bottom));\n        for (int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev = top_.back();\n            std::vector<int>\
    \ row(blocks-2*h+1);\n            for (int i=0;i<int(row.size());++i) row[i]=pick(prev[i],prev[i+h]);\n\
    \            top_.push_back(std::move(row));\n        }\n    }\n\n    int size()\
    \ const { return int(values_.size()); }\n    std::span<const T> values() const\
    \ { return values_; }\n\n    [[nodiscard]] std::optional<int> arg_extremum(int\
    \ l, int r) const {\n        return search(l,r,[](int i){return i;},[&](int a,int\
    \ b){return pick(a,b);});\n    }\n\n    [[nodiscard]] const T* extremum(int l,\
    \ int r) const {\n        return search(l,r,[&](int i){return &values_[i];},[&](const\
    \ T* a,const T* b) {\n            if constexpr (Tie == ExtremumTie::earliest)\n\
    \                return compare_(*b,*a) ? b : a;\n            else\n         \
    \       return compare_(*a,*b) ? a : b;\n        }).value_or(nullptr);\n    }\n\
    \nprivate:\n    template<class Lift,class Choose>\n    auto search(int l,int r,Lift\
    \ lift,Choose choose) const -> std::optional<decltype(lift(0))> {\n        if\
    \ (l < 0 || l > r || r > size()) throw std::out_of_range(\"invalid extremum range\"\
    );\n        if (l == r) return std::nullopt;\n        --r;\n        const int\
    \ a=l/block, b=r/block;\n        if (a == b) return lift(partial(l,r));\n    \
    \    auto first=lift(partial(l,(a+1)*block-1)), last=lift(partial(b*block,r));\n\
    \        if (a+1 < b) {\n            const int k=std::bit_width(unsigned(b-a-1))-1;\n\
    \            const auto mid=choose(lift(top_[k][a+1]),lift(top_[k][b-(1<<k)]));\n\
    \            first=choose(first,mid);\n        }\n        return choose(first,last);\n\
    \    }\n};\n} // namespace eez::daily\n#line 5 \"fast/data-structure/RectangleTopKIndex.hpp\"\
    \n#include <array>\n#line 7 \"fast/data-structure/RectangleTopKIndex.hpp\"\n#include\
    \ <cstddef>\n#line 10 \"fast/data-structure/RectangleTopKIndex.hpp\"\n#include\
    \ <numeric>\n#line 16 \"fast/data-structure/RectangleTopKIndex.hpp\"\n\nnamespace\
    \ eez::fast {\n\nclass RectangleTopKIndex {\npublic:\n    using I=std::int64_t;\n\
    \    struct Point { I x,y,weight; bool operator==(const Point&) const=default;\
    \ };\n    struct Box { I xl,xr,yl,yr; };\n    struct Hit { int index; Point point;\
    \ bool operator==(const Hit&) const=default; };\n    enum class Preference { largest,smallest\
    \ };\n\nprivate:\n    using Rmq=eez::daily::RangeExtremumIndex<int>;\n    struct\
    \ Layer {\n        Rmq best;\n        std::vector<int> zeros;\n    };\n    struct\
    \ View {int xl,xr,yl,yr;};\n    struct Slice {int d,l,r;};\n    std::vector<Point>\
    \ p_;\n    std::vector<int> x_order_,y_order_,y_start_,rank_,by_rank_;\n    std::vector<I>\
    \ ys_;\n    std::vector<Layer> layer_;\n    std::uint32_t full_y_=1;\n    static\
    \ constexpr int direct_limit=32;\n\n    View view(Box q) const {\n        if(q.xl>q.xr||q.yl>q.yr)throw\
    \ std::invalid_argument(\"reversed rectangle top-k bounds\");\n        const auto\
    \ a=std::lower_bound(x_order_.begin(),x_order_.end(),q.xl,\n                 \
    \                     [&](int i,I x){return p_[i].x<x;});\n        const auto\
    \ b=std::upper_bound(x_order_.begin(),x_order_.end(),q.xr,\n                 \
    \                     [&](I x,int i){return x<p_[i].x;});\n        const auto\
    \ c=std::lower_bound(ys_.begin(),ys_.end(),q.yl);\n        const auto d=std::upper_bound(ys_.begin(),ys_.end(),q.yr);\n\
    \        return {static_cast<int>(a-x_order_.begin()),static_cast<int>(b-x_order_.begin()),\n\
    \                static_cast<int>(c-ys_.begin()),static_cast<int>(d-ys_.begin())};\n\
    \    }\n    bool empty(View z) const {return z.xl==z.xr||z.yl==z.yr;}\n    int\
    \ direct_size(View z) const {return std::min(z.xr-z.xl,y_start_[z.yr]-y_start_[z.yl]);}\n\
    \    template<class F>\n    void direct(View z,Box q,F&& f) const {\n        if(z.xr-z.xl<=y_start_[z.yr]-y_start_[z.yl]){\n\
    \            for(int j=z.xl;j<z.xr;++j){\n                const int i=x_order_[j];\n\
    \                if(q.yl<=p_[i].y&&p_[i].y<=q.yr)f(rank_[i]);\n            }\n\
    \        }else{\n            for(int j=y_start_[z.yl];j<y_start_[z.yr];++j){\n\
    \                const int i=y_order_[j];\n                if(q.xl<=p_[i].x&&p_[i].x<=q.xr)f(rank_[i]);\n\
    \            }\n        }\n    }\n    template<class F>\n    void cover(View q,Slice\
    \ s,std::uint32_t a,std::uint32_t b,F& f) const {\n        if(s.l==s.r||b<=std::uint32_t(q.yl)||std::uint32_t(q.yr)<=a)return;\n\
    \        if(std::uint32_t(q.yl)<=a&&(b<=std::uint32_t(q.yr)||q.yr==int(ys_.size()))){\n\
    \            f(s);\n            return;\n        }\n        const auto& z=layer_[s.d].zeros;\n\
    \        const int l=z[s.l],r=z[s.r],n=z.back();\n        const auto m=a+(b-a)/2;\n\
    \        cover(q,{s.d+1,l,r},a,m,f);\n        cover(q,{s.d+1,n+(s.l-l),n+(s.r-r)},m,b,f);\n\
    \    }\n    template<class F>\n    void cover(View q,F&& f) const {cover(q,{0,q.xl,q.xr},0,full_y_,f);}\n\
    \    Hit hit(int rank) const {\n        const int i=by_rank_[rank];\n        return\
    \ {i,p_[i]};\n    }\n\npublic:\n    explicit RectangleTopKIndex(std::span<const\
    \ Point> points,Preference order=Preference::largest) {\n        if(points.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"rectangle top-k size\");\n        if(order!=Preference::largest&&order!=Preference::smallest)\n\
    \            throw std::invalid_argument(\"invalid rectangle top-k order\");\n\
    \        p_.assign(points.begin(),points.end());\n        const int n=static_cast<int>(p_.size());\n\
    \        x_order_.resize(n);\n        std::iota(x_order_.begin(),x_order_.end(),0);\n\
    \        y_order_=x_order_;by_rank_=x_order_;rank_.resize(n);\n        std::sort(x_order_.begin(),x_order_.end(),[&](int\
    \ i,int j){\n            return std::pair{p_[i].x,i}<std::pair{p_[j].x,j};\n \
    \       });\n        std::sort(y_order_.begin(),y_order_.end(),[&](int i,int j){\n\
    \            return std::pair{p_[i].y,i}<std::pair{p_[j].y,j};\n        });\n\
    \        std::sort(by_rank_.begin(),by_rank_.end(),[&](int i,int j){\n       \
    \     if(p_[i].weight==p_[j].weight)return i<j;\n            return order==Preference::largest?p_[i].weight>p_[j].weight:p_[i].weight<p_[j].weight;\n\
    \        });\n        for(int i=0;i<n;++i)rank_[by_rank_[i]]=i;\n        std::vector<std::uint32_t>\
    \ y_rank(n);\n        for(int j=0;j<n;++j){\n            const int i=y_order_[j];\n\
    \            if(ys_.empty()||ys_.back()!=p_[i].y){ys_.push_back(p_[i].y);y_start_.push_back(j);}\n\
    \            y_rank[i]=static_cast<std::uint32_t>(ys_.size()-1);\n        }\n\
    \        y_start_.push_back(n);\n        if(!n)return;\n        full_y_=std::bit_ceil(static_cast<std::uint32_t>(ys_.size()));\n\
    \        const int bits=std::bit_width(full_y_)-1;\n        layer_.reserve(bits+1);\n\
    \        auto a=x_order_;\n        std::vector<int> next(n);\n        for(int\
    \ depth=0;depth<=bits;++depth){\n            std::vector<int> score(n);\n    \
    \        for(int i=0;i<n;++i)score[i]=rank_[a[i]];\n            layer_.push_back({Rmq(std::move(score)),{}});\n\
    \            if(depth==bits)break;\n            const auto mask=std::uint32_t(1)<<(bits-1-depth);\n\
    \            auto& z=layer_.back().zeros;\n            z.resize(std::size_t(n)+1);\n\
    \            for(int i=0;i<n;++i)z[i+1]=z[i]+((y_rank[a[i]]&mask)==0);\n     \
    \       int l=0,r=z.back();\n            for(int i:a){\n                if(y_rank[i]&mask)next[r++]=i;\n\
    \                else next[l++]=i;\n            }\n            a.swap(next);\n\
    \        }\n    }\n\n    std::size_t count(Box box) const {\n        const auto\
    \ q=view(box);\n        if(empty(q))return 0;\n        std::size_t out=0;\n  \
    \      if(direct_size(q)<=direct_limit)direct(q,box,[&](int){++out;});\n     \
    \   else cover(q,[&](Slice z){out+=z.r-z.l;});\n        return out;\n    }\n \
    \   std::optional<Hit> best(Box box) const {\n        const auto q=view(box);\n\
    \        if(empty(q))return std::nullopt;\n        int rank=std::numeric_limits<int>::max();\n\
    \        if(direct_size(q)<=direct_limit)direct(q,box,[&](int z){rank=std::min(rank,z);});\n\
    \        else cover(q,[&](Slice z){rank=std::min(rank,*layer_[z.d].best.extremum(z.l,z.r));});\n\
    \        return rank==std::numeric_limits<int>::max()?std::nullopt:std::optional{hit(rank)};\n\
    \    }\n    // Emit receives a Hit; returning false stops after that already-emitted\
    \ point.\n    template<class Emit>\n    std::size_t top_each(Box box,std::size_t\
    \ k,Emit&& emit) const {\n        const auto q=view(box);\n        if(!k||empty(q))return\
    \ 0;\n        std::size_t done=0;\n        if(direct_size(q)<=direct_limit){\n\
    \            std::array<int,direct_limit> ranks;\n            int used=0;\n  \
    \          direct(q,box,[&](int z){ranks[used++]=z;});\n            std::sort(ranks.begin(),ranks.begin()+used);\n\
    \            for(int i=0;i<used;++i){\n                ++done;\n             \
    \   if(!emit(hit(ranks[i]))||done==k)break;\n            }\n            return\
    \ done;\n        }\n        struct Item {Slice s;int mid,rank;};\n        const\
    \ auto worse=[](Item a,Item b){return a.rank>b.rank;};\n        const auto entry=[&](Slice\
    \ z){\n            const auto& rmq=layer_[z.d].best;\n            const int m=*rmq.arg_extremum(z.l,z.r);\n\
    \            return Item{z,m,rmq.values()[m]};\n        };\n        std::vector<Item>\
    \ heap;\n        heap.reserve(2*layer_.size());\n        cover(q,[&](Slice z){heap.push_back(entry(z));});\n\
    \        std::make_heap(heap.begin(),heap.end(),worse);\n        const auto push=[&](Slice\
    \ z){\n            if(z.l==z.r)return;\n            heap.push_back(entry(z));std::push_heap(heap.begin(),heap.end(),worse);\n\
    \        };\n        while(!heap.empty()){\n            std::pop_heap(heap.begin(),heap.end(),worse);\n\
    \            const auto z=heap.back();heap.pop_back();\n            ++done;\n\
    \            if(!emit(hit(z.rank))||done==k)break;\n            push({z.s.d,z.s.l,z.mid});\n\
    \            push({z.s.d,z.mid+1,z.s.r});\n        }\n        return done;\n \
    \   }\n    std::vector<Hit> top_k(Box box,std::size_t k) const {\n        std::vector<Hit>\
    \ out;\n        top_each(box,k,[&](Hit x){out.push_back(x);return true;});\n \
    \       return out;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RectangleTopKIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/RectangleTopKIndex.hpp.html\n\
    #include \"../../daily/data-structure/RangeExtremumIndex.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \nclass RectangleTopKIndex {\npublic:\n    using I=std::int64_t;\n    struct Point\
    \ { I x,y,weight; bool operator==(const Point&) const=default; };\n    struct\
    \ Box { I xl,xr,yl,yr; };\n    struct Hit { int index; Point point; bool operator==(const\
    \ Hit&) const=default; };\n    enum class Preference { largest,smallest };\n\n\
    private:\n    using Rmq=eez::daily::RangeExtremumIndex<int>;\n    struct Layer\
    \ {\n        Rmq best;\n        std::vector<int> zeros;\n    };\n    struct View\
    \ {int xl,xr,yl,yr;};\n    struct Slice {int d,l,r;};\n    std::vector<Point>\
    \ p_;\n    std::vector<int> x_order_,y_order_,y_start_,rank_,by_rank_;\n    std::vector<I>\
    \ ys_;\n    std::vector<Layer> layer_;\n    std::uint32_t full_y_=1;\n    static\
    \ constexpr int direct_limit=32;\n\n    View view(Box q) const {\n        if(q.xl>q.xr||q.yl>q.yr)throw\
    \ std::invalid_argument(\"reversed rectangle top-k bounds\");\n        const auto\
    \ a=std::lower_bound(x_order_.begin(),x_order_.end(),q.xl,\n                 \
    \                     [&](int i,I x){return p_[i].x<x;});\n        const auto\
    \ b=std::upper_bound(x_order_.begin(),x_order_.end(),q.xr,\n                 \
    \                     [&](I x,int i){return x<p_[i].x;});\n        const auto\
    \ c=std::lower_bound(ys_.begin(),ys_.end(),q.yl);\n        const auto d=std::upper_bound(ys_.begin(),ys_.end(),q.yr);\n\
    \        return {static_cast<int>(a-x_order_.begin()),static_cast<int>(b-x_order_.begin()),\n\
    \                static_cast<int>(c-ys_.begin()),static_cast<int>(d-ys_.begin())};\n\
    \    }\n    bool empty(View z) const {return z.xl==z.xr||z.yl==z.yr;}\n    int\
    \ direct_size(View z) const {return std::min(z.xr-z.xl,y_start_[z.yr]-y_start_[z.yl]);}\n\
    \    template<class F>\n    void direct(View z,Box q,F&& f) const {\n        if(z.xr-z.xl<=y_start_[z.yr]-y_start_[z.yl]){\n\
    \            for(int j=z.xl;j<z.xr;++j){\n                const int i=x_order_[j];\n\
    \                if(q.yl<=p_[i].y&&p_[i].y<=q.yr)f(rank_[i]);\n            }\n\
    \        }else{\n            for(int j=y_start_[z.yl];j<y_start_[z.yr];++j){\n\
    \                const int i=y_order_[j];\n                if(q.xl<=p_[i].x&&p_[i].x<=q.xr)f(rank_[i]);\n\
    \            }\n        }\n    }\n    template<class F>\n    void cover(View q,Slice\
    \ s,std::uint32_t a,std::uint32_t b,F& f) const {\n        if(s.l==s.r||b<=std::uint32_t(q.yl)||std::uint32_t(q.yr)<=a)return;\n\
    \        if(std::uint32_t(q.yl)<=a&&(b<=std::uint32_t(q.yr)||q.yr==int(ys_.size()))){\n\
    \            f(s);\n            return;\n        }\n        const auto& z=layer_[s.d].zeros;\n\
    \        const int l=z[s.l],r=z[s.r],n=z.back();\n        const auto m=a+(b-a)/2;\n\
    \        cover(q,{s.d+1,l,r},a,m,f);\n        cover(q,{s.d+1,n+(s.l-l),n+(s.r-r)},m,b,f);\n\
    \    }\n    template<class F>\n    void cover(View q,F&& f) const {cover(q,{0,q.xl,q.xr},0,full_y_,f);}\n\
    \    Hit hit(int rank) const {\n        const int i=by_rank_[rank];\n        return\
    \ {i,p_[i]};\n    }\n\npublic:\n    explicit RectangleTopKIndex(std::span<const\
    \ Point> points,Preference order=Preference::largest) {\n        if(points.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"rectangle top-k size\");\n        if(order!=Preference::largest&&order!=Preference::smallest)\n\
    \            throw std::invalid_argument(\"invalid rectangle top-k order\");\n\
    \        p_.assign(points.begin(),points.end());\n        const int n=static_cast<int>(p_.size());\n\
    \        x_order_.resize(n);\n        std::iota(x_order_.begin(),x_order_.end(),0);\n\
    \        y_order_=x_order_;by_rank_=x_order_;rank_.resize(n);\n        std::sort(x_order_.begin(),x_order_.end(),[&](int\
    \ i,int j){\n            return std::pair{p_[i].x,i}<std::pair{p_[j].x,j};\n \
    \       });\n        std::sort(y_order_.begin(),y_order_.end(),[&](int i,int j){\n\
    \            return std::pair{p_[i].y,i}<std::pair{p_[j].y,j};\n        });\n\
    \        std::sort(by_rank_.begin(),by_rank_.end(),[&](int i,int j){\n       \
    \     if(p_[i].weight==p_[j].weight)return i<j;\n            return order==Preference::largest?p_[i].weight>p_[j].weight:p_[i].weight<p_[j].weight;\n\
    \        });\n        for(int i=0;i<n;++i)rank_[by_rank_[i]]=i;\n        std::vector<std::uint32_t>\
    \ y_rank(n);\n        for(int j=0;j<n;++j){\n            const int i=y_order_[j];\n\
    \            if(ys_.empty()||ys_.back()!=p_[i].y){ys_.push_back(p_[i].y);y_start_.push_back(j);}\n\
    \            y_rank[i]=static_cast<std::uint32_t>(ys_.size()-1);\n        }\n\
    \        y_start_.push_back(n);\n        if(!n)return;\n        full_y_=std::bit_ceil(static_cast<std::uint32_t>(ys_.size()));\n\
    \        const int bits=std::bit_width(full_y_)-1;\n        layer_.reserve(bits+1);\n\
    \        auto a=x_order_;\n        std::vector<int> next(n);\n        for(int\
    \ depth=0;depth<=bits;++depth){\n            std::vector<int> score(n);\n    \
    \        for(int i=0;i<n;++i)score[i]=rank_[a[i]];\n            layer_.push_back({Rmq(std::move(score)),{}});\n\
    \            if(depth==bits)break;\n            const auto mask=std::uint32_t(1)<<(bits-1-depth);\n\
    \            auto& z=layer_.back().zeros;\n            z.resize(std::size_t(n)+1);\n\
    \            for(int i=0;i<n;++i)z[i+1]=z[i]+((y_rank[a[i]]&mask)==0);\n     \
    \       int l=0,r=z.back();\n            for(int i:a){\n                if(y_rank[i]&mask)next[r++]=i;\n\
    \                else next[l++]=i;\n            }\n            a.swap(next);\n\
    \        }\n    }\n\n    std::size_t count(Box box) const {\n        const auto\
    \ q=view(box);\n        if(empty(q))return 0;\n        std::size_t out=0;\n  \
    \      if(direct_size(q)<=direct_limit)direct(q,box,[&](int){++out;});\n     \
    \   else cover(q,[&](Slice z){out+=z.r-z.l;});\n        return out;\n    }\n \
    \   std::optional<Hit> best(Box box) const {\n        const auto q=view(box);\n\
    \        if(empty(q))return std::nullopt;\n        int rank=std::numeric_limits<int>::max();\n\
    \        if(direct_size(q)<=direct_limit)direct(q,box,[&](int z){rank=std::min(rank,z);});\n\
    \        else cover(q,[&](Slice z){rank=std::min(rank,*layer_[z.d].best.extremum(z.l,z.r));});\n\
    \        return rank==std::numeric_limits<int>::max()?std::nullopt:std::optional{hit(rank)};\n\
    \    }\n    // Emit receives a Hit; returning false stops after that already-emitted\
    \ point.\n    template<class Emit>\n    std::size_t top_each(Box box,std::size_t\
    \ k,Emit&& emit) const {\n        const auto q=view(box);\n        if(!k||empty(q))return\
    \ 0;\n        std::size_t done=0;\n        if(direct_size(q)<=direct_limit){\n\
    \            std::array<int,direct_limit> ranks;\n            int used=0;\n  \
    \          direct(q,box,[&](int z){ranks[used++]=z;});\n            std::sort(ranks.begin(),ranks.begin()+used);\n\
    \            for(int i=0;i<used;++i){\n                ++done;\n             \
    \   if(!emit(hit(ranks[i]))||done==k)break;\n            }\n            return\
    \ done;\n        }\n        struct Item {Slice s;int mid,rank;};\n        const\
    \ auto worse=[](Item a,Item b){return a.rank>b.rank;};\n        const auto entry=[&](Slice\
    \ z){\n            const auto& rmq=layer_[z.d].best;\n            const int m=*rmq.arg_extremum(z.l,z.r);\n\
    \            return Item{z,m,rmq.values()[m]};\n        };\n        std::vector<Item>\
    \ heap;\n        heap.reserve(2*layer_.size());\n        cover(q,[&](Slice z){heap.push_back(entry(z));});\n\
    \        std::make_heap(heap.begin(),heap.end(),worse);\n        const auto push=[&](Slice\
    \ z){\n            if(z.l==z.r)return;\n            heap.push_back(entry(z));std::push_heap(heap.begin(),heap.end(),worse);\n\
    \        };\n        while(!heap.empty()){\n            std::pop_heap(heap.begin(),heap.end(),worse);\n\
    \            const auto z=heap.back();heap.pop_back();\n            ++done;\n\
    \            if(!emit(hit(z.rank))||done==k)break;\n            push({z.s.d,z.s.l,z.mid});\n\
    \            push({z.s.d,z.mid+1,z.s.r});\n        }\n        return done;\n \
    \   }\n    std::vector<Hit> top_k(Box box,std::size_t k) const {\n        std::vector<Hit>\
    \ out;\n        top_each(box,k,[&](Hit x){out.push_back(x);return true;});\n \
    \       return out;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: fast/data-structure/RectangleTopKIndex.hpp
  requiredBy:
  - tests/rectangle_top_k_index.cpp
  - benchmarks/rectangle_top_k_index.cpp
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/RectangleTopKIndex.hpp
layout: document
title: "\u9577\u65B9\u5F62\u5185\u306E\u4E0A\u4F4D K \u70B9\u3092\u91CD\u307F\u9806\
  \u306B\u5217\u6319"
---

## 問題

座標と重みを持つ点の列に対し、軸平行の長方形に入る点の上位 $K$ 個を重み順に求める。重みの大きい順と小さい順を選択でき、同じ重みなら元の点番号が小さいものを先に返す。

点はあらかじめ固定し、長方形は問い合わせごとにオンラインで指定する。長方形の境界上にある点も数える。同じ座標・重みの点も、番号が異なれば別の点。

## API

`eez::fast::RectangleTopKIndex` を使う。座標と重みは符号付き64ビットで、負の重みや64ビットの端の値も使える。

| 項目 | 意味 |
| --- | --- |
| `RectangleTopKIndex(points[,preference])` | `Point{x,y,weight}` の列を前処理する。既定は `Preference::largest`。 |
| `Preference::smallest` | 小さい重みから列挙する。どちらでも同点は点番号の昇順。 |
| `Box{xl,xr,yl,yr}` | 閉長方形。幅や高さが0でもよい。端の大小関係が逆なら `std::invalid_argument`。 |
| `count(box)` | 長方形内の点数。 |
| `best(box)` | 上位1点。存在しなければ `std::nullopt`。 |
| `top_k(box,k)` | 最大 $K$ 点を順位順に返す。該当点が $K$ より少なければ、ある点だけ返す。 |
| `top_each(box,k,callback)` | 上位から順に `Hit` を渡す。コールバックが `false` を返した点で停止し、その点も数えた呼び出し回数を返す。 |
| `Hit{index,point}` | 元の点番号（0始まり）とその点。 |

空入力・点が入らない長方形・$K=0$ の列挙は空。同じ座標にある点をまとめないので、同じ重みの点でも順番は一意。

[OfflineRectangleOrderStatistics](https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineRectangleOrderStatistics.hpp.html) は、長方形を先にすべて与えて、重複度込みの第 $K$ 値と和を得る用途向け。本実装は点の **IDと座標を持つ列挙** が必要な場合に使う。重複度をまとめた $K$ 番目や部分和のAPIではない。

## 計算量と仕組み

点数 $N$、異なる $y$ 座標数 $U$、$H=1+\lceil\log_2\max(U,1)\rceil$ とする。以下は $N\ge2$ のときで、点が高々1個なら構築・各問い合わせは定数時間。

- [RangeExtremumIndex](https://28q.github.io/eezCPLibrary/daily/data-structure/RangeExtremumIndex.hpp.html) 1段の時間・領域上界を $S(N)=N+(N/64)\log(1+N/64)$ と置く。前処理 $O(N\log N+HS(N))$、領域 $O(HS(N))$。64要素ごとの疎表の費用を含む。
- `count` と `best` は $O(\log N)$。実際に $$K'$$ 点を列挙すると、時間 $$O(\log N+K'\log(K'+H))$$、作業領域 $$O(H+K')$$。

点を $x$ 順に並べ、 $y$ の波レット行列の各段に、元の点の優先順位に対する静的な区間最小値索引を持つ。問い合わせを互いに重ならない $O(H)$ 個の区間に分ける。各区間の最上位点をヒープに入れ、1点取り出すたびに残りをその点の前後に分ける。各区間の最上位点の中で一番よい点が、まだ出していない全点の中でも一番よい点になる。どちらかの軸で候補が32点以下なら、その軸から直接調べる。

## 使用例

~~~cpp
#include "fast/data-structure/RectangleTopKIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::RectangleTopKIndex;
    const std::vector<Index::Point> points{ {0,0,7}, {1,1,-2}, {1,1,7}, {3,0,9} };
    const Index index(points);
    const auto hits = index.top_k({0,1,0,1}, 2);
    assert(hits.size() == 2 && hits[0].index == 0 && hits[1].index == 2);
    assert(index.count({0,1,0,1}) == 3);
}
~~~

## 計測

狭い方の座標帯を走査する方式と、必要な各順位を OfflineRectangleOrderStatistics へ一括で渡す方式と比較した。後者は点番号まで一致するように、点番号を含む順位をスコアに使った。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。すべての返した点が一致した。

| 入力 | 点数 | 問い合わせ数 | $K$ | 狭い方の座標帯を走査 | この索引 | オフラインで全順位 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 広い長方形、1位のみ | 65,000 | 7,800 | 1 | 2,868.77 | 155.18 | 100.21 |
| 広い長方形、上位8点 | 48,000 | 4,200 | 8 | 1,622.27 | 94.65 | 158.07 |
| 狭い長方形 | 65,000 | 18,000 | 5 | 32.97 | 79.58 | 49.47 |
| 問い合わせが少数 | 36,000 | 6 | 3 | 10.14 | 32.68 | 15.47 |
| 上位256点の列挙 | 15,000 | 800 | 256 | 114.13 | 42.15 | 未計測 |

最上位だけをまとめて知る場合は既存のオフライン版が、長方形が細い場合や問い合わせが少数の場合は座標帯の走査が速いことがある。計測用コードは `benchmarks/rectangle_top_k_index.cpp`。

## 参考

- [Navarro・Nekrich・Russo, Space-Efficient Data-Analysis Queries on Grids](https://arxiv.org/abs/1106.4649)
