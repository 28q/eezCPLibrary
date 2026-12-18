#include "../daily/data-structure/ForwardJumpSequence.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <vector>

using eez::daily::ForwardJumpSequence;
using I = std::size_t;
using U = std::uint64_t;

struct Label {
    U multiplier, offset, cost;
};
constexpr U mod = 65521;
constexpr Label identity{1,0,0};
auto compose = [](const Label& a,const Label& b) {
    return Label{a.multiplier*b.multiplier%mod,
        (b.multiplier*a.offset+b.offset)%mod,a.cost+b.cost};
};

template<class Walk>
void verify(const Walk& result,const std::vector<I>& to,const std::vector<Label>& a,
            I start,U steps,I limit,U budget) {
    I count = 0;
    std::optional<I> last;
    U cost = 0, v0 = 0, v1 = 1;
    auto i = start;
    while (i < to.size() && i < limit && count < steps && a[i].cost <= budget-cost) {
        const auto& x = a[i];
        v0 = (x.multiplier*v0+x.offset)%mod;
        v1 = (x.multiplier*v1+x.offset)%mod;
        cost += x.cost;
        ++count;
        last = i;
        i = to[i];
    }
    assert(result.destination == i && result.last_source == last && result.steps == count);
    assert(result.aggregate.cost == cost);
    assert(result.aggregate.offset == v0);
    assert(result.aggregate.multiplier == (mod+v1-v0)%mod);
}

int main() {
    constexpr auto inf = std::numeric_limits<U>::max();
    std::mt19937_64 gen(5484952);
    for (unsigned t = 0; t < 900; ++t) {
        const I n = t%140;
        std::vector<I> next(n);
        std::vector<Label> a(n);
        const auto label = [&]() { return Label{gen()%mod,gen()%mod,gen()%16}; };
        const auto destination = [&](I i) { return std::min(n,i+1+static_cast<I>(gen()%9)); };
        for (I i = 0; i < n; ++i) next[i] = destination(i),a[i] = label();
        ForwardJumpSequence ds(next,a,compose,identity,t%29);
        for (unsigned q = 0; q < 100; ++q) {
            if (n && q%2 == 0) {
                const I i = gen()%n;
                if (q%6 == 0) ds.set(i,next[i]=destination(i),a[i]=label());
                else if (q%6 == 2) ds.set_next(i,next[i]=destination(i));
                else ds.set_label(i,a[i]=label());
                assert(ds.next(i) == next[i] && ds.label(i).offset == a[i].offset);
            }
            const I s = gen()%(n+1), limit = (q%3 == 0 ? n : gen()%(n+1));
            const U length = (q%5 == 0 ? inf : gen()%32), budget = gen()%127;
            verify(ds.walk(s,length),next,a,s,length,n,inf);
            verify(ds.exit(s,limit),next,a,s,inf,limit,inf);
            verify(ds.max_prefix(s,[=](const auto& x){return x.cost <= budget;}),
                   next,a,s,inf,n,budget);
        }
    }

    constexpr I n = 210000;
    std::vector<I> next(n);
    std::iota(next.begin(),next.end(),I{1});
    std::vector<U> values(n,2);
    ForwardJumpSequence chain(next,values,std::plus<U>{},U{0});
    auto full = chain.walk(0,inf);
    assert(full.destination == n && full.steps == n && full.last_source == n-1);
    assert(full.aggregate == 2*n);
    auto until = chain.exit(1,n/2);
    assert(until.last_source == n/2-1 && until.aggregate == n-2);
    chain.set(n/3,n,4);
    full = chain.exit(0,n/2);
    assert(full.destination == n && full.steps == n/3+1 && full.aggregate == 2*(n/3)+4);
    auto budget = chain.max_prefix(0,[](U s){return s <= 2*(n/3)+3;});
    assert(budget.destination == n/3 && budget.steps == n/3 && budget.last_source == n/3-1);
    assert(!chain.walk(n,5).last_source);
    try { chain.set_next(0,0); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)chain.max_prefix(0,[](U){return false;}); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)chain.exit(0,n+1); assert(false); }
    catch (const std::out_of_range&) {}

    const ForwardJumpSequence bool_labels(std::vector<I>{1,2},std::vector<bool>{true,false},
                                          std::logical_and<bool>{},true);
    assert(bool_labels.label(0) && !bool_labels.walk(0,2).aggregate);
}
