#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/BitSegmentTree.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/BitSegmentTree.hpp.html
#include <bit>
#include <cassert>
#include <stdexcept>
#include <vector>
namespace eez::fast {
template<class S, auto Op, auto Identity>
class BitSegmentTree {
    int n_, base_;
    std::vector<S> a_;
    static int base_for(std::size_t n) {
        if(n > (1u<<29)) throw std::length_error("BitSegmentTree size");
        return static_cast<int>(std::bit_ceil(static_cast<unsigned>(n)));
    }

    // The first candidate node is known to fail. Descend, consuming good siblings.
    int search_down(int p, S& v, auto& f, bool left) const {
        while(p<base_){
            int q=p*2+!left;
            auto w=left?Op(v,a_[q]):Op(a_[q],v);
            if(f(w)){v=w;q^=1;}
            p=q;
        }
        return p-base_+!left;
    }
public:
    explicit BitSegmentTree(int n=0):n_(n),base_(base_for(static_cast<unsigned>(n))),a_(2u*base_,Identity()) {}
    explicit BitSegmentTree(const std::vector<S>& v)
        :n_(0),base_(base_for(v.size())),a_(2u*base_,Identity()) {
        n_=static_cast<int>(v.size());
        for(int i=0;i<n_;++i)a_[base_+i]=v[i];
        for(int p=base_-1;p;--p)a_[p]=Op(a_[p*2],a_[p*2+1]);
    }
    void set(int i,S x){
        assert(0<=i&&i<n_);
        int p=base_+i;
        a_[p]=x;
        for(p>>=1;p;p>>=1)a_[p]=Op(a_[p*2],a_[p*2+1]);
    }
    S get(int i)const{assert(0<=i&&i<n_);return a_[base_+i];}
    S all_prod()const{return a_[1];}
    S prod(int l,int r)const{
        assert(0<=l&&l<=r&&r<=n_);
        if(l==r)return Identity();
        const auto len=static_cast<unsigned>(r-l);
        if(std::has_single_bit(len) && (static_cast<unsigned>(l)&(len-1))==0)
            return a_[(base_+l)>>std::countr_zero(len)];
        // Split at the least common ancestor. Consume the two disjoint covers
        // from the outside in, skipping zero bits of their lengths.
        const auto half=std::bit_floor(static_cast<unsigned>(l^(r-1)));
        const auto mid=static_cast<unsigned>(r-1)&~(half-1);
        auto x=mid-l,y=r-mid;
        const auto p=static_cast<unsigned>(base_+l-1), q=static_cast<unsigned>(base_+r);
        S vl=a_[(p>>std::countr_zero(x))+1], vr=a_[(q>>std::countr_zero(y))-1];
        x&=x-1; y&=y-1;
        while(x){vl=Op(vl,a_[(p>>std::countr_zero(x))+1]);x&=x-1;}
        while(y){vr=Op(a_[(q>>std::countr_zero(y))-1],vr);y&=y-1;}
        return Op(vl,vr);
    }
    int max_right(int l,auto f)const{
        assert(0<=l&&l<=n_&&f(Identity()));
        if(l==n_)return n_;
        auto v=Identity();
        for(unsigned x=static_cast<unsigned>(base_+l); x<2u*base_; ){
            auto step=x&(~x+1);
            const int p=x>>std::countr_zero(step);
            auto w=Op(v,a_[p]);
            if(!f(w))return search_down(p,v,f,true);
            v=w;x+=step;
        }
        return n_;
    }
    int min_left(int r,auto f)const{
        assert(0<=r&&r<=n_&&f(Identity()));
        auto v=Identity();
        for(unsigned x=static_cast<unsigned>(r); x; ){
            auto step=x&(~x+1);
            const int p=((base_+x)>>std::countr_zero(step))-1;
            auto w=Op(a_[p],v);
            if(!f(w))return search_down(p,v,f,false);
            v=w;x-=step;
        }
        return 0;
    }
};
}
