#include "../fast/optimization/RankedIntervalScheduleIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

using Index=eez::fast::RankedIntervalScheduleIndex;
using Interval=Index::Interval;
using Weight=Index::Weight;
using Id=std::size_t;
using Plan=std::vector<Id>;

template<class T>
concept RvalueEnumeration = requires(T&& t) { std::move(t).enumerate(); };
static_assert(!RvalueEnumeration<Index>);
static_assert(!std::is_copy_assignable_v<Index>);
static_assert(!std::is_move_assignable_v<Index>);
static_assert(!std::is_copy_constructible_v<Index::Enumerator>);
static_assert(std::is_move_constructible_v<Index::Enumerator>);

static std::map<Plan,Weight> exhaustive(const std::vector<Interval>& jobs) {
    assert(jobs.size()<18);
    std::vector<Id> sorted(jobs.size());
    std::iota(sorted.begin(),sorted.end(),0);
    std::sort(sorted.begin(),sorted.end(),[&](Id a,Id b) {
        return std::pair{jobs[a].start,a}<std::pair{jobs[b].start,b};
    });
    std::map<Plan,Weight> out;
    for (std::size_t mask=0;mask<(std::size_t(1)<<jobs.size());++mask) {
        Plan p;
        Weight w=0;
        std::int64_t last=std::numeric_limits<std::int64_t>::min();
        bool ok=true;
        for (const auto id:sorted) if ((mask>>id)&1) {
            if (jobs[id].start<last) { ok=false; break; }
            p.push_back(id);
            w+=jobs[id].weight;
            last=jobs[id].end;
        }
        if (ok) out.emplace(std::move(p),w);
    }
    return out;
}

static std::size_t check(const std::vector<Interval>& jobs,std::size_t cap) {
    const auto feasible=exhaustive(jobs);
    std::vector<Weight> best;
    for (const auto& [p,w]:feasible) best.push_back(w);
    std::sort(best.begin(),best.end(),std::greater<>());
    const Index index(jobs);
    assert(index.size()==jobs.size());
    assert(index.optimal_weight()==best.front());
    auto a=index.enumerate();
    auto b=index.enumerate(Index::WitnessMode::scores_only);
    const auto n=std::min(cap,best.size());
    std::set<Plan> seen;
    std::vector<std::pair<Id,Plan>> issued;
    for (std::size_t rank=0;rank<n;++rank) {
        const auto x=a.next(),y=b.next();
        assert(x&&y&&x->handle&&!y->handle);
        assert(x->weight==best[rank]&&y->weight==best[rank]);
        auto p=a.indices(*x->handle);
        assert(feasible.at(p)==x->weight);
        assert(seen.insert(p).second);
        issued.emplace_back(*x->handle,std::move(p));
    }
    if (n==best.size()) {
        assert(!a.next()&&!a.next()&&!b.next()&&!b.next());
    }
    auto moved=std::move(a);
    auto peer=index.enumerate();
    for (std::size_t i=0;i<n;++i) {
        const auto& [h,p]=issued[i];
        const auto x=peer.next();
        assert(x&&x->handle&&x->weight==best[i]);
        // Canonical ordering and IDs are stable across fresh streams.
        assert(h==*x->handle&&peer.indices(*x->handle)==p&&moved.indices(h)==p);
    }
    if (n<best.size()) {
        const auto x=moved.next(),y=b.next();
        assert(x&&y&&x->weight==best[n]&&y->weight==best[n]);
    }
    return n;
}

