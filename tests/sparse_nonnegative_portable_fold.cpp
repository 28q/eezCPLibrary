#include "fast/convolution/SparseNonnegativeConvolution.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

namespace sn = eez::fast::sparse_nonnegative_detail;
namespace nt = eez::fast::convolution64_detail;
using U = std::uint64_t;
using F = std::uint32_t;
using S = std::size_t;

static std::size_t check_mask(const std::vector<F>& ids, S n, const sn::FoldSparseStages& plan) {
    std::vector<unsigned char> active(n / 8);
    for (F id : ids) active[id / 8] = 1;
    std::size_t entries = 0;
    S span = n / 16;
    for (S i = 0; i < plan.count; ++i, span /= 2) {
        assert(span > 0);
        std::vector<F> expected;
        for (S base = 0; base < active.size(); base += 2 * span) {
            for (S j = 0; j < span; ++j) {
                if (active[base + j] || active[base + span + j]) {
                    expected.push_back(static_cast<F>(8 * (base + j)));
                    active[base + j] = active[base + span + j] = 1;
                }
            }
        }
        assert(expected == plan.anchors[i]);
        entries += expected.size();
    }
    assert(entries <= n / 8);
    return entries;
}

template<U P, U G>
static void check(const std::vector<F>& ids, S n, const sn::FoldSparseStages& schedule,
                  std::mt19937_64& rng) {
    const auto tw = nt::roots<P, G>(n);
    std::vector<F> initial(n);
    for (F id : ids) initial[id] = static_cast<F>(rng() % P);
    auto expected=initial,scalar=initial;
    nt::forward<P>(expected,tw);
    using Scalar=sn::FoldScalar<P>;
    std::vector<F> quotient(n);
    for (S i=0; i<n; ++i) {
        quotient[i]=Scalar::quote(tw[i]);
        const F x=static_cast<F>(rng()%P);
        assert(Scalar::mul_const(x,tw[i],quotient[i])==U(x)*tw[i]%P);
        assert(Scalar::mul_const(static_cast<F>(P-1),tw[i],quotient[i])==U(P-1)*tw[i]%P);
    }
    sn::fold_scalar_forward<P>(scalar,tw,quotient,schedule);
    assert(expected==scalar);
    auto inverse=tw;
    for(S k=2;k<n;k*=2)for(S j=1;j<k;++j)inverse[k+j]=static_cast<F>(P-tw[2*k-j]);
    for(S i=0;i<n;++i){
        const F q=Scalar::quote(inverse[i]);
        if(tw[i]&&inverse[i]!=tw[i]) {
            const S k=std::bit_floor(i),j=i-k;
            assert(j&&q==static_cast<F>(~Scalar::quote(tw[2*k-j])));
        }
        quotient[i]=q;
    }
    sn::fold_scalar_inverse<P>(scalar,inverse,quotient);
    assert(initial==scalar);

}

int main() {
    std::mt19937_64 rng(0x2439d92d419bfc6cULL);
    std::size_t cases = 0, entries = 0, scheduled = 0;
    for (S n : {64, 16384, 32768, 65536, 131072, 262144, 524288}) {
        for (unsigned mode = 0; mode < 7; ++mode) {
            const S k = mode == 0 ? 0 : mode == 1 ? 1 : mode == 2 ? 17 :
                mode == 3 ? 448 : mode == 4 ? n / 256 : mode == 5 ? n / 32 : n / 32 + 1;
            std::vector<F> ids;
            for (S i = 0; i < k; ++i) {
                const S v = mode == 1 ? n - 1 : mode == 3 ? ((i * n / 512) + (i & 7)) % n :
                    mode == 4 ? n / 2 + i % 16 : rng() % n;
                ids.push_back(static_cast<F>(v));
            }
            const auto plan = sn::fold_sparse_stages(ids, n);
            entries += check_mask(ids, n, plan);
            scheduled += plan.count;
            check<998244353,3>(ids, n, plan, rng);
            check<2113929217,5>(ids, n, plan, rng);
            cases += 2;
        }
    }
    assert(scheduled && entries);
    std::cout << cases << " exact transforms, " << scheduled << " planned stages, "
              << entries << " checked anchors\n";
}
