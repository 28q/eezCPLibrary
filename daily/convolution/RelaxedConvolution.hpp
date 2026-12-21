#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/RelaxedConvolution.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/RelaxedConvolution.hpp.html

#include <cstddef>
#include <functional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Both input streams are extended together. Returns c_t = sum_i a_i*b_(t-i)
// on the push at timestamp t. The block backend must preserve operand order.
template<class T,class Convolution,class Add=std::plus<T>,class Multiply=std::multiplies<T>>
class RelaxedConvolution {
    T zero;
    [[no_unique_address]] Convolution convolution;
    [[no_unique_address]] Add add;
    [[no_unique_address]] Multiply mul;
    std::vector<T> a,b,out;

    void accumulate(std::size_t i,const T& x) { out[i]=add(out[i],x); }

    void schedule(std::size_t p,std::size_t w,std::size_t x,std::size_t y) {
        if(w<=32) {
            for(std::size_t i=0;i<w;++i)
                for(std::size_t j=0;j<w;++j)
                    accumulate(p+i+j,mul(a[x+i],b[y+j]));
        } else {
            auto block=convolution(std::span<const T>(a).subspan(x,w),
                                   std::span<const T>(b).subspan(y,w));
            if(block.size()!=2*w-1)
                throw std::length_error("invalid relaxed convolution block size");
            for(std::size_t j=0;j<block.size();++j) accumulate(p+j,block[j]);
        }
    }

public:
    RelaxedConvolution(T identity,Convolution backend,Add addition={},Multiply multiplication={})
        : zero(std::move(identity)),convolution(std::move(backend)),
          add(std::move(addition)),mul(std::move(multiplication)) {}

    std::size_t size() const { return a.size(); }

    T push(const T& x,const T& y) {
        a.push_back(x);
        b.push_back(y);
        const std::size_t p=a.size(),t=p-1;
        if(out.size()<p) out.resize(p,zero);
        accumulate(t,mul(a[0],b[t]));
        if(t) accumulate(t,mul(a[t],b[0]));

        // Assign positive index pairs to the scale w <= min(i,j) < 2*w.
        // Each later w-block completed at p contributes starting at sum p.
        for(std::size_t w=1;w<=p/2 && p%w==0;w*=2) {
            if(2*w-1>out.max_size()-p)
                throw std::length_error("relaxed convolution too large");
            const std::size_t end=p+(2*w-1);
            if(out.size()<end) out.resize(end,zero);
            schedule(p,w,w,p-w);
            if(w!=p-w) schedule(p,w,p-w,w);
        }
        return out[t];
    }
};

} // namespace eez::daily
