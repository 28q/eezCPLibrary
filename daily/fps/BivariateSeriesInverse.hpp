#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/BivariateSeriesInverse.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/BivariateSeriesInverse.hpp.html
#include "FormalPowerSeries.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Return 1/f modulo (x^height,y^width). Input and output use row-major x then y.
template<class Field,class Convolution>
std::vector<Field> bivariate_series_inverse(std::span<const Field> f,std::size_t height,
                                             std::size_t width,Convolution&& convolution) {
    using V=std::vector<Field>;
    const auto max=std::numeric_limits<std::size_t>::max();
    if (width&&height>max/width) throw std::length_error("bivariate series size");
    if (f.size()!=height*width) throw std::invalid_argument("bivariate series shape");
    if (f.empty()) return {};
    const bool transpose=width>height;
    V transposed;
    if (transpose) {
        transposed.resize(f.size());
        for (std::size_t i=0;i<height;++i)
            for (std::size_t j=0;j<width;++j) transposed[j*height+i]=f[i*width+j];
        f=transposed;
        std::swap(height,width);
    }
    if (width>max/2+1) throw std::length_error("bivariate packing stride");
    const auto stride=width+(width-1);
    if (height-1>(max-width)/stride) throw std::length_error("bivariate packed size");
    const auto packed_size=[&](std::size_t rows) { return (rows-1)*stride+width; };
    auto convolve=[&](std::span<const Field> a,std::span<const Field> b) {
        if (!a.empty()&&a.size()-1>max-b.size()) throw std::length_error("bivariate convolution size");
        return convolution(a,b);
    };
    FormalPowerSeries<Field,decltype(convolve)> univariate(convolve);
    if (width==1) return univariate.inverse(f,height);
    V g=univariate.inverse(f.first(width),width);
    const auto pack=[&](std::span<const Field> a,std::size_t rows) {
        V packed(packed_size(rows));
        for (std::size_t i=0;i<rows;++i)
            std::copy_n(a.data()+i*width,width,packed.data()+i*stride);
        return packed;
    };
    for (std::size_t ready=1;ready<height;) {
        const auto count=std::min(ready,height-ready),next=ready+count;
        const auto b=pack(g,ready);
        V error(packed_size(count));
        {
            auto product=convolve(pack(f,next),b);
            product.resize(packed_size(next),Field{});
            for (std::size_t i=0;i<count;++i)
                for (std::size_t j=0;j<width;++j)
                    error[i*stride+j]=Field{}-product[(ready+i)*stride+j];
        }
        auto append=convolve(b,error);
        append.resize(packed_size(count),Field{});
        g.resize(next*width);
        for (std::size_t i=0;i<count;++i)
            std::copy_n(append.data()+i*stride,width,g.data()+(ready+i)*width);
        ready=next;
    }
    if (!transpose) return g;
    for (std::size_t i=0;i<height;++i)
        for (std::size_t j=0;j<width;++j) transposed[j*height+i]=g[i*width+j];
    return transposed;
}

} // namespace eez::daily
