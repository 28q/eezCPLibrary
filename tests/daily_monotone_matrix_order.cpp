#include "../daily/algorithm/MonotoneMatrixOrder.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::MonotoneMatrixOrder;
using I = std::int64_t;
using U = std::uint64_t;

template<class Matrix, class Less>
void verify(const Matrix& a, const Less& less, std::mt19937& gen, bool exhaustive) {
    const auto h = a.size(), w = a.front().size();
    const MonotoneMatrixOrder ds(h,w,[&](std::size_t i,std::size_t j) { return a[i][j]; },less);
    std::vector<I> flat;
    for (const auto& row : a) flat.insert(flat.end(),row.begin(),row.end());
    std::sort(flat.begin(),flat.end(),less);
    assert(ds.size() == flat.size());
    assert(!ds.kth(flat.size()));
    for (std::size_t t = 0; t < (exhaustive ? flat.size() : 13); ++t) {
        const auto k = exhaustive ? t : gen()%flat.size();
        const auto selected = ds.kth(k);
        assert(selected && selected->value == flat[k]);
        const I bound = flat[k];
        const auto lo = std::lower_bound(flat.begin(),flat.end(),bound,less);
        const auto hi = std::upper_bound(flat.begin(),flat.end(),bound,less);
        const auto rank = ds.rank(bound);
        assert(rank.less == static_cast<U>(lo-flat.begin()) && rank.equal == static_cast<U>(hi-lo));
        assert(ds.count_less(bound) == rank.less && ds.count_band(bound,bound) == rank.equal);
        assert(selected->ranks.less == rank.less && selected->ranks.equal == rank.equal);
        for (std::size_t i = 0; i < h; ++i) {
            auto f = std::find(a[i].begin(),a[i].end(),bound);
            if (f == a[i].end()) continue;
            const auto j = static_cast<std::size_t>(f-a[i].begin());
            assert(rank.first_equal->row == i && rank.first_equal->column == j);
            assert(selected->ranks.first_equal->row == i && selected->ranks.first_equal->column == j);
            break;
        }
        I low = static_cast<I>(gen()%300)-150, high = static_cast<I>(gen()%300)-150;
        if (less(high,low) && t%3) std::swap(low,high);
        const auto expected = std::count_if(flat.begin(),flat.end(),[&](I x) {
            return !less(x,low) && !less(high,x);
        });
        assert(ds.count_band(low,high) == static_cast<U>(expected));
    }
}

int main() {
    std::mt19937 gen(865688);
    for (int code = 0; code < 19683; ++code) {
        auto m = code;
        std::array<std::array<I,3>,3> a{};
        for (auto& row : a) for (auto& x : row) x = m%3, m /= 3;
        bool valid = true;
        for (unsigned i = 0; i < 3; ++i) for (unsigned j = 0; j < 3; ++j)
            valid &= (!i || a[i-1][j] <= a[i][j]) && (!j || a[i][j-1] <= a[i][j]);
        if (valid) verify(a,std::less<>{},gen,true);
    }
    for (unsigned t = 0; t < 1500; ++t) {
        const auto h = 1u + gen()%25, w = 1u + gen()%31;
        std::vector<std::vector<I>> a(h,std::vector<I>(w));
        for (std::size_t i = 0; i < h; ++i) for (std::size_t j = 0; j < w; ++j) {
            I x = -100;
            if (i) x = std::max(x,a[i-1][j]);
            if (j) x = std::max(x,a[i][j-1]);
            a[i][j] = x + static_cast<I>(gen()%9);
        }
        if (t%2) {
            for (auto& row : a) for (auto& x : row) x = -x;
            verify(a,std::greater<>{},gen,false);
        } else verify(a,std::less<>{},gen,false);
    }

    struct Key { unsigned group, unrelated; };
    const MonotoneMatrixOrder grouped(12,3,
            [](auto i,auto j) { return Key{static_cast<unsigned>(i/2+j),
                static_cast<unsigned>(10*i+j)}; },
            [](const Key& a,const Key& b) { return a.group < b.group; });
    const auto result = grouped.kth(14);
    assert(result->value.group == 3 && result->value.unrelated == 22);
    assert(result->ranks.first_equal->row == 2 && result->ranks.first_equal->column == 2);
    assert(result->ranks.less == 12 && result->ranks.equal == 6);

    const MonotoneMatrixOrder empty(42,0,[](auto,auto) { assert(false); return 1; });
    assert(empty.size() == 0 && empty.count_band(0,1) == 0 && !empty.kth(0));
    assert(!empty.rank(1).first_equal);
    const auto width = std::numeric_limits<std::size_t>::max();
    const MonotoneMatrixOrder ultra_wide(1,width,[](auto,auto j) { return static_cast<U>(j); });
    assert(ultra_wide.count_band(0,width) == width);
    assert(ultra_wide.kth(width-1)->value == width-1);
    assert(ultra_wide.kth(0)->value == 0);

    if constexpr (sizeof(std::size_t) >= sizeof(U)) {
        try {
            (void)MonotoneMatrixOrder(width,2,[](auto,auto) { return 0; });
            assert(false);
        } catch (const std::length_error&) {}
        std::size_t calls = 0;
        const std::size_t n = width/4;
        const MonotoneMatrixOrder ultra_tall(n,3,[&](auto i,auto j) {
            ++calls;
            return static_cast<U>(i)*3+j;
        });
        const auto middle = ultra_tall.size()/2;
        const auto witness = ultra_tall.kth(middle);
        assert(witness->value == middle && witness->ranks.less == middle);
        assert(witness->ranks.first_equal->row == middle/3 && witness->ranks.first_equal->column == middle%3);
        assert(calls < 30000);
    }
}
