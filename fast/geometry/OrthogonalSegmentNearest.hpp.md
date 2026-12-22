---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/orthogonal_segment_nearest.cpp
    title: benchmarks/orthogonal_segment_nearest.cpp
  - icon: ':warning:'
    path: tests/orthogonal_segment_nearest.cpp
    title: tests/orthogonal_segment_nearest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentNearest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalSegmentNearest.hpp
  bundledCode: "#line 2 \"fast/geometry/OrthogonalSegmentNearest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentNearest.hpp.html\n\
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
    #line 5 \"fast/geometry/OrthogonalSegmentNearest.hpp\"\n#include <bit>\n#include\
    \ <cstddef>\n#line 8 \"fast/geometry/OrthogonalSegmentNearest.hpp\"\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\nclass OrthogonalSegmentNearest {\npublic:\n    using Point =\
    \ eez::daily::IntPoint;\n    using Cost = __int128_t;\n    struct Segment { Point\
    \ a,b; std::int64_t weight=0; };\n    enum class Metric { manhattan, chebyshev\
    \ };\n    enum class Backend { automatic, direct, sweep, box_tree };\n    struct\
    \ Options {\n        Backend backend=Backend::automatic;\n        std::size_t\
    \ direct_budget=500'000;\n        // Zero selects the guarded automatic budget,\
    \ not an unlimited tree.\n        std::size_t tree_budget=0;\n    };\n    struct\
    \ Answer {\n        Cost score;\n        std::size_t segment;\n        Point point;\n\
    \        bool operator==(const Answer&) const = default;\n    };\n    struct Result\
    \ {\n        std::vector<std::optional<Answer>> at;\n        std::size_t tree_queries=0;\n\
    \        std::size_t sweep_queries=0;\n    };\n\nprivate:\n    using I = std::int64_t;\n\
    \    using Id = std::size_t;\n    using W = Cost;\n    static constexpr Id none=std::numeric_limits<Id>::max();\n\
    \    struct Box { I xl,yl,xr,yr,w; };\n    struct Key { W value=0; Id id=none;\
    \ };\n\n    static Key best(Key a,Key b) {\n        return b.id!=none && (a.id==none\
    \ || a.value<b.value ||\n               (a.value==b.value && b.id<a.id)) ? b :\
    \ a;\n    }\n    static W abs(W v) { return v<0?-v:v; }\n    static W value(Box\
    \ b,Point p,Metric m) {\n        const W x=abs(W(p.x)-std::clamp(p.x,b.xl,b.xr));\n\
    \        const W y=abs(W(p.y)-std::clamp(p.y,b.yl,b.yr));\n        return (m==Metric::manhattan?x+y:std::max(x,y))+b.w;\n\
    \    }\n    static void relax(std::optional<Answer>& r,std::span<const Box> s,Point\
    \ p,Id id,Metric m) {\n        if(id==none) return;\n        const auto b=s[id];\n\
    \        const W x=value(b,p,m);\n        if(!r || x<r->score || (x==r->score\
    \ && id<r->segment))\n            r=Answer{x,id,{std::clamp(p.x,b.xl,b.xr),std::clamp(p.y,b.yl,b.yr)}};\n\
    \    }\n\n    class Tree {\n        struct Node { Box box; Id l,r,first=none,second=none,min_id=none;\
    \ };\n        std::span<const Box> s_;\n        std::vector<Id> x_,y_,scratch_;\n\
    \        std::vector<bool> in_left_;\n        std::vector<Node> t_;\n\n      \
    \  W center(Id i,bool y) const {\n            const auto b=s_[i];\n          \
    \  return y?W(b.yl)+b.yr:W(b.xl)+b.xr;\n        }\n        Id build(Id l,Id r)\
    \ {\n            const Id id=t_.size();\n            t_.push_back({{},l,r});\n\
    \            if(r-l<=8) {\n                auto& a=t_[id];\n                a.box=s_[x_[l]];\n\
    \                a.min_id=x_[l];\n                for(Id j=l+1;j<r;++j) {\n  \
    \                  auto b=s_[x_[j]];\n                    a.box={std::min(a.box.xl,b.xl),std::min(a.box.yl,b.yl),\n\
    \                           std::max(a.box.xr,b.xr),std::max(a.box.yr,b.yr),std::min(a.box.w,b.w)};\n\
    \                    a.min_id=std::min(a.min_id,x_[j]);\n                }\n \
    \               return id;\n            }\n            const Id mid=l+(r-l)/2;\n\
    \            const bool y_axis=center(y_[r-1],true)-center(y_[l],true)>\n    \
    \            center(x_[r-1],false)-center(x_[l],false);\n            const auto&\
    \ split=y_axis?y_:x_;\n            auto& other=y_axis?x_:y_;\n            for(Id\
    \ j=l;j<r;++j) in_left_[split[j]]=j<mid;\n            Id a=l,b=mid;\n        \
    \    for(Id j=l;j<r;++j) {\n                const Id k=other[j];\n           \
    \     scratch_[in_left_[k]?a++:b++]=k;\n            }\n            std::copy(scratch_.begin()+l,scratch_.begin()+r,other.begin()+l);\n\
    \            const Id L=build(l,mid),R=build(mid,r);\n            const auto A=t_[L].box,B=t_[R].box;\n\
    \            t_[id]={{std::min(A.xl,B.xl),std::min(A.yl,B.yl),\n             \
    \        std::max(A.xr,B.xr),std::max(A.yr,B.yr),std::min(A.w,B.w)},\n       \
    \             l,r,L,R,std::min(t_[L].min_id,t_[R].min_id)};\n            return\
    \ id;\n        }\n\n    public:\n        explicit Tree(std::span<const Box> boxes)\
    \ : s_(boxes),x_(s_.size()),y_(s_.size()),\n            scratch_(s_.size()),in_left_(s_.size())\
    \ {\n            std::iota(x_.begin(),x_.end(),Id(0));\n            std::iota(y_.begin(),y_.end(),Id(0));\n\
    \            for(bool y:{false,true}) {\n                auto& a=y?y_:x_;\n  \
    \              std::sort(a.begin(),a.end(),[&](Id i,Id j) {\n                \
    \    return std::pair{center(i,y),i}<std::pair{center(j,y),j};\n             \
    \   });\n            }\n            if (!s_.empty()) build(0,s_.size());\n   \
    \         std::vector<Id>().swap(y_);\n            std::vector<Id>().swap(scratch_);\n\
    \            std::vector<bool>().swap(in_left_);\n        }\n\n        bool ask(Point\
    \ p,Metric mode,std::size_t& budget,std::optional<Answer>& out) const {\n    \
    \        if(t_.empty())return true;\n            const auto visit=[&](auto&& self,Id\
    \ u,W bound)->bool {\n                if(!budget) return false;\n            \
    \    --budget;\n                const auto& a=t_[u];\n                if(out&&(bound>out->score||(bound==out->score&&a.min_id>=out->segment)))\n\
    \                    return true;\n                if(a.first==none) {\n     \
    \               const auto n=a.r-a.l;\n                    if(budget<n) return\
    \ false;\n                    budget-=n;\n                    for(Id j=a.l;j<a.r;++j)relax(out,s_,p,x_[j],mode);\n\
    \                    return true;\n                }\n                const W\
    \ x=value(t_[a.first].box,p,mode),y=value(t_[a.second].box,p,mode);\n        \
    \        if(x<=y) return self(self,a.first,x)&&self(self,a.second,y);\n      \
    \          return self(self,a.second,y)&&self(self,a.first,x);\n            };\n\
    \            return visit(visit,0,value(t_[0].box,p,mode));\n        }\n    };\n\
    \n    static void sweep(std::span<const Box> boxes,std::span<const Point> query,Metric\
    \ mode,\n                      std::span<std::optional<Answer>> out) {\n     \
    \   const Id n=boxes.size(), q=query.size();\n        if(!n||!q) return;\n   \
    \     const bool cheb=mode==Metric::chebyshev;\n        const auto transformed=[&](Point\
    \ p) {\n            return cheb?std::pair{W(p.x)+p.y,W(p.x)-p.y}:std::pair{W(p.x),W(p.y)};\n\
    \        };\n        // Closest foot outside the projection interval is an endpoint.\n\
    \        for(int sx:{1,-1})for(int sy:{1,-1}) {\n            struct Event { W\
    \ x,y; Id id; bool query; };\n            std::vector<Event> events;\n       \
    \     std::vector<W> ys;\n            events.reserve(2*n+q);ys.reserve(2*n);\n\
    \            for(Id i=0;i<n;++i) for(Point p:{Point{boxes[i].xl,boxes[i].yl},\n\
    \                                          Point{boxes[i].xr,boxes[i].yr}}) {\n\
    \                auto [x,y]=transformed(p);\n                events.push_back({sx*x,sy*y,i,false});ys.push_back(sy*y);\n\
    \            }\n            for(Id i=0;i<q;++i) {\n                auto [x,y]=transformed(query[i]);events.push_back({sx*x,sy*y,i,true});\n\
    \            }\n            std::sort(events.begin(),events.end(),[](auto a,auto\
    \ b) {\n                return std::tie(a.x,a.query)<std::tie(b.x,b.query);\n\
    \            });\n            std::sort(ys.begin(),ys.end());\n            ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \            std::vector<Key> bit(ys.size()+1);\n            for(auto [x,y,id,is_query]:events)\
    \ {\n                Id i=std::upper_bound(ys.begin(),ys.end(),y)-ys.begin();\n\
    \                if(is_query) {\n                    Key got;\n              \
    \      for(;i;i&=i-1)got=best(got,bit[i]);\n                    relax(out[id],boxes,query[id],got.id,mode);\n\
    \                } else {\n                    Key k{x+y-W(cheb?2:1)*boxes[id].w,id};\n\
    \                    for(;i<bit.size();i+=i&(Id(0)-i))bit[i]=best(bit[i],k);\n\
    \                }\n            }\n        }\n        // The perpendicular foot\
    \ is available when the query projection is inside.\n        for(bool vertical:{false,true})\
    \ {\n            const auto along=[&](Point p){return vertical?p.y:p.x;};\n  \
    \          const auto across=[&](Point p){return vertical?p.x:p.y;};\n       \
    \     const auto height=[&](Id i){return vertical?boxes[i].xl:boxes[i].yl;};\n\
    \            std::vector<Id> order;\n            for(Id i=0;i<n;++i)\n       \
    \         if(vertical?boxes[i].yl<boxes[i].yr:boxes[i].xl<boxes[i].xr)order.push_back(i);\n\
    \            if(order.empty()) continue;\n            std::sort(order.begin(),order.end(),[&](Id\
    \ a,Id b){return height(a)<height(b);});\n            std::vector<I> axis;\n \
    \           axis.reserve(q);\n            for(Point p:query) axis.push_back(along(p));\n\
    \            std::sort(axis.begin(),axis.end());\n            axis.erase(std::unique(axis.begin(),axis.end()),axis.end());\n\
    \            std::vector<Id> iq(q),ix(q);\n            std::iota(iq.begin(),iq.end(),Id(0));\n\
    \            std::sort(iq.begin(),iq.end(),[&](Id a,Id b){return across(query[a])<across(query[b]);});\n\
    \            const Id base=axis.size();\n            for(Id i=0;i<q;++i) ix[i]=std::lower_bound(axis.begin(),axis.end(),along(query[i]))-axis.begin();\n\
    \            for(int sign:{1,-1}) {\n                std::vector<Key> tag(2*base);\n\
    \                Id j=0;\n                for(Id i:iq) {\n                   \
    \ const I at=across(query[i]);\n                    while(j<order.size()&&(sign>0?height(order[j])<=at:height(order[j])>=at))\
    \ {\n                        const Id k=order[j++];\n                        const\
    \ auto v=boxes[k];\n                        const I l=vertical?v.yl:v.xl,r=vertical?v.yr:v.xr;\n\
    \                        Id a=base+(std::lower_bound(axis.begin(),axis.end(),l)-axis.begin());\n\
    \                        Id b=base+(std::upper_bound(axis.begin(),axis.end(),r)-axis.begin());\n\
    \                        const Key z{W(sign)*height(k)-v.w,k};\n             \
    \           for(;a<b;a/=2,b/=2) {\n                            if(a%2){tag[a]=best(tag[a],z);++a;}\n\
    \                            if(b%2){--b;tag[b]=best(tag[b],z);}\n           \
    \             }\n                    }\n                    Key z;\n         \
    \           for(Id k=base+ix[i];k;k/=2)z=best(z,tag[k]);\n                   \
    \ relax(out[i],boxes,query[i],z.id,mode);\n                }\n               \
    \ std::reverse(order.begin(),order.end());\n                std::reverse(iq.begin(),iq.end());\n\
    \            }\n        }\n    }\n\npublic:\n    static Result solve(std::span<const\
    \ Segment> inputs,std::span<const Point> queries,Metric mode,\n              \
    \          Options options) {\n        if (mode!=Metric::manhattan && mode!=Metric::chebyshev)\n\
    \            throw std::invalid_argument(\"invalid orthogonal segment metric\"\
    );\n        if (options.backend!=Backend::automatic && options.backend!=Backend::direct\
    \ &&\n            options.backend!=Backend::sweep && options.backend!=Backend::box_tree)\n\
    \            throw std::invalid_argument(\"invalid orthogonal segment backend\"\
    );\n        constexpr Id ceiling=std::numeric_limits<std::ptrdiff_t>::max();\n\
    \        if (inputs.size()>ceiling/3 || queries.size()>ceiling/3)\n          \
    \  throw std::length_error(\"orthogonal segment nearest size\");\n        std::vector<Box>\
    \ boxes;\n        boxes.reserve(inputs.size());\n        for (const auto& s:inputs)\
    \ {\n            if(s.a.x!=s.b.x&&s.a.y!=s.b.y)\n                throw std::invalid_argument(\"\
    non-axis-aligned segment\");\n            boxes.push_back({std::min(s.a.x,s.b.x),std::min(s.a.y,s.b.y),\n\
    \                             std::max(s.a.x,s.b.x),std::max(s.a.y,s.b.y),s.weight});\n\
    \        }\n        Result out{std::vector<std::optional<Answer>>(queries.size())};\n\
    \        if(boxes.empty()||queries.empty()) return out;\n        if(options.backend==Backend::direct\
    \ ||\n            (options.backend==Backend::automatic && boxes.size()<=options.direct_budget/queries.size()))\
    \ {\n            for(Id j=0;j<queries.size();++j)\n                for(Id i=0;i<boxes.size();++i)\
    \ relax(out.at[j],boxes,queries[j],i,mode);\n            return out;\n       \
    \ }\n        if(options.backend!=Backend::sweep) {\n            const Tree tree(boxes);\n\
    \            constexpr Id lim=std::numeric_limits<Id>::max();\n            const\
    \ auto sat=[=](Id a,Id b){return b&&a>lim/b?lim:a*b;};\n            const Id n=boxes.size()+queries.size();\n\
    \            const Id scale=sat(n,std::bit_width(n));\n            const Id start_budget=sat(scale,2);\n\
    \            const bool calibrate=options.backend==Backend::automatic&&!options.tree_budget;\n\
    \            Id budget=options.backend==Backend::box_tree?lim:\n             \
    \   options.tree_budget?options.tree_budget:start_budget;\n            constexpr\
    \ Id sample=32;\n            for(;out.tree_queries<queries.size();) {\n      \
    \          if(options.backend==Backend::box_tree) budget=lim;\n              \
    \  if(!tree.ask(queries[out.tree_queries],mode,budget,out.at[out.tree_queries]))\
    \ {\n                    out.at[out.tree_queries].reset();\n                 \
    \   break;\n                }\n                ++out.tree_queries;\n         \
    \       if(calibrate && out.tree_queries==sample && queries.size()>sample) {\n\
    \                    const Id spent=start_budget-budget;\n                   \
    \ const Id hard_cap=sat(scale,32);\n                    const Id per_query=spent/sample+(spent%sample!=0);\n\
    \                    if(per_query>hard_cap/queries.size()) break;\n          \
    \          const Id estimate=sat(sat(per_query,queries.size()),2);\n         \
    \           budget=std::min(hard_cap,std::max(start_budget,estimate))-spent;\n\
    \                }\n            }\n        }\n        if(out.tree_queries<queries.size())\
    \ {\n            auto tail=queries.subspan(out.tree_queries);\n            sweep(boxes,tail,mode,std::span(out.at).subspan(out.tree_queries));\n\
    \            out.sweep_queries=tail.size();\n        }\n        return out;\n\
    \    }\n\n    static Result solve(std::span<const Segment> inputs,std::span<const\
    \ Point> queries,\n                        Metric mode=Metric::manhattan) {\n\
    \        return solve(inputs,queries,mode,Options{});\n    }\n};\n\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalSegmentNearest.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentNearest.hpp.html\n\
    #include \"../../daily/geometry/IntegerGeometry.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n\
    class OrthogonalSegmentNearest {\npublic:\n    using Point = eez::daily::IntPoint;\n\
    \    using Cost = __int128_t;\n    struct Segment { Point a,b; std::int64_t weight=0;\
    \ };\n    enum class Metric { manhattan, chebyshev };\n    enum class Backend\
    \ { automatic, direct, sweep, box_tree };\n    struct Options {\n        Backend\
    \ backend=Backend::automatic;\n        std::size_t direct_budget=500'000;\n  \
    \      // Zero selects the guarded automatic budget, not an unlimited tree.\n\
    \        std::size_t tree_budget=0;\n    };\n    struct Answer {\n        Cost\
    \ score;\n        std::size_t segment;\n        Point point;\n        bool operator==(const\
    \ Answer&) const = default;\n    };\n    struct Result {\n        std::vector<std::optional<Answer>>\
    \ at;\n        std::size_t tree_queries=0;\n        std::size_t sweep_queries=0;\n\
    \    };\n\nprivate:\n    using I = std::int64_t;\n    using Id = std::size_t;\n\
    \    using W = Cost;\n    static constexpr Id none=std::numeric_limits<Id>::max();\n\
    \    struct Box { I xl,yl,xr,yr,w; };\n    struct Key { W value=0; Id id=none;\
    \ };\n\n    static Key best(Key a,Key b) {\n        return b.id!=none && (a.id==none\
    \ || a.value<b.value ||\n               (a.value==b.value && b.id<a.id)) ? b :\
    \ a;\n    }\n    static W abs(W v) { return v<0?-v:v; }\n    static W value(Box\
    \ b,Point p,Metric m) {\n        const W x=abs(W(p.x)-std::clamp(p.x,b.xl,b.xr));\n\
    \        const W y=abs(W(p.y)-std::clamp(p.y,b.yl,b.yr));\n        return (m==Metric::manhattan?x+y:std::max(x,y))+b.w;\n\
    \    }\n    static void relax(std::optional<Answer>& r,std::span<const Box> s,Point\
    \ p,Id id,Metric m) {\n        if(id==none) return;\n        const auto b=s[id];\n\
    \        const W x=value(b,p,m);\n        if(!r || x<r->score || (x==r->score\
    \ && id<r->segment))\n            r=Answer{x,id,{std::clamp(p.x,b.xl,b.xr),std::clamp(p.y,b.yl,b.yr)}};\n\
    \    }\n\n    class Tree {\n        struct Node { Box box; Id l,r,first=none,second=none,min_id=none;\
    \ };\n        std::span<const Box> s_;\n        std::vector<Id> x_,y_,scratch_;\n\
    \        std::vector<bool> in_left_;\n        std::vector<Node> t_;\n\n      \
    \  W center(Id i,bool y) const {\n            const auto b=s_[i];\n          \
    \  return y?W(b.yl)+b.yr:W(b.xl)+b.xr;\n        }\n        Id build(Id l,Id r)\
    \ {\n            const Id id=t_.size();\n            t_.push_back({{},l,r});\n\
    \            if(r-l<=8) {\n                auto& a=t_[id];\n                a.box=s_[x_[l]];\n\
    \                a.min_id=x_[l];\n                for(Id j=l+1;j<r;++j) {\n  \
    \                  auto b=s_[x_[j]];\n                    a.box={std::min(a.box.xl,b.xl),std::min(a.box.yl,b.yl),\n\
    \                           std::max(a.box.xr,b.xr),std::max(a.box.yr,b.yr),std::min(a.box.w,b.w)};\n\
    \                    a.min_id=std::min(a.min_id,x_[j]);\n                }\n \
    \               return id;\n            }\n            const Id mid=l+(r-l)/2;\n\
    \            const bool y_axis=center(y_[r-1],true)-center(y_[l],true)>\n    \
    \            center(x_[r-1],false)-center(x_[l],false);\n            const auto&\
    \ split=y_axis?y_:x_;\n            auto& other=y_axis?x_:y_;\n            for(Id\
    \ j=l;j<r;++j) in_left_[split[j]]=j<mid;\n            Id a=l,b=mid;\n        \
    \    for(Id j=l;j<r;++j) {\n                const Id k=other[j];\n           \
    \     scratch_[in_left_[k]?a++:b++]=k;\n            }\n            std::copy(scratch_.begin()+l,scratch_.begin()+r,other.begin()+l);\n\
    \            const Id L=build(l,mid),R=build(mid,r);\n            const auto A=t_[L].box,B=t_[R].box;\n\
    \            t_[id]={{std::min(A.xl,B.xl),std::min(A.yl,B.yl),\n             \
    \        std::max(A.xr,B.xr),std::max(A.yr,B.yr),std::min(A.w,B.w)},\n       \
    \             l,r,L,R,std::min(t_[L].min_id,t_[R].min_id)};\n            return\
    \ id;\n        }\n\n    public:\n        explicit Tree(std::span<const Box> boxes)\
    \ : s_(boxes),x_(s_.size()),y_(s_.size()),\n            scratch_(s_.size()),in_left_(s_.size())\
    \ {\n            std::iota(x_.begin(),x_.end(),Id(0));\n            std::iota(y_.begin(),y_.end(),Id(0));\n\
    \            for(bool y:{false,true}) {\n                auto& a=y?y_:x_;\n  \
    \              std::sort(a.begin(),a.end(),[&](Id i,Id j) {\n                \
    \    return std::pair{center(i,y),i}<std::pair{center(j,y),j};\n             \
    \   });\n            }\n            if (!s_.empty()) build(0,s_.size());\n   \
    \         std::vector<Id>().swap(y_);\n            std::vector<Id>().swap(scratch_);\n\
    \            std::vector<bool>().swap(in_left_);\n        }\n\n        bool ask(Point\
    \ p,Metric mode,std::size_t& budget,std::optional<Answer>& out) const {\n    \
    \        if(t_.empty())return true;\n            const auto visit=[&](auto&& self,Id\
    \ u,W bound)->bool {\n                if(!budget) return false;\n            \
    \    --budget;\n                const auto& a=t_[u];\n                if(out&&(bound>out->score||(bound==out->score&&a.min_id>=out->segment)))\n\
    \                    return true;\n                if(a.first==none) {\n     \
    \               const auto n=a.r-a.l;\n                    if(budget<n) return\
    \ false;\n                    budget-=n;\n                    for(Id j=a.l;j<a.r;++j)relax(out,s_,p,x_[j],mode);\n\
    \                    return true;\n                }\n                const W\
    \ x=value(t_[a.first].box,p,mode),y=value(t_[a.second].box,p,mode);\n        \
    \        if(x<=y) return self(self,a.first,x)&&self(self,a.second,y);\n      \
    \          return self(self,a.second,y)&&self(self,a.first,x);\n            };\n\
    \            return visit(visit,0,value(t_[0].box,p,mode));\n        }\n    };\n\
    \n    static void sweep(std::span<const Box> boxes,std::span<const Point> query,Metric\
    \ mode,\n                      std::span<std::optional<Answer>> out) {\n     \
    \   const Id n=boxes.size(), q=query.size();\n        if(!n||!q) return;\n   \
    \     const bool cheb=mode==Metric::chebyshev;\n        const auto transformed=[&](Point\
    \ p) {\n            return cheb?std::pair{W(p.x)+p.y,W(p.x)-p.y}:std::pair{W(p.x),W(p.y)};\n\
    \        };\n        // Closest foot outside the projection interval is an endpoint.\n\
    \        for(int sx:{1,-1})for(int sy:{1,-1}) {\n            struct Event { W\
    \ x,y; Id id; bool query; };\n            std::vector<Event> events;\n       \
    \     std::vector<W> ys;\n            events.reserve(2*n+q);ys.reserve(2*n);\n\
    \            for(Id i=0;i<n;++i) for(Point p:{Point{boxes[i].xl,boxes[i].yl},\n\
    \                                          Point{boxes[i].xr,boxes[i].yr}}) {\n\
    \                auto [x,y]=transformed(p);\n                events.push_back({sx*x,sy*y,i,false});ys.push_back(sy*y);\n\
    \            }\n            for(Id i=0;i<q;++i) {\n                auto [x,y]=transformed(query[i]);events.push_back({sx*x,sy*y,i,true});\n\
    \            }\n            std::sort(events.begin(),events.end(),[](auto a,auto\
    \ b) {\n                return std::tie(a.x,a.query)<std::tie(b.x,b.query);\n\
    \            });\n            std::sort(ys.begin(),ys.end());\n            ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \            std::vector<Key> bit(ys.size()+1);\n            for(auto [x,y,id,is_query]:events)\
    \ {\n                Id i=std::upper_bound(ys.begin(),ys.end(),y)-ys.begin();\n\
    \                if(is_query) {\n                    Key got;\n              \
    \      for(;i;i&=i-1)got=best(got,bit[i]);\n                    relax(out[id],boxes,query[id],got.id,mode);\n\
    \                } else {\n                    Key k{x+y-W(cheb?2:1)*boxes[id].w,id};\n\
    \                    for(;i<bit.size();i+=i&(Id(0)-i))bit[i]=best(bit[i],k);\n\
    \                }\n            }\n        }\n        // The perpendicular foot\
    \ is available when the query projection is inside.\n        for(bool vertical:{false,true})\
    \ {\n            const auto along=[&](Point p){return vertical?p.y:p.x;};\n  \
    \          const auto across=[&](Point p){return vertical?p.x:p.y;};\n       \
    \     const auto height=[&](Id i){return vertical?boxes[i].xl:boxes[i].yl;};\n\
    \            std::vector<Id> order;\n            for(Id i=0;i<n;++i)\n       \
    \         if(vertical?boxes[i].yl<boxes[i].yr:boxes[i].xl<boxes[i].xr)order.push_back(i);\n\
    \            if(order.empty()) continue;\n            std::sort(order.begin(),order.end(),[&](Id\
    \ a,Id b){return height(a)<height(b);});\n            std::vector<I> axis;\n \
    \           axis.reserve(q);\n            for(Point p:query) axis.push_back(along(p));\n\
    \            std::sort(axis.begin(),axis.end());\n            axis.erase(std::unique(axis.begin(),axis.end()),axis.end());\n\
    \            std::vector<Id> iq(q),ix(q);\n            std::iota(iq.begin(),iq.end(),Id(0));\n\
    \            std::sort(iq.begin(),iq.end(),[&](Id a,Id b){return across(query[a])<across(query[b]);});\n\
    \            const Id base=axis.size();\n            for(Id i=0;i<q;++i) ix[i]=std::lower_bound(axis.begin(),axis.end(),along(query[i]))-axis.begin();\n\
    \            for(int sign:{1,-1}) {\n                std::vector<Key> tag(2*base);\n\
    \                Id j=0;\n                for(Id i:iq) {\n                   \
    \ const I at=across(query[i]);\n                    while(j<order.size()&&(sign>0?height(order[j])<=at:height(order[j])>=at))\
    \ {\n                        const Id k=order[j++];\n                        const\
    \ auto v=boxes[k];\n                        const I l=vertical?v.yl:v.xl,r=vertical?v.yr:v.xr;\n\
    \                        Id a=base+(std::lower_bound(axis.begin(),axis.end(),l)-axis.begin());\n\
    \                        Id b=base+(std::upper_bound(axis.begin(),axis.end(),r)-axis.begin());\n\
    \                        const Key z{W(sign)*height(k)-v.w,k};\n             \
    \           for(;a<b;a/=2,b/=2) {\n                            if(a%2){tag[a]=best(tag[a],z);++a;}\n\
    \                            if(b%2){--b;tag[b]=best(tag[b],z);}\n           \
    \             }\n                    }\n                    Key z;\n         \
    \           for(Id k=base+ix[i];k;k/=2)z=best(z,tag[k]);\n                   \
    \ relax(out[i],boxes,query[i],z.id,mode);\n                }\n               \
    \ std::reverse(order.begin(),order.end());\n                std::reverse(iq.begin(),iq.end());\n\
    \            }\n        }\n    }\n\npublic:\n    static Result solve(std::span<const\
    \ Segment> inputs,std::span<const Point> queries,Metric mode,\n              \
    \          Options options) {\n        if (mode!=Metric::manhattan && mode!=Metric::chebyshev)\n\
    \            throw std::invalid_argument(\"invalid orthogonal segment metric\"\
    );\n        if (options.backend!=Backend::automatic && options.backend!=Backend::direct\
    \ &&\n            options.backend!=Backend::sweep && options.backend!=Backend::box_tree)\n\
    \            throw std::invalid_argument(\"invalid orthogonal segment backend\"\
    );\n        constexpr Id ceiling=std::numeric_limits<std::ptrdiff_t>::max();\n\
    \        if (inputs.size()>ceiling/3 || queries.size()>ceiling/3)\n          \
    \  throw std::length_error(\"orthogonal segment nearest size\");\n        std::vector<Box>\
    \ boxes;\n        boxes.reserve(inputs.size());\n        for (const auto& s:inputs)\
    \ {\n            if(s.a.x!=s.b.x&&s.a.y!=s.b.y)\n                throw std::invalid_argument(\"\
    non-axis-aligned segment\");\n            boxes.push_back({std::min(s.a.x,s.b.x),std::min(s.a.y,s.b.y),\n\
    \                             std::max(s.a.x,s.b.x),std::max(s.a.y,s.b.y),s.weight});\n\
    \        }\n        Result out{std::vector<std::optional<Answer>>(queries.size())};\n\
    \        if(boxes.empty()||queries.empty()) return out;\n        if(options.backend==Backend::direct\
    \ ||\n            (options.backend==Backend::automatic && boxes.size()<=options.direct_budget/queries.size()))\
    \ {\n            for(Id j=0;j<queries.size();++j)\n                for(Id i=0;i<boxes.size();++i)\
    \ relax(out.at[j],boxes,queries[j],i,mode);\n            return out;\n       \
    \ }\n        if(options.backend!=Backend::sweep) {\n            const Tree tree(boxes);\n\
    \            constexpr Id lim=std::numeric_limits<Id>::max();\n            const\
    \ auto sat=[=](Id a,Id b){return b&&a>lim/b?lim:a*b;};\n            const Id n=boxes.size()+queries.size();\n\
    \            const Id scale=sat(n,std::bit_width(n));\n            const Id start_budget=sat(scale,2);\n\
    \            const bool calibrate=options.backend==Backend::automatic&&!options.tree_budget;\n\
    \            Id budget=options.backend==Backend::box_tree?lim:\n             \
    \   options.tree_budget?options.tree_budget:start_budget;\n            constexpr\
    \ Id sample=32;\n            for(;out.tree_queries<queries.size();) {\n      \
    \          if(options.backend==Backend::box_tree) budget=lim;\n              \
    \  if(!tree.ask(queries[out.tree_queries],mode,budget,out.at[out.tree_queries]))\
    \ {\n                    out.at[out.tree_queries].reset();\n                 \
    \   break;\n                }\n                ++out.tree_queries;\n         \
    \       if(calibrate && out.tree_queries==sample && queries.size()>sample) {\n\
    \                    const Id spent=start_budget-budget;\n                   \
    \ const Id hard_cap=sat(scale,32);\n                    const Id per_query=spent/sample+(spent%sample!=0);\n\
    \                    if(per_query>hard_cap/queries.size()) break;\n          \
    \          const Id estimate=sat(sat(per_query,queries.size()),2);\n         \
    \           budget=std::min(hard_cap,std::max(start_budget,estimate))-spent;\n\
    \                }\n            }\n        }\n        if(out.tree_queries<queries.size())\
    \ {\n            auto tail=queries.subspan(out.tree_queries);\n            sweep(boxes,tail,mode,std::span(out.at).subspan(out.tree_queries));\n\
    \            out.sweep_queries=tail.size();\n        }\n        return out;\n\
    \    }\n\n    static Result solve(std::span<const Segment> inputs,std::span<const\
    \ Point> queries,\n                        Metric mode=Metric::manhattan) {\n\
    \        return solve(inputs,queries,mode,Options{});\n    }\n};\n\n} // namespace\
    \ eez::fast\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: fast/geometry/OrthogonalSegmentNearest.hpp
  requiredBy:
  - benchmarks/orthogonal_segment_nearest.cpp
  - tests/orthogonal_segment_nearest.cpp
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/OrthogonalSegmentNearest.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u8EF8\u5E73\u884C\u7DDA\u5206\u3078\u306E\u6700\u8FD1\
  \u8DDD\u96E2"
---

## 問題

符号付き重み $w_i$ が付いた水平・垂直線分 $S_i$ と、問い合わせ点 $p_j$ が与えられる。各点について

$$
\min_i \left(w_i+\min_{x\in S_i}d(p_j,x)\right)
$$

と、それを達成する線分・線分上の点を求める。距離 $d$ はマンハッタン距離（$L_1$）またはチェビシェフ距離（$L_\infty$）を選べる。例えば、候補の線分ごとに利用費が異なるとき、移動距離と利用費の合計を多くの出発点について求められる。

線分は両端点を含み、重なり・交差・長さ0を許す。入力時の端点順は問わない。

## API

`eez::fast::OrthogonalSegmentNearest` の型と関数を使う。

| 項目 | 意味 |
| --- | --- |
| `Segment{a,b,weight}` | 2個の `Point{x,y}` と重み。座標・重みは符号付き64ビット。重みの既定値は0。 |
| `solve(segments,queries,metric[,options])` | 入力順にまとめて回答する。距離の既定値は `Metric::manhattan`。 |
| `Metric::chebyshev` | チェビシェフ距離を選ぶ。 |
| `result.at[j]` | 問い合わせ $j$ の `optional<Answer>`。線分がない場合は `std::nullopt`。 |
| `answer.score, segment, point` | 費用の最小値（符号付き128ビット）、線分の0始まりの番号、線分上で最小値を達成する点。 |
| `Options{backend,direct_budget,tree_budget}` | 計算方式（既定 `automatic`）、自動選択で全探索を使う比較回数上限（既定50万）、木の明示的な探索予算（既定0）。 |
| `result.tree_queries, sweep_queries` | 空間木・走査で確定した問い合わせ数。全探索では両方0。 |

同じ最小値を達成する線分が複数あれば、元の配列で最初の線分を選ぶ。返す点は問い合わせ座標をその線分上に収めた点であり、最小値を達成する点が複数あっても一意に決まる。斜めの線分は `std::invalid_argument`。

## 計算量

線分が $N$ 本、問い合わせが $Q$ 個で、$K=N+Q$。

| `Backend` | 時間 | 主な使い所 |
| --- | --- | --- |
| `sweep` | $O(K\log K)$ | 広い問い合わせや線分が重なり合うときも上界がほしい |
| `direct` | $O(NQ+K)$ | 問い合わせ・線分が少ない |
| `box_tree` | $N\ge2$ で $O(N\log N+NQ+K)$ | 短い線分に対して、局所的な問い合わせが多い |
| `automatic` | 既定では $O(K\log K)$ | 入力の分布が分からない |

どの方式も、出力込みの領域は $O(K)$。$K\le1$ では定数時間・領域。`box_tree` で $N\le1$ の場合、前処理は定数時間で、全回答に $O(Q)$ 時間。

`automatic` はまず線分数と問い合わせ数の積から全探索を候補にする。積が上限を超えると空間木を試し、先頭の最大32問の探索量を目安に予算を調整する。上限に達しても確定済みの答えは再計算せず、未確定分だけを走査に渡す。予算には木のノード訪問と葉にある線分の比較を含む。予算0は既定の自動調整を表し、全探索・木の予算を手動で大きくすると、既定の計算量上界を越えうる。探索予算は正しさに影響しない。

## 仕組み

線分上の最近点として、端点または垂線の足を選べる。

- **端点**：問い合わせを基準に平面を4象限に分ける。各象限では重み付きマンハッタン距離の最小化を線形式の最大値に変換し、座標順の走査と Fenwick 木で求める。チェビシェフ距離の場合は $(x+y,x-y)$ に変換し、距離と重みをともに2倍して比較する。
- **垂線の足**：例えば水平線分では、問い合わせの $x$ 座標が線分の区間に入るものから、高さの差と重みの和が最小のものを探す。高さ順の正逆2回の走査で、区間の最大値更新・1点の問い合わせにできる。垂直線分も同様。

空間木は、節点の包囲長方形までの距離に、配下の最小重みを足したものを費用の下界に使う。負の重みでも枝刈りは厳密。

## 使用例

~~~cpp
#include "fast/geometry/OrthogonalSegmentNearest.hpp"
#include <cassert>
#include <vector>

int main() {
    using Nearest = eez::fast::OrthogonalSegmentNearest;
    const std::vector<Nearest::Segment> segments{
        { {0,0}, {5,0}, 3 },
        { {2,3}, {2,7}, -2 },
    };
    const std::vector<Nearest::Point> queries{ {4,4}, {0,1} };
    const auto r = Nearest::solve(segments, queries);
    assert(r.at[0] && r.at[0]->score == 0 && r.at[0]->segment == 1);
    assert(r.at[0]->point.x == 2 && r.at[0]->point.y == 4);
    assert(r.at[1] && r.at[1]->score == 2);
}
~~~

## 計測

チェビシェフ距離について、同じ問い合わせを4方式で処理し、全方式の答えが一致することを確認した。前処理込み、GCC `-O3 -mno-avx -mno-avx2`、5回の中央値（ms）。

| 入力 | $N$ | $Q$ | 全探索 | 空間木 | 走査 | 自動 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 長い水平・垂直線分の混在 | 8,500 | 9,000 | 544.42 | 55.86 | 61.86 | 56.57 |
| 短い線分 | 16,000 | 8,000 | 841.13 | 16.23 | 96.87 | 15.38 |
| 正負の重みが付いた長い線分 | 18,000 | 8,000 | 867.74 | 79.74 | 107.08 | 85.26 |
| 問い合わせが少数 | 20,000 | 12 | 1.35 | 10.28 | 71.90 | 1.32 |
| 問い合わせの垂線と交わる長い平行線分 | 9,000 | 6,200 | 315.46 | 719.45 | 29.63 | 33.81 |

短い線分では空間木のほうが速く、少数の問い合わせでは全探索が速い。最下行は空間木が苦手な構成で、自動は32問の後に走査へ切り替えた。計測用コードは `benchmarks/orthogonal_segment_nearest.cpp`。

## 参考

- [Graf・Hinrichs, A plane sweep algorithm for the all nearest neighbors problem for a set of convex planar objects](https://www.eurocg.org/tizian.cs.uni-bonn.de/EuroCG93/gh-psaan-93.pdf)
- [Song ほか, P2Seg: Distance query from point to segments](https://www.sciencedirect.com/science/article/pii/S0010448525001083)

どちらも関連研究。この実装の計算量は上記の軸平行線分・2距離への特殊化に対するもの。