static void api_controls() {
    const Index empty(std::vector<Interval>{});
    auto a=empty.enumerate();
    try { (void)a.indices(0); assert(false); } catch (const std::out_of_range&) {}
    auto x=a.next();
    assert(x&&x->weight==0&&x->handle&&a.indices(*x->handle).empty());
    assert(!a.next()&&!a.next());
    auto swap_in=empty.enumerate();
    auto old=swap_in.next();
    assert(old&&old->handle);
    auto destination=empty.enumerate(Index::WitnessMode::scores_only);
    destination=std::move(swap_in);
    assert(destination.indices(*old->handle).empty()&&!destination.next());
    auto no=empty.enumerate(Index::WitnessMode::scores_only);
    auto y=no.next();
    assert(y&&y->weight==0&&!y->handle);
    try { (void)no.indices(0); assert(false); } catch (const std::logic_error&) {}
    assert(!no.next()&&!no.next());

    for (auto bad:std::vector<Interval>{{0,0,0},{0,0,100},{3,2,-100}}) {
        try { const Index bad_index(std::vector<Interval>{bad}); (void)bad_index; assert(false); }
        catch (const std::invalid_argument&) {}
    }
    const auto hi=std::numeric_limits<std::int64_t>::max();
    const auto lo=std::numeric_limits<std::int64_t>::min();
    const std::vector<Interval> wide{{lo,-5,hi},{-5,0,hi},{0,hi,hi}};
    assert(check(wide,100)==8);
    const Index wide_index(wide);
    assert(wide_index.optimal_weight()==Weight(hi)*3);
    const std::vector<Interval> negative{{lo,-5,lo},{-5,0,lo},{0,hi,lo}};
    assert(check(negative,100)==8);
    const std::vector<Interval> duplicate{{0,5,0},{0,5,0},{5,7,0},{5,7,0}};
    assert(check(duplicate,100)==9);
    std::vector<Interval> zero;
    for (int i=0;i<11;++i) zero.push_back({i,i+1,0});
    assert(check(zero,5000)==2048);
}

static void closed_form_stress() {
    constexpr int n=35000;
    std::vector<Interval> a;
    std::vector<Weight> wanted{0};
    std::mt19937_64 rng(112215);
    for (int i=0;i<n;++i) {
        const auto w=static_cast<std::int64_t>(rng()%5001)-2500;
        a.push_back({-3,1+static_cast<std::int64_t>(rng()%10000),w});
        wanted.push_back(w);
    }
    std::sort(wanted.begin(),wanted.end(),std::greater<>());
    const Index x(a);
    auto s=x.enumerate();
    std::vector<bool> seen(n);
    bool empty=false;
    for (auto val:wanted) {
        const auto x=s.next();
        assert(x&&x->handle&&val==x->weight);
        const auto p=s.indices(*x->handle);
        assert(p.size()<=1);
        if (p.empty()) { assert(!empty&&val==0); empty=true; }
        else { assert(!seen[p[0]]&&a[p[0]].weight==val); seen[p[0]]=true; }
    }
    assert(!s.next()&&empty);
}

int main() {
    api_controls();
    std::size_t tests=0,ranked=0;
    std::mt19937_64 rng(221215);
    for (int rep=0;rep<3600;++rep) {
        const auto n=rng()%12;
        const std::int64_t bias=rep%4==0?std::numeric_limits<std::int64_t>::min():
            rep%4==1?std::numeric_limits<std::int64_t>::max()-60:0;
        std::vector<Interval> jobs(n);
        for (std::size_t i=0;i<n;++i) {
            const auto l=bias+static_cast<std::int64_t>(rng()%25);
            const auto r=l+1+static_cast<std::int64_t>(rng()%20);
            const auto w=rep%8==0?0:rep%8==1?std::numeric_limits<std::int64_t>::max():
                rep%8==2?std::numeric_limits<std::int64_t>::min():static_cast<std::int64_t>(rng()%23)-11;
            jobs[i]={l,r,w};
        }
        ranked+=check(jobs,rep%4==0?0:rep%4==1?1:rep%4==2?40:10000);
        ++tests;
    }
    closed_form_stress();
    std::cout<<tests<<" independent inputs, "<<ranked
             <<" ranked score+witness+resume comparisons, and 35001 closed-form results passed"<<std::endl;
}
