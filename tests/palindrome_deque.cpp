#include "../fast/string/PalindromeDeque.hpp"

#include <algorithm>
#include <cassert>
#include <deque>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

template<int S>
void check(const eez::fast::PalindromeDeque<S>& q, const std::deque<int>& a) {
    int n = int(a.size()), p = 0, s = 0, best = 0, pc = 0, sc = 0;
    long long occ = 0;
    std::set<std::vector<int>> seen;
    for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) {
        bool ok = true;
        for (int i = l, j = r; i < j; ++i, --j) if (a[i] != a[j]) {
            ok = false;
            break;
        }
        if (!ok) continue;
        ++occ;
        seen.emplace(a.begin()+l, a.begin()+r+1);
        int len = r-l+1;
        best = std::max(best,len);
        if (l == 0) { p = std::max(p,len); ++pc; }
        if (r+1 == n) { s = std::max(s,len); ++sc; }
    }
    assert(q.size() == n && q.distinct() == int(seen.size()));
    assert(q.prefix() == p && q.suffix() == s && q.longest() == best);
    assert(q.occurrences() == occ && q.prefix_count() == pc && q.suffix_count() == sc);
}

template<int S>
void fuzz(unsigned seed) {
    std::mt19937 rng(seed);
    eez::fast::PalindromeDeque<S> q;
    std::deque<int> a;
    for (int step = 0; step < 12000; ++step) {
        int op = int(rng()%4), c = int(rng()%S);
        if (a.empty()) op %= 2;
        if (a.size() == 20) op = 2+op%2;
        if (op == 0) { q.push_front(c); a.push_front(c); }
        if (op == 1) { q.push_back(c); a.push_back(c); }
        if (op == 2) { q.pop_front(); a.pop_front(); }
        if (op == 3) { q.pop_back(); a.pop_back(); }
        check(q,a);
    }
}

int main() {
    fuzz<1>(3701);
    fuzz<2>(3713);
    fuzz<7>(3719);
    fuzz<256>(3727);
    eez::fast::PalindromeDeque<2> q;
    int rejected = 0;
    try { q.pop_front(); } catch (const std::out_of_range&) { ++rejected; }
    try { q.pop_back(); } catch (const std::out_of_range&) { ++rejected; }
    try { q.push_front(-1); } catch (const std::out_of_range&) { ++rejected; }
    try { q.push_back(2); } catch (const std::out_of_range&) { ++rejected; }
    assert(rejected == 4);
    check(q,{});
    for (int round = 0; round < 3; ++round) {
        int n = 100001;
        for (int i = 0; i < n; ++i) {
            if (round%2) q.push_front(1); else q.push_back(0);
        }
        for (int k = n; k; --k) {
            assert(q.size() == k && q.distinct() == k && q.longest() == k);
            assert(q.prefix() == k && q.suffix() == k);
            assert(q.prefix_count() == k && q.suffix_count() == k);
            assert(q.occurrences() == 1LL*k*(k+1)/2);
            if (round%2) q.pop_back(); else q.pop_front();
        }
        check(q,{});
    }
}
