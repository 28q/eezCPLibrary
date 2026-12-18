#include "../daily/algorithm/MoOrder.hpp"
#include "../daily/data-structure/IntervalAssignMap.hpp"
#include "../daily/data-structure/MeldableHeap.hpp"
#include "../daily/data-structure/OfflinePointRectangleSum.hpp"
#include "../daily/data-structure/RangeMajorityIndex.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstddef>
#include <deque>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <random>
#include <set>
#include <utility>
#include <vector>

using namespace eez::daily;

static void intervals_and_heap(std::mt19937& gen) {
    for (int round=0;round<50;++round) {
        IntervalAssignMap<int,int> s(7);
        std::vector<int> a(125,7);
        std::array<MeldableHeap<int>,6> heaps;
        std::array<std::multiset<int>,6> direct;
        for (int q=0;q<900;++q) {
            auto l=gen()%126, r=gen()%126;
            if(l>r) std::swap(l,r);
            int v=int(gen()%19)-9;
            s.assign(int(l)-60,int(r)-60,v);
            std::fill(a.begin()+l,a.begin()+r,v);
            std::map<int,int> want;
            int last=7;
            for (std::size_t i=0;i<a.size();++i) {
                if (a[i]!=last) want.emplace(int(i)-60,a[i]);
                last=a[i];
                assert(s.get(int(i)-60)==a[i]);
            }
            if(last!=7) want.emplace(65,7);
            assert(s.changes()==want && s.get(INT_MIN)==7 && s.get(INT_MAX)==7);

            auto i=gen()%heaps.size(), j=gen()%heaps.size();
            if (gen()%4<2) {
                heaps[i].push(v);
                direct[i].insert(v);
            } else if (gen()%2) {
                heaps[i].meld(heaps[j]);
                if (i!=j) direct[i].merge(direct[j]);
            } else if (!direct[i].empty()) {
                assert(!heaps[i].empty() && heaps[i].pop()==*direct[i].begin());
                direct[i].erase(direct[i].begin());
            }
            for (std::size_t k=0;k<heaps.size();++k) {
                assert(heaps[k].size()==direct[k].size() && heaps[k].empty()==direct[k].empty());
                if (!direct[k].empty()) assert(heaps[k].top()==*direct[k].begin());
            }
        }
    }

    IntervalAssignMap<long long,int> s(1);
    s.assign(LLONG_MIN,LLONG_MAX,8);
    s.assign(-1,1,9);
    s.assign(-1,1,8);
    assert(s.changes().size()==2 && s.get(LLONG_MIN)==8 && s.get(LLONG_MAX)==1);
    MeldableHeap<int> long_spine;
    for (int i=250000;i>0;--i) long_spine.push(i);
    auto moved=std::move(long_spine);
    assert(long_spine.empty() && moved.size()==250000 && moved.top()==1);
    moved.clear(); // Must not recurse down the all-left spine.
    assert(moved.empty());
    const auto ptr_less=[](const auto& a,const auto& b){return *a<*b;};
    MeldableHeap<std::unique_ptr<int>,decltype(ptr_less)> a(ptr_less),b(ptr_less);
    a.push(std::make_unique<int>(17));
    b.push(std::make_unique<int>(6));
    b.push(std::make_unique<int>(20));
    a.meld(b);
    assert(b.empty() && *a.pop()==6 && *a.pop()==17 && *a.pop()==20);
}

struct Window {
    const std::vector<int>& values;
    std::deque<int> positions;
    std::vector<long long> answers;
    void add_left(int i) { if(!positions.empty()) assert(i+1==positions.front()); positions.push_front(i); }
    void add_right(int i) { if(!positions.empty()) assert(i==positions.back()+1); positions.push_back(i); }
    void remove_left(int i) { assert(!positions.empty() && positions.front()==i); positions.pop_front(); }
    void remove_right(int i) { assert(!positions.empty() && positions.back()==i); positions.pop_back(); }
    void answer(std::size_t q) {
        long long w=1, sum=0;
        for (int i:positions) sum+=w++*values[i]; // Position-sensitive fold rather than only length.
        answers[q]=sum;
    }
};
static void queries(std::mt19937& gen) {
    for (int round=0;round<900;++round) {
        const int n=round%127;
        std::vector<int> a(n);
        for(auto& x:a) x=int(gen()%(1+round%51))-20;
        const RangeMajorityIndex idx(a);
        assert(idx.size()==a.size());
        std::vector<std::pair<int,int>> ranges;
        std::vector<long long> mo_want;
        std::vector<WeightedPoint2D<int,long long>> points;
        for (int i=0;i<n;++i)
            points.push_back({int(gen()%35)-17,int(gen()%31)-15,a[i]});
        std::vector<QueryRectangle<int>> rects;
        std::vector<long long> rect_want;
        for (int q=0;q<100;++q) {
            int l=gen()%(n+1), r=gen()%(n+1), x=int(gen()%60)-30;
            if(l>r) std::swap(l,r);
            ranges.emplace_back(l,r);
            long long sum=0;
            std::map<int,int> count;
            for(int i=l;i<r;++i) {
                sum+=static_cast<long long>(i-l+1)*a[i];
                ++count[a[i]];
            }
            mo_want.push_back(sum);
            std::optional<int> majority;
            for (const auto& [v,k]:count) if(k>(r-l)/2) majority=v;
            assert(idx.majority(l,r)==majority && idx.count(l,r,x)==std::size_t(count[x]));

            int xl=int(gen()%40)-20, xr=int(gen()%40)-20;
            int yl=int(gen()%40)-20, yr=int(gen()%40)-20;
            if(xl>xr) std::swap(xl,xr);
            if(yl>yr) std::swap(yl,yr);
            rects.push_back({xl,yl,xr,yr});
            sum=0;
            for (auto p:points) if(xl<=p.x&&p.x<xr&&yl<=p.y&&p.y<yr) sum+=p.weight;
            rect_want.push_back(sum);
        }
        Window state{a,{},std::vector<long long>(ranges.size())};
        run_mo(n,ranges,state);
        assert(state.positions.empty() && state.answers==mo_want);
        assert(offline_point_rectangle_sum(points,rects)==rect_want);
    }
    const std::vector<WeightedPoint2D<long long,long long>> points{{LLONG_MIN,0,LLONG_MIN}};
    const std::vector<QueryRectangle<long long>> rects{{-1,-1,1,1},{LLONG_MIN,-1,LLONG_MAX,1}};
    assert((offline_point_rectangle_sum(points,rects)==std::vector<long long>{0,LLONG_MIN}));
    RangeMajorityIndex tie(std::vector{4,5,4,5});
    assert(!tie.majority(0,4) && tie.majority(0,3)==4 && tie.majority(1,4)==5);
}

int main() {
    std::mt19937 gen(721623);
    intervals_and_heap(gen);
    queries(gen);
}
