#define PROBLEM "https://judge.yosupo.jp/problem/static_range_mode_query"
#include "../../daily/algorithm/RollbackMo.hpp"

#include <iostream>

struct ModeState {
    const std::vector<int>& a;
    std::vector<int> freq;
    std::vector<std::pair<int,int>> undo;
    std::vector<std::pair<int,int>> answers;
    int mode = -1;

    std::size_t snapshot() const { return undo.size(); }
    void add_right(int i) {
        int x = a[i];
        undo.emplace_back(x, mode);
        ++freq[x];
        if (mode == -1 || freq[x] > freq[mode]) mode = x;
    }
    void add_left(int i) { add_right(i); }
    void rollback(std::size_t k) {
        while (undo.size() > k) {
            auto [x, old] = undo.back();
            undo.pop_back();
            --freq[x];
            mode = old;
        }
    }
    void answer(std::size_t id) { answers[id] = {mode, freq[mode]}; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    auto keys = a;
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    for (auto& x : a)
        x = int(std::lower_bound(keys.begin(), keys.end(), x)-keys.begin());
    std::vector<std::pair<int,int>> ranges(q);
    for (auto& [l,r] : ranges) std::cin >> l >> r;
    ModeState state{a, std::vector<int>(keys.size()), {},
                    std::vector<std::pair<int,int>>(q)};
    state.undo.reserve(n);
    eez::daily::rollback_mo(n, ranges, state);
    for (auto [x,f] : state.answers) std::cout << keys[x] << ' ' << f << '\n';
}
