#include "../daily/string/BinaryCrossSwapEqualization.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

int main() {
    using namespace eez::daily;
    std::uint64_t pairs = 0;
    for (int n = 0; n <= 7; ++n) {
        int half = 1<<n, states = half*half;
        std::vector<int> d(states, -1);
        std::queue<int> q;
        // Multi-source BFS starts in every already-equal pair.
        for (int x = 0; x < half; ++x) {
            int s = (x<<n) | x;
            d[s]=0; q.push(s);
        }
        while (!q.empty()) {
            int s = q.front(); q.pop();
            for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
                if (((s>>i) & 1) == ((s>>(n+j)) & 1)) continue;
                int t = s ^ (1<<i) ^ (1<<(n+j));
                if (d[t] == -1) { d[t]=d[s]+1; q.push(t); }
            }
        }
        for (int s = 0; s < states; ++s) {
            std::string a(n,'0'), b(n,'0');
            for (int i = 0; i < n; ++i) {
                a[i]=char('0'+((s>>i)&1)); b[i]=char('0'+((s>>(n+i))&1));
            }
            const auto c = binary_cross_swap_equalization_count(a,b);
            const auto p = binary_cross_swap_equalization_plan(a,b);
            assert(c.has_value()==(d[s]>=0) && p.has_value()==c.has_value());
            if (p) {
                assert(p->size()==*c && *c==static_cast<std::size_t>(d[s]));
                for (auto [i,j] : *p) { assert(i<a.size() && j<b.size()); std::swap(a[i],b[j]); }
                assert(a==b);
            }
            ++pairs;
        }
    }
    assert(pairs==21845);
    // Three public LC1247 samples.
    assert(binary_cross_swap_equalization_count("xx","yy",'x','y')==1);
    assert(binary_cross_swap_equalization_count("xy","yx",'x','y')==2);
    assert(!binary_cross_swap_equalization_count("xx","xy",'x','y'));
    assert(!binary_cross_swap_equalization_plan("0","00"));
    assert(!binary_cross_swap_equalization_count("0x","0x"));
    assert(!binary_cross_swap_equalization_count("","",'z','z'));
    const std::string bytes("\0\xFF",2), rev(bytes.rbegin(),bytes.rend());
    assert(binary_cross_swap_equalization_count(bytes,rev,'\0',char(0xff))==2);
    std::string a(200000,'0'),b(200000,'1');
    auto p=binary_cross_swap_equalization_plan(a,b);
    assert(p && p->size()==100000);
    for (auto [i,j] : *p) std::swap(a[i],b[j]);
    assert(a==b);
    std::cout<<pairs<<" exhaustive two-string BFS pairs, all shortest plans replayed\n";
}
