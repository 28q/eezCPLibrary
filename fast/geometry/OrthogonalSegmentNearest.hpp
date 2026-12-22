#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalSegmentNearest.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentNearest.hpp.html
#include "../../daily/geometry/IntegerGeometry.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

class OrthogonalSegmentNearest {
public:
    using Point = eez::daily::IntPoint;
    using Cost = __int128_t;
    struct Segment { Point a,b; std::int64_t weight=0; };
    enum class Metric { manhattan, chebyshev };
    enum class Backend { automatic, direct, sweep, box_tree };
    struct Options {
        Backend backend=Backend::automatic;
        std::size_t direct_budget=500'000;
        // Zero selects the guarded automatic budget, not an unlimited tree.
        std::size_t tree_budget=0;
    };
    struct Answer {
        Cost score;
        std::size_t segment;
        Point point;
        bool operator==(const Answer&) const = default;
    };
    struct Result {
        std::vector<std::optional<Answer>> at;
        std::size_t tree_queries=0;
        std::size_t sweep_queries=0;
    };

private:
    using I = std::int64_t;
    using Id = std::size_t;
    using W = Cost;
    static constexpr Id none=std::numeric_limits<Id>::max();
    struct Box { I xl,yl,xr,yr,w; };
    struct Key { W value=0; Id id=none; };

    static Key best(Key a,Key b) {
        return b.id!=none && (a.id==none || a.value<b.value ||
               (a.value==b.value && b.id<a.id)) ? b : a;
    }
    static W abs(W v) { return v<0?-v:v; }
    static W value(Box b,Point p,Metric m) {
        const W x=abs(W(p.x)-std::clamp(p.x,b.xl,b.xr));
        const W y=abs(W(p.y)-std::clamp(p.y,b.yl,b.yr));
        return (m==Metric::manhattan?x+y:std::max(x,y))+b.w;
    }
    static void relax(std::optional<Answer>& r,std::span<const Box> s,Point p,Id id,Metric m) {
        if(id==none) return;
        const auto b=s[id];
        const W x=value(b,p,m);
        if(!r || x<r->score || (x==r->score && id<r->segment))
            r=Answer{x,id,{std::clamp(p.x,b.xl,b.xr),std::clamp(p.y,b.yl,b.yr)}};
    }

    class Tree {
        struct Node { Box box; Id l,r,first=none,second=none,min_id=none; };
        std::span<const Box> s_;
        std::vector<Id> x_,y_,scratch_;
        std::vector<bool> in_left_;
        std::vector<Node> t_;

        W center(Id i,bool y) const {
            const auto b=s_[i];
            return y?W(b.yl)+b.yr:W(b.xl)+b.xr;
        }
        Id build(Id l,Id r) {
            const Id id=t_.size();
            t_.push_back({{},l,r});
            if(r-l<=8) {
                auto& a=t_[id];
                a.box=s_[x_[l]];
                a.min_id=x_[l];
                for(Id j=l+1;j<r;++j) {
                    auto b=s_[x_[j]];
                    a.box={std::min(a.box.xl,b.xl),std::min(a.box.yl,b.yl),
                           std::max(a.box.xr,b.xr),std::max(a.box.yr,b.yr),std::min(a.box.w,b.w)};
                    a.min_id=std::min(a.min_id,x_[j]);
                }
                return id;
            }
            const Id mid=l+(r-l)/2;
            const bool y_axis=center(y_[r-1],true)-center(y_[l],true)>
                center(x_[r-1],false)-center(x_[l],false);
            const auto& split=y_axis?y_:x_;
            auto& other=y_axis?x_:y_;
            for(Id j=l;j<r;++j) in_left_[split[j]]=j<mid;
            Id a=l,b=mid;
            for(Id j=l;j<r;++j) {
                const Id k=other[j];
                scratch_[in_left_[k]?a++:b++]=k;
            }
            std::copy(scratch_.begin()+l,scratch_.begin()+r,other.begin()+l);
            const Id L=build(l,mid),R=build(mid,r);
            const auto A=t_[L].box,B=t_[R].box;
            t_[id]={{std::min(A.xl,B.xl),std::min(A.yl,B.yl),
                     std::max(A.xr,B.xr),std::max(A.yr,B.yr),std::min(A.w,B.w)},
                    l,r,L,R,std::min(t_[L].min_id,t_[R].min_id)};
            return id;
        }

