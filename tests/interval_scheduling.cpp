#include "../fast/data-structure/OnlineIntervalScheduling.hpp"
#include "../fast/data-structure/OfflineIntervalScheduling.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>

using eez::fast::OfflineIntervalScheduling;
using eez::fast::OnlineIntervalScheduling;
using ll = long long;
struct Test {
    OnlineIntervalScheduling online;
    OfflineIntervalScheduling offline;
    std::set<std::pair<ll, int>> order;
    std::vector<std::pair<ll, ll>> jobs;
    std::vector<int> expected;
    void check() {
        ll x = LLONG_MIN;
        int n = 0;
        for (auto [r, i] : order) {
            if (x <= jobs[i].first) {
                x = r;
                ++n;
            }
        }
        assert(online.count() == n);
        expected.push_back(n);
    }
    int add(ll l, ll r) {
        int i = online.insert(l, r);
        assert(i == int(jobs.size()) && offline.insert(l, r) == i);
        jobs.emplace_back(l, r);
        order.emplace(r, i);
        check();
        return i;
    }
    void del(int id) {
        assert(online.erase(id) && offline.erase(id));
        order.erase({jobs[id].second, id});
        check();
    }
    void verify() const { assert(offline.solve() == expected); }
};
int main() {
    Test sample;
    sample.verify();
    assert(!sample.online.count() && !sample.online.erase(-1) && !sample.offline.erase(0));
    sample.add(2,4); sample.add(3,5); sample.add(4,6); sample.add(5,7);
    sample.add(0,2); sample.add(1,3);
    sample.del(4); sample.del(5);
    sample.verify();
    assert((sample.expected == std::vector<int>{1,1,2,2,3,3,3,2}));
    assert(!sample.online.erase(5) && !sample.offline.erase(5));
    sample.add(LLONG_MIN, LLONG_MIN+1);
    sample.add(LLONG_MAX-1, LLONG_MAX);
    sample.add(LLONG_MIN, LLONG_MAX);
    sample.add(LLONG_MIN, LLONG_MAX);
    sample.del(8);
    sample.verify();
    for (int i = 0; i < 2; ++i) {
        try {
            if (i) sample.offline.insert(1,0);
            else sample.online.insert(2,2);
            assert(false);
        } catch (const std::invalid_argument&) {}
    }
    // A single short interval can repeatedly hide an entire skyline.
    Test layers;
    for (int i = 0; i < 1024; ++i) layers.add(i, 2048+i);
    for (int i = 0; i < 512; ++i) layers.del(layers.add(1200,1201));
    for (int i = 1023; i >= 0; --i) layers.del(i);
    layers.verify();
    // Many distinct possible terminals, and deletions from old batches.
    Test lanes;
    for (int i = 2047; i >= 0; --i) lanes.add(i, i+63);
    for (int i = 0; i < 2048; ++i) lanes.del((i * 137) % 2048);
    lanes.verify();
    std::mt19937 gen(712919);
    for (int test = 0; test < 360; ++test) {
        Test t;
        std::vector<int> ids;
        for (int step = 0; step < 280; ++step) {
            if (ids.empty() || gen() % 100 < 40u + test % 54) {
                ll l = int(gen() % 160) - 80;
                ll r = l + 1 + gen() % (test%2 ? 67 : 5);
                if (gen()%19 == 0) l = LLONG_MIN;
                if (gen()%19 == 0) r = LLONG_MAX;
                ids.push_back(t.add(l, r));
            } else {
                int pos = int(gen() % ids.size());
                t.del(ids[pos]);
                ids[pos] = ids.back();
                ids.pop_back();
            }
        }
        t.verify();
    }
    std::cout << "Interval scheduling OK\n";
}
