#include "../daily/data-structure/IndexedMinMaxQueue.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <random>
#include <vector>

using V = std::int64_t;
template<class Less>
static void random_case(Less less,unsigned seed) {
    using Q = eez::daily::IndexedMinMaxQueue<V,Less>;
    std::mt19937_64 rng(seed);
    const V specials[] = {std::numeric_limits<V>::min(),-2,0,0,0,1,2,std::numeric_limits<V>::max()};
    for (int t = 0; t < 185; ++t) {
        const auto n = 1+rng()%170;
        std::vector<std::optional<V>> init(n);
        std::map<std::size_t,V> a;
        for (std::size_t i = 0; i < n; ++i) {
            if (rng()%3) init[i] = a[i] = specials[rng()%8];
        }
        Q q(init,less);
        assert(q.capacity() == n);
        for (int step = 0; step < 1300; ++step) {
            std::optional<std::size_t> mn,mx;
            for (auto [i,x] : a) {
                if (!mn || less(x,a.at(*mn))) mn = i;
                if (!mx || less(a.at(*mx),x)) mx = i;
            }
            assert(q.min_id() == mn && q.max_id() == mx && q.size() == a.size());
            assert(q.empty() == a.empty());
            const auto id = rng()%n;
            const auto p = a.find(id);
            assert(q.contains(id) == (p != a.end()));
            if (p != a.end()) assert(q.get(id) == p->second);
            switch (rng()%7) {
            case 0:
            case 1:
            case 2: {
                const auto x = specials[rng()%8];
                q.set(id,x);
                a[id] = x;
                break;
            }
            case 3:
                assert(q.erase(id) == (a.erase(id) != 0));
                break;
            case 4: {
                const auto v = q.extract(id);
                if (p == a.end()) assert(!v);
                else { assert(v == p->second); a.erase(p); }
                break;
            }
            case 5: {
                const auto v = q.pop_min();
                if (!mn) assert(!v);
                else { assert(v && v->first == mn && v->second == a.at(*mn)); a.erase(*mn); }
                break;
            }
            case 6: {
                const auto v = q.pop_max();
                if (!mx) assert(!v);
                else { assert(v && v->first == mx && v->second == a.at(*mx)); a.erase(*mx); }
                break;
            }
            }
        }
    }
}
int main() {
    using Q = eez::daily::IndexedMinMaxQueue<int>;
    Q empty(0);
    assert(empty.empty() && !empty.min_id() && !empty.max_id() && !empty.pop_min() && !empty.pop_max());
    bool bad = false;
    try { empty.set(0,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    random_case(std::less<>{},13);
    random_case(std::greater<>{},8119);
    random_case([](V a,V b){return (a>0)<(b>0);},40398);
    const auto cmp=[](const std::unique_ptr<int>& a,const std::unique_ptr<int>& b){return *a<*b;};
    eez::daily::IndexedMinMaxQueue<std::unique_ptr<int>,decltype(cmp)> move_only(4,cmp);
    move_only.set(3,std::make_unique<int>(1));
    move_only.set(1,std::make_unique<int>(2));
    move_only.set(1,std::make_unique<int>(1));
    assert(move_only.min_id()==1 && move_only.max_id()==1);
    auto got=move_only.pop_min();
    assert(got && got->first==1 && *got->second==1);
    auto last=move_only.extract(3);
    assert(last && **last==1 && move_only.empty());

    constexpr std::size_t n=250000;
    std::vector<std::optional<int>> init(n);
    for (std::size_t i=0;i<n;++i) init[i]=n-i;
    Q big(std::move(init));
    assert(big.min_id()==n-1 && big.max_id()==0);
    for (std::size_t i=0;i<n/2;++i) {
        assert(big.pop_min()->first==n-1-i);
        assert(big.pop_max()->first==i);
    }
    assert(big.empty());
}
