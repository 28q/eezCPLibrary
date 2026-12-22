#include "../fast/data-structure/OfflineDistinctSubarrayFolds.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

template<class T,class Op,class Less=std::less<>>
std::size_t check(const std::vector<T>& a,Op op,const std::vector<DistinctSubarrayFoldRange>& q,
                  DistinctSubarrayFoldOptions opt={},Less less={}) {
    const auto got=offline_distinct_subarray_folds<T>(a,op,q,opt,less);
    std::size_t witnessed=0;
    for (std::size_t id=0;id<q.size();++id) {
        const auto [l,r,k]=q[id];
        std::map<T,std::pair<std::size_t,std::size_t>,Less> seen(less);
        for (auto x=l;x<r;++x) {
            T value=a[x];
            for (auto y=x+1;y<=r;++y) {
                if (y-x>=opt.min_length) {
                    auto [it,was_new]=seen.try_emplace(value,x,y);
                    if (!was_new && it->second.first<x) it->second={x,y};
                }
                if (y==r||y-x>=opt.max_length) break;
                value=op(value,a[y]);
            }
        }
        assert(got[id].count==seen.size());
        if (!k || *k>=seen.size()) {
            assert(!got[id].kth);
            continue;
        }
        ++witnessed;
        auto it=seen.begin();
        std::advance(it,static_cast<std::ptrdiff_t>(*k));
        const auto& hit=*got[id].kth;
        assert(!less(hit.value,it->first)&&!less(it->first,hit.value));
        assert(hit.l==it->second.first&&hit.r==it->second.second);
        assert(hit.l>=l&&hit.r<=r&&hit.r-hit.l>=opt.min_length&&hit.r-hit.l<=opt.max_length);
        auto actual=a[hit.l];
        for (auto x=hit.l+1;x<hit.r;++x) actual=op(actual,a[x]);
        assert(!less(hit.value,actual)&&!less(actual,hit.value));
    }
    return witnessed;
}

template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}

void boundary_tests() {
    const auto sum=std::plus<int>{};
    const int small[]{1,1,1};
    const DistinctSubarrayFoldRange q[]{ {0,3,0}, {0,3,1}, {0,3,2}, {0,3,3}, {1,1}, {1,3,1} };
    const auto a=offline_distinct_subarray_folds<int>(small,sum,q);
    assert(a[0].count==3&&a[0].kth->value==1&&a[0].kth->l==2&&a[0].kth->r==3);
    assert(a[1].kth->value==2&&a[1].kth->l==1&&a[1].kth->r==3);
    assert(a[2].kth->value==3&&a[2].kth->l==0&&a[2].kth->r==3);
    assert(a[3].count==3&&!a[3].kth&&a[4].count==0&&!a[4].kth);
    assert(a[5].count==2&&a[5].kth->value==2);
    const auto constant=[](int x,int y){return std::min(x,y);};
    const auto b=offline_distinct_subarray_folds<int>(small,constant,q);
    assert(b[0].count==1); // There are six nonempty occurrences, not six distinct folds.

    const DistinctSubarrayFoldRange empty[]{ {0,0,0} };
    assert(offline_distinct_subarray_folds<int>({},sum,empty,{1,1,0})[0].count==0);
    const auto large=std::numeric_limits<std::size_t>::max();
    const DistinctSubarrayFoldRange outside_k[]{ {0,3,large}, {0,3} };
    const auto c=offline_distinct_subarray_folds<int>(small,sum,outside_k,{1,large,10});
    assert(c[0].count==3&&!c[0].kth&&c[1].count==3&&!c[1].kth);
    const auto d=offline_distinct_subarray_folds<int>(small,sum,q,{large,large,0});
    for (const auto& x:d) assert(x.count==0&&!x.kth);

    const DistinctSubarrayFoldRange reversed[]{ {2,1} },out_of_bounds[]{ {0,4} };
    throws<std::invalid_argument>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,q,{0,3});});
    throws<std::invalid_argument>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,q,{2,1});});
    throws<std::out_of_range>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,reversed);});
    throws<std::out_of_range>([&]{(void)offline_distinct_subarray_folds<int>(small,sum,out_of_bounds);});
    const std::vector<int> many(100,1);
    const DistinctSubarrayFoldRange whole[]{ {0,many.size(),2} };
    const auto bounded=offline_distinct_subarray_folds<int>(many,sum,whole,{1,3,297});
    assert(bounded[0].count==3&&bounded[0].kth->l==97&&bounded[0].kth->r==100);
    throws<std::length_error>([&]{(void)offline_distinct_subarray_folds<int>(many,sum,whole,{1,3,296});});
    throws<std::length_error>([&]{(void)offline_distinct_subarray_folds<int>(many,sum,whole,{1,large,400});});

    const auto min_i=std::numeric_limits<std::int64_t>::min(),max_i=std::numeric_limits<std::int64_t>::max();
    const auto max_u=std::numeric_limits<std::uint64_t>::max();
    const std::vector<DistinctSubarrayFoldRange> queries{{1,5,0},{1,5,1},{1,5,2},{2,4,99},{3,6,1},{1,5,3}};
    (void)check<std::int64_t>({min_i,0,max_i,-1,min_i,max_i},
          [](auto x,auto y){return std::max(x,y);},queries,{1,large},std::greater<>());
    (void)check<std::uint64_t>({0,max_u,max_u-1,1,0,max_u},
          std::bit_or<std::uint64_t>{},queries,{1,3});

    struct Tagged {
        int score,tag;
        Tagged()=delete;
        Tagged(int s,int t):score(s),tag(t){}
    };
    const auto less=[](const Tagged& x,const Tagged& y){return x.score<y.score;};
    // Taking the leftmost minimum is associative; score-only order is a congruence.
    const auto first_min=[&](const Tagged& x,const Tagged& y){return less(y,x)?y:x;};
    (void)check<Tagged>({{3,0},{1,1},{2,2},{1,3},{2,4},{2,5}},first_min,queries,{},less);

    std::vector<int> wide(2000,1);
    const std::vector<DistinctSubarrayFoldRange> short_ranges{{0,8,4},{1992,2000,0},{900,905,99}};
    (void)check(wide,sum,short_ranges,{2,7});
    struct Immutable {
        const int value;
        explicit Immutable(int x):value(x){}
        Immutable(const Immutable&)=default;
        Immutable(Immutable&&)=delete;
    };
    const std::vector<Immutable> immutable(30,Immutable{1});
    const auto plus=[](Immutable x,Immutable y){return Immutable{x.value+y.value};};
    const auto lt=[](Immutable x,Immutable y){return x.value<y.value;};
    const DistinctSubarrayFoldRange short_only[]{{0,2,1},{27,30,0}};
    const auto static_no_assign=offline_distinct_subarray_folds<Immutable>(immutable,plus,short_only,{},lt);
    assert(static_no_assign[0].kth->value.value==2&&static_no_assign[1].kth->l==29);
    const DistinctSubarrayFoldRange long_only[]{{0,30,14}};
    const auto rank_no_assign=offline_distinct_subarray_folds<Immutable>(immutable,plus,long_only,{},lt);
    assert(rank_no_assign[0].count==30&&rank_no_assign[0].kth->value.value==15);
}

