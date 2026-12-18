#include "../daily/algorithm/SubarrayExtremaProfile.hpp"

#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <random>
#include <vector>

using I = std::int64_t;
struct Mod {
    int x = 0;
    explicit Mod(int value = 0) : x((value%13+13)%13) {}
    Mod& operator+=(Mod b) { x = (x+b.x)%13; return *this; }
    Mod& operator-=(Mod b) { x = (x+13-b.x)%13; return *this; }
};
template<class T, class Less, class Weight>
static void check(const std::vector<T>& a, Less less, Weight weight) {
    eez::daily::SubarrayExtremaProfile<T,Less> p(a,less);
    const auto ans = p.best_by_length();
    const auto sum = p.template sum_by_length<I>(weight);
    const auto modular = p.template sum_by_length<Mod>(
        [&](std::size_t i, T item) { return Mod(static_cast<int>(weight(i,item) % 13)); },Mod{});
    const auto n = a.size();
    assert(ans.size() == n && p.size() == n && sum.size() == n);
    for (std::size_t k = 1; k <= n; ++k) {
        std::size_t best = n, left = n;
        I acc = 0;
        std::vector<std::size_t> counts(n);
        for (std::size_t i = 0; i+k <= n; ++i) {
            auto owner = i;
            for (std::size_t j = i+1; j < i+k; ++j)
                if (less(a[j],a[owner])) owner = j;
            ++counts[owner];
            acc += weight(owner,a[owner]);
            if (best == n || less(a[best],a[owner]) ||
                (!less(a[owner],a[best]) && owner < best)) {
                best = owner;
                left = i;
            }
        }
        for (std::size_t i = 0; i < n; ++i)
            assert(p.owned_count(i,k) == counts[i]);
        assert(sum[k-1] == acc && modular[k-1].x == (acc%13+13)%13);
        assert(ans[k-1].extremum == best && ans[k-1].left == left && ans[k-1].right == left+k);
    }
    for (std::size_t i = 0; i < n; ++i) {
        const auto [l,r] = p.span(i);
        assert(l <= i && i < r && r <= n && p.owned_count(i,r-l) == 1);
        assert(p.owned_count(i,0) == 0 && p.owned_count(i,n+1) == 0);
        assert(p.owned_count(i,r-l+1) == 0);
    }
}
int main() {
    const auto weight = [](std::size_t i, I v) { return v%37 - 5*I(i); };
    for (int n = 0, cases = 1; n <= 8; ++n, cases *= 3) {
        for (int code = 0; code < cases; ++code) {
            std::vector<I> a(n);
            int x = code;
            for (auto& y : a) { y = x%3-1; x /= 3; }
            check(a,std::less<>{},weight);
            check(a,std::greater<>{},weight);
        }
    }
    std::mt19937_64 rng(591829);
    const I vals[] = {std::numeric_limits<I>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<I>::max()};
    for (int t = 0; t < 2200; ++t) {
        std::vector<I> a(rng()%41);
        for (auto& x : a) x = vals[rng()%9];
        check(a,std::less<>{},weight);
        check(a,[](I x,I y) { return (x > 0) < (y > 0); },weight);
    }
    const auto sample = [](std::vector<I> a, const std::vector<I>& expected) {
        eez::daily::SubarrayExtremaProfile p(a);
        const auto ans = p.best_by_length();
        for (std::size_t k = 0; k < a.size(); ++k) assert(a[ans[k].extremum] == expected[k]);
    };
    sample({2,6,1,12},{12,2,1,1});
    sample({1,2,3,5,1,13,3},{13,3,2,1,1,1,1});
    sample({3,5,4,7,6,2},{7,6,4,4,3,2});

    using eez::daily::SubarrayExtremaProfile;
    const SubarrayExtremaProfile<bool> binary({true,true,false,false,true});
    assert((binary.sum_by_length<int>() == std::vector<int>{3,1,0,0,0}));
    constexpr std::size_t n = 300000;
    std::vector<I> a(n);
    for (std::size_t i = 0; i < n; ++i) a[i] = i;
    const SubarrayExtremaProfile p(a);
    const auto ans = p.best_by_length();
    const auto sum = p.sum_by_length<I>();
    for (std::size_t k = 1; k <= n; ++k) {
        assert(ans[k-1].left == n-k && ans[k-1].right == n && ans[k-1].extremum == n-k);
        assert(sum[k-1] == I(n-k)*I(n-k+1)/2);
    }
}
