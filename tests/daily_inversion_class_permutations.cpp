#include "../daily/algorithm/InversionClassPermutations.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using P = eez::daily::InversionClassPermutations;
using Seq = std::vector<std::size_t>;
using U = std::uint64_t;

static U inv(const Seq& a) {
    U ans = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < i; ++j) ans += a[j] > a[i];
    return ans;
}
struct Big {
    std::array<std::uint32_t,4> x{};
    Big& operator+=(const Big& b) {
        U carry = 0;
        for (std::size_t i = 0; i < x.size(); ++i) {
            const U z = U(x[i])+b.x[i]+carry;
            x[i] = std::uint32_t(z);
            carry = z>>32;
        }
        assert(!carry);
        return *this;
    }
    std::optional<U> narrow() const {
        if (x[2] || x[3]) return std::nullopt;
        return U(x[0]) | (U(x[1])<<32);
    }
};
static std::vector<std::vector<Big>> exact_table(std::size_t n) {
    std::vector<std::vector<Big>> f(n+1);
    f[0].resize(1);
    f[0][0].x[0] = 1;
    for (std::size_t d = 1; d <= n; ++d) {
        f[d].resize(d*(d-1)/2+1);
        for (std::size_t k = 0; k < f[d-1].size(); ++k)
            for (std::size_t i = 0; i < d; ++i) f[d][k+i] += f[d-1][k];
    }
    return f;
}
static Big independent_rank(const std::vector<std::vector<Big>>& f, Seq p, std::size_t k) {
    Seq available(p.size());
    std::iota(available.begin(),available.end(),0);
    Big ans;
    for (auto x : p) {
        const auto it = std::find(available.begin(),available.end(),x);
        assert(it != available.end());
        const auto d = std::size_t(it-available.begin());
        const auto& next = f[available.size()-1];
        for (std::size_t i = 0; i < d && i <= k; ++i)
            if (k-i < next.size()) ans += next[k-i];
        assert(k >= d);
        k -= d;
        available.erase(it);
    }
    assert(k == 0);
    return ans;
}
int main() {
    for (std::size_t n = 0; n <= 8; ++n) {
        Seq a(n);
        std::iota(a.begin(),a.end(),0);
        std::vector<std::vector<Seq>> bins(n ? n*(n-1)/2+1 : 1);
        do { bins[inv(a)].push_back(a); } while (std::next_permutation(a.begin(),a.end()));
        for (std::size_t k = 0; k < bins.size(); ++k) {
            const P p(n,k);
            assert(p.count() == bins[k].size());
            for (std::size_t i = 0; i < bins[k].size(); ++i) {
                assert(p.kth(i) == bins[k][i]);
                assert(p.rank(bins[k][i]) == i);
            }
            assert(!p.kth(bins[k].size()));
        }
    }
    bool bad = false;
    try { (void)P(0,1); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    for (const Seq& a : {Seq{0,0,2},Seq{0,1},Seq{0,1,3},Seq{0,1,2}}) {
        bad = false;
        try { (void)P(3,1).rank(a); } catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
    }
    const auto f = exact_table(32);
    const auto top = std::numeric_limits<U>::max();
    std::mt19937_64 rng(3979);
    for (std::size_t n = 18; n <= 32; ++n)
      for (std::size_t k = 0; k < f[n].size(); ++k) {
        const P p(n,k);
        const auto count = f[n][k].narrow();
        assert(p.count() == count);
        const U variants[] = {0,count ? *count-1 : top,count ? rng()%*count : rng()};
        for (auto r : variants) {
            const auto a = p.kth(r);
            assert(a && inv(*a) == k && p.rank(*a) == r);
            assert(independent_rank(f,*a,k).narrow() == r);
        }
        if (!count) {
            auto mirror = P(n,n*(n-1)/2-k);
            const auto a = *mirror.kth(0);
            auto last = a;
            for (auto& v : last) v = n-1-v;
            assert(!p.rank(last));
            assert(!independent_rank(f,last,k).narrow());
        }
      }
    constexpr std::size_t n = 27000;
    const P almost_sorted(n,1), almost_reversed(n,U(n)*(n-1)/2-1);
    assert(almost_sorted.count() == n-1 && almost_reversed.count() == n-1);
    auto first = almost_sorted.kth(0);
    assert(first && first->back() == n-2 && almost_sorted.rank(*first) == 0);
    const auto last = almost_reversed.kth(n-2);
    assert(last && almost_reversed.rank(*last) == n-2);
}
