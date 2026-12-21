#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRangeValueOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeValueOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class PersistentRangeValueOrder {
    using I = std::uint32_t;
public:
    using Key = std::int64_t;
    class Version {
        friend PersistentRangeValueOrder;
        const PersistentRangeValueOrder* owner_ = nullptr;
        I root_ = 0;
        Version(const PersistentRangeValueOrder* owner,I root) : owner_(owner),root_(root) {}
    public:
        Version() = default;
        friend bool operator==(const Version&,const Version&) = default;
    };
    struct Hit {
        Key value;
        std::size_t first;
        friend bool operator==(const Hit&,const Hit&) = default;
    };

private:
    struct Pos { I left=0,right=0,count=0; };
    struct Value { I left=0,right=0,positions=0; };
    struct Record { I key,position; };
    std::size_t n_;
    std::vector<Key> keys_;
    std::vector<Pos> pos_{Pos{},Pos{}}; // 0 = empty, 1 = whole segment is occupied
    std::vector<Value> val_{Value{}};
    I initial_=0;

    template<class Node>
    static I save(std::vector<Node>& arena,Node node) {
        if (arena.size() >= std::numeric_limits<I>::max())
            throw std::length_error("persistent order arena");
        const auto i = I(arena.size());
        arena.push_back(node);
        return i;
    }
    I pcount(I v,std::size_t l,std::size_t r) const {
        return v == 1 ? I(r-l) : pos_[v].count;
    }
    I combine_pos(I x,I y,std::size_t l,std::size_t m,std::size_t r) {
        if (x == y && x < 2) return x;
        return save(pos_,{x,y,I(pcount(x,l,m)+pcount(y,m,r))});
    }
    I build_pos(std::span<const Record> a,std::size_t l,std::size_t r) {
        if (a.empty()) return 0;
        if (a.size() == r-l) return 1;
        const auto m = l+(r-l)/2;
        const auto it = std::partition_point(a.begin(),a.end(),[&](Record x) { return x.position < m; });
        const auto s = std::size_t(it-a.begin());
        const auto x = build_pos(a.first(s),l,m),y = build_pos(a.subspan(s),m,r);
        return combine_pos(x,y,l,m,r);
    }
    I build(std::span<Record> a,std::span<Record> scratch,std::size_t l,std::size_t r) {
        if (a.empty()) return 0;
        const auto p = build_pos(a,0,n_);
        if (r-l == 1) return save(val_,{0,0,p});
        const auto m = l+(r-l)/2;
        std::size_t s = 0;
        for (auto x : a) s += x.key < m;
        std::size_t i = 0,j = s;
        for (auto x : a) scratch[x.key < m ? i++ : j++] = x;
        std::copy(scratch.begin(),scratch.end(),a.begin());
        const auto x = build(a.first(s),scratch.first(s),l,m);
        const auto y = build(a.subspan(s),scratch.subspan(s),m,r);
        return save(val_,{x,y,p});
    }
    I set_pos(I v,std::size_t l,std::size_t r,std::size_t i,bool on) {
        if (v < 2 && (v == 1) == on) return v;
        if (r-l == 1) return on ? 1 : 0;
        auto x = v < 2 ? v : pos_[v].left;
        auto y = v < 2 ? v : pos_[v].right;
        const auto m = l+(r-l)/2;
        if (i < m) x = set_pos(x,l,m,i,on);
        else y = set_pos(y,m,r,i,on);
        return combine_pos(x,y,l,m,r);
    }
    I write(I v,std::size_t l,std::size_t r,I k,std::size_t i,bool on) {
        auto node = val_[v];
        node.positions = set_pos(node.positions,0,n_,i,on);
        if (!node.positions) return 0;
        if (r-l != 1) {
            const auto m = l+(r-l)/2;
            if (k < m) node.left = write(node.left,l,m,k,i,on);
            else node.right = write(node.right,m,r,k,i,on);
        }
        return save(val_,node);
    }
    I replace(I v,std::size_t l,std::size_t r,I before,I after,std::size_t i) {
        auto node = val_[v];
        const auto m = l+(r-l)/2;
        if (before < m && after < m) node.left = replace(node.left,l,m,before,after,i);
        else if (before >= m && after >= m) node.right = replace(node.right,m,r,before,after,i);
        else if (before < m) {
            node.left = write(node.left,l,m,before,i,false);
            node.right = write(node.right,m,r,after,i,true);
        } else {
            node.left = write(node.left,l,m,after,i,true);
            node.right = write(node.right,m,r,before,i,false);
        }
        // The position still belongs to this common ancestor, so its position root is unchanged.
        return save(val_,node);
    }
    std::size_t query_pos(I v,std::size_t l,std::size_t r,std::size_t x,std::size_t y) const {
        if (!v || y <= l || r <= x) return 0;
        if (v == 1) return std::min(r,y)-std::max(l,x);
        if (x <= l && r <= y) return pos_[v].count;
        const auto m = l+(r-l)/2;
        return query_pos(pos_[v].left,l,m,x,y)+query_pos(pos_[v].right,m,r,x,y);
    }
    std::size_t first_pos(I v,std::size_t l,std::size_t r,std::size_t x,std::size_t y) const {
        if (!v || y <= l || r <= x) return n_;
        if (v == 1) return std::max(l,x);
        const auto m = l+(r-l)/2;
        const auto a = first_pos(pos_[v].left,l,m,x,y);
        return a == n_ ? first_pos(pos_[v].right,m,r,x,y) : a;
    }
    std::size_t below(I p,std::size_t x,std::size_t y,std::size_t bound) const {
        if (bound == keys_.size()) return y-x;
        std::size_t ans = 0,l = 0,r = keys_.size();
        while (p && bound > l) {
            if (bound >= r) return ans+query_pos(val_[p].positions,0,n_,x,y);
            const auto m = l+(r-l)/2;
            if (bound <= m) { p = val_[p].left; r = m; }
            else {
                ans += query_pos(val_[val_[p].left].positions,0,n_,x,y);
                p = val_[p].right;
                l = m;
            }
        }
        return ans;
    }
    std::pair<I,I> select(I p,std::size_t x,std::size_t y,std::size_t k) const {
        std::size_t l = 0,r = keys_.size();
        while (r-l > 1) {
            const auto m = l+(r-l)/2;
            const auto left = val_[p].left;
            const auto n = query_pos(val_[left].positions,0,n_,x,y);
            if (k < n) { p = left; r = m; }
            else { k -= n; p = val_[p].right; l = m; }
        }
        return {I(l),val_[p].positions};
    }
    void check(Version v,std::size_t x,std::size_t y) const {
        if (v.owner_ != this) throw std::invalid_argument("foreign persistent order version");
        if (x > y || y > n_) throw std::out_of_range("persistent order range");
    }
    std::size_t id(Key x) const {
        return std::size_t(std::lower_bound(keys_.begin(),keys_.end(),x)-keys_.begin());
    }