    public:
        explicit Tree(std::span<const Box> boxes) : s_(boxes),x_(s_.size()),y_(s_.size()),
            scratch_(s_.size()),in_left_(s_.size()) {
            std::iota(x_.begin(),x_.end(),Id(0));
            std::iota(y_.begin(),y_.end(),Id(0));
            for(bool y:{false,true}) {
                auto& a=y?y_:x_;
                std::sort(a.begin(),a.end(),[&](Id i,Id j) {
                    return std::pair{center(i,y),i}<std::pair{center(j,y),j};
                });
            }
            if (!s_.empty()) build(0,s_.size());
            std::vector<Id>().swap(y_);
            std::vector<Id>().swap(scratch_);
            std::vector<bool>().swap(in_left_);
        }

        bool ask(Point p,Metric mode,std::size_t& budget,std::optional<Answer>& out) const {
            if(t_.empty())return true;
            const auto visit=[&](auto&& self,Id u,W bound)->bool {
                if(!budget) return false;
                --budget;
                const auto& a=t_[u];
                if(out&&(bound>out->score||(bound==out->score&&a.min_id>=out->segment)))
                    return true;
                if(a.first==none) {
                    const auto n=a.r-a.l;
                    if(budget<n) return false;
                    budget-=n;
                    for(Id j=a.l;j<a.r;++j)relax(out,s_,p,x_[j],mode);
                    return true;
                }
                const W x=value(t_[a.first].box,p,mode),y=value(t_[a.second].box,p,mode);
                if(x<=y) return self(self,a.first,x)&&self(self,a.second,y);
                return self(self,a.second,y)&&self(self,a.first,x);
            };
            return visit(visit,0,value(t_[0].box,p,mode));
        }
    };

