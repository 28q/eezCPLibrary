#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SummatoryDeconvolution.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SummatoryDeconvolution.hpp.html

#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// small[x] = sum_{i<=x} f(i), g_sum and h_sum are prefix sums of
// g and g*f (Dirichlet convolution), where g(1) is the ring identity.
template<class T,class G,class H>
T summatory_deconvolution(std::uint64_t n,std::span<const T> small,G g_sum,H h_sum) {
    using U=std::uint64_t;
    if (small.empty()) throw std::invalid_argument("empty prefix table");
    const U b=small.size()-1;
    if (n<=b) return small[n];
    const U d_max=n/(b+1);
    if (b+1<=d_max) throw std::invalid_argument("need floor(sqrt(n)) prefixes");
    std::vector<T> high;
    if (d_max>=high.max_size()) throw std::length_error("too many quotient states");
    high.assign(std::size_t(d_max)+1,small[0]);
    for (U d=d_max;d;--d) {
        const U x=n/d;
        T value=h_sum(x);
        for (U i=2;i<=x;) {
            const U q=x/i,j=x/q;
            // floor(floor(n/d)/i)=floor(n/(d*i)). If q>b, d*i<=d_max.
            const T& f=q<=b ? small[q] : high[d*i];
            value=value-(g_sum(j)-g_sum(i-1))*f;
            if (j==x) break; // avoid overflowing j+1 when x=UINT64_MAX
            i=j+1;
        }
        high[d]=value;
    }
    return high[1];
}

} // namespace eez::daily