public:
    explicit PersistentRangeValueOrder(std::span<const Key> a,std::span<const Key> allowed = {})
        : n_(a.size()) {
        if (n_ > std::numeric_limits<I>::max()) throw std::length_error("persistent order array");
        keys_.assign(a.begin(),a.end());
        keys_.insert(keys_.end(),allowed.begin(),allowed.end());
        std::sort(keys_.begin(),keys_.end());
        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());
        if (keys_.size() > std::numeric_limits<I>::max()) throw std::length_error("persistent order keys");
        std::vector<Record> data;
        data.reserve(n_);
        for (std::size_t i = 0; i < n_; ++i) data.push_back({I(id(a[i])),I(i)});
        std::vector<Record> scratch(n_);
        initial_ = build(data,scratch,0,keys_.size());
    }
    PersistentRangeValueOrder(const PersistentRangeValueOrder&) = delete;
    PersistentRangeValueOrder& operator=(const PersistentRangeValueOrder&) = delete;

    std::size_t size() const { return n_; }
    std::size_t nodes() const { return pos_.size()+val_.size()-3; }
    Version initial() const { return Version(this,initial_); }
    Key get(Version v,std::size_t i) const {
        if (i >= n_) throw std::out_of_range("persistent order position");
        check(v,i,i+1);
        return keys_[select(v.root_,i,i+1,0).first];
    }
    Version set(Version v,std::size_t i,Key x) {
        if (i >= n_) throw std::out_of_range("persistent order position");
        check(v,i,i+1);
        const auto k = id(x);
        if (k == keys_.size() || keys_[k] != x) throw std::invalid_argument("unregistered persistent order key");
        const auto old = select(v.root_,i,i+1,0).first;
        return old == k ? v : Version(this,replace(v.root_,0,keys_.size(),old,I(k),i));
    }
    std::size_t count_less(Version v,std::size_t l,std::size_t r,Key x) const {
        check(v,l,r);
        return l == r ? 0 : below(v.root_,l,r,id(x));
    }
    std::size_t count_band(Version v,std::size_t l,std::size_t r,Key lo,Key hi) const {
        check(v,l,r);
        if (l == r || lo > hi) return 0;
        const auto y = std::size_t(std::upper_bound(keys_.begin(),keys_.end(),hi)-keys_.begin());
        return below(v.root_,l,r,y)-below(v.root_,l,r,id(lo));
    }
    // The witness is the earliest occurrence of the selected value in [l,r).
    std::optional<Hit> kth(Version v,std::size_t l,std::size_t r,std::size_t k) const {
        check(v,l,r);
        if (k >= r-l) return std::nullopt;
        const auto [id,p] = select(v.root_,l,r,k);
        return Hit{keys_[id],first_pos(p,0,n_,l,r)};
    }
};

}  // namespace eez::daily
