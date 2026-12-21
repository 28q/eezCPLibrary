#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseBitPaint.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseBitPaint.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class SparseBitPaint {
    using U=std::uint64_t;
    using S=std::size_t;
    struct Node { S a=0,b=0; U ones=0; bool flipped=false; };
    U n_;
    S root_=0;
    std::vector<Node> nodes_{2};
    std::vector<S> free_;

    S reserve(Node node) {
        if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}
        S p=free_.back();free_.pop_back();nodes_[p]=node;return p;
    }
    void destroy(S p) {
        if(p<2)return;
        destroy(nodes_[p].a);destroy(nodes_[p].b);free_.push_back(p);
    }
    S invert(S p,U len) {
        if(p<2)return 1-p;
        nodes_[p].ones=len-nodes_[p].ones;
        nodes_[p].flipped=!nodes_[p].flipped;
        return p;
    }
    U ones(S p,U len) const { return p==0 ? 0 : p==1 ? len : nodes_[p].ones; }
    enum class Op { zero, one, flip };
    S edit(S p,U l,U r,U a,U b,Op op) {
        if(b<=l||r<=a)return p;
        if(a<=l&&r<=b){
            if(op==Op::flip)return invert(p,r-l);
            destroy(p);return op==Op::one;
        }
        const U m=l+(r-l)/2;
        S x=p<2?p:nodes_[p].a,y=p<2?p:nodes_[p].b;
        if(p>=2&&nodes_[p].flipped){x=invert(x,m-l);y=invert(y,r-m);}
        x=edit(x,l,m,a,b,op);y=edit(y,m,r,a,b,op);
        if(x==y&&x<2){if(p>=2)free_.push_back(p);return x;}
        Node next{x,y,ones(x,m-l)+ones(y,r-m),false};
        if(p<2)return reserve(next);
        nodes_[p]=next;return p;
    }
    U count(S p,U l,U r,U a,U b,bool invert_flag) const {
        if(b<=l||r<=a)return 0;
        if(p<2)return (bool(p)!=invert_flag) ? (b<r?b:r)-(a>l?a:l) : 0;
        if(a<=l&&r<=b)return invert_flag?r-l-nodes_[p].ones:nodes_[p].ones;
        U m=l+(r-l)/2;bool f=invert_flag!=nodes_[p].flipped;
        return count(nodes_[p].a,l,m,a,b,f)+count(nodes_[p].b,m,r,a,b,f);
    }
    U select(S p,U l,U r,U k,bool bit,bool invert_flag) const {
        if(p<2)return l+k;
        U m=l+(r-l)/2;
        bool f=invert_flag!=nodes_[p].flipped;
        const U left=ones(nodes_[p].a,m-l);
        const U good=(bit!=f)?left:m-l-left;
        if(k<good)return select(nodes_[p].a,l,m,k,bit,f);
        return select(nodes_[p].b,m,r,k-good,bit,f);
    }
    void check(U l,U r) const { if(l>r||r>n_)throw std::out_of_range("SparseBitPaint range"); }

public:
    explicit SparseBitPaint(U n,bool initially=false):n_(n),root_(initially){}
    U size() const { return n_; }
    void assign(U l,U r,bool bit) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,bit?Op::one:Op::zero);}
    void flip(U l,U r) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,Op::flip);}
    U count(U l,U r,bool bit=true) const {
        check(l,r);
        if(l==r)return 0;
        const U x=count(root_,0,n_,l,r,false);
        return bit?x:r-l-x;
    }
    U rank(U r,bool bit=true) const {return count(0,r,bit);}
    std::optional<U> select(U k,bool bit=true) const {
        const U all=ones(root_,n_);
        if(k>=(bit?all:n_-all))return std::nullopt;
        return select(root_,0,n_,k,bit,false);
    }
};

} // namespace eez::daily