std::pair<std::size_t,std::size_t> structured() {
    constexpr std::size_t n=145000,p=157,min_len=5;
    std::vector<int> a(n);
    for (std::size_t i=0;i<n;++i) a[i]=static_cast<int>(i%p);
    std::mt19937_64 rng(20261222);
    std::vector<DistinctSubarrayFoldRange> q;
    for (int i=0;i<7500;++i) {
        auto l=rng()%(n+1),r=rng()%(n+1);
        if (l>r) std::swap(l,r);
        if (i%7==0) r=std::min(n,l+r%12);
        q.push_back({l,r,i%3?std::optional<std::size_t>(rng()%(p+5)):std::nullopt});
    }
    const auto right=[](int,int y){return y;};
    const auto got=offline_distinct_subarray_folds<int>(a,right,q,{min_len,25});
    std::size_t witnessed=0;
    for (std::size_t i=0;i<q.size();++i) {
        const auto [l,r,k]=q[i];
        const auto d=r-l<min_len?0:std::min(p,r-l-min_len+1);
        assert(got[i].count==d);
        if (!k||*k>=d) {
            assert(!got[i].kth);
            continue;
        }
        ++witnessed;
        auto left=*k;
        for (std::size_t v=0;v<p;++v) {
            const auto back=(r-1+p-v)%p;
            if (back>r-l-min_len) continue;
            if (left) {--left;continue;}
            const auto end=r-back;
            assert(got[i].kth->value==static_cast<int>(v)&&got[i].kth->r==end&&got[i].kth->l==end-min_len);
            break;
        }
    }
    return {q.size(),witnessed};
}

} // namespace

int main() {
    boundary_tests();
    auto [tested,witnessed]=structured();
    for (std::size_t n=0,number=1;n<=5;++n,number*=3) {
        for (std::size_t id=0;id<number;++id) {
            std::vector<unsigned> a;
            for (auto k=id; a.size()<n; k/=3) a.push_back(static_cast<unsigned>(k%3));
            std::vector<DistinctSubarrayFoldRange> q;
            for (std::size_t r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l)
                for (std::size_t k=0;k<4;++k) q.push_back({l,r,k});
            for (auto [low,high]:{std::pair<std::size_t,std::size_t>{1,8},{2,3},{3,3}}) {
                witnessed+=check(a,std::bit_or<unsigned>{},q,{low,high});
                witnessed+=check(a,std::bit_xor<unsigned>{},q,{low,high});
                tested+=2*q.size();
            }
        }
    }
    std::mt19937_64 rng(221715);
    for (int rep=0;rep<2100;++rep) {
        const auto n=rng()%35;
        const auto low=1+rng()%9, high=low+rng()%25;
        std::vector<DistinctSubarrayFoldRange> q;
        for (int i=0;i<35;++i) {
            auto l=rng()%(n+1),r=rng()%(n+1);
            if (l>r) std::swap(l,r);
            q.push_back({l,r,i%3?std::optional<std::size_t>(rng()%21):std::nullopt});
        }
        if (rep%3==0) {
            using Fn=std::array<int,4>;
            std::vector<Fn> a(n);
            for (auto& f:a) for (auto& x:f) x=static_cast<int>(rng()%4);
            const auto compose=[](Fn x,Fn y){return Fn{y[x[0]],y[x[1]],y[x[2]],y[x[3]]};};
            witnessed+=check(a,compose,q,{low,high});
        } else {
            std::vector<std::uint64_t> a(n);
            for (auto& x:a) x=rng()%65536;
            if (rep%2) witnessed+=check(a,[](auto x,auto y){return std::gcd(x,y);},q,{low,high});
            else witnessed+=check(a,std::bit_and<std::uint64_t>{},q,{low,high});
        }
        tested+=q.size();
    }
    std::cout<<tested<<" exact distinct fold queries, "<<witnessed<<" ranked witnesses\n";
}
