#include "../daily/algorithm/RollbackMo.hpp"

#include <cassert>
#include <deque>
#include <map>
#include <random>

struct Sequence {
    const std::vector<int>& values;
    const std::vector<std::pair<int,int>>& ranges;
    std::deque<int> indices;
    std::vector<bool> added_left;
    std::vector<int> answered;
    static constexpr unsigned base = 31;

    std::size_t snapshot() const { return added_left.size(); }
    void add_left(int i) { indices.push_front(i); added_left.push_back(true); }
    void add_right(int i) { indices.push_back(i); added_left.push_back(false); }
    void rollback(std::size_t depth) {
        while (added_left.size() > depth) {
            if (added_left.back()) indices.pop_front();
            else indices.pop_back();
            added_left.pop_back();
        }
    }
    void answer(std::size_t id) {
        assert(++answered[id] == 1);
        auto [l,r] = ranges[id];
        assert(int(indices.size()) == r-l);
        unsigned got = 0, want = 0;
        for (std::size_t j = 0; j < indices.size(); ++j) {
            assert(indices[j] == l+int(j));
            got = base*got + unsigned(values[indices[j]]);
            want = base*want + unsigned(values[l+int(j)]);
        }
        assert(got == want); // composition of affine maps x -> 31x + value
    }
};

struct Mode {
    const std::vector<int>& values;
    std::vector<int> freq;
    struct Change { int v, old_max; };
    std::vector<Change> history;
    int best = 0;
    std::vector<int> answers;

    std::size_t snapshot() const { return history.size(); }
    void add_right(int i) {
        const int v = values[i];
        history.push_back({v, best});
        best = std::max(best, ++freq[v]);
    }
    void add_left(int i) { add_right(i); }
    void rollback(std::size_t depth) {
        while (history.size() > depth) {
            auto [v, old] = history.back();
            history.pop_back();
            --freq[v];
            best = old;
        }
    }
    void answer(std::size_t id) { assert(answers[id] == -1); answers[id] = best; }
};

int main() {
    std::mt19937 rng(812908);
    for (int n : {0,1,2,3,9,35,305})
        for (int q : {0,1,2,5,30,125,1200}) {
            std::vector<int> a(n);
            for (auto& x : a) x = rng()%17;
            std::vector<std::pair<int,int>> ranges(q);
            for (auto& [l,r] : ranges) {
                l = rng()%(n+1); r = rng()%(n+1);
                if (l>r) std::swap(l,r);
            }
            Sequence seq{a, ranges, {}, {}, std::vector<int>(q)};
            Mode mode{a, std::vector<int>(17), {}, 0, std::vector<int>(q,-1)};
            for (int run = 0; run < 2; ++run) {
                eez::daily::rollback_mo(n,ranges,seq);
                eez::daily::rollback_mo(n,ranges,mode);
                assert(seq.indices.empty() && seq.added_left.empty());
                assert(mode.best == 0 && mode.history.empty());
                for (int c : mode.freq) assert(c == 0);
                for (int i = 0; i < q; ++i) {
                    auto [l,r] = ranges[i];
                    int best = 0;
                    std::map<int,int> f;
                    for (int j = l; j < r; ++j) best = std::max(best, ++f[a[j]]);
                    assert(mode.answers[i] == best && seq.answered[i] == 1);
                    mode.answers[i] = -1;
                    seq.answered[i] = 0;
                }
            }
        }
}
