---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: fast/geometry/SubarrayLinearSupport.hpp
    title: "\u70B9\u5217\u306E\u533A\u9593\u3067\u5185\u7A4D\u306E\u6700\u5927\u30FB\
      \u6700\u5C0F\u3092\u6C42\u3081\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/SubarrayLinearSupport.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/SubarrayLinearSupport.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"fast/geometry/SubarrayLinearSupport.hpp\"\n#include <bit>\n#include\
    \ <cstddef>\n#line 8 \"fast/geometry/SubarrayLinearSupport.hpp\"\n#include <iterator>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\nclass SubarrayLinearSupport\
    \ {\npublic:\n    using Point=eez::daily::IntPoint;\n    using Wide=__int128_t;\n\
    \    enum class Catalogs { cascaded,binary_search };\n    static constexpr std::int64_t\
    \ coordinate_limit=(std::int64_t(1)<<30)-1;\n    struct Witness {\n        Wide\
    \ value;\n        std::size_t index;\n        Point point;\n        bool operator==(const\
    \ Witness&) const=default;\n    };\n    struct Width {\n        Witness low,high;\n\
    \        Wide value() const { return high.value-low.value; }\n    };\n\nprivate:\n\
    \    using I=std::int64_t;\n    using Id=std::uint32_t;\n    static constexpr\
    \ Id none=std::numeric_limits<Id>::max();\n    using U=__uint128_t;\n    static\
    \ constexpr std::size_t leaf_size=8;\n    struct Direction { std::int32_t x,y;\
    \ std::uint64_t code; };\n    struct QueryDirection { Wide x,y; std::uint64_t\
    \ code; };\n    static constexpr Direction east{1,0,0};\n    // Quadrant and a\
    \ monotone fixed-point ratio; ties use exact arithmetic.\n    static std::uint64_t\
    \ code(Wide x,Wide y) {\n        if(!x&&!y)return 0;\n        U u=0,v=0;\n   \
    \     std::uint64_t sector=0;\n        if(x>0&&y>=0){u=x;v=y;}\n        else if(y>0&&x<=0){u=y;v=-x;sector=1;}\n\
    \        else if(x<0&&y<=0){u=-x;v=-y;sector=2;}\n        else{u=-y;v=x;sector=3;}\n\
    \        return (sector<<62)+static_cast<std::uint64_t>((v<<62)/(u+v));\n    }\n\
    \    static Direction key(I x,I y) {\n        return {static_cast<std::int32_t>(x),static_cast<std::int32_t>(y),code(x,y)};\n\
    \    }\n    static QueryDirection query(Wide x,Wide y) {return {x,y,code(x,y)};}\n\
    \    struct Entry {\n        Direction key;\n        Id open,tie;\n        Id\
    \ left=0,right=0;\n    };\n    std::vector<Point> p_;\n    std::vector<std::vector<Entry>>\
    \ lists_;\n    Catalogs policy_;\n    std::size_t direct_threshold_;\n\n    template<class\
    \ A,class B>\n    static bool less_angle(A a,B b) {\n        if(a.code!=b.code)return\
    \ a.code<b.code;\n        return Wide(a.x)*b.y>Wide(a.y)*b.x;\n    }\n    template<class\
    \ A,class B>\n    static bool same_angle(A a,B b) {\n        return a.code==b.code&&Wide(a.x)*b.y==Wide(a.y)*b.x;\n\
    \    }\n\n    Wide dot(Id i,QueryDirection d) const {\n        return d.x*p_[i].x+d.y*p_[i].y;\n\
    \    }\n    bool xy_less(Id a,Id b) const {\n        if(p_[a].x!=p_[b].x)return\
    \ p_[a].x<p_[b].x;\n        if(p_[a].y!=p_[b].y)return p_[a].y<p_[b].y;\n    \
    \    return a<b;\n    }\n    bool clockwise(Id a,Id b,Id c) const {\n        const\
    \ Point u=p_[a],v=p_[b],w=p_[c];\n        return (Wide(v.x)-u.x)*(Wide(w.y)-u.y)<(Wide(v.y)-u.y)*(Wide(w.x)-u.x);\n\
    \    }\n    std::vector<Entry> local(std::span<const Id> sorted) const {\n   \
    \     if(sorted.size()==1)return {{east,sorted[0],sorted[0]}};\n        std::vector<Id>\
    \ hull;\n        for(Id v:sorted){\n            while(hull.size()>1&&clockwise(hull[hull.size()-2],hull.back(),v))hull.pop_back();\n\
    \            hull.push_back(v);\n        }\n        const std::size_t bottom=hull.size();\n\
    \        for(std::size_t i=sorted.size()-1;i--;){\n            Id v=sorted[i];\n\
    \            while(hull.size()>bottom&&clockwise(hull[hull.size()-2],hull.back(),v))hull.pop_back();\n\
    \            hull.push_back(v);\n        }\n        struct Edge {Direction normal;Id\
    \ from,to;};\n        std::vector<Edge> normals;\n        normals.reserve(hull.size()-1);\n\
    \        for(std::size_t i=1;i<hull.size();++i){\n            Id a=hull[i-1],b=hull[i];\n\
    \            normals.push_back({key(p_[b].y-p_[a].y,p_[a].x-p_[b].x),a,b});\n\
    \        }\n        auto head=std::min_element(normals.begin(),normals.end(),[](const\
    \ auto& a,const auto& b){\n            return less_angle(a.normal,b.normal);\n\
    \        });\n        if(head==normals.begin() && same_angle(head->normal,normals.back().normal))\
    \ {\n            head=normals.end()-1;\n            while(head!=normals.begin()&&same_angle((head-1)->normal,head->normal))--head;\n\
    \        }\n        std::rotate(normals.begin(),head,normals.end());\n       \
    \ std::vector<Entry> out;\n        for(std::size_t i=0;i<normals.size();){\n \
    \           auto z=normals[i++];\n            Id open=z.to,tie=std::min(z.from,z.to);\n\
    \            while(i<normals.size()&&same_angle(z.normal,normals[i].normal)){\n\
    \                open=normals[i++].to;\n                tie=std::min(tie,open);\n\
    \            }\n            out.push_back({z.normal,open,tie});\n        }\n \
    \       if(less_angle(east,out.front().key)) {\n            Id open=out.back().open;\n\
    \            out.insert(out.begin(),{east,open,open});\n        }\n        return\
    \ out;\n    }\n    void cascade(std::size_t v,std::size_t l,std::size_t r,std::vector<Entry>\
    \ own) {\n        const auto& A=lists_[l];\n        const auto& B=lists_[r];\n\
    \        auto& dest=lists_[v];\n        dest.reserve(own.size()+(A.size()+1)/2+(B.size()+1)/2);\n\
    \        std::size_t i=0,a=0,b=0,lp=0,rp=0,k=0;\n        while(i<own.size()||a<A.size()||b<B.size()){\n\
    \            Direction key=i<own.size()?own[i].key:a<A.size()?A[a].key:B[b].key;\n\
    \            if(a<A.size()&&less_angle(A[a].key,key))key=A[a].key;\n         \
    \   if(b<B.size()&&less_angle(B[b].key,key))key=B[b].key;\n            if(i<own.size()&&same_angle(own[i].key,key))k=i++;\n\
    \            if(a<A.size()&&same_angle(A[a].key,key))a+=2;\n            if(b<B.size()&&same_angle(B[b].key,key))b+=2;\n\
    \            while(lp+1<A.size()&&!less_angle(key,A[lp+1].key))++lp;\n       \
    \     while(rp+1<B.size()&&!less_angle(key,B[rp+1].key))++rp;\n            dest.push_back({key,own[k].open,same_angle(key,own[k].key)?own[k].tie:own[k].open,\n\
    \                            static_cast<Id>(lp),static_cast<Id>(rp)});\n    \
    \    }\n    }\n    std::vector<Id> build(std::size_t v,std::size_t l,std::size_t\
    \ r) {\n        const auto m=l+(r-l)/2;\n        std::vector<Id> ids;\n      \
    \  if(r-l<=leaf_size){\n            ids.reserve(r-l);\n            for(std::size_t\
    \ i=l;i<r;++i)ids.push_back(static_cast<Id>(i));\n            std::sort(ids.begin(),ids.end(),[&](Id\
    \ a,Id b){return xy_less(a,b);});\n        }else{\n            auto L=build(2*v,l,m),R=build(2*v+1,m,r);\n\
    \            ids.reserve(L.size()+R.size());\n            std::merge(L.begin(),L.end(),R.begin(),R.end(),std::back_inserter(ids),\n\
    \                       [&](Id a,Id b){return xy_less(a,b);});\n        }\n  \
    \      ids.erase(std::unique(ids.begin(),ids.end(),[&](Id a,Id b){return p_[a]==p_[b];}),ids.end());\n\
    \        auto own=local(ids);\n        if(r-l>leaf_size&&policy_==Catalogs::cascaded)cascade(v,2*v,2*v+1,std::move(own));\n\
    \        else lists_[v]=std::move(own);\n        return ids;\n    }\n    static\
    \ Id predecessor(const std::vector<Entry>& a,QueryDirection d) {\n        return\
    \ static_cast<Id>(std::upper_bound(a.begin(),a.end(),d,\n            [](auto x,const\
    \ auto& y){return less_angle(x,y.key);})-a.begin()-1);\n    }\n    // Every second\
    \ child key is in the parent, leaving at most one correction.\n    static Id child(const\
    \ std::vector<Entry>& a,QueryDirection d,Id base) {\n        if(std::size_t(base)+1<a.size()&&!less_angle(d,a[base+1].key))++base;\n\
    \        return base;\n    }\n    struct Best { Id id=none; Wide value=0; };\n\
    \    void update(Best& b,Id id,QueryDirection d) const {\n        const Wide w=dot(id,d);\n\
    \        if(b.id==none||w>b.value||(w==b.value&&id<b.id)) b={id,w};\n    }\n \
    \   void search(std::size_t v,std::size_t l,std::size_t r,std::size_t ql,std::size_t\
    \ qr,\n                QueryDirection d,Id rank,Best& best) const {\n        const\
    \ auto& a=lists_[v];\n        if(ql<=l&&r<=qr) {\n            const auto& e=a[policy_==Catalogs::cascaded?rank:predecessor(a,d)];\n\
    \            update(best,e.tie!=e.open&&same_angle(d,e.key)?e.tie:e.open,d);\n\
    \            return;\n        }\n        if(r-l<=leaf_size){\n            for(std::size_t\
    \ i=std::max(l,ql);i<std::min(r,qr);++i)update(best,static_cast<Id>(i),d);\n \
    \           return;\n        }\n        const auto m=l+(r-l)/2,L=2*v,R=L+1;\n\
    \        if(ql<m)search(L,l,m,ql,qr,d,\n                      policy_==Catalogs::cascaded?child(lists_[L],d,a[rank].left):0,best);\n\
    \        if(m<qr)search(R,m,r,ql,qr,d,\n                      policy_==Catalogs::cascaded?child(lists_[R],d,a[rank].right):0,best);\n\
    \    }\n    Witness solve(std::size_t l,std::size_t r,QueryDirection d) const\
    \ {\n        if(d.x==0&&d.y==0)return {0,l,p_[l]};\n        Best best;\n     \
    \   if(r-l<=direct_threshold_){\n            for(std::size_t i=l;i<r;++i)update(best,static_cast<Id>(i),d);\n\
    \        } else {\n            const Id root=policy_==Catalogs::cascaded?predecessor(lists_[1],d):0;\n\
    \            search(1,0,p_.size(),l,r,d,root,best);\n        }\n        return\
    \ {best.value,best.id,p_[best.id]};\n    }\n    void check_range(std::size_t l,std::size_t\
    \ r) const {\n        if(l>r||r>p_.size())throw std::out_of_range(\"invalid subarray\
    \ linear support range\");\n    }\npublic:\n    explicit SubarrayLinearSupport(std::span<const\
    \ Point> p,Catalogs policy=Catalogs::cascaded,\n                             \
    \      std::size_t direct_threshold=12)\n        :policy_(policy),direct_threshold_(direct_threshold)\
    \ {\n        if(policy!=Catalogs::cascaded&&policy!=Catalogs::binary_search)\n\
    \            throw std::invalid_argument(\"invalid subarray linear support catalog\
    \ policy\");\n        if(p.size()>none/4||p.size()>std::size_t(std::numeric_limits<std::ptrdiff_t>::max())/4)\n\
    \            throw std::length_error(\"subarray linear support size\");\n    \
    \    for(const auto v:p)\n            if(v.x< -coordinate_limit||v.x>coordinate_limit||v.y<\
    \ -coordinate_limit||v.y>coordinate_limit)\n                throw std::invalid_argument(\"\
    subarray linear support coordinate\");\n        p_.assign(p.begin(),p.end());\n\
    \        if(!p_.empty()){\n            lists_.resize(2*std::bit_ceil((p_.size()+leaf_size-1)/leaf_size));\n\
    \            build(1,0,p_.size());\n        }\n    }\n    std::optional<Witness>\
    \ maximum(std::size_t l,std::size_t r,Point direction) const {\n        check_range(l,r);\n\
    \        if(l==r)return std::nullopt;\n        return solve(l,r,query(direction.x,direction.y));\n\
    \    }\n    std::optional<Witness> minimum(std::size_t l,std::size_t r,Point direction)\
    \ const {\n        check_range(l,r);\n        if(l==r)return std::nullopt;\n \
    \       auto a=solve(l,r,query(-Wide(direction.x),-Wide(direction.y)));\n    \
    \    a.value=-a.value;\n        return a;\n    }\n    std::optional<Width> width(std::size_t\
    \ l,std::size_t r,Point direction) const {\n        check_range(l,r);\n      \
    \  if(l==r)return std::nullopt;\n        auto high=solve(l,r,query(direction.x,direction.y));\n\
    \        auto low=solve(l,r,query(-Wide(direction.x),-Wide(direction.y)));\n \
    \       low.value=-low.value;\n        return Width{low,high};\n    }\n};\n\n\
    } // namespace eez::fast\n#line 3 \"tests/subarray_linear_support.cpp\"\n#include\
    \ <cassert>\n#line 6 \"tests/subarray_linear_support.cpp\"\n#include <iostream>\n\
    #line 9 \"tests/subarray_linear_support.cpp\"\n#include <random>\n#line 11 \"\
    tests/subarray_linear_support.cpp\"\nusing S=eez::fast::SubarrayLinearSupport;\n\
    using P=S::Point;\nusing W=S::Wide;\nusing I=std::int64_t;\n\nstatic std::size_t\
    \ checked=0;\nstatic void check(const std::vector<P>& p,const S& a,const S& b,\n\
    \                  std::size_t l,std::size_t r,P d){\n    std::optional<S::Witness>\
    \ lo,hi;\n    for(std::size_t i=l;i<r;i++){\n        const W w=W(p[i].x)*d.x+W(p[i].y)*d.y;\n\
    \        if(!lo||w<lo->value)lo=S::Witness{w,i,p[i]};\n        if(!hi||w>hi->value)hi=S::Witness{w,i,p[i]};\n\
    \    }\n    assert(a.maximum(l,r,d)==hi&&b.maximum(l,r,d)==hi);\n    assert(a.minimum(l,r,d)==lo&&b.minimum(l,r,d)==lo);\n\
    \    const auto x=a.width(l,r,d),y=b.width(l,r,d);\n    assert(bool(x)==bool(lo)&&bool(y)==bool(lo));\n\
    \    if(x)assert(x->low==lo&&x->high==hi&&y->low==lo&&y->high==hi&&x->value()==hi->value-lo->value);\n\
    \    ++checked;\n}\n\nint main(){\n    const std::vector<P> alphabet{{-1,-1},{-1,0},{-1,1},{0,0},{1,-1},{1,0},{1,1}};\n\
    \    for(int mask=0;mask<2401;mask++){\n        int z=mask;\n        std::vector<P>\
    \ p(4);\n        for(auto& q:p){q=alphabet[z%7];z/=7;}\n        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);\n\
    \        for(int l=0;l<=4;l++)for(int r=l;r<=4;r++)\n            for(int x=-2;x<=2;x++)for(int\
    \ y=-2;y<=2;y++)check(p,a,b,l,r,{x,y});\n    }\n    std::mt19937_64 rng(10537477);\n\
    \    constexpr I C=S::coordinate_limit, L=std::numeric_limits<I>::min(), R=std::numeric_limits<I>::max();\n\
    \    for(int tc=0;tc<2300;tc++){\n        std::vector<P> p(rng()%156);\n     \
    \   auto coord=[&]()->I{return tc%6==0?I(rng()%65)-32:tc%6==1?I(rng()%7)-3:\n\
    \                                     tc%6==2?(I(rng()%3)-1)*C:I(rng()%2000000)-1000000;};\n\
    \        for(auto& q:p)q={coord(),tc%6==0?2*q.x:coord()};\n        if(tc%6==0)for(auto&\
    \ q:p)q.y=2*q.x;\n        S a(p,S::Catalogs::cascaded,tc%2?0:12),b(p,S::Catalogs::binary_search,0);\n\
    \        for(int j=0;j<49;j++){\n            std::size_t l=rng()%(p.size()+1),r=rng()%(p.size()+1);\n\
    \            if(l>r)std::swap(l,r);\n            P d=j%8==0?P{R,L}:j%8==1?P{L,L}:j%8==2?P{L,0}:P{I(rng()%51)-25,I(rng()%51)-25};\n\
    \            if(j%8==3&&p.size()>3){\n                auto u=p[rng()%p.size()],v=p[rng()%p.size()];\n\
    \                d={-u.y+v.y,u.x-v.x};\n            }\n            check(p,a,b,l,r,d);\n\
    \        }\n    }\n    {\n        std::vector<P> p{{C,C},{-C,-C},{-C,C},{C,-C},{-C,-C}};\n\
    \        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);\n \
    \       for(auto d:{P{L,L},P{L,R},P{R,L},P{R,R},P{L,0},P{0,L},P{0,0},P{L+1,L},P{L,L+1},P{R-1,R},P{R,R-1}})check(p,a,b,0,p.size(),d);\n\
    \        bool range=false,coord=false;\n        try{a.maximum(2,1,{0,0});}catch(const\
    \ std::out_of_range&){range=true;}\n        try{S bad(std::vector<P>{{std::numeric_limits<I>::min(),0}});}\n\
    \        catch(const std::invalid_argument&){coord=true;}\n        assert(range&&coord);\n\
    \    }\n    {\n        // Non-collinear query and exact edge normal can share\
    \ the same angular bucket.\n        std::vector<P> p;\n        for(int i=0;i<97;i++)p.push_back({i%9,9-(i%9)});\n\
    \        p[11]={4,4}; p[16]={-9,-2}; p[73]={1,0};\n        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);\n\
    \        for(std::size_t k=0;k<24;k++)\n            for(auto d:{P{R,R},P{R-1,R},P{R,R-1},P{L,L},P{L+1,L},P{L,L+1}})\n\
    \                check(p,a,b,k,p.size()-k,d);\n    }\n    std::cout<<checked<<\"\
    \ exact maximum/minimum/width queries with stable witnesses\\n\";\n}\n"
  code: "#include \"../fast/geometry/SubarrayLinearSupport.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\
    using S=eez::fast::SubarrayLinearSupport;\nusing P=S::Point;\nusing W=S::Wide;\n\
    using I=std::int64_t;\n\nstatic std::size_t checked=0;\nstatic void check(const\
    \ std::vector<P>& p,const S& a,const S& b,\n                  std::size_t l,std::size_t\
    \ r,P d){\n    std::optional<S::Witness> lo,hi;\n    for(std::size_t i=l;i<r;i++){\n\
    \        const W w=W(p[i].x)*d.x+W(p[i].y)*d.y;\n        if(!lo||w<lo->value)lo=S::Witness{w,i,p[i]};\n\
    \        if(!hi||w>hi->value)hi=S::Witness{w,i,p[i]};\n    }\n    assert(a.maximum(l,r,d)==hi&&b.maximum(l,r,d)==hi);\n\
    \    assert(a.minimum(l,r,d)==lo&&b.minimum(l,r,d)==lo);\n    const auto x=a.width(l,r,d),y=b.width(l,r,d);\n\
    \    assert(bool(x)==bool(lo)&&bool(y)==bool(lo));\n    if(x)assert(x->low==lo&&x->high==hi&&y->low==lo&&y->high==hi&&x->value()==hi->value-lo->value);\n\
    \    ++checked;\n}\n\nint main(){\n    const std::vector<P> alphabet{{-1,-1},{-1,0},{-1,1},{0,0},{1,-1},{1,0},{1,1}};\n\
    \    for(int mask=0;mask<2401;mask++){\n        int z=mask;\n        std::vector<P>\
    \ p(4);\n        for(auto& q:p){q=alphabet[z%7];z/=7;}\n        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);\n\
    \        for(int l=0;l<=4;l++)for(int r=l;r<=4;r++)\n            for(int x=-2;x<=2;x++)for(int\
    \ y=-2;y<=2;y++)check(p,a,b,l,r,{x,y});\n    }\n    std::mt19937_64 rng(10537477);\n\
    \    constexpr I C=S::coordinate_limit, L=std::numeric_limits<I>::min(), R=std::numeric_limits<I>::max();\n\
    \    for(int tc=0;tc<2300;tc++){\n        std::vector<P> p(rng()%156);\n     \
    \   auto coord=[&]()->I{return tc%6==0?I(rng()%65)-32:tc%6==1?I(rng()%7)-3:\n\
    \                                     tc%6==2?(I(rng()%3)-1)*C:I(rng()%2000000)-1000000;};\n\
    \        for(auto& q:p)q={coord(),tc%6==0?2*q.x:coord()};\n        if(tc%6==0)for(auto&\
    \ q:p)q.y=2*q.x;\n        S a(p,S::Catalogs::cascaded,tc%2?0:12),b(p,S::Catalogs::binary_search,0);\n\
    \        for(int j=0;j<49;j++){\n            std::size_t l=rng()%(p.size()+1),r=rng()%(p.size()+1);\n\
    \            if(l>r)std::swap(l,r);\n            P d=j%8==0?P{R,L}:j%8==1?P{L,L}:j%8==2?P{L,0}:P{I(rng()%51)-25,I(rng()%51)-25};\n\
    \            if(j%8==3&&p.size()>3){\n                auto u=p[rng()%p.size()],v=p[rng()%p.size()];\n\
    \                d={-u.y+v.y,u.x-v.x};\n            }\n            check(p,a,b,l,r,d);\n\
    \        }\n    }\n    {\n        std::vector<P> p{{C,C},{-C,-C},{-C,C},{C,-C},{-C,-C}};\n\
    \        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);\n \
    \       for(auto d:{P{L,L},P{L,R},P{R,L},P{R,R},P{L,0},P{0,L},P{0,0},P{L+1,L},P{L,L+1},P{R-1,R},P{R,R-1}})check(p,a,b,0,p.size(),d);\n\
    \        bool range=false,coord=false;\n        try{a.maximum(2,1,{0,0});}catch(const\
    \ std::out_of_range&){range=true;}\n        try{S bad(std::vector<P>{{std::numeric_limits<I>::min(),0}});}\n\
    \        catch(const std::invalid_argument&){coord=true;}\n        assert(range&&coord);\n\
    \    }\n    {\n        // Non-collinear query and exact edge normal can share\
    \ the same angular bucket.\n        std::vector<P> p;\n        for(int i=0;i<97;i++)p.push_back({i%9,9-(i%9)});\n\
    \        p[11]={4,4}; p[16]={-9,-2}; p[73]={1,0};\n        S a(p,S::Catalogs::cascaded,0),b(p,S::Catalogs::binary_search,0);\n\
    \        for(std::size_t k=0;k<24;k++)\n            for(auto d:{P{R,R},P{R-1,R},P{R,R-1},P{L,L},P{L+1,L},P{L,L+1}})\n\
    \                check(p,a,b,k,p.size()-k,d);\n    }\n    std::cout<<checked<<\"\
    \ exact maximum/minimum/width queries with stable witnesses\\n\";\n}\n"
  dependsOn:
  - fast/geometry/SubarrayLinearSupport.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/subarray_linear_support.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/subarray_linear_support.cpp
layout: document
redirect_from:
- /library/tests/subarray_linear_support.cpp
- /library/tests/subarray_linear_support.cpp.html
title: tests/subarray_linear_support.cpp
---
