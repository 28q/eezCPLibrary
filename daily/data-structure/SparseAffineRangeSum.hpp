#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseAffineRangeSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseAffineRangeSum.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// The implicit array starts with a single uniform value.
template<class T>
class SparseAffineRangeSum {
    using I=std::uint32_t;
    using U=std::uint64_t;
    struct Affine {T a,b;};
    using Tag=std::optional<Affine>;
    struct Node {T sum,fill;Tag lazy;I left=0,right=0;};
    U n_;
    T initial_;
    std::vector<Node> nodes_;

    static Affine compose(const Affine& newer,const Affine& older){
        return {newer.a*older.a,newer.a*older.b+newer.b};
    }
    static Tag join(const Tag& newer,const Tag& older){
        return newer&&older ? Tag(compose(*newer,*older)) : (newer?newer:older);
    }
    static T map(const Affine& f,const T& v,U len){return f.a*v+f.b*T(len);}
    static T point(const Affine& f,const T& v){return f.a*v+f.b;}
    I make(U len,const T& fill){
        if(nodes_.size()>std::numeric_limits<I>::max())throw std::length_error("SparseAffineRangeSum nodes");
        nodes_.push_back({fill*T(len),fill,std::nullopt});return static_cast<I>(nodes_.size()-1);
    }
    void cover(I p,U len,const Affine& f){
        auto& a=nodes_[p];
        a.sum=map(f,a.sum,len);
        if(a.left||a.right)a.lazy=join(Tag(f),a.lazy);
        else a.fill=point(f,a.fill);
    }
    void push(I p,U left,U right){
        auto& a=nodes_[p];
        if(!a.lazy)return;
        const auto f=*a.lazy;
        if(a.left)cover(a.left,left,f);
        if(a.right)cover(a.right,right,f);
        a.fill=point(f,a.fill);a.lazy.reset();
    }
    I update(I p,U l,U r,U a,U b,const Affine& f,const T& fill){
        if(r<=a||b<=l)return p;
        if(!p)p=make(r-l,fill);
        if(a<=l&&r<=b){cover(p,r-l,f);return p;}
        const U m=l+(r-l)/2;
        push(p,m-l,r-m);
        T child_fill=nodes_[p].fill;
        I x=update(nodes_[p].left,l,m,a,b,f,child_fill);
        I y=update(nodes_[p].right,m,r,a,b,f,child_fill);
        auto& q=nodes_[p];q.left=x;q.right=y;
        q.sum=(x?nodes_[x].sum:child_fill*T(m-l))+(y?nodes_[y].sum:child_fill*T(r-m));
        return p;
    }
    T read(I p,U l,U r,U a,U b,const Tag& carry,const T& fill) const {
        if(r<=a||b<=l)return T{};
        if(!p||(!nodes_[p].left&&!nodes_[p].right)){
            const auto& x=p?nodes_[p].fill:fill;
            return (carry?point(*carry,x):x)*T((r<b?r:b)-(l>a?l:a));
        }
        const auto& x=nodes_[p];
        if(a<=l&&r<=b)return carry?map(*carry,x.sum,r-l):x.sum;
        auto c=join(carry,x.lazy);
        U m=l+(r-l)/2;
        return read(x.left,l,m,a,b,c,x.fill)+read(x.right,m,r,a,b,c,x.fill);
    }
    void check(U l,U r)const{if(l>r||r>n_)throw std::out_of_range("SparseAffineRangeSum range");}
    I root_=0;

public:
    explicit SparseAffineRangeSum(U n,T initial=T{}):n_(n),initial_(std::move(initial)){
        nodes_.push_back({T{},initial_,std::nullopt});
    }
    U size()const{return n_;}
    std::size_t allocated_nodes()const{return nodes_.size()-1;}
    void apply(U l,U r,const T& a,const T& b){
        check(l,r);if(l<r)root_=update(root_,0,n_,l,r,{a,b},initial_);
    }
    T sum(U l,U r)const{
        check(l,r);
        return l==r?T{}:read(root_,0,n_,l,r,std::nullopt,initial_);
    }
    T get(U i)const{
        if(i>=n_)throw std::out_of_range("SparseAffineRangeSum point");
        return sum(i,i+1);
    }
};

} // namespace eez::daily