    static void sweep(std::span<const Box> boxes,std::span<const Point> query,Metric mode,
                      std::span<std::optional<Answer>> out) {
        const Id n=boxes.size(), q=query.size();
        if(!n||!q) return;
        const bool cheb=mode==Metric::chebyshev;
        const auto transformed=[&](Point p) {
            return cheb?std::pair{W(p.x)+p.y,W(p.x)-p.y}:std::pair{W(p.x),W(p.y)};
        };
        // Closest foot outside the projection interval is an endpoint.
        for(int sx:{1,-1})for(int sy:{1,-1}) {
            struct Event { W x,y; Id id; bool query; };
            std::vector<Event> events;
            std::vector<W> ys;
            events.reserve(2*n+q);ys.reserve(2*n);
            for(Id i=0;i<n;++i) for(Point p:{Point{boxes[i].xl,boxes[i].yl},
                                          Point{boxes[i].xr,boxes[i].yr}}) {
                auto [x,y]=transformed(p);
                events.push_back({sx*x,sy*y,i,false});ys.push_back(sy*y);
            }
            for(Id i=0;i<q;++i) {
                auto [x,y]=transformed(query[i]);events.push_back({sx*x,sy*y,i,true});
            }
            std::sort(events.begin(),events.end(),[](auto a,auto b) {
                return std::tie(a.x,a.query)<std::tie(b.x,b.query);
            });
            std::sort(ys.begin(),ys.end());
            ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
            std::vector<Key> bit(ys.size()+1);
            for(auto [x,y,id,is_query]:events) {
                Id i=std::upper_bound(ys.begin(),ys.end(),y)-ys.begin();
                if(is_query) {
                    Key got;
                    for(;i;i&=i-1)got=best(got,bit[i]);
                    relax(out[id],boxes,query[id],got.id,mode);
                } else {
                    Key k{x+y-W(cheb?2:1)*boxes[id].w,id};
                    for(;i<bit.size();i+=i&(Id(0)-i))bit[i]=best(bit[i],k);
                }
            }
        }
        // The perpendicular foot is available when the query projection is inside.
        for(bool vertical:{false,true}) {
            const auto along=[&](Point p){return vertical?p.y:p.x;};
            const auto across=[&](Point p){return vertical?p.x:p.y;};
            const auto height=[&](Id i){return vertical?boxes[i].xl:boxes[i].yl;};
            std::vector<Id> order;
            for(Id i=0;i<n;++i)
                if(vertical?boxes[i].yl<boxes[i].yr:boxes[i].xl<boxes[i].xr)order.push_back(i);
            if(order.empty()) continue;
            std::sort(order.begin(),order.end(),[&](Id a,Id b){return height(a)<height(b);});
            std::vector<I> axis;
            axis.reserve(q);
            for(Point p:query) axis.push_back(along(p));
            std::sort(axis.begin(),axis.end());
            axis.erase(std::unique(axis.begin(),axis.end()),axis.end());
            std::vector<Id> iq(q),ix(q);
            std::iota(iq.begin(),iq.end(),Id(0));
            std::sort(iq.begin(),iq.end(),[&](Id a,Id b){return across(query[a])<across(query[b]);});
            const Id base=axis.size();
            for(Id i=0;i<q;++i) ix[i]=std::lower_bound(axis.begin(),axis.end(),along(query[i]))-axis.begin();
            for(int sign:{1,-1}) {
                std::vector<Key> tag(2*base);
                Id j=0;
                for(Id i:iq) {
                    const I at=across(query[i]);
                    while(j<order.size()&&(sign>0?height(order[j])<=at:height(order[j])>=at)) {
                        const Id k=order[j++];
                        const auto v=boxes[k];
                        const I l=vertical?v.yl:v.xl,r=vertical?v.yr:v.xr;
                        Id a=base+(std::lower_bound(axis.begin(),axis.end(),l)-axis.begin());
                        Id b=base+(std::upper_bound(axis.begin(),axis.end(),r)-axis.begin());
                        const Key z{W(sign)*height(k)-v.w,k};
                        for(;a<b;a/=2,b/=2) {
                            if(a%2){tag[a]=best(tag[a],z);++a;}
                            if(b%2){--b;tag[b]=best(tag[b],z);}
                        }
                    }
                    Key z;
                    for(Id k=base+ix[i];k;k/=2)z=best(z,tag[k]);
                    relax(out[i],boxes,query[i],z.id,mode);
                }
                std::reverse(order.begin(),order.end());
                std::reverse(iq.begin(),iq.end());
            }
        }
    }

public:
    static Result solve(std::span<const Segment> inputs,std::span<const Point> queries,Metric mode,
                        Options options) {
        if (mode!=Metric::manhattan && mode!=Metric::chebyshev)
            throw std::invalid_argument("invalid orthogonal segment metric");
        if (options.backend!=Backend::automatic && options.backend!=Backend::direct &&
            options.backend!=Backend::sweep && options.backend!=Backend::box_tree)
            throw std::invalid_argument("invalid orthogonal segment backend");
        constexpr Id ceiling=std::numeric_limits<std::ptrdiff_t>::max();
        if (inputs.size()>ceiling/3 || queries.size()>ceiling/3)
            throw std::length_error("orthogonal segment nearest size");
        std::vector<Box> boxes;
        boxes.reserve(inputs.size());
        for (const auto& s:inputs) {
            if(s.a.x!=s.b.x&&s.a.y!=s.b.y)
                throw std::invalid_argument("non-axis-aligned segment");
            boxes.push_back({std::min(s.a.x,s.b.x),std::min(s.a.y,s.b.y),
                             std::max(s.a.x,s.b.x),std::max(s.a.y,s.b.y),s.weight});
        }
        Result out{std::vector<std::optional<Answer>>(queries.size())};
        if(boxes.empty()||queries.empty()) return out;
        if(options.backend==Backend::direct ||
            (options.backend==Backend::automatic && boxes.size()<=options.direct_budget/queries.size())) {
            for(Id j=0;j<queries.size();++j)
                for(Id i=0;i<boxes.size();++i) relax(out.at[j],boxes,queries[j],i,mode);
            return out;
        }
        if(options.backend!=Backend::sweep) {
            const Tree tree(boxes);
            constexpr Id lim=std::numeric_limits<Id>::max();
            const auto sat=[=](Id a,Id b){return b&&a>lim/b?lim:a*b;};
            const Id n=boxes.size()+queries.size();
            const Id scale=sat(n,std::bit_width(n));
            const Id start_budget=sat(scale,2);
            const bool calibrate=options.backend==Backend::automatic&&!options.tree_budget;
            Id budget=options.backend==Backend::box_tree?lim:
                options.tree_budget?options.tree_budget:start_budget;
            constexpr Id sample=32;
            for(;out.tree_queries<queries.size();) {
                if(options.backend==Backend::box_tree) budget=lim;
                if(!tree.ask(queries[out.tree_queries],mode,budget,out.at[out.tree_queries])) {
                    out.at[out.tree_queries].reset();
                    break;
                }
                ++out.tree_queries;
                if(calibrate && out.tree_queries==sample && queries.size()>sample) {
                    const Id spent=start_budget-budget;
                    const Id hard_cap=sat(scale,32);
                    const Id per_query=spent/sample+(spent%sample!=0);
                    if(per_query>hard_cap/queries.size()) break;
                    const Id estimate=sat(sat(per_query,queries.size()),2);
                    budget=std::min(hard_cap,std::max(start_budget,estimate))-spent;
                }
            }
        }
        if(out.tree_queries<queries.size()) {
            auto tail=queries.subspan(out.tree_queries);
            sweep(boxes,tail,mode,std::span(out.at).subspan(out.tree_queries));
            out.sweep_queries=tail.size();
        }
        return out;
    }

    static Result solve(std::span<const Segment> inputs,std::span<const Point> queries,
                        Metric mode=Metric::manhattan) {
        return solve(inputs,queries,mode,Options{});
    }
};

} // namespace eez::fast
