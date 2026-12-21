#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleUnionLatticeIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleUnionLatticeIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class RectangleUnionLatticeIndex {
public:
    using I=std::int64_t;
    using U=std::uint64_t;
    using Point=std::pair<I,I>;
    struct Rectangle { I xl,xr,yl,yr; };
private:
    using Z=std::size_t;
    struct Node { Z left=0,right=0,cover=0; U length=0; };
    struct Slab { I xl,xr; Z root; U before,after; };
    std::vector<I> ys_;
    std::vector<Node> tree_{Node{}};
    std::vector<Slab> slabs_;

    static U gap(I hi,I lo) { return U(hi)-U(lo); }
    static I add(I lo,U offset) {
        if (lo>=0) return lo+I(offset);
        const U magnitude=0-U(lo);
        return offset>=magnitude?I(offset-magnitude):lo+I(offset);
    }
    Z change(Z v,Z l,Z r,Z a,Z b,bool start) {
        if (b<=l || r<=a) return v;
        auto node=tree_[v];
        if (a<=l && r<=b) {
            if (start) ++node.cover;
            else --node.cover; // The corresponding start has the same canonical range.
        } else {
            const auto m=l+(r-l)/2;
            node.left=change(node.left,l,m,a,b,start);
            node.right=change(node.right,m,r,a,b,start);
        }
        node.length=node.cover?gap(ys_[r],ys_[l]):tree_[node.left].length+tree_[node.right].length;
        if (!node.cover && !node.left && !node.right) return 0;
        tree_.push_back(node);
        return tree_.size()-1;
    }
    U smaller_y(Z v,Z l,Z r,I y) const {
        if (!v || y<=ys_[l]) return 0;
        const auto& node=tree_[v];
        if (y>=ys_[r]) return node.length;
        if (node.cover) return gap(y,ys_[l]);
        const auto m=l+(r-l)/2;
        return smaller_y(node.left,l,m,y)+smaller_y(node.right,m,r,y);
    }
    I kth_y(Z v,U k) const {
        for (Z l=0,r=ys_.size()-1;;) {
            const auto& node=tree_[v];
            if (node.cover) return add(ys_[l],k);
            const auto m=l+(r-l)/2;
            const U before=tree_[node.left].length;
            if (k<before) {v=node.left; r=m;}
            else {k-=before; v=node.right; l=m;}
        }
    }
    const Slab* before_or_at(I x) const {
        const auto i=std::upper_bound(slabs_.begin(),slabs_.end(),x,
            [](I p,const Slab& s){return p<s.xl;});
        return i==slabs_.begin()?nullptr:&*(i-1);
    }

public:
    explicit RectangleUnionLatticeIndex(std::span<const Rectangle> rectangles) {
        struct Event { I x,yl,yr; bool start; };
        std::vector<Event> events;
        for (auto [xl,xr,yl,yr]:rectangles) {
            if (xl>xr || yl>yr) throw std::invalid_argument("inverted rectangle union bounds");
            if (xl==xr || yl==yr) continue;
            ys_.push_back(yl); ys_.push_back(yr);
            events.push_back({xl,yl,yr,true});
            events.push_back({xr,yl,yr,false});
        }
        std::sort(ys_.begin(),ys_.end());
        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());
        std::sort(events.begin(),events.end(),[](Event a,Event b){return a.x<b.x;});
        Z root=0;
        U sum=0;
        for (Z i=0;i<events.size();) {
            const I x=events[i].x;
            do {
                const auto e=events[i++];
                const auto a=std::lower_bound(ys_.begin(),ys_.end(),e.yl)-ys_.begin();
                const auto b=std::lower_bound(ys_.begin(),ys_.end(),e.yr)-ys_.begin();
                root=change(root,0,ys_.size()-1,a,b,e.start);
            } while (i<events.size() && events[i].x==x);
            const auto len=tree_[root].length;
            if (i<events.size() && len) {
                const I xr=events[i].x;
                const U w=gap(xr,x);
                if (w>(std::numeric_limits<U>::max()-sum)/len)
                    throw std::overflow_error("rectangle union count exceeds uint64");
                slabs_.push_back({x,xr,root,sum,sum+w*len});
                sum+=w*len;
            }
        }
    }
    U size() const { return slabs_.empty()?0:slabs_.back().after; }

    U rank(I x,I y) const {
        const auto s=before_or_at(x);
        if (!s) return 0;
        if (s->xr<=x) return s->after;
        return s->before+gap(x,s->xl)*tree_[s->root].length+smaller_y(s->root,0,ys_.size()-1,y);
    }
    bool contains(I x,I y) const {
        const auto s=before_or_at(x);
        if (!s || s->xr<=x || y<ys_.front() || y>=ys_.back()) return false;
        Z v=s->root,l=0,r=ys_.size()-1;
        while (v) {
            const auto& a=tree_[v];
            if (a.cover) return true;
            const auto m=l+(r-l)/2;
            if (y<ys_[m]) {v=a.left; r=m;}
            else {v=a.right; l=m;}
        }
        return false;
    }
    std::optional<Point> kth(U k) const {
        if (k>=size()) return std::nullopt;
        const auto& s=*std::partition_point(slabs_.begin(),slabs_.end(),
            [k](const Slab& slab){return slab.after<=k;});
        const auto j=k-s.before,len=tree_[s.root].length;
        return Point{add(s.xl,j/len),kth_y(s.root,j%len)};
    }
};

} // namespace eez::daily
