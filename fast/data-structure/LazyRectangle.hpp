#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/LazyRectangle.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/LazyRectangle.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

// Online insertion, permanent IDs, closed rectangles. Algebra supplies a
// commutative monoid with a size-aware action. compose(newer,older) applies
// older first; applying a tag to the empty set has no effect.
template<class Algebra,class Coord = std::int64_t>
class LazyRectangle {
    static_assert(std::is_integral_v<Coord>);
public:
    using value_type = typename Algebra::value_type;
    using action_type = typename Algebra::action_type;
    struct Point { Coord x,y; value_type value; };
private:
    using T = value_type;
    using F = action_type;
    struct Box {
        Coord xl,yl,xr,yr;
        bool outside(const Box& b) const {
            return xr < b.xl || yr < b.yl || xl > b.xr || yl > b.yr;
        }
        bool covers(const Box& b) const {
            return xl <= b.xl && yl <= b.yl && xr >= b.xr && yr >= b.yr;
        }
    };
    struct Node { Box bounds; T sum; int live; };
    struct Seed { Point pt; int id,live; };
    struct Position { int block, slot; };
    struct Block {
        int n = 0;
        std::vector<Node> tree;
        std::vector<std::optional<F>> lazy;
        std::vector<int> ids;
        Block() = default;
        Block(int len,const T& e) : n(len), tree(2*n,Node{Box{},e,0}), lazy(n), ids(n) {}
    };
    static constexpr int limit = std::numeric_limits<int>::max()/2;
    Algebra ops_;
    int live_ = 0;
    std::vector<Position> pos_;
    std::vector<Block> blocks_; // first block = initial points; rest = binary counter

    void pull(Block& b,int p) {
        auto& v = b.tree[p];
        const auto& a = b.tree[2*p];
        const auto& c = b.tree[2*p+1];
        v.sum = ops_.combine(a.sum,c.sum);
        v.live = a.live+c.live;
    }
    void cover(Block& b,int p,const F& f) {
        auto& v = b.tree[p];
        if (!v.live) return;
        v.sum = ops_.apply(f,v.sum,v.live);
        if (p < b.n) {
            auto& z = b.lazy[p];
            if (z) z = ops_.compose(f,*z);
            else z = f;
        }
    }
    void push(Block& b,int p) {
        auto& f = b.lazy[p];
        if (f) {
            cover(b,2*p,*f);
            cover(b,2*p+1,*f);
            f.reset();
        }
    }
    // A complete binary tree has contiguous leaf slots [n,2n); x and y
    // splits alternate. Ordering by ID breaks ties without splitting a
    // coordinate threshold into more than one partial child on that axis.
    void build(Block& b,int idx,int p,Seed* data,int len,bool y) {
        auto& v = b.tree[p];
        if (len == 1) {
            const auto& [pt,id,live] = *data;
            v = {{pt.x,pt.y,pt.x,pt.y},pt.value,live};
            pos_[id] = {idx,p};
            b.ids[p-b.n] = id;
            return;
        }
        int k = int(std::bit_floor(unsigned(len)));
        int h = k/2+std::min(k/2,len-k);
        std::nth_element(data,data+h,data+len,[y](const Seed& a,const Seed& c) {
            Coord i = y ? a.pt.y : a.pt.x, j = y ? c.pt.y : c.pt.x;
            return i != j ? i < j : a.id < c.id;
        });
        build(b,idx,2*p,data,h,!y);
        build(b,idx,2*p+1,data+h,len-h,!y);
        const auto& a = b.tree[2*p].bounds;
        const auto& c = b.tree[2*p+1].bounds;
        v.bounds = {std::min(a.xl,c.xl),std::min(a.yl,c.yl),
                    std::max(a.xr,c.xr),std::max(a.yr,c.yr)};
        pull(b,p);
    }
    Position expose(int id) {
        if (id < 0 || id >= int(pos_.size())) throw std::out_of_range("point ID");
        auto [idx,p] = pos_[id];
        for (int i = int(std::bit_width(unsigned(p)))-1; i > 0; --i)
            push(blocks_[idx],p>>i);
        return {idx,p};
    }
    bool replace(int id,const T* value) {
        auto [idx,p] = expose(id);
        auto& b = blocks_[idx];
        auto& v = b.tree[p];
        if (!v.live) return false;
        if (value) v.sum = *value;
        else {
            v.live = 0;
            v.sum = ops_.identity();
            --live_;
        }
        while ((p /= 2) != 0) pull(b,p);
        return true;
    }
    T query(Block& b,int p,const Box& box) {
        const auto& v = b.tree[p];
        if (!v.live || box.outside(v.bounds)) return ops_.identity();
        if (box.covers(v.bounds)) return v.sum;
        push(b,p);
        return ops_.combine(query(b,2*p,box),query(b,2*p+1,box));
    }
    void update(Block& b,int p,const Box& box,const F& f) {
        const auto& v = b.tree[p];
        if (!v.live || box.outside(v.bounds)) return;
        if (box.covers(v.bounds)) return cover(b,p,f);
        push(b,p);
        update(b,2*p,box,f);
        update(b,2*p+1,box,f);
        pull(b,p);
    }

public:
    LazyRectangle(const std::vector<Point>& points,Algebra ops) : ops_(std::move(ops)) {
        if (points.size() > std::size_t(limit)) throw std::length_error("too many points");
        live_ = int(points.size());
        pos_.resize(live_);
        blocks_.emplace_back(live_,ops_.identity());
        if (!live_) return;
        std::vector<Seed> data;
        data.reserve(live_);
        for (int i = 0; i < live_; ++i) data.push_back({points[i],i,1});
        build(blocks_[0],0,1,data.data(),live_,false);
    }
    int size() const { return live_; }

