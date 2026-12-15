#include "../daily/linear-algebra/XorBasis.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using eez::daily::XorBasis;

static void check(const XorBasis<std::uint8_t>& b, const std::vector<int>& xs) {
    std::vector<int> space{0};
    for (int x : xs) {
        int n = int(space.size());
        for (int j = 0; j < n; ++j) space.push_back(space[j]^x);
    }
    std::sort(space.begin(),space.end());
    space.erase(std::unique(space.begin(),space.end()),space.end());
    assert((1u << b.rank()) == space.size());
    for (int x = 0; x < 16; ++x) {
        assert(b.contains(x) == std::binary_search(space.begin(),space.end(),x));
        std::vector<int> shift;
        for (int y : space) shift.push_back(x^y);
        std::sort(shift.begin(),shift.end());
        assert(b.minimum(x) == shift.front() && b.maximum(x) == shift.back());
        for (std::size_t k=0; k<shift.size(); ++k) assert(b.kth(x,k) == shift[k]);
        assert(!b.kth(x,shift.size()));
    }
}
int main() {
    for (int mask=0; mask<4096; ++mask) {
        XorBasis<std::uint8_t> b;
        std::vector<int> selected;
        for (int i=0; i<12; ++i) if ((mask>>i)&1) {
            auto old = b.rank();
            bool fresh = b.insert(i+1);
            assert(b.rank() == old+fresh);
            assert(!b.insert(i+1));
            selected.push_back(i+1);
        }
        check(b,selected);
    }
    std::mt19937 rng(235768);
    for (int t=0;t<300;++t) {
        XorBasis<std::uint8_t> b;
        std::vector<int> selected;
        int prefix=rng()%6;
        for (int i=0;i<10;++i) {
            if (i==prefix) {
                int token=b.snapshot();
                b.insert(201);
                b.insert(223);
                b.rollback(token);
                check(b,selected);
            }
            selected.push_back(rng()%16);
            b.insert(selected.back());
        }
        check(b,selected);
    }
    XorBasis<> b;
    using U = std::uint64_t;
    const U top=U(1)<<63, max=~U(0);
    assert(b.kth(max,0)==max && !b.kth(max,1));
    assert(b.insert(top|7) && !b.insert(top|7));
    assert(b.minimum(max)==(max^(top|7)) && b.kth(0,1)==(top|7));
    for (int i=0;i<63;++i) assert(b.insert(U(1)<<i));
    assert(b.rank()==64 && b.kth(top,max)==max && b.kth(max,top)==top);
    b.rollback(0);
    assert(b.rank()==0 && !b.contains(top));
}
