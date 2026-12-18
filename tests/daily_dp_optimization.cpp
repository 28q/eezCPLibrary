#include "../daily/dp/BoundedKnapsack.hpp"
#include "../daily/dp/DivideConquerDP.hpp"
#include "../daily/dp/KnuthOptimization.hpp"
#include "../daily/optimization/MonotoneConvexHullTrick.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>

int main() {
    using namespace eez::daily;
    std::mt19937 rng(38);
    auto rand = [&](int n) { return int(rng() % n); };
    for (int rep = 0; rep < 1500; ++rep) {
        int rows = rand(130), cols = rand(130) + 1;
        std::vector<int> centers(rows), bias(cols);
        for (int& x : centers) x = rand(cols * 4) - cols;
        for (int& x : bias) x = rand(120) - 60;
        std::sort(centers.begin(), centers.end());
        auto val = [&](int i, int j) { int d = j - centers[i]; return d*d + bias[j]; };
        auto got = monotone_row_minima(rows, cols, val);
        for (int i = 0; i < rows; ++i) {
            int best = 0;
            for (int j = 1; j < cols; ++j) if (val(i,j) < val(i,best)) best = j;
            assert(got[i] == best);
        }
    }
    std::size_t queries = 0;
    auto many = monotone_row_minima(1 << 15, 1 << 16, [&](int i, int j) {
        ++queries;
        auto d = std::int64_t(2 * i) - j;
        return d * d;
    });
    for (std::size_t i = 0; i < many.size(); ++i) assert(many[i] == int(2*i));
    assert(queries < 1'250'000);
    for (int rep = 0; rep < 1200; ++rep) {
        const int n = rand(35);
        std::vector<long long> prefix(n+1);
        for (int i = 0; i < n; ++i) prefix[i+1] = prefix[i] + rand(rep % 3 ? 30 : 1);
        auto cost = [&](int l, int r) { return prefix[r] - prefix[l]; };
        auto res = knuth_optimization<long long>(n, cost);
        std::vector slow(n+1, std::vector<long long>(n+1));
        for (int len=2; len<=n; ++len) for (int l=0; l+len<=n; ++l) {
            int r=l+len, opt=l+1;
            for (int k=l+2; k<r; ++k)
                if (slow[l][k]+slow[k][r] < slow[l][opt]+slow[opt][r]) opt=k;
            slow[l][r]=slow[l][opt]+slow[opt][r]+cost(l,r);
            assert(res.dp[l][r]==slow[l][r] && res.split[l][r]==opt);
        }
    }
    for (int rep = 0; rep < 2200; ++rep) {
        const int n = rand(12), w = rand(70);
        std::vector<BoundedKnapsackItem> items(n);
        std::vector<long long> slow(w+1);
        for (auto& item : items) {
            item={rand(30),rand(8),rand(71)-11};
            auto [a,count,v]=item;
            auto next=slow;
            for(int c=0;c<=w;++c) for(int k=1;k<=count && a*k<=c;++k)
                next[c]=std::max(next[c],slow[c-k*a]+k*v);
            slow.swap(next);
        }
        assert(bounded_knapsack(items,w)==slow);
    }
    const auto wide = bounded_knapsack({{1,1,9'000'000'000'000'000'000LL}},1000);
    assert(wide.front()==0 && wide.back()==9'000'000'000'000'000'000LL);
    const auto stress = bounded_knapsack({{1,1'000'000'000,2},{0,4,3}},1'000'000);
    assert(stress.front()==12 && stress.back()==2'000'012);
    for (int rep = 0; rep < 2400; ++rep) {
        MonotoneConvexHullTrick hull;
        std::vector<std::pair<long long,long long>> lines;
        long long a=30, x=-120;
        for (int i=0;i<100;++i) {
            if (rand(3)) {
                a-=rand(3);
                long long b=rand(rep % 2 == 0 ? 300 : 2)-1;
                assert(hull.add(a,b)==lines.size());
                lines.emplace_back(a,b);
            } else {
                x+=rand(6);
                auto best=hull.query(x);
                assert(bool(best)==!lines.empty());
                if (!best) continue;
                std::pair<long long,std::size_t> slow{lines.front().first*x+lines.front().second,0};
                for(std::size_t k=1;k<lines.size();++k)
                    slow=std::min(slow,{lines[k].first*x+lines[k].second,k});
                assert(best->value==slow.first && best->id==slow.second);
            }
        }
    }
    MonotoneConvexHullTrick extremes;
    extremes.add(1'000'000'000,1'000'000'000);
    extremes.add(0,0);
    extremes.add(-1'000'000'000,1'000'000'000);
    assert(extremes.query(-1'000'000'000)->id==0);
    assert(extremes.query(-1)->id==0);
    assert(extremes.query(1)->id==1);
    assert(extremes.query(1'000'000'000)->id==2);
}