    int append(Coord x,Coord y,const T& value) {
        int id = int(pos_.size());
        if (id == limit) throw std::length_error("too many points");
        int idx = 1, len = 1;
        while (idx < int(blocks_.size()) && blocks_[idx].n) {
            len += blocks_[idx].n;
            ++idx;
        }
        if (idx == int(blocks_.size())) blocks_.emplace_back();
        Block fresh(len,ops_.identity());
        std::vector<Seed> data;
        data.reserve(len);
        data.push_back({{x,y,value},id,1});
        pos_.push_back({idx,0});
        for (int i = 1; i < idx; ++i) {
            auto& b = blocks_[i];
            // Fully materialize old tags before introducing the new point.
            for (int p = 1; p < b.n; ++p) push(b,p);
            for (int p = b.n; p < 2*b.n; ++p) {
                auto& v = b.tree[p];
                data.push_back({{v.bounds.xl,v.bounds.yl,v.sum},b.ids[p-b.n],v.live});
            }
            b = Block{};
        }
        build(fresh,idx,1,data.data(),len,false);
        blocks_[idx] = std::move(fresh);
        ++live_;
        return id;
    }
    bool erase(int id) { return replace(id,nullptr); }
    bool set(int id,const T& value) { return replace(id,&value); }
    std::optional<T> get(int id) {
        auto [idx,p] = expose(id);
        const auto& v = blocks_[idx].tree[p];
        if (!v.live) return std::nullopt;
        return v.sum;
    }
    T fold(Coord xl,Coord yl,Coord xr,Coord yr) {
        T ans = ops_.identity();
        if (xl <= xr && yl <= yr)
            for (auto& b : blocks_) if (b.n)
                ans = ops_.combine(ans,query(b,1,{xl,yl,xr,yr}));
        return ans;
    }
    void apply(Coord xl,Coord yl,Coord xr,Coord yr,const F& f) {
        if (xl <= xr && yl <= yr)
            for (auto& b : blocks_) if (b.n) update(b,1,{xl,yl,xr,yr},f);
    }
};
} // namespace eez::fast
