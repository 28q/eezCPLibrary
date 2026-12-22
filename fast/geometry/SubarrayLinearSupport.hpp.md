---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/subarray_linear_support.cpp
    title: benchmarks/subarray_linear_support.cpp
  - icon: ':warning:'
    path: tests/subarray_linear_support.cpp
    title: tests/subarray_linear_support.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/SubarrayLinearSupport.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/SubarrayLinearSupport.hpp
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
    } // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/SubarrayLinearSupport.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/SubarrayLinearSupport.hpp.html\n\
    #include \"../../daily/geometry/IntegerGeometry.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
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
    } // namespace eez::fast\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: fast/geometry/SubarrayLinearSupport.hpp
  requiredBy:
  - benchmarks/subarray_linear_support.cpp
  - tests/subarray_linear_support.cpp
  timestamp: '2026-12-22 14:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/SubarrayLinearSupport.hpp
layout: document
title: "\u70B9\u5217\u306E\u533A\u9593\u3067\u5185\u7A4D\u306E\u6700\u5927\u30FB\u6700\
  \u5C0F\u3092\u6C42\u3081\u308B"
---

## 問題

2次元の点列 $P_0,\ldots,P_{N-1}$、半開区間 $[l,r)$、方向ベクトル $d$ に対し、

$$
\min_{l\le i<r} P_i\cdot d,\qquad
\max_{l\le i<r} P_i\cdot d
$$

と、それぞれを達成する点の番号を求める。点列は座標順でなくてもよく、同じ点が複数回現れてもよい。点を結ぶ折れ線が自己交差しないといった条件もない。

位置や時刻で点を並べたとき、指定区間の点がある直線のどちら側にあるか、ある方向にどれだけ広がっているかを調べるのに使える。

## API

`eez::fast::SubarrayLinearSupport` を使う。`Point{x,y}` は符号付き64ビット座標を持つ。

| 項目 | 意味 |
| --- | --- |
| `SubarrayLinearSupport(points[,policy[,direct_threshold]])` | 点列を前処理する。変更はできない。 |
| `maximum(l,r,d)` / `minimum(l,r,d)` | 内積の最大値または最小値と、その点を返す。 |
| `width(l,r,d)` | 両方の結果を `low` と `high` に持つ。幅 `value()` は最大値と最小値の差。 |
| `Witness{value,index,point}` | 内積の値（符号付き128ビット）、点の0始まりの番号、座標。 |
| `Catalogs::cascaded` | 一度の二分探索から、同じ方向を子の凸包に伝える。既定。 |
| `Catalogs::binary_search` | 各凸包を個別に二分探索する。補助情報が少なく、前処理が軽い。 |
| `direct_threshold` | 長さがこの値以下の区間は全探索する。既定は12。 |

最大値・最小値が同じ点は、元の点列で最初のものを選ぶ。ゼロ方向では $l$ を返す。空区間は `std::nullopt`。不正な区間は `std::out_of_range`。

前処理する点座標の絶対値は `coordinate_limit = (1LL << 30) - 1` 以下。方向ベクトルの成分は符号付き64ビットの全範囲を使える。内積と方向の比較は128ビット整数で厳密に計算する。幅は方向ベクトルの長さで割っていないため、単位を揃える場合は呼び出し側で正規化する。

## 計算量と仕組み

点数 $N\ge2$ で、前処理・領域は両方式とも $O(N\log N)$。既定の問い合わせは $O(\log N)$、`binary_search` は $O(\log^2 N)$。点が高々1個では前処理・照会は定数時間。全探索を選ぶ長さの上限を任意に大きくした場合は、その経路に $O(r-l)$ かかる。

区間をセグメント木の節点に分解し、各節点の凸包で内積を最大にする頂点を選ぶ。凸包の各辺の外向き法線だけが、最大値を取る頂点の切り替わる方向になる。辺の法線と一致する場合は、その辺上の元の点の最小番号を保存して使う。

高速版は、各節点で自身の法線リストに子のリストの2要素おきのサンプルを合流しておく。根で方向を二分探索した後は、親の順位から子の順位を定数時間で求められる。角度を整数で粗く分類するが、分類が一致した場合は外積の比較で決着させるため、丸めで順位や同点判定が変わらない。

## 使用例

~~~cpp
#include "fast/geometry/SubarrayLinearSupport.hpp"
#include <cassert>
#include <vector>

int main() {
    using Index = eez::fast::SubarrayLinearSupport;
    const std::vector<Index::Point> points{ {10,10}, {2,0}, {1,3}, {3,1} };
    const Index idx(points);
    const auto q = idx.width(1,4,{1,2});
    assert(q && q->low.index == 1 && q->high.index == 2);
    assert(q->low.value == 2 && q->high.value == 7 && q->value() == 5);
}
~~~

## 計測

同じ点列・問い合わせで答えと点番号が一致することを確認した。点数は32,768。C++20、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。時間は前処理と問い合わせの合計。

| 入力・区間 | 問い合わせ数 | 全探索 | 個別に二分探索 | カスケード |
| --- | ---: | ---: | ---: | ---: |
| 凸位置にある点・広い区間 | 17,000 | 466.53 | 71.57 | 90.91 |
| ランダムな点・広い区間 | 17,000 | 459.07 | 46.89 | 48.98 |
| 長さ1〜12 | 100,000 | 6.31 | 35.28 | 54.56 |
| 問い合わせが少数 | 24 | 0.64 | 22.86 | 38.90 |
| 凸位置にある点・ほぼ配列全体 | 17,000 | 1,165.51 | 82.78 | 78.90 |

最後の行は問い合わせだけなら、個別に二分探索する方式の50.78 msに対して36.95 ms。カスケードは前処理が重く、短い区間や問い合わせが少ない場合は索引を作らず全探索する方が速い。計測用コードは `benchmarks/subarray_linear_support.cpp`。

## 参考

- [Chazelle・Guibas, Fractional Cascading: II. Applications](https://www.cs.princeton.edu/~chazelle/pubs/FractionalCascading2.pdf)（凸包木の方向探索）
- [Wang, Algorithms for Subpath Convex Hull Queries and Ray-Shooting Among Segments](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.SoCG.2020.69)（関連する単純な折れ線の部分パス凸包探索。本実装は点列から内積の極値だけを求める方式）
