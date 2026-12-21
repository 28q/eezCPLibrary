#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointKdTree.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PointKdTree.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class PointKdTree {
    struct Entry { IntPoint p; std::size_t id; };
    struct Box {
        IntPoint lo, hi;
        bool contains(IntPoint p) const {
            return lo.x<=p.x && p.x<=hi.x && lo.y<=p.y && p.y<=hi.y;
        }
        bool overlaps(Box b) const {
            return lo.x<=b.hi.x && b.lo.x<=hi.x && lo.y<=b.hi.y && b.lo.y<=hi.y;
        }
        std::int64_t distance_squared(IntPoint p) const {
            const auto dx = p.x-std::clamp(p.x,lo.x,hi.x), dy = p.y-std::clamp(p.y,lo.y,hi.y);
            return dx*dx+dy*dy;
        }
        void extend(Box b) {
            lo={std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)};
            hi={std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)};
        }
    };
    std::vector<Entry> entries_;
    std::vector<Box> boxes_;
    static std::size_t mid(std::size_t l,std::size_t r) { return l+(r-l)/2; }

    void build(std::size_t l,std::size_t r,bool axis) {
        const auto m=mid(l,r);
        auto base=entries_.begin();
        std::nth_element(base+l,base+m,base+r,[&](const Entry& a,const Entry& b){
            auto x=axis?a.p.y:a.p.x, y=axis?b.p.y:b.p.x;
            return x!=y?x<y:a.id<b.id;
        });
        boxes_[m]={entries_[m].p,entries_[m].p};
        if(l<m){build(l,m,!axis);boxes_[m].extend(boxes_[mid(l,m)]);}
        if(m+1<r){build(m+1,r,!axis);boxes_[m].extend(boxes_[mid(m+1,r)]);}
    }

    template<class Take>
    void range(Box query,std::size_t l,std::size_t r,const Take& take) const {
        if(l==r) return;
        const auto m=mid(l,r);
        const auto b=boxes_[m];
        if(!query.overlaps(b))return;
        if(query.contains(b.lo)&&query.contains(b.hi)){take(l,r);return;}
        if(query.contains(entries_[m].p))take(m,m+1);
        range(query,l,m,take);
        range(query,m+1,r,take);
    }
    static Box rectangle(IntPoint lo,IntPoint hi) {
        if(lo.x>hi.x||lo.y>hi.y)throw std::invalid_argument("inverted kd-tree query box");
        return {lo,hi};
    }

public:
    struct Neighbor { std::size_t id; std::int64_t distance_squared; };

    explicit PointKdTree(std::span<const IntPoint> points) : boxes_(points.size()) {
        entries_.reserve(points.size());
        for(std::size_t i=0;i<points.size();++i)entries_.push_back({points[i],i});
        if(!points.empty())build(0,points.size(),false);
    }
    std::size_t size()const{return entries_.size();}

    std::vector<Neighbor> k_nearest(IntPoint p,std::size_t k)const{
        using Key=std::pair<std::int64_t,std::size_t>;
        std::priority_queue<Key> best;
        k=std::min(k,size());
        if(!k)return {};
        auto visit=[&](auto&& self,std::size_t l,std::size_t r)->void{
            if(l==r)return;
            auto m=mid(l,r);
            if(best.size()==k&&boxes_[m].distance_squared(p)>best.top().first)return;
            const Key key{squared_distance(entries_[m].p,p),entries_[m].id};
            if(best.size()<k)best.push(key);
            else if(key<best.top()){best.pop();best.push(key);}
            if(l<m&&m+1<r&&boxes_[mid(l,m)].distance_squared(p)>boxes_[mid(m+1,r)].distance_squared(p)){
                self(self,m+1,r);self(self,l,m);
            }else{
                self(self,l,m);self(self,m+1,r);
            }
        };
        visit(visit,0,size());
        std::vector<Neighbor> out(k);
        while(k){auto [d,id]=best.top();best.pop();out[--k]={id,d};}
        return out;
    }
    std::optional<Neighbor> nearest(IntPoint p) const {
        auto v=k_nearest(p,1);
        return v.empty()?std::nullopt:std::optional(v.front());
    }
    std::size_t count_box(IntPoint lo,IntPoint hi) const {
        std::size_t count=0;
        range(rectangle(lo,hi),0,size(),[&](auto l,auto r){count+=r-l;});
        return count;
    }
    std::vector<std::size_t> report_box(IntPoint lo,IntPoint hi) const {
        std::vector<std::size_t> ids;
        range(rectangle(lo,hi),0,size(),[&](auto l,auto r){
            for(auto i=l;i<r;++i)ids.push_back(entries_[i].id);
        });
        return ids;
    }
};

} // namespace eez::daily
