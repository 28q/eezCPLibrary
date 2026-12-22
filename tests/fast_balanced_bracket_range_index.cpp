#include "../fast/string/BalancedBracketRangeIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

using Result=BalancedBracketRangeAnswer;
using Interval=std::pair<std::size_t,std::size_t>;

Result brute(const std::vector<int>& source,std::size_t l,std::size_t r) {
    Result answer;
    std::vector<int> local;
    local.reserve(r-l);
    for (auto i=l;i<r;++i) {
        local.clear();
        for (auto j=i;j<r;++j) {
            const int t=source[j];
            if (t>0) local.push_back(t);
            else if (t<0&&!local.empty()&&std::int64_t(t)+local.back()==0) local.pop_back();
            else break;
            if (local.empty()) {
                ++answer.count;
                if (!answer.longest||j+1-i>answer.longest->second-answer.longest->first)
                    answer.longest.emplace(i,j+1);
            }
        }
    }
    return answer;
}

template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}

void boundary_tests() {
    const BalancedBracketRangeIndex empty{std::string_view{}};
    assert(empty.size()==0&&empty.query(0,0)==Result{});
    throws<std::out_of_range>([&]{(void)empty.query(0,1);});
    throws<std::out_of_range>([&]{(void)empty.query(1,0);});
    const BalancedBracketRangeIndex literal("([])[]x{}<>");
    assert(literal.size()==11);
    assert((literal.query(0,11)==Result{7,Interval(0,6)}));
    assert((literal.query(1,11)==Result{5,Interval(7,11)}));
    assert((literal.query(7,11)==Result{3,Interval(7,11)}));
    assert(literal.query(6,7)==Result{});
    throws<std::out_of_range>([&]{(void)literal.query(7,12);});
    throws<std::out_of_range>([&]{(void)literal.query(8,7);});

    const BalancedBracketRangeIndex tie("()z{}");
    assert((tie.query(0,5)==Result{2,Interval(0,2)}));
    assert((tie.query(1,5)==Result{1,Interval(3,5)}));
    const BalancedBracketRangeIndex mismatch("([)]()");
    assert((mismatch.query(0,6)==Result{1,Interval(4,6)}));
    const BalancedBracketRangeIndex valid_descendant("([[]})[<>]");
    assert((valid_descendant.query(0,10)==Result{3,Interval(6,10)}));
    assert((valid_descendant.query(0,6)==Result{1,Interval(2,4)}));

    const int high=std::numeric_limits<int>::max(),low=std::numeric_limits<int>::min();
    std::vector<int> type{high,-high,low,high,1,-1,2,-2,-high,0,3,-3};
    const BalancedBracketRangeIndex all_types(type);
    for (std::size_t r=0;r<=type.size();++r) for (std::size_t l=0;l<=r;++l)
        assert(all_types.query(l,r)==brute(type,l,r));
    const auto expected=all_types.query(0,type.size());
    const auto n=type.size();
    type.assign(type.size(),0);
    assert(all_types.query(0,n)==expected);
}

std::size_t wide() {
    constexpr std::size_t k=116000,n=2*k;
    std::vector<int> deep(n,1),flat(n);
    std::fill(deep.begin()+k,deep.end(),-1);
    for (std::size_t i=0;i<k;++i) {
        const auto type=static_cast<int>(1+i%5);
        flat[2*i]=type;flat[2*i+1]=-type;
    }
    const BalancedBracketRangeIndex nested(deep),siblings(flat);
    const auto tri=[](std::size_t m){return std::uint64_t(m)*(m+1)/2;};
    assert((nested.query(0,n)==Result{k,Interval(0,n)}));
    assert((siblings.query(0,n)==Result{tri(k),Interval(0,n)}));
    assert(siblings.query(0,n).count>std::numeric_limits<std::uint32_t>::max());
    std::mt19937_64 rng(222017);
    for (std::size_t i=0;i<11000;++i) {
        auto l=rng()%(n+1),r=rng()%(n+1);
        if (l>r) std::swap(l,r);
        if (i%5==0) r=std::min(n,l+i%23);
        const auto a=l<k&&r>k?std::min(k-l,r-k):0;
        Result deep_expect;
        if (a) {deep_expect.count=a;deep_expect.longest.emplace(k-a,k+a);}
        assert(nested.query(l,r)==deep_expect);
        const auto first=(l+1)/2,last=r/2;
        Result flat_expect;
        if (first<last) {flat_expect.count=tri(last-first);flat_expect.longest.emplace(first*2,last*2);}
        assert(siblings.query(l,r)==flat_expect);
    }
    return 22000;
}

} // namespace

int main() {
    boundary_tests();
    std::size_t checks=wide();
    for (std::size_t n=0,number=1;n<=6;++n,number*=5) {
        for (std::size_t id=0;id<number;++id) {
            std::vector<int> s;
            for (auto z=id;s.size()<n;z/=5) s.push_back(static_cast<int>(z%5)-2);
            const BalancedBracketRangeIndex tree(s);
            assert(tree.size()==n);
            for (std::size_t r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l) {
                assert(tree.query(l,r)==brute(s,l,r));
                ++checks;
            }
        }
    }
    std::mt19937_64 rng(222020);
    for (int run=0;run<2200;++run) {
        std::vector<int> s(rng()%100);
        for (auto& x:s) x=static_cast<int>(rng()%9)-4;
        // Intentionally test deep mixed siblings and multiply nested spans;
        // uniform random brackets alone create mostly tiny runs.
        if (run%3==0) {
            std::vector<int> wrapped;
            for (int j=0;j<12;++j) wrapped.push_back(j%3+1);
            for (int j=0;j<20;++j) {
                const auto p=1+static_cast<int>(rng()%4);
                wrapped.push_back(p);wrapped.push_back(-p);
            }
            for (int j=12;j--;) wrapped.push_back(-(j%3+1));
            s.insert(s.begin()+s.size()/2,wrapped.begin(),wrapped.end());
        }
        const BalancedBracketRangeIndex tree(s);
        for (int j=0;j<42;++j) {
            auto l=rng()%(s.size()+1),r=rng()%(s.size()+1);
            if (l>r) std::swap(l,r);
            assert(tree.query(l,r)==brute(s,l,r));
            ++checks;
        }
    }
    std::cout<<checks<<" exact balanced bracket range outcomes\n";
}
