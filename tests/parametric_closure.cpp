#include "../fast/optimization/ParametricClosure.hpp"
#include <cassert>
#include <random>

using namespace eez::fast::closure;
using Z = __int128_t;
using Hard = std::vector<std::pair<int,int>>;
constexpr long long large = std::numeric_limits<long long>::max();

// Enumerate all feasible sets, without using a cut formulation or thresholds.
void check(const std::vector<Item>& items, const std::vector<Penalty>& soft, const Hard& hard) {
    struct Candidate { int set; Z profit, cost; };
    const int n = items.size();
    const auto result = solve(items, soft, hard);
    assert(static_cast<int>(result.size()) == n);
    std::vector<Candidate> candidates;
    for (int set = 0; set < (1 << n); ++set) {
        auto contains = [&](int v) { return (set >> v) & 1; };
        bool feasible = true;
        for (auto [u,v] : hard) if (contains(u) && !contains(v)) feasible = false;
        if (!feasible) continue;
        Candidate c{set, 0, 0};
        for (int i = 0; i < n; ++i) if (contains(i)) {
            c.profit += items[i].profit;
            c.cost += items[i].cost;
        }
        for (auto [u,v,w] : soft) if (contains(u) && !contains(v)) c.profit -= w;
        candidates.push_back(c);
    }
    auto query = [&](long long p, long long q) {
        Z best = -(Z(1) << 126);
        int every = 0, some = 0;
        bool first = true;
        for (auto [set,profit,cost] : candidates) {
            const auto value = profit*q - cost*p;
            if (first || value > best) {
                best = value;
                every = some = set;
                first = false;
            } else if (value == best) {
                every &= set;
                some |= set;
            }
        }
        for (int v = 0; v < n; ++v) {
            assert(result[v].selected(p,q) == bool((every >> v)&1));
            assert(result[v].selected(p,q,true) == bool((some >> v)&1));
        }
    };
    for (const auto& x : result) {
        assert(x.den > 0 && std::gcd(x.num,x.den) == 1);
        query(x.num,x.den);
        if (x.num > std::numeric_limits<long long>::min()) query(x.num-1,x.den);
        if (x.num < large) query(x.num+1,x.den);
    }
    for (long long p : {-91,-12,-1,0,1,6,45,103}) for (long long q : {1,3,7})
        query(p,q);
}

int main() {
    check({}, {}, {});
    check({{-24,12}}, {}, {});
    check({{6,4},{15,10},{3,2},{0,1}}, {}, {{0,1},{1,2},{2,0},{2,1},{0,0}});
    check({{8,3},{-15,2},{2,1},{20,1}},
          {{0,1,7},{0,1,2},{1,2,0},{2,1,3},{3,3,4}}, {{0,2},{2,0}});
    check({{large/2+1,large-1},{-large/2,1}}, {}, {{0,1}});
    check({{1,1},{0,large-1}}, {{0,1,large-1}}, {});
    check({{large,large}}, {}, {});
    check({{-large,large}}, {}, {});
    check({{large-20,large-2},{-3,1},{3,1}}, {{0,1,10},{1,2,2}}, {});

    std::mt19937 rng(223783);
    for (int t=0;t<1800;++t) {
        const int n=1+rng()%9;
        std::vector<Item> items(n);
        for(auto& x:items)x={int(rng()%71)-35,int(rng()%11)+1};
        std::vector<Penalty> soft;
        Hard hard;
        for(int i=rng()%(3*n+1);i>0;--i)
            soft.push_back({int(rng()%n),int(rng()%n),int(rng()%13)});
        for(int i=rng()%(n+1);i>0;--i)
            hard.emplace_back(rng()%n,rng()%n);
        if(t%7==0) {
            for(auto& x:items)x.profit=x.cost*2;
            if(t%2)soft.clear();
        }
        check(items,soft,hard);
    }

    constexpr int n=100000;
    std::vector<Item> chain(n,{0,1});
    Hard arcs;
    for(int i=1;i<n;++i)arcs.emplace_back(i-1,i);
    chain.front().profit=1;
    chain.back().profit=-1;
    auto tied=solve(chain,{},arcs);
    for(auto x:tied) {
        assert(x.num==0 && x.den==1 && !x.selected(0) && x.selected(0,1,true));
        assert(x.selected(-1) && !x.selected(1,1,true));
    }

    auto invalid=[](auto fn) {
        try {fn();} catch(const std::invalid_argument&) {return;}
        assert(false);
    };
    auto overflow=[](auto fn) {
        try {fn();} catch(const std::overflow_error&) {return;}
        assert(false);
    };
    auto range=[](auto fn) {
        try {fn();} catch(const std::out_of_range&) {return;}
        assert(false);
    };
    invalid([] { solve({{2,0}}); });
    invalid([] { solve({{2,-2}}); });
    invalid([] { solve({{2,3}},{{0,0,-1}}); });
    invalid([] { Threshold{1,2}.selected(2,0); });
    invalid([] { Threshold{1,2}.selected(2,-1); });
    overflow([] { solve({{std::numeric_limits<long long>::min(),1}}); });
    overflow([] { solve({{large,1},{1,1}}); });
    overflow([] { solve({{0,large},{0,1}}); });
    overflow([] { solve({{large,1}},{{0,0,1}}); });
    range([] { solve({},{{0,0,0}}); });
    range([] { solve({{0,1}}, {}, {{0,1}}); });
    range([] { solve({{0,1}}, {{-1,0,3}}); });
}
