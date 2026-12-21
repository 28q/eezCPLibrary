#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DenseSegmentTree2D.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DenseSegmentTree2D.hpp.html
#include "SegmentTree.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T,class Op>
class DenseSegmentTree2D {
    using S=std::size_t;
    S h_,w_,ybase_,xbase_,stride_;
    T id_;
    [[no_unique_address]] Op op_;
    std::vector<T> a_;

    S i(S y,S x) const { return y*stride_+x; }
    T row(S y,S l,S r) const {
        T acc=id_;
        for(l+=xbase_,r+=xbase_;l<r;l>>=1,r>>=1){
            if(l&1)acc=op_(acc,a_[i(y,l++)]);
            if(r&1)acc=op_(acc,a_[i(y,--r)]);
        }
        return acc;
    }
    void check(S y,S x) const {
        if(y>=h_||x>=w_)throw std::out_of_range("DenseSegmentTree2D point");
    }

public:
    DenseSegmentTree2D(S h,S w,T identity,Op op)
        :h_(h),w_(w),ybase_(segment_tree_detail::leaves(h)),xbase_(segment_tree_detail::leaves(w)),
         stride_(xbase_*2),id_(std::move(identity)),op_(std::move(op)) {
        if(h_&&w_){
            if(ybase_*2>a_.max_size()/stride_)throw std::length_error("DenseSegmentTree2D grid");
            a_.assign(ybase_*2*stride_,id_);
        }
    }
    DenseSegmentTree2D(const std::vector<std::vector<T>>& grid,T identity,Op op)
        :DenseSegmentTree2D(grid.size(),grid.empty()?0:grid.front().size(),std::move(identity),std::move(op)){
        for(const auto& row:grid)if(row.size()!=w_)throw std::invalid_argument("DenseSegmentTree2D ragged grid");
        if(a_.empty())return;
        for(S y=0;y<h_;++y){
            for(S x=0;x<w_;++x)a_[i(y+ybase_,x+xbase_)]=grid[y][x];
            for(S x=xbase_;--x;)a_[i(y+ybase_,x)]=op_(a_[i(y+ybase_,2*x)],a_[i(y+ybase_,2*x+1)]);
        }
        for(S y=ybase_;--y;)for(S x=1;x<stride_;++x)
            a_[i(y,x)]=op_(a_[i(2*y,x)],a_[i(2*y+1,x)]);
    }
    S height() const{return h_;}
    S width() const{return w_;}
    T get(S y,S x) const{check(y,x);return a_[i(y+ybase_,x+xbase_)];}
    void set(S y,S x,const T& value) {
        check(y,x);y+=ybase_;x+=xbase_;
        a_[i(y,x)]=value;
        for(S k=x;k>>=1;)a_[i(y,k)]=op_(a_[i(y,2*k)],a_[i(y,2*k+1)]);
        while(y>>=1)for(S k=x;k;k>>=1)a_[i(y,k)]=op_(a_[i(2*y,k)],a_[i(2*y+1,k)]);
    }
    T fold(S y0,S x0,S y1,S x1) const {
        if(y0>y1||x0>x1||y1>h_||x1>w_)throw std::out_of_range("DenseSegmentTree2D range");
        if(y0==y1||x0==x1)return id_;
        T acc=id_;
        for(y0+=ybase_,y1+=ybase_;y0<y1;y0>>=1,y1>>=1){
            if(y0&1)acc=op_(acc,row(y0++,x0,x1));
            if(y1&1)acc=op_(acc,row(--y1,x0,x1));
        }
        return acc;
    }
};

} // namespace eez::daily
