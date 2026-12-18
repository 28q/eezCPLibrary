#include "../daily/data-structure/RetroactiveQueue.hpp"

#include <cassert>
#include <deque>
#include <limits>
#include <memory>
#include <optional>
#include <random>
#include <vector>

using Queue = eez::daily::RetroactiveQueue<int>;
struct Edit { int kind = 0, value = 0; };

static bool valid(const std::vector<Edit>& a) {
    std::deque<int> q;
    for (const auto& e : a) {
        if (e.kind == 1) q.push_back(e.value);
        if (e.kind == -1) {
            if (q.empty()) return false;
            q.pop_front();
        }
    }
    return true;
}
static void check(const Queue& q, const std::vector<Edit>& a) {
    std::deque<std::size_t> slots;
    std::vector<std::optional<std::size_t>> matches(a.size());
    for (std::size_t t = 0; t <= a.size(); ++t) {
        assert(q.size(t) == slots.size());
        assert(!q.kth_slot(t, slots.size()));
        assert(!q.kth_slot(t, std::numeric_limits<std::size_t>::max()));
        if (slots.empty()) {
            assert(!q.front_slot(t) && !q.back_slot(t));
        } else {
            assert(q.front_slot(t) == slots.front());
            assert(q.back_slot(t) == slots.back());
            for (std::size_t k = 0; k < slots.size(); ++k) assert(q.kth_slot(t,k) == slots[k]);
        }
        if (t == a.size()) break;
        assert(q.event(t) == (a[t].kind == 1 ? Queue::Event::enqueue :
            a[t].kind == -1 ? Queue::Event::dequeue : Queue::Event::empty));
        if (a[t].kind == 1) {
            assert(q.pushed_value(t) && *q.pushed_value(t) == a[t].value);
            slots.push_back(t);
        } else {
            assert(!q.pushed_value(t));
            if (a[t].kind == -1) {
                matches[t] = slots.front();
                matches[slots.front()] = t;
                slots.pop_front();
            }
        }
    }
    for (std::size_t t = 0; t < a.size(); ++t) assert(q.matching_slot(t) == matches[t]);
}
static void try_edit(Queue& q, std::vector<Edit>& a, std::size_t i, Edit e) {
    const auto old = a[i];
    const bool compatible = e.kind == 0 ? old.kind != 0 : old.kind == 0;
    a[i] = e;
    const bool accept = compatible && valid(a);
    const bool actual = e.kind == 0 ? q.erase(i) :
        e.kind == 1 ? q.emplace_enqueue(i, e.value) : q.insert_dequeue(i);
    assert(actual == accept);
    if (!accept) a[i] = old;
}
int main() {
    check(Queue(0), {});
    bool bad = false;
    try { Queue(0).insert_dequeue(0); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)Queue(0).size(1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);

    constexpr int n = 8;
    for (int code = 0; code < 6561; ++code) {
        std::vector<Edit> a(n);
        int x = code;
        for (int i = 0; i < n; ++i, x /= 3) a[i] = {x % 3 - 1, i % 2};
        if (!valid(a)) continue;
        Queue q(n);
        for (int i = 0; i < n; ++i) {
            if (a[i].kind == 1) assert(q.emplace_enqueue(i,a[i].value));
            if (a[i].kind == -1) assert(q.insert_dequeue(i));
        }
        check(q,a);
        for (int i = 0; i < n; ++i) for (int kind = -1; kind <= 1; ++kind) {
            auto copyq = q;
            auto copya = a;
            try_edit(copyq,copya,i,{kind,42});
            check(copyq,copya);
        }
    }
    std::mt19937 rng(601987);
    for (int trial = 0; trial < 180; ++trial) {
        const int m = 1 + rng()%61;
        Queue q(m);
        std::vector<Edit> a(m);
        for (int s = 0; s < 1800; ++s) {
            try_edit(q,a,rng()%m,{int(rng()%3)-1,int(rng()%5)});
            if (s%19 == 0) check(q,a);
        }
        check(q,a);
    }
    constexpr std::size_t m = 100001;
    Queue q(m);
    for (std::size_t i = 0; i < m; i += 2) assert(q.emplace_enqueue(i, 9));
    for (std::size_t i = 1; i < m; i += 2) assert(q.insert_dequeue(i));
    for (std::size_t i = 0; i < m; ++i) {
        assert(q.size(i) == i%2);
        if (i % 2 != 0) assert(q.front_slot(i) == i-1);
        else if (i+1 < m) assert(!q.erase(i));
    }
    assert(q.size(m) == 1 && q.back_slot(m) == m-1);
    eez::daily::RetroactiveQueue<std::unique_ptr<int>> movable(2);
    assert(movable.emplace_enqueue(0,std::make_unique<int>(33)));
    const auto* p = movable.pushed_value(0);
    assert(p && **p == 33 && movable.insert_dequeue(1) && !movable.erase(0));
    assert(movable.pushed_value(0) == p && movable.erase(1) && movable.erase(0));
}
