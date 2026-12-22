---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RangeExtremumIndex.hpp
    title: "\u9759\u7684\u306A\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\u5927\u4F4D\
      \u7F6E"
  - icon: ':warning:'
    path: fast/data-structure/RectangleTopKIndex.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u4E0A\u4F4D K \u70B9\u3092\u91CD\u307F\u9806\
      \u306B\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \       return out;\n    }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/rectangle_top_k_index.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/rectangle_top_k_index.cpp\"\n#include <iostream>\n\
    #line 9 \"tests/rectangle_top_k_index.cpp\"\n#include <random>\n#line 11 \"tests/rectangle_top_k_index.cpp\"\
    \nusing S=eez::fast::RectangleTopKIndex;\nusing P=S::Point;\nusing B=S::Box;\n\
    using I=S::I;\nusing Hit=S::Hit;\n\nstatic std::size_t checked=0,outputs=0;\n\
    static void check(const std::vector<P>& p,const S& index,B q,std::size_t k,std::size_t\
    \ stop,bool asc){\n    std::vector<Hit> expect;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const auto x=p[i];\n        if(q.xl<=x.x&&x.x<=q.xr&&q.yl<=x.y&&x.y<=q.yr)expect.push_back({int(i),x});\n\
    \    }\n    std::sort(expect.begin(),expect.end(),[&](const auto& a,const auto&\
    \ b){\n        if(a.point.weight==b.point.weight)return a.index<b.index;\n   \
    \     return asc?a.point.weight<b.point.weight:a.point.weight>b.point.weight;\n\
    \    });\n    assert(index.count(q)==expect.size());\n    assert(index.best(q)==(expect.empty()?std::nullopt:std::optional{expect.front()}));\n\
    \    if(expect.size()>k)expect.resize(k);\n    assert(index.top_k(q,k)==expect);\n\
    \    outputs+=expect.size();\n    std::vector<Hit> early;\n    const auto emitted=index.top_each(q,k,[&](Hit\
    \ z){\n        early.push_back(z);\n        return early.size()<stop;\n    });\n\
    \    if(expect.size()>stop)expect.resize(stop);\n    assert(early==expect&&emitted==expect.size());\n\
    \    ++checked;\n}\n\nint main(){\n    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();\n\
    \    for(auto pref:{S::Preference::largest,S::Preference::smallest}){\n      \
    \  const bool asc=pref==S::Preference::smallest;\n        check({},S({},pref),{L,R,L,R},0,1,asc);\n\
    \        std::vector<P> p{{L,L,R},{R,R,L},{L,L,R},{L,R,L},{R,L,R},{0,0,0},{0,0,0}};\n\
    \        const S initial(p,pref);\n        for(I a:{L,I(0),R})for(I b:{L,I(0),R})\n\
    \            for(I c:{L,I(0),R})for(I d:{L,I(0),R})if(a<=b&&c<=d)\n          \
    \      check(p,initial,{a,b,c,d},R,1,asc);\n    }\n\n    std::mt19937_64 gen(394548298);\n\
    \    for(int z=0;z<1700;z++){\n        const int n=int(gen()%215);\n        std::vector<P>\
    \ p;\n        for(int i=0;i<n;i++){\n            const I x=z%17==0?gen()%2?L:R:I(gen()%801)-400;\n\
    \            const I y=z%13==0?gen()%2?L:R:z%7==0?0:z%5==0?I(gen()%3)-1:I(gen()%801)-400;\n\
    \            const I w=z%3==0?I(gen()%5)-2:z%9==4?gen()%2?L:R:I(gen()%2000001)-1000000;\n\
    \            p.push_back({x,y,w});\n        }\n        for(auto pref:{S::Preference::largest,S::Preference::smallest}){\n\
    \            const bool asc=pref==S::Preference::smallest;\n            const\
    \ S index(p,pref);\n            for(int j=0;j<35;j++){\n                I a=I(gen()%901)-450,b=I(gen()%901)-450,c=I(gen()%901)-450,d=I(gen()%901)-450;\n\
    \                if(a>b)std::swap(a,b);\n                if(c>d)std::swap(c,d);\n\
    \                if(j%7==0){a=L;d=R;}\n                if(j%11==0){b=R;c=L;}\n\
    \                if(j%13==0)c=d;\n                const auto k=j%9==0?std::size_t(R):j%5==0?0:gen()%51;\n\
    \                check(p,index,{a,b,c,d},k,1+gen()%9,asc);\n            }\n  \
    \      }\n    }\n    {\n        constexpr int n=60000;\n        std::vector<P>\
    \ p;\n        p.reserve(n);\n        for(int i=0;i<n;++i)p.push_back({i%1777,i%1999,-(i%147)});\n\
    \        const S index(p);\n        check(p,index,{0,1776,0,1998},40000,1,false);\n\
    \        check(p,index,{L,R,511,1998},R,20,false);\n        check(p,index,{168,1234,155,925},1000,13,false);\n\
    \        bool bad=false;\n        try {index.count({1,0,L,R});} catch(const std::invalid_argument&){bad=true;}\n\
    \        assert(bad);\n        std::size_t calls=0;\n        assert(index.top_each({L,R,L,R},0,[&](auto){++calls;return\
    \ true;})==0&&calls==0);\n    }\n    std::cout<<checked<<\" independent boxes\
    \ and \"<<outputs<<\" ordered payload/ID checks\\n\";\n}\n"
  code: "#include \"../fast/data-structure/RectangleTopKIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\
    using S=eez::fast::RectangleTopKIndex;\nusing P=S::Point;\nusing B=S::Box;\nusing\
    \ I=S::I;\nusing Hit=S::Hit;\n\nstatic std::size_t checked=0,outputs=0;\nstatic\
    \ void check(const std::vector<P>& p,const S& index,B q,std::size_t k,std::size_t\
    \ stop,bool asc){\n    std::vector<Hit> expect;\n    for(std::size_t i=0;i<p.size();++i){\n\
    \        const auto x=p[i];\n        if(q.xl<=x.x&&x.x<=q.xr&&q.yl<=x.y&&x.y<=q.yr)expect.push_back({int(i),x});\n\
    \    }\n    std::sort(expect.begin(),expect.end(),[&](const auto& a,const auto&\
    \ b){\n        if(a.point.weight==b.point.weight)return a.index<b.index;\n   \
    \     return asc?a.point.weight<b.point.weight:a.point.weight>b.point.weight;\n\
    \    });\n    assert(index.count(q)==expect.size());\n    assert(index.best(q)==(expect.empty()?std::nullopt:std::optional{expect.front()}));\n\
    \    if(expect.size()>k)expect.resize(k);\n    assert(index.top_k(q,k)==expect);\n\
    \    outputs+=expect.size();\n    std::vector<Hit> early;\n    const auto emitted=index.top_each(q,k,[&](Hit\
    \ z){\n        early.push_back(z);\n        return early.size()<stop;\n    });\n\
    \    if(expect.size()>stop)expect.resize(stop);\n    assert(early==expect&&emitted==expect.size());\n\
    \    ++checked;\n}\n\nint main(){\n    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();\n\
    \    for(auto pref:{S::Preference::largest,S::Preference::smallest}){\n      \
    \  const bool asc=pref==S::Preference::smallest;\n        check({},S({},pref),{L,R,L,R},0,1,asc);\n\
    \        std::vector<P> p{{L,L,R},{R,R,L},{L,L,R},{L,R,L},{R,L,R},{0,0,0},{0,0,0}};\n\
    \        const S initial(p,pref);\n        for(I a:{L,I(0),R})for(I b:{L,I(0),R})\n\
    \            for(I c:{L,I(0),R})for(I d:{L,I(0),R})if(a<=b&&c<=d)\n          \
    \      check(p,initial,{a,b,c,d},R,1,asc);\n    }\n\n    std::mt19937_64 gen(394548298);\n\
    \    for(int z=0;z<1700;z++){\n        const int n=int(gen()%215);\n        std::vector<P>\
    \ p;\n        for(int i=0;i<n;i++){\n            const I x=z%17==0?gen()%2?L:R:I(gen()%801)-400;\n\
    \            const I y=z%13==0?gen()%2?L:R:z%7==0?0:z%5==0?I(gen()%3)-1:I(gen()%801)-400;\n\
    \            const I w=z%3==0?I(gen()%5)-2:z%9==4?gen()%2?L:R:I(gen()%2000001)-1000000;\n\
    \            p.push_back({x,y,w});\n        }\n        for(auto pref:{S::Preference::largest,S::Preference::smallest}){\n\
    \            const bool asc=pref==S::Preference::smallest;\n            const\
    \ S index(p,pref);\n            for(int j=0;j<35;j++){\n                I a=I(gen()%901)-450,b=I(gen()%901)-450,c=I(gen()%901)-450,d=I(gen()%901)-450;\n\
    \                if(a>b)std::swap(a,b);\n                if(c>d)std::swap(c,d);\n\
    \                if(j%7==0){a=L;d=R;}\n                if(j%11==0){b=R;c=L;}\n\
    \                if(j%13==0)c=d;\n                const auto k=j%9==0?std::size_t(R):j%5==0?0:gen()%51;\n\
    \                check(p,index,{a,b,c,d},k,1+gen()%9,asc);\n            }\n  \
    \      }\n    }\n    {\n        constexpr int n=60000;\n        std::vector<P>\
    \ p;\n        p.reserve(n);\n        for(int i=0;i<n;++i)p.push_back({i%1777,i%1999,-(i%147)});\n\
    \        const S index(p);\n        check(p,index,{0,1776,0,1998},40000,1,false);\n\
    \        check(p,index,{L,R,511,1998},R,20,false);\n        check(p,index,{168,1234,155,925},1000,13,false);\n\
    \        bool bad=false;\n        try {index.count({1,0,L,R});} catch(const std::invalid_argument&){bad=true;}\n\
    \        assert(bad);\n        std::size_t calls=0;\n        assert(index.top_each({L,R,L,R},0,[&](auto){++calls;return\
    \ true;})==0&&calls==0);\n    }\n    std::cout<<checked<<\" independent boxes\
    \ and \"<<outputs<<\" ordered payload/ID checks\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/RectangleTopKIndex.hpp
  - daily/data-structure/RangeExtremumIndex.hpp
  isVerificationFile: false
  path: tests/rectangle_top_k_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/rectangle_top_k_index.cpp
layout: document
redirect_from:
- /library/tests/rectangle_top_k_index.cpp
- /library/tests/rectangle_top_k_index.cpp.html
title: tests/rectangle_top_k_index.cpp
---
