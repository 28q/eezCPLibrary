#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/FourierTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/FourierTransform.hpp.html
#include <bit>
#include <cmath>
#include <complex>
#include <cstddef>
#include <limits>
#include <numbers>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
using FourierComplex=std::complex<long double>;

namespace fourier_detail {
inline std::size_t padded_size(std::size_t n) {
    if(n>std::bit_floor(std::vector<FourierComplex>().max_size()))
        throw std::length_error("Fourier transform padding exceeds vector capacity");
    return std::bit_ceil(n);
}
}  // namespace fourier_detail

inline void fft_power_of_two(std::span<FourierComplex> a,bool inverse=false) {
    const auto n=a.size();
    if(!n) return;
    if(!std::has_single_bit(n)) throw std::invalid_argument("FFT size must be a power of two");
    for(std::size_t i=1,j=0;i<n;++i) {
        auto bit=n/2;
        for(;j&bit;bit>>=1) j^=bit;
        j^=bit;
        if(i<j) std::swap(a[i],a[j]);
    }
    constexpr auto pi=std::numbers::pi_v<long double>;
    for(std::size_t half=1;half<n;half*=2) {
        const auto angle=(inverse?pi:-pi)/static_cast<long double>(half);
        const auto step=std::polar(1.0L,angle);
        for(std::size_t i=0;i<n;i+=2*half) {
            FourierComplex w{1};
            for(std::size_t j=0;j<half;++j) {
                if(j && j%256==0) w=std::polar(1.0L,angle*static_cast<long double>(j));
                const auto x=a[i+j],y=a[i+j+half]*w;
                a[i+j]=x+y;a[i+j+half]=x-y;
                w*=step;
            }
        }
    }
    if(inverse) for(auto& x:a) x/=static_cast<long double>(n);
}

// Uses Bluestein's identity when the input length is not a power of two.
inline std::vector<FourierComplex> discrete_fourier_transform(
    std::span<const FourierComplex> input,bool inverse=false) {
    const auto n=input.size();
    if(!n) return {};
    if(std::has_single_bit(n)) {
        std::vector<FourierComplex> out(input.begin(),input.end());
        fft_power_of_two(out,inverse);
        return out;
    }
    if(n>std::numeric_limits<std::size_t>::max()/2) throw std::length_error("Bluestein length overflows");
    const auto m=fourier_detail::padded_size(2*n-1);
    std::vector<FourierComplex> a(m),b(m),chirp(n);
    constexpr auto pi=std::numbers::pi_v<long double>;
    const auto factor=(inverse?pi:-pi)/static_cast<long double>(n);
    const auto period=2*n;
    for(std::size_t i=0,q=0;i<n;++i) {
        chirp[i]=std::polar(1.0L,factor*static_cast<long double>(q));
        a[i]=input[i]*chirp[i];
        b[i]=std::conj(chirp[i]);
        if(i) b[m-i]=b[i];
        const auto step=2*i+1;
        q=q>=period-step?q-(period-step):q+step;
    }
    fft_power_of_two(a);fft_power_of_two(b);
    for(std::size_t i=0;i<m;++i) a[i]*=b[i];
    fft_power_of_two(a,true);
    a.resize(n);
    for(std::size_t i=0;i<n;++i) {
        a[i]*=chirp[i];
        if(inverse) a[i]/=static_cast<long double>(n);
    }
    return a;
}

inline std::vector<long double> real_convolution(
    std::span<const long double> a,std::span<const long double> b) {
    if(a.empty() || b.empty()) return {};
    if(a.size()>std::numeric_limits<std::size_t>::max()-(b.size()-1))
        throw std::length_error("real convolution length overflows");
    const auto n=a.size()+b.size()-1,m=fourier_detail::padded_size(n);
    std::vector<FourierComplex> x(m),y(m);
    for(std::size_t i=0;i<a.size();++i) x[i]=a[i];
    for(std::size_t i=0;i<b.size();++i) y[i]=b[i];
    fft_power_of_two(x);fft_power_of_two(y);
    for(std::size_t i=0;i<m;++i) x[i]*=y[i];
    fft_power_of_two(x,true);
    std::vector<long double> out(n);
    for(std::size_t i=0;i<n;++i) out[i]=x[i].real();
    return out;
}
}  // namespace eez::daily
