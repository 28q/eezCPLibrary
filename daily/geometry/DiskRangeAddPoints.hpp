#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskRangeAddPoints.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/DiskRangeAddPoints.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// T with Op and identity is a commutative monoid.
template<class T, class Op>
class DiskRangeAddPoints {
    using I = std::int64_t;
    struct Box {
        IntPoint lo, hi;
        I near2(IntPoint p) const {
            return squared_distance(p,{std::clamp(p.x,lo.x,hi.x),std::clamp(p.y,lo.y,hi.y)});
        }
        I far2(IntPoint p) const {
            const I x = std::max(hi.x-p.x,p.x-lo.x), y = std::max(hi.y-p.y,p.y-lo.y);
            return x*x + y*y;
        }
        Box merge(Box b) const {
            return { {std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)},
                     {std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)} };
        }
    };
    struct Node { Box box; T lazy; };
    struct Entry { IntPoint p; std::size_t id; };
    T identity_;
    Op op_;
    std::vector<Node> nodes_;
    std::vector<std::size_t> perm_, inverse_;

    static void validate(IntPoint p) {
        constexpr I bound = 1000000000;
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("disk coverage coordinate out of range");
    }
    void build(std::vector<Entry>& a,std::size_t l,std::size_t r,bool axis) {
        const auto v=nodes_.size();
        nodes_.push_back({ {a[l].p,a[l].p},identity_ });
        if (r-l==1) { perm_[l]=a[l].id; inverse_[a[l].id]=l; return; }
        const auto m=l+(r-l)/2;
        std::nth_element(a.begin()+l,a.begin()+m,a.begin()+r,[axis](Entry x,Entry y) {
            auto u=axis?x.p.y:x.p.x, w=axis?y.p.y:y.p.x;
            return u!=w?u<w:x.id<y.id;
        });
        build(a,l,m,!axis);
        build(a,m,r,!axis);
        nodes_[v].box=nodes_[v+1].box.merge(nodes_[v+2*(m-l)].box);
    }
    void update(std::size_t v,std::size_t l,std::size_t r,IntPoint p,I radius2,const T& weight) {
        auto& node=nodes_[v];
        if (node.box.near2(p)>radius2) return;
        if (node.box.far2(p)<=radius2) { node.lazy=op_(node.lazy,weight); return; }
        // Singleton boxes have equal near2 and far2, so split only nonleaves.
        const auto m=l+(r-l)/2;
        update(v+1,l,m,p,radius2,weight);
        update(v+2*(m-l),m,r,p,radius2,weight);
    }
    void collect(std::size_t v,std::size_t l,std::size_t r,const T& up,std::vector<T>& out) const {
        const T acc=op_(up,nodes_[v].lazy);
        if (r-l==1) { out[perm_[l]]=acc; return; }
        const auto m=l+(r-l)/2;
        collect(v+1,l,m,acc,out);
        collect(v+2*(m-l),m,r,acc,out);
    }
public:
    DiskRangeAddPoints(std::span<const IntPoint> points,T identity,Op op)
        : identity_(std::move(identity)),op_(std::move(op)) {
        const auto n=points.size();
        if (n>nodes_.max_size()/2) throw std::length_error("too many disk coverage points");
        std::vector<Entry> a;
        a.reserve(n);
        for (std::size_t i=0;i<n;++i) {
            validate(points[i]);
            a.push_back({points[i],i});
        }
        perm_.resize(n);
        inverse_.resize(n);
        if (n) {
            nodes_.reserve(2*n-1);
            build(a,0,n,false);
        }
    }
    std::size_t size() const { return perm_.size(); }
    // radius_squared is already squared; valid range is [0, INT64_MAX].
    void add_disk(IntPoint center,I radius_squared,const T& weight) {
        validate(center);
        if (radius_squared<0) throw std::invalid_argument("negative squared radius");
        if (size()) update(0,0,size(),center,radius_squared,weight);
    }
    T value(std::size_t id) const {
        auto i=inverse_.at(id);
        std::size_t l=0,r=size(),v=0;
        T acc=identity_;
        for (;;) {
            acc=op_(acc,nodes_[v].lazy);
            if (r-l==1) return acc;
            const auto m=l+(r-l)/2;
            if (i<m) { ++v; r=m; }
            else { v+=2*(m-l); l=m; }
        }
    }
    std::vector<T> values() const {
        std::vector<T> out(size(),identity_);
        if (size()) collect(0,0,size(),identity_,out);
        return out;
    }
};

} // namespace eez::daily
