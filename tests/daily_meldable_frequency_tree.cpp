#include "../daily/data-structure/MeldableFrequencyTree.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <random>
#include <vector>

using Tree = eez::daily::MeldableFrequencyTree;
using Key = Tree::Key;
using Count = Tree::Count;
using Map = std::map<Key,Count>;
constexpr auto hi = std::numeric_limits<Key>::max();

static std::vector<Key> check(const Tree& t, const Map& a, const std::vector<Key>& universe) {
    std::vector<Key> expanded;
    Key mode = 0;
    Count peak = 0;
    for (auto [x,f] : a) {
        expanded.insert(expanded.end(),f,x);
        if (f > peak) { peak = f; mode = x; }
    }
    assert(t.size() == expanded.size());
    assert(t.mode().has_value() == (peak > 0));
    if (peak) assert(t.mode()->key == mode && t.mode()->count == peak);
    for (std::size_t i = 0; i < expanded.size(); ++i) assert(t.kth(i) == expanded[i]);
    assert(!t.kth(expanded.size()) && !t.kth(hi));
    for (const auto k : universe) {
        const auto lower = std::lower_bound(expanded.begin(),expanded.end(),k);
        const auto upper = std::upper_bound(expanded.begin(),expanded.end(),k);
        assert(t.count(k) == Count(upper-lower));
        assert(t.count_lt(k) == Count(lower-expanded.begin()));
        assert(t.count_leq(k) == Count(upper-expanded.begin()));
        assert(t.count_range(k,hi) == Count(expanded.end()-lower));
    }
    return expanded;
}
static void random_test(const std::vector<Key>& keys, Key bound) {
    std::mt19937_64 rng(4307831);
    auto key = [&] { return keys[rng()%keys.size()]; };
    auto bag = [&] { return std::size_t(rng()%6); };
    std::array<Tree,6> trees{Tree(bound),Tree(bound),Tree(bound),Tree(bound),Tree(bound),Tree(bound)};
    std::array<Map,6> naive;
    for (int step = 0; step < 15000; ++step) {
        const auto a = bag(), b = (a+1+rng()%5)%6;
        auto& t = trees[a];
        auto& m = naive[a];
        switch (rng()%4) {
        case 0: {
            const auto k = key(), count = rng()%8;
            assert(t.set(k,count));
            if (count) m[k] = count;
            else m.erase(k);
            break;
        }
        case 1:
            assert(t.merge(trees[b]) && trees[b].size() == 0);
            for (auto [k,f] : naive[b]) m[k] += f;
            naive[b].clear();
            break;
        case 2: {
            const auto expanded = check(t,m,keys);
            const auto cut = rng()%(expanded.size()+1);
            trees[b] = t.split_off(cut);
            m.clear();
            naive[b].clear();
            for (std::size_t i = 0; i < expanded.size(); ++i)
                ++(i<cut ? m : naive[b])[expanded[i]];
            break;
        }
        default: {
            const auto x = key();
            trees[b] = t.split_at(x);
            naive[b].clear();
            for (auto it = m.lower_bound(x); it != m.end();) {
                naive[b].insert(*it);
                it = m.erase(it);
            }
            break;
        }
        }
        check(t,m,keys);
        check(trees[b],naive[b],keys);
    }
}
int main() {
    const std::vector<Key> keys{0,1,2,3,11,21,100,1000,Key(1)<<63,(Key(1)<<63)+1,hi-1,hi};
    random_test(keys,hi);
    random_test({0,1,2,3,5,10,12,16,31,33},33);
    random_test({0},0);
    Tree t;
    assert(t.set(hi,hi));
    assert(t.kth(hi-1) == hi && t.count_range(hi,hi) == hi);
    assert(!t.set(0,1) && t.size() == hi);
    auto upper = t.split_off(3);
    assert(t.size() == 3 && upper.size() == hi-3 && t.count(hi) == 3);
    assert(t.merge(upper) && t.size() == hi && upper.size() == 0);
    assert(upper.set(0,1) && !t.merge(upper) && t.size() == hi && upper.size() == 1);
    assert(!t.merge(t));
    Tree small(7);
    assert(!t.merge(small));
    bool bad = false;
    try { small.set(8,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad && small.size() == 0);
    bad = false;
    try { (void)small.split_off(1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad && small.count_leq(hi) == 0);
    Tree a(199999), b(199999);
    for (Key k = 0; k < 200000; ++k) assert((k%2 ? a : b).set(k,1));
    assert(a.merge(b) && a.size() == 200000 && b.size() == 0);
    b = a.split_at(55555);
    assert(a.size() == 55555 && b.size() == 144445);
    assert(a.kth(55554) == 55554 && b.kth(0) == 55555);
}
