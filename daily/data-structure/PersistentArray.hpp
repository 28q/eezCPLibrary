#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentArray.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentArray.hpp.html
#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Immutable array; copying a handle does not copy elements.
template<class T>
class PersistentArray {
public:
    using Index=std::uint64_t;
private:
    struct Node;
    using Ptr=std::shared_ptr<const Node>;
    struct Node {
        std::optional<T> uniform;
        Ptr left,right;
        explicit Node(const T& x):uniform(x) {}
        Node(Ptr a,Ptr b):left(std::move(a)),right(std::move(b)) {}
    };
    Index n_;
    Ptr root_;
    PersistentArray(Index n,Ptr root):n_(n),root_(std::move(root)) {}
    static const Ptr& child(const Ptr& p,bool right) {
        return p->uniform ? p : (right?p->right:p->left);
    }
    static Ptr overlay(const Ptr& dst,const Ptr& src,Index a,Index b,Index l,Index r) {
        if (dst==src || r<=a || b<=l) return dst;
        if (l<=a && b<=r) return src;
        auto m=a+(b-a)/2;
        auto x=overlay(child(dst,false),child(src,false),a,m,l,r);
        auto y=overlay(child(dst,true),child(src,true),m,b,l,r);
        if (x==y && x->uniform) return x;
        return std::make_shared<Node>(std::move(x),std::move(y));
    }
    template<class Emit>
    static void diff(const Ptr& p,const Ptr& q,Index a,Index b,Index l,Index r,Emit& emit) {
        if (p==q || r<=a || b<=l) return;
        if (p->uniform && q->uniform) {
            if (!(*p->uniform==*q->uniform)) emit(l>a?l:a,r<b?r:b);
            return;
        }
        auto m=a+(b-a)/2;
        diff(child(p,false),child(q,false),a,m,l,r,emit);
        diff(child(p,true),child(q,true),m,b,l,r,emit);
    }
    void check(Index l,Index r) const {
        if (l>r || r>n_) throw std::out_of_range("PersistentArray range");
    }
public:
    PersistentArray(Index n,const T& initial):PersistentArray(n,std::make_shared<Node>(initial)) {}
    Index size() const { return n_; }
    // Returned by value: it can outlive this version.
    T get(Index i) const {
        if (i>=n_) throw std::out_of_range("PersistentArray index");
        Index a=0,b=n_;
        auto* p=&root_;
        while (!(*p)->uniform) {
            auto m=a+(b-a)/2;
            if (i<m) { p=&(*p)->left; b=m; }
            else { p=&(*p)->right; a=m; }
        }
        return *(*p)->uniform;
    }
    PersistentArray fill(Index l,Index r,const T& value) const {
        check(l,r);
        if (l==r) return *this;
        return PersistentArray(n_,overlay(root_,std::make_shared<Node>(value),0,n_,l,r));
    }
    PersistentArray set(Index i,const T& value) const {
        if (i>=n_) throw std::out_of_range("PersistentArray index");
        return fill(i,i+1,value);
    }
    PersistentArray copy(Index l,Index r,const PersistentArray& source) const {
        check(l,r);
        if (n_!=source.n_) throw std::invalid_argument("PersistentArray length");
        if (l==r) return *this;
        return PersistentArray(n_,overlay(root_,source.root_,0,n_,l,r));
    }
    // Emits disjoint increasing (not necessarily maximal) differing ranges.
    template<class Emit>
    void differences(Index l,Index r,const PersistentArray& other,Emit emit) const {
        check(l,r);
        if (n_!=other.n_) throw std::invalid_argument("PersistentArray length");
        if (l<r) diff(root_,other.root_,0,n_,l,r,emit);
    }
};

} // namespace eez::daily
