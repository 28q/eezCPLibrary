#include "../daily/algorithm/OfflineLifetimes.hpp"

#include <array>
#include <cassert>
#include <random>

using Counts = std::array<int,9>;
using eez::daily::Lifetime;
struct State {
    Counts count{};
    std::vector<int> active;
    std::vector<Counts> answers;
    std::size_t snapshot() const { return active.size(); }
    void apply(int id) { ++count[id+4]; active.push_back(id); }
    void rollback(std::size_t n) {
        while (active.size() > n) {
            --count[active.back()+4];
            active.pop_back();
        }
    }
    void answer(int t) {
        assert(int(answers.size()) == t);
        answers.push_back(count);
    }
};

int main() {
    std::mt19937 rng(84314);
    for (int trial = 0; trial < 1500; ++trial) {
        const int times = rng()%135, n = rng()%210;
        std::vector<Lifetime> events;
        std::vector<Counts> expected(times);
        State s;
        s.apply(1); // pre-existing caller state is not rolled back
        for (auto& x : expected) x = s.count;
        for (int i = 0; i < n; ++i) {
            int l = rng()%(times+1), r = rng()%(times+1), id = int(rng()%9)-4;
            if (l > r) std::swap(l,r);
            events.push_back({l,r,id});
            for (int t=l; t<r; ++t) ++expected[t][id+4];
        }
        eez::daily::run_lifetimes(times,events,s);
        assert(s.active == std::vector<int>{1});
        Counts base{};
        base[5] = 1;
        assert(s.count == base);
        assert(s.answers == expected);
    }
}
