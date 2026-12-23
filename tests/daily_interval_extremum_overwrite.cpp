#include "../daily/algorithm/IntervalExtremumOverwrite.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

int main() {
    using namespace eez::daily;
    std::uint64_t checked = 0;
    for (int n = 0, count = 1; n <= 6; ++n, count *= 3) {
        std::vector<std::vector<int>> s(count, std::vector<int>(n));
        for (int v = 0; v < count; ++v) {
            int tmp = v;
            for (int i = n; i-- > 0;) { s[v][i] = tmp%3; tmp/=3; }
        }
        for (bool mx : {false, true}) {
            std::vector<std::vector<int>> edge(count);
            for (int v = 0; v < count; ++v) {
                for (int l = 0; l < n; ++l) for (int r = l+1; r <= n; ++r) {
                    auto t = s[v];
                    auto b = t.begin()+l, e = t.begin()+r;
                    int x = mx ? *std::max_element(b,e) : *std::min_element(b,e);
                    std::fill(b,e,x);
                    int u = 0; for (int y : t) u = u*3+y;
                    if (u != v) edge[v].push_back(u);
                }
            }
            for (int v = 0; v < count; ++v) {
                std::vector<int> d(count,-1);
                d[v] = 0;
                std::queue<int> queue; queue.push(v);
                while (!queue.empty()) {
                    int x = queue.front(); queue.pop();
                    for (int y : edge[x]) if (d[y] < 0) {
                        d[y] = d[x]+1; queue.push(y);
                    }
                }
                for (int u = 0; u < count; ++u) {
                    const auto p = mx ? interval_set_to_max_plan(s[v],s[u]) :
                                        interval_set_to_min_plan(s[v],s[u]);
                    assert(p.has_value() == (d[u] >= 0));
                    if (p) {
                        assert(p->size() == static_cast<std::size_t>(d[u]));
                        auto cur = s[v];
                        for (auto [l,r] : *p) {
                            assert(l < r && r <= cur.size());
                            auto b = cur.begin()+l, e = cur.begin()+r;
                            int x = mx ? *std::max_element(b,e) : *std::min_element(b,e);
                            std::fill(b,e,x);
                        }
                        assert(cur == s[u]);
                    }
                    ++checked;
                }
            }
        }
    }
    assert(checked == 1195742);
    // Codeforces 1904D1/D2 published samples (YES/NO only).
    const std::vector<std::vector<int>> a{{1,2,3,2,4}, {3,4,2,2,4}, {3,2,1,1,1}, {1,1}, {1,1,2}};
    const std::vector<std::vector<int>> b{{1,3,3,2,4}, {3,4,3,4,4}, {3,3,3,2,2}, {1,2}, {2,1,2}};
    const bool yes[] = {true,false,true,false,false};
    for (std::size_t i = 0; i < a.size(); ++i) assert(interval_set_to_max_plan(a[i],b[i]).has_value()==yes[i]);
    assert(!interval_set_to_min_plan(a[0],b[4]));
    using Int = std::int64_t;
    const Int lo = std::numeric_limits<Int>::min(), hi = std::numeric_limits<Int>::max();
    const std::array<Int,4> c{hi,lo,hi,lo}, d{lo,lo,lo,lo}, e{hi,hi,hi,hi};
    assert(interval_set_to_min_plan(c,d)->size()==1 && interval_set_to_max_plan(c,e)->size()==1);
    constexpr int n = 200000;
    std::vector<int> large(n), target(n);
    for (int i = 0; i < n; i += 2) {
        large[i] = target[i] = target[i+1] = i+1;
        large[i+1] = -1;
    }
    const auto many = interval_set_to_max_plan(large,target);
    assert(many && many->size()==n/2);
    for (auto [l,r] : *many) {
        assert(r==l+2);
        large[l+1] = std::max(large[l],large[l+1]);
    }
    assert(large==target);
    std::cout << checked << " min/max BFS pair distances and witness replays passed\n";
}
