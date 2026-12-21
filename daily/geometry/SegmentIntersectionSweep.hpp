#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentIntersectionSweep.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentIntersectionSweep.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct IntSegment { IntPoint a,b; };

// Returns any intersecting pair of closed segments, including touching or coincident ones.
inline std::optional<std::pair<std::size_t,std::size_t>>
any_segment_intersection(std::span<const IntSegment> segments) {
    using I=std::int64_t;
    using Id=std::size_t;
    struct Event { I x,y; int kind; Id id; };
    std::vector<IntSegment> s(segments.begin(),segments.end());
    std::vector<Event> events;
    for(Id i=0;i<s.size();++i){
        auto& [a,b]=s[i];
        for(auto p:{a,b}) if(p.x<-1'000'000||p.x>1'000'000||p.y<-1'000'000||p.y>1'000'000)
            throw std::out_of_range("segment sweep coordinate");
        if(b<a)std::swap(a,b);
        if(a.x==b.x)events.push_back({a.x,a.y,1,i});
        else{
            events.push_back({a.x,a.y,0,i});
            events.push_back({b.x,b.y,2,i});
        }
    }
    std::sort(events.begin(),events.end(),[](auto a,auto b){
        return std::tie(a.x,a.kind,a.y,a.id)<std::tie(b.x,b.kind,b.y,b.id);
    });
    I x=0;
    struct Order {
        using is_transparent=void;
        struct Height { I y; };
        const std::vector<IntSegment>& s;
        const I& x;
        std::pair<I,I> rational_y(Id i)const{
            auto [a,b]=s[i];
            return {a.y*(b.x-x)+b.y*(x-a.x),b.x-a.x};
        }
        bool operator()(Id i,Id j)const{
            auto [a,b]=rational_y(i);
            auto [c,d]=rational_y(j);
            if(a*d!=c*b)return a*d<c*b;
            return i<j;
        }
        bool operator()(Id i,Height h)const{
            auto [a,b]=rational_y(i);return a<h.y*b;
        }
        bool operator()(Height h,Id i)const{
            auto [a,b]=rational_y(i);return h.y*b<=a;
        }
    };
    std::set<Id,Order> active(Order{s,x});
    const auto hit=[&](Id a,Id b){
        return segment_relation(s[a].a,s[a].b,s[b].a,s[b].b)!=SegmentRelation::disjoint;
    };
    const auto answer=[](Id a,Id b){return std::pair{std::min(a,b),std::max(a,b)};};
    // If the relative order of active segments changed, a neighboring pair would
    // have intersected and already been found at its insertion or neighbor join.
    for(Id i=0;i<events.size();){
        x=events[i].x;
        std::optional<Id> vertical;
        do{
            auto e=events[i++];
            if(e.kind==0){
                auto it=active.insert(e.id).first;
                auto next=std::next(it);
                if(next!=active.end()&&hit(*it,*next))return answer(*it,*next);
                if(it!=active.begin()&&hit(*it,*std::prev(it)))return answer(*it,*std::prev(it));
            }else if(e.kind==2){
                auto it=active.find(e.id);
                auto next=std::next(it);
                if(it!=active.begin()&&next!=active.end()&&hit(*std::prev(it),*next))
                    return answer(*std::prev(it),*next);
                active.erase(it);
            }else{
                if(vertical&&s[*vertical].b.y>=s[e.id].a.y)return answer(*vertical,e.id);
                vertical=e.id;
                auto it=active.lower_bound(Order::Height{s[e.id].a.y});
                if(it!=active.end()&&hit(*it,e.id))return answer(*it,e.id);
            }
        }while(i<events.size()&&events[i].x==x);
    }
    return std::nullopt;
}

} // namespace eez::daily
