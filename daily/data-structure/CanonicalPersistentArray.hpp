#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CanonicalPersistentArray.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/CanonicalPersistentArray.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Exact hash-free interning of immutable, fixed-coordinate arrays.
template<class T,class Less = std::less<>>
class CanonicalPersistentArray {
public:
    using Index = std::uint64_t;

private:
    using Id = std::size_t;

public:
    class Version {
        friend CanonicalPersistentArray;
        const CanonicalPersistentArray* owner_ = nullptr;
        Id root_ = 0;
        Version(const CanonicalPersistentArray* owner,Id root) : owner_(owner),root_(root) {}
    public:
        Version() = default;
        friend bool operator==(const Version&,const Version&) = default;
    };
    struct MergeResult {
        std::optional<Version> version;
        std::optional<Index> conflict;
    };

private:
    struct Node {
        const T* uniform = nullptr;
        Id left = 0,right = 0;
    };
    Index n_;
    std::map<T,Id,Less> leaves_;
    std::map<std::pair<Id,Id>,Id> forks_;
    std::vector<Node> nodes_;
    Id initial_;

    Id leaf(const T& value) {
        auto [it,created] = leaves_.try_emplace(value,nodes_.size());
        if (created) {
            try { nodes_.push_back({std::addressof(it->first),0,0}); }
            catch (...) { leaves_.erase(it); throw; }
        }
        return it->second;
    }
    Id branch(Id l,Id r) {
        if (l == r && nodes_[l].uniform) return l;
        auto [it,created] = forks_.try_emplace(std::pair{l,r},nodes_.size());
        if (created) {
            try { nodes_.push_back({nullptr,l,r}); }
            catch (...) { forks_.erase(it); throw; }
        }
        return it->second;
    }
    Id child(Id v,bool right) const {
        return nodes_[v].uniform ? v : right ? nodes_[v].right : nodes_[v].left;
    }
    void check(Version v) const {
        if (v.owner_ != this) throw std::invalid_argument("foreign canonical array version");
    }
    void bounds(Index l,Index r) const {
        if (l > r || r > n_) throw std::out_of_range("canonical array range");
    }
    Id overlay(Id dst,Id src,Index a,Index b,Index l,Index r) {
        if (dst == src || b <= l || r <= a) return dst;
        if (l <= a && b <= r) return src;
        const auto m = a+(b-a)/2;
        const auto lower = overlay(child(dst,false),child(src,false),a,m,l,r);
        const auto upper = overlay(child(dst,true),child(src,true),m,b,l,r);
        return branch(lower,upper);
    }
    std::optional<Index> first(Id x,Id y,Index a,Index b,Index l,Index r) const {
        if (x == y || b <= l || r <= a) return std::nullopt;
        if (nodes_[x].uniform && nodes_[y].uniform) return std::max(a,l);
        const auto m = a+(b-a)/2;
        if (auto p = first(child(x,false),child(y,false),a,m,l,r)) return p;
        return first(child(x,true),child(y,true),m,b,l,r);
    }
    std::optional<Index> conflict(Id o,Id x,Id y,Index a,Index b,Index l,Index r) const {
        if (o == x || o == y || x == y || b <= l || r <= a) return std::nullopt;
        if (nodes_[o].uniform && nodes_[x].uniform && nodes_[y].uniform) return std::max(a,l);
        const auto m = a+(b-a)/2;
        if (auto p = conflict(child(o,false),child(x,false),child(y,false),a,m,l,r)) return p;
        return conflict(child(o,true),child(x,true),child(y,true),m,b,l,r);
    }
    Id meld(Id o,Id x,Id y,Index a,Index b,Index l,Index r) {
        if (b <= l || r <= a) return o;
        if (o == x) return overlay(o,y,a,b,l,r);
        if (o == y || x == y) return overlay(o,x,a,b,l,r);
        const auto m = a+(b-a)/2;
        const auto lower = meld(child(o,false),child(x,false),child(y,false),a,m,l,r);
        const auto upper = meld(child(o,true),child(x,true),child(y,true),m,b,l,r);
        return branch(lower,upper);
    }

public:
    explicit CanonicalPersistentArray(Index n,const T& value,Less less = {})
        : n_(n),leaves_(std::move(less)),initial_(leaf(value)) {}
    CanonicalPersistentArray(const CanonicalPersistentArray&) = delete;
    CanonicalPersistentArray& operator=(const CanonicalPersistentArray&) = delete;

    Index size() const { return n_; }
    std::size_t nodes() const { return nodes_.size(); }
    Version initial() const { return Version(this,initial_); }
    const T& get(Version v,Index i) const {
        check(v);
        if (i >= n_) throw std::out_of_range("canonical array index");
        Index a = 0,b = n_;
        auto p = v.root_;
        while (!nodes_[p].uniform) {
            const auto m = a+(b-a)/2;
            if (i < m) { p = nodes_[p].left; b = m; }
            else { p = nodes_[p].right; a = m; }
        }
        return *nodes_[p].uniform;
    }
    Version fill(Version v,Index l,Index r,const T& value) {
        check(v);
        bounds(l,r);
        return l == r ? v : Version(this,overlay(v.root_,leaf(value),0,n_,l,r));
    }
    Version set(Version v,Index i,const T& value) {
        if (i >= n_) throw std::out_of_range("canonical array index");
        return fill(v,i,i+1,value);
    }
    Version copy(Version dst,Version src,Index l,Index r) {
        check(dst);
        check(src);
        bounds(l,r);
        return l == r ? dst : Version(this,overlay(dst.root_,src.root_,0,n_,l,r));
    }
    std::optional<Index> first_difference(Version x,Version y,Index l,Index r) const {
        check(x);
        check(y);
        bounds(l,r);
        if (l == r) return std::nullopt;
        return first(x.root_,y.root_,0,n_,l,r);
    }
    MergeResult merge(Version base,Version left,Version right,Index l,Index r) {
        check(base);
        check(left);
        check(right);
        bounds(l,r);
        if (l == r) return {base,std::nullopt};
        if (auto p = conflict(base.root_,left.root_,right.root_,0,n_,l,r)) return {std::nullopt,p};
        return {Version(this,meld(base.root_,left.root_,right.root_,0,n_,l,r)),std::nullopt};
    }
    MergeResult merge(Version base,Version left,Version right) {
        return merge(base,left,right,0,n_);
    }
};

}  // namespace eez::daily
