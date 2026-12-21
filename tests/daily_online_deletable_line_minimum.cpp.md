---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OnlineDeletableLineMinimum.hpp
    title: "\u524A\u9664\u3068\u7F6E\u63DB\u304C\u3067\u304D\u308B\u30AA\u30F3\u30E9\
      \u30A4\u30F3\u76F4\u7DDA\u6700\u5C0F\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OnlineDeletableLineMinimum.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineDeletableLineMinimum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Square-root\
    \ blocks of lines by reusable ID, with online x queries.\n// Comparisons are exact\
    \ for int64_t coefficients and abscissas.\nclass OnlineDeletableLineMinimum {\n\
    public:\n    using I=std::size_t;\n    using Int=std::int64_t;\n    struct Line\
    \ { Int slope,intercept; bool operator==(const Line&) const=default; };\n    struct\
    \ Hit { I id; Line line; std::optional<Int> value; };\nprivate:\n    using U=std::uint64_t;\n\
    \    static constexpr Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();\n\
    \    static constexpr U sign=U{1}<<63;\n    static constexpr I none=std::numeric_limits<I>::max();\n\
    \    struct Break { Int start; I id; };\n    struct Block { std::vector<I> sorted;\
    \ std::vector<Break> hull; };\n    I width_,size_=0;\n    std::vector<std::optional<Line>>\
    \ lines_;\n    std::vector<Block> blocks_;\n\n    static I width(I n,I b) {\n\
    \        return b?b:std::max<I>(1,static_cast<I>(std::sqrt(static_cast<long double>(n))));\n\
    \    }\n    bool less(I i,I j) const {\n        const auto a=*lines_[i],b=*lines_[j];\n\
    \        if(a.slope!=b.slope) return a.slope>b.slope;\n        if(a.intercept!=b.intercept)\
    \ return a.intercept<b.intercept;\n        return i<j;\n    }\n    // First signed\
    \ x at which the lower-slope line j wins over i.\n    std::optional<Int> first_win(I\
    \ i,I j) const {\n        const auto a=*lines_[i],b=*lines_[j];\n        const\
    \ U denominator=U(a.slope)-U(b.slope);\n        const bool strict=i<j; // i wins\
    \ equality, so j needs x > ratio\n        if (b.intercept>=a.intercept) {\n  \
    \          const U m=U(b.intercept)-U(a.intercept),q=m/denominator;\n        \
    \    const U extra=strict || m%denominator!=0;\n            if(q>U(hi)-extra)\
    \ return std::nullopt;\n            return static_cast<Int>(q+extra);\n      \
    \  }\n        const U m=U(a.intercept)-U(b.intercept);\n        U q=m/denominator;\n\
    \        if(strict && m%denominator==0) --q;\n        return q>=sign?lo:-static_cast<Int>(q);\n\
    \    }\n    I better(I i,I j,Int x) const {\n        if(i==none) return j;\n \
    \       if(j==none) return i;\n        const auto a=*lines_[i],b=*lines_[j];\n\
    \        if(a.slope==b.slope) return less(i,j)?i:j;\n        if(a.slope<b.slope)\
    \ std::swap(i,j);\n        const auto start=first_win(i,j);\n        return start\
    \ && *start<=x?j:i;\n    }\n    static U magnitude(Int x) { return x<0?0-U(x):U(x);\
    \ }\n    static std::optional<Int> compute(Line a,Int x) {\n        const U s=magnitude(a.slope),z=magnitude(x),b=magnitude(a.intercept);\n\
    \        if(s && z>std::numeric_limits<U>::max()/s) return std::nullopt;\n   \
    \     const U p=s*z;\n        bool negative=(a.slope<0)!=(x<0);\n        U m;\n\
    \        if(negative==(a.intercept<0)) {\n            const U lim=negative?sign:U(hi);\n\
    \            if(p>lim || b>lim-p) return std::nullopt;\n            m=p+b;\n \
    \       } else if(p>=b) m=p-b;\n        else { m=b-p; negative=!negative; }\n\
    \        if(!negative) return m>U(hi)?std::nullopt:std::optional<Int>(static_cast<Int>(m));\n\
    \        if(m>sign) return std::nullopt;\n        return m==sign?lo:-static_cast<Int>(m);\n\
    \    }\n    void rebuild(Block& block) const {\n        auto& hull=block.hull;\n\
    \        hull.clear();\n        I previous=none;\n        for(auto i:block.sorted)\
    \ {\n            if(previous!=none && lines_[previous]->slope==lines_[i]->slope)\
    \ continue;\n            previous=i;\n            std::optional<Int> start=lo;\n\
    \            while(!hull.empty()) {\n                start=first_win(hull.back().id,i);\n\
    \                if(!start || hull.back().start<*start) break;\n             \
    \   hull.pop_back();\n                if(hull.empty()) start=lo;\n           \
    \ }\n            if(start) hull.push_back({*start,i});\n        }\n    }\n   \
    \ void replace(I i,std::optional<Line> line) {\n        auto& old=lines_.at(i);\n\
    \        if(old==line) return;\n        auto& block=blocks_[i/width_];\n     \
    \   auto cmp=[&](I a,I b){return less(a,b);};\n        if(old) {\n           \
    \ block.sorted.erase(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp));\n\
    \            --size_;\n        }\n        old=line;\n        if(old) {\n     \
    \       block.sorted.insert(std::lower_bound(block.sorted.begin(),block.sorted.end(),i,cmp),i);\n\
    \            ++size_;\n        }\n        rebuild(block);\n    }\npublic:\n  \
    \  explicit OnlineDeletableLineMinimum(I ids,I block=0)\n        :width_(width(ids,block)),lines_(ids),blocks_(ids/width_+(ids%width_!=0))\
    \ {\n        for(I k=0;k<blocks_.size();++k) {\n            const auto n=std::min(width_,ids-k*width_);\n\
    \            blocks_[k].sorted.reserve(n);\n            blocks_[k].hull.reserve(n);\n\
    \        }\n    }\n    explicit OnlineDeletableLineMinimum(std::span<const std::optional<Line>>\
    \ initial,I block=0)\n        :OnlineDeletableLineMinimum(initial.size(),block)\
    \ {\n        std::copy(initial.begin(),initial.end(),lines_.begin());\n      \
    \  for(I i=0;i<initial.size();++i) if(initial[i]) {\n            ++size_;\n  \
    \          blocks_[i/width_].sorted.push_back(i);\n        }\n        for(auto&\
    \ b:blocks_) {\n            std::sort(b.sorted.begin(),b.sorted.end(),[&](I i,I\
    \ j){return less(i,j);});\n            rebuild(b);\n        }\n    }\n    I capacity()\
    \ const { return lines_.size(); }\n    I size() const { return size_; }\n    std::optional<Line>\
    \ get(I i) const { return lines_.at(i); }\n    void set(I i,Line line) { replace(i,line);\
    \ }\n    bool erase(I i) {\n        if(!lines_.at(i)) return false;\n        replace(i,std::nullopt);\n\
    \        return true;\n    }\n    std::optional<Hit> minimum(I l,I r,Int x) const\
    \ {\n        if(l>r || r>capacity()) throw std::out_of_range(\"deletable line\
    \ interval\");\n        I best=none;\n        auto i=l;\n        auto one=[&](I\
    \ j) { if(lines_[j]) best=better(best,j,x); };\n        while(i<r && i%width_)\
    \ one(i++);\n        while(r-i>=width_) {\n            const auto& h=blocks_[i/width_].hull;\n\
    \            const auto p=std::upper_bound(h.begin(),h.end(),x,[](Int x,const\
    \ Break& b){return x<b.start;});\n            if(p!=h.begin()) best=better(best,std::prev(p)->id,x);\n\
    \            i+=width_;\n        }\n        while(i<r) one(i++);\n        if(best==none)\
    \ return std::nullopt;\n        const auto line=*lines_[best];\n        return\
    \ Hit{best,line,compute(line,x)};\n    }\n    std::optional<Hit> minimum(Int x)\
    \ const { return minimum(0,capacity(),x); }\n};\n\n} // namespace eez::daily\n\
    #line 3 \"tests/daily_online_deletable_line_minimum.cpp\"\n#include <array>\n\
    #include <cassert>\n#line 8 \"tests/daily_online_deletable_line_minimum.cpp\"\n\
    #include <random>\n#line 10 \"tests/daily_online_deletable_line_minimum.cpp\"\n\
    \nusing D=eez::daily::OnlineDeletableLineMinimum;\nusing S=D::Int;\nusing U=std::uint64_t;\n\
    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    std::mt19937_64 rng(56710);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\n// Independent signed-magnitude 128-bit evaluation in four 32-bit limbs.\n\
    // The implementation under test never evaluates an overflowing product.\nstruct\
    \ Exact {\n    bool negative=false;\n    std::array<std::uint32_t,4> limbs{};\n\
    \    static U mag(S x) { return x<0?U(-(x+1))+1:U(x); }\n    static Exact from(S\
    \ x) {\n        auto m=mag(x);\n        return {x<0,{std::uint32_t(m),std::uint32_t(m>>32),0,0}};\n\
    \    }\n    static Exact multiply(S a,S b) {\n        auto x=from(a),y=from(b);\n\
    \        Exact result;\n        result.negative=(a<0)!=(b<0);\n        for(int\
    \ i=0;i<2;++i) {\n            U carry=0;\n            for(int j=0;j<2;++j) {\n\
    \                const U v=U(x.limbs[i])*y.limbs[j]+result.limbs[i+j]+carry;\n\
    \                result.limbs[i+j]=static_cast<std::uint32_t>(v);\n          \
    \      carry=v>>32;\n            }\n            result.limbs[i+2]=static_cast<std::uint32_t>(carry);\n\
    \        }\n        result.normalize();\n        return result;\n    }\n    void\
    \ normalize() {\n        if(std::all_of(limbs.begin(),limbs.end(),[](auto x){return\
    \ x==0;})) negative=false;\n    }\n    bool mag_less(const Exact& b) const {\n\
    \        return std::lexicographical_compare(limbs.rbegin(),limbs.rend(),b.limbs.rbegin(),b.limbs.rend());\n\
    \    }\n    bool operator<(const Exact& b) const {\n        if (negative!=b.negative)\
    \ return negative;\n        return negative?b.mag_less(*this):mag_less(b);\n \
    \   }\n    Exact plus(Exact b) const {\n        Exact a=*this;\n        if(a.negative==b.negative)\
    \ {\n            U carry=0;\n            for(int i=0;i<4;++i) {\n            \
    \    const U v=U(a.limbs[i])+b.limbs[i]+carry;\n                a.limbs[i]=static_cast<std::uint32_t>(v);\n\
    \                carry=v>>32;\n            }\n        } else {\n            if(a.mag_less(b))\
    \ std::swap(a,b);\n            U borrow=0;\n            for(int i=0;i<4;++i) {\n\
    \                const U v=U(b.limbs[i])+borrow;\n                const auto old=U(a.limbs[i]);\n\
    \                a.limbs[i]=static_cast<std::uint32_t>(old-v);\n             \
    \   borrow=(old<v);\n            }\n        }\n        a.normalize();\n      \
    \  return a;\n    }\n    std::optional<S> narrow() const {\n        if(limbs[3]\
    \ || limbs[2]) return std::nullopt;\n        const auto v=(U(limbs[1])<<32)|limbs[0];\n\
    \        constexpr U sign=U{1}<<63;\n        if(negative && v==sign) return lo;\n\
    \        if(v>=sign) return std::nullopt;\n        return negative?-static_cast<S>(v):static_cast<S>(v);\n\
    \    }\n};\nvoid check(const D& ds,const std::vector<std::optional<D::Line>>&\
    \ a,std::size_t l,std::size_t r,S x) {\n    std::optional<std::size_t> best;\n\
    \    Exact val;\n    for(auto i=l;i<r;++i) if(a[i]) {\n        auto v=Exact::multiply(a[i]->slope,x).plus(Exact::from(a[i]->intercept));\n\
    \        if(!best || v<val) { best=i; val=v; }\n    }\n    auto hit=ds.minimum(l,r,x);\n\
    \    if(!best) { assert(!hit); return; }\n    assert(hit && hit->id==*best &&\
    \ hit->line==*a[*best] && hit->value==val.narrow());\n}\nvoid exhaustive() {\n\
    \    const std::array<S,9> wide{lo,lo+1,-2,-1,0,1,2,hi-1,hi};\n    for(S a:wide)\
    \ for(S b:wide) for(S c:wide) for(S d:wide) {\n        std::vector<std::optional<D::Line>>\
    \ lines{D::Line{a,b},D::Line{c,d}};\n        for(int width:{1,2}) {\n        \
    \    D ds(2,width);\n            ds.set(0,*lines[0]); ds.set(1,*lines[1]);\n \
    \           for(S x:wide) check(ds,lines,0,2,x);\n        }\n    }\n}\nvoid randomized(){\n\
    \    for(int t=0;t<360;++t) {\n        int n=pick(160);\n        const std::array<std::size_t,7>\
    \ widths{0,1,2,8,45,500,std::numeric_limits<std::size_t>::max()};\n        D ds(n,widths[t%widths.size()]);\n\
    \        std::vector<std::optional<D::Line>> a(n);\n        auto value=[&]() ->\
    \ S {\n            const int x=pick(19);\n            if(x==0)return lo;\n   \
    \         if(x==1)return lo+1;\n            if(x==2)return hi;\n            if(x==3)return\
    \ hi-1;\n            if(x<=7)return static_cast<S>(rng());\n            return\
    \ x-13;\n        };\n        std::size_t live=0;\n        for(int q=0;q<1100;++q)\
    \ {\n            if(n && q%3<2) {\n                int i=pick(n);\n          \
    \      if(q%5==0) {\n                    assert(ds.erase(i)==bool(a[i]));\n  \
    \                  live-=bool(a[i]);\n                    a[i].reset();\n    \
    \            } else {\n                    live+=!a[i];\n                    a[i]=D::Line{value(),value()};\n\
    \                    ds.set(i,*a[i]);\n                }\n                assert(ds.get(i)==a[i]\
    \ && ds.size()==live);\n            }\n            int l=pick(n+1),r=pick(n+1);\n\
    \            if(l>r)std::swap(l,r);\n            check(ds,a,l,r,value());\n  \
    \      }\n    }\n}\nvoid edges(){\n    D ds(3,1);\n    ds.set(0,{lo,lo});ds.set(1,{hi,hi});\n\
    \    auto x=ds.minimum(1);\n    assert(x && x->id==0 && !x->value);\n    ds.erase(0);\n\
    \    x=ds.minimum(-1);\n    assert(x && x->id==1 && x->value==0);\n    ds.set(2,{lo,lo});\n\
    \    x=ds.minimum(-1);\n    assert(x && x->id==1 && x->value==0); // tie; earlier\
    \ id wins\n    ds.erase(1);\n    x=ds.minimum(0);\n    assert(x && x->id==2 &&\
    \ x->value==lo);\n    const std::vector<std::optional<D::Line>> initial{D::Line{7,9},std::nullopt,D::Line{0,-1},D::Line{0,-1}};\n\
    \    D bulk(initial,2);\n    assert(bulk.size()==3 && !bulk.get(1));\n    for(S\
    \ b=-20;b<=20;++b) check(bulk,initial,0,4,b);\n    constexpr int n=60000;\n  \
    \  D many(n);\n    for(int i=0;i<n;++i) many.set(i,{i,i%2});\n    assert(many.minimum(-2)->id==n-1\
    \ && many.minimum(2)->id==0);\n    for(int i=0;i<n;i+=2) assert(many.erase(i));\n\
    \    assert(many.minimum(-2)->id==n-1 && many.minimum(2)->id==1);\n    assert(many.minimum(2345,12345,-2)->id==12343);\n\
    }\nint main(){ exhaustive(); randomized(); edges(); }\n"
  code: "#include \"../daily/data-structure/OnlineDeletableLineMinimum.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\nusing\
    \ D=eez::daily::OnlineDeletableLineMinimum;\nusing S=D::Int;\nusing U=std::uint64_t;\n\
    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    std::mt19937_64 rng(56710);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\n// Independent signed-magnitude 128-bit evaluation in four 32-bit limbs.\n\
    // The implementation under test never evaluates an overflowing product.\nstruct\
    \ Exact {\n    bool negative=false;\n    std::array<std::uint32_t,4> limbs{};\n\
    \    static U mag(S x) { return x<0?U(-(x+1))+1:U(x); }\n    static Exact from(S\
    \ x) {\n        auto m=mag(x);\n        return {x<0,{std::uint32_t(m),std::uint32_t(m>>32),0,0}};\n\
    \    }\n    static Exact multiply(S a,S b) {\n        auto x=from(a),y=from(b);\n\
    \        Exact result;\n        result.negative=(a<0)!=(b<0);\n        for(int\
    \ i=0;i<2;++i) {\n            U carry=0;\n            for(int j=0;j<2;++j) {\n\
    \                const U v=U(x.limbs[i])*y.limbs[j]+result.limbs[i+j]+carry;\n\
    \                result.limbs[i+j]=static_cast<std::uint32_t>(v);\n          \
    \      carry=v>>32;\n            }\n            result.limbs[i+2]=static_cast<std::uint32_t>(carry);\n\
    \        }\n        result.normalize();\n        return result;\n    }\n    void\
    \ normalize() {\n        if(std::all_of(limbs.begin(),limbs.end(),[](auto x){return\
    \ x==0;})) negative=false;\n    }\n    bool mag_less(const Exact& b) const {\n\
    \        return std::lexicographical_compare(limbs.rbegin(),limbs.rend(),b.limbs.rbegin(),b.limbs.rend());\n\
    \    }\n    bool operator<(const Exact& b) const {\n        if (negative!=b.negative)\
    \ return negative;\n        return negative?b.mag_less(*this):mag_less(b);\n \
    \   }\n    Exact plus(Exact b) const {\n        Exact a=*this;\n        if(a.negative==b.negative)\
    \ {\n            U carry=0;\n            for(int i=0;i<4;++i) {\n            \
    \    const U v=U(a.limbs[i])+b.limbs[i]+carry;\n                a.limbs[i]=static_cast<std::uint32_t>(v);\n\
    \                carry=v>>32;\n            }\n        } else {\n            if(a.mag_less(b))\
    \ std::swap(a,b);\n            U borrow=0;\n            for(int i=0;i<4;++i) {\n\
    \                const U v=U(b.limbs[i])+borrow;\n                const auto old=U(a.limbs[i]);\n\
    \                a.limbs[i]=static_cast<std::uint32_t>(old-v);\n             \
    \   borrow=(old<v);\n            }\n        }\n        a.normalize();\n      \
    \  return a;\n    }\n    std::optional<S> narrow() const {\n        if(limbs[3]\
    \ || limbs[2]) return std::nullopt;\n        const auto v=(U(limbs[1])<<32)|limbs[0];\n\
    \        constexpr U sign=U{1}<<63;\n        if(negative && v==sign) return lo;\n\
    \        if(v>=sign) return std::nullopt;\n        return negative?-static_cast<S>(v):static_cast<S>(v);\n\
    \    }\n};\nvoid check(const D& ds,const std::vector<std::optional<D::Line>>&\
    \ a,std::size_t l,std::size_t r,S x) {\n    std::optional<std::size_t> best;\n\
    \    Exact val;\n    for(auto i=l;i<r;++i) if(a[i]) {\n        auto v=Exact::multiply(a[i]->slope,x).plus(Exact::from(a[i]->intercept));\n\
    \        if(!best || v<val) { best=i; val=v; }\n    }\n    auto hit=ds.minimum(l,r,x);\n\
    \    if(!best) { assert(!hit); return; }\n    assert(hit && hit->id==*best &&\
    \ hit->line==*a[*best] && hit->value==val.narrow());\n}\nvoid exhaustive() {\n\
    \    const std::array<S,9> wide{lo,lo+1,-2,-1,0,1,2,hi-1,hi};\n    for(S a:wide)\
    \ for(S b:wide) for(S c:wide) for(S d:wide) {\n        std::vector<std::optional<D::Line>>\
    \ lines{D::Line{a,b},D::Line{c,d}};\n        for(int width:{1,2}) {\n        \
    \    D ds(2,width);\n            ds.set(0,*lines[0]); ds.set(1,*lines[1]);\n \
    \           for(S x:wide) check(ds,lines,0,2,x);\n        }\n    }\n}\nvoid randomized(){\n\
    \    for(int t=0;t<360;++t) {\n        int n=pick(160);\n        const std::array<std::size_t,7>\
    \ widths{0,1,2,8,45,500,std::numeric_limits<std::size_t>::max()};\n        D ds(n,widths[t%widths.size()]);\n\
    \        std::vector<std::optional<D::Line>> a(n);\n        auto value=[&]() ->\
    \ S {\n            const int x=pick(19);\n            if(x==0)return lo;\n   \
    \         if(x==1)return lo+1;\n            if(x==2)return hi;\n            if(x==3)return\
    \ hi-1;\n            if(x<=7)return static_cast<S>(rng());\n            return\
    \ x-13;\n        };\n        std::size_t live=0;\n        for(int q=0;q<1100;++q)\
    \ {\n            if(n && q%3<2) {\n                int i=pick(n);\n          \
    \      if(q%5==0) {\n                    assert(ds.erase(i)==bool(a[i]));\n  \
    \                  live-=bool(a[i]);\n                    a[i].reset();\n    \
    \            } else {\n                    live+=!a[i];\n                    a[i]=D::Line{value(),value()};\n\
    \                    ds.set(i,*a[i]);\n                }\n                assert(ds.get(i)==a[i]\
    \ && ds.size()==live);\n            }\n            int l=pick(n+1),r=pick(n+1);\n\
    \            if(l>r)std::swap(l,r);\n            check(ds,a,l,r,value());\n  \
    \      }\n    }\n}\nvoid edges(){\n    D ds(3,1);\n    ds.set(0,{lo,lo});ds.set(1,{hi,hi});\n\
    \    auto x=ds.minimum(1);\n    assert(x && x->id==0 && !x->value);\n    ds.erase(0);\n\
    \    x=ds.minimum(-1);\n    assert(x && x->id==1 && x->value==0);\n    ds.set(2,{lo,lo});\n\
    \    x=ds.minimum(-1);\n    assert(x && x->id==1 && x->value==0); // tie; earlier\
    \ id wins\n    ds.erase(1);\n    x=ds.minimum(0);\n    assert(x && x->id==2 &&\
    \ x->value==lo);\n    const std::vector<std::optional<D::Line>> initial{D::Line{7,9},std::nullopt,D::Line{0,-1},D::Line{0,-1}};\n\
    \    D bulk(initial,2);\n    assert(bulk.size()==3 && !bulk.get(1));\n    for(S\
    \ b=-20;b<=20;++b) check(bulk,initial,0,4,b);\n    constexpr int n=60000;\n  \
    \  D many(n);\n    for(int i=0;i<n;++i) many.set(i,{i,i%2});\n    assert(many.minimum(-2)->id==n-1\
    \ && many.minimum(2)->id==0);\n    for(int i=0;i<n;i+=2) assert(many.erase(i));\n\
    \    assert(many.minimum(-2)->id==n-1 && many.minimum(2)->id==1);\n    assert(many.minimum(2345,12345,-2)->id==12343);\n\
    }\nint main(){ exhaustive(); randomized(); edges(); }\n"
  dependsOn:
  - daily/data-structure/OnlineDeletableLineMinimum.hpp
  isVerificationFile: false
  path: tests/daily_online_deletable_line_minimum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_deletable_line_minimum.cpp
layout: document
redirect_from:
- /library/tests/daily_online_deletable_line_minimum.cpp
- /library/tests/daily_online_deletable_line_minimum.cpp.html
title: tests/daily_online_deletable_line_minimum.cpp
---
