#include "../fast/string/DynamicRegularSubstringIndex.hpp"
#include "../daily/string/RegularSubstringProfile.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

using Answer=DynamicRegularSubstringAnswer;
using Interval=Answer::Interval;

Answer brute(const std::vector<int>& text,int states,int initial,
             std::span<const int> delta,std::span<const int> accepted,
             std::size_t l,std::size_t r) {
    Answer out;
    for (auto i=l;i<r;++i) {
        int q=initial;
        for (auto j=i;j<r;++j) {
            q=delta[static_cast<std::size_t>(text[j])*static_cast<std::size_t>(states)+q];
            if (q<0) break;
            if (std::find(accepted.begin(),accepted.end(),q)==accepted.end()) continue;
            ++out.count;
            const auto span=j+1-i;
            // Enumeration visits starts in increasing order, so only a strict
            // change of length can beat a previously found extremum.
            if (!out.shortest||span<out.shortest->second-out.shortest->first) out.shortest.emplace(i,j+1);
            if (!out.longest||span>out.longest->second-out.longest->first) out.longest.emplace(i,j+1);
        }
    }
    return out;
}

template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}

void boundary_tests() {
    const int text[]{0,1,0},delta[]{0,1,1,0},acc[]{1};
    DynamicRegularSubstringIndex idx(text,2,2,0,delta,acc,{1});
    assert(idx.size()==3&&idx.symbol(1)==1);
    assert((idx.all()==Answer{4,Interval(1,2),Interval(0,3)}));
    assert(idx.query(0,3)==idx.all());
    assert(idx.query(0,0)==Answer{}&&idx.query(3,3)==Answer{});
    idx.set(1,0);
    assert(idx.symbol(1)==0&&idx.all()==Answer{});
    idx.set(0,1);
    idx.set(0,1);
    assert((idx.all()==Answer{3,Interval(0,1),Interval(0,3)}));
    assert(idx.query(1,3)==Answer{});

    const int broken[]{-1},state[]{0},repeat[]{0,0,0};
    const DynamicRegularSubstringIndex empty({},1,1,0,broken,state,{3,0});
    const DynamicRegularSubstringIndex dead(repeat,1,1,0,broken,state);
    assert(!empty.size()&&empty.all()==Answer{}&&empty.query(0,0)==Answer{});
    assert(dead.all()==Answer{}&&dead.query(1,2)==Answer{}); // The empty word is not counted.
    const int none[]{0},plain_rules[]{0};
    const DynamicRegularSubstringIndex no_accept(none,1,1,0,plain_rules,{});
    assert(no_accept.all()==Answer{});

    const int bad_symbol[]{2},bad_accept[]{2},broken_low[]{-2,1,1,0},broken_high[]{2,1,1,0};
    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,0,2,0,delta,acc); });
    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,2,0,0,delta,acc); });
    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,2,2,2,delta,acc); });
    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,acc,acc); });
    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,delta,acc,{0}); });
    throws<std::length_error>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,delta,acc,{1,13}); });
    const DynamicRegularSubstringIndex exact_budget(text,2,2,0,delta,acc,{1,14});
    assert(exact_budget.all().count==4);
    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(bad_symbol,2,2,0,delta,acc); });
    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,broken_low,acc); });
    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,broken_high,acc); });
    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,delta,bad_accept); });
    throws<std::out_of_range>([&]{ (void)idx.query(2,1); });
    throws<std::out_of_range>([&]{ (void)idx.query(0,4); });
    throws<std::out_of_range>([&]{ idx.set(3,0); });
    throws<std::out_of_range>([&]{ idx.set(0,-1); });
    throws<std::out_of_range>([&]{ (void)idx.symbol(3); });
    assert((idx.all()==Answer{3,Interval(0,1),Interval(0,3)}));

    // Input containers can be reused freely; table and accepted list are copied.
    std::vector<int> word{1,0},tab{0,1,1,0},yes{1};
    DynamicRegularSubstringIndex copy_test(word,2,2,0,tab,yes,
        {std::numeric_limits<std::size_t>::max(),2});
    word.clear();tab.clear();yes.clear();
    assert((copy_test.all()==Answer{2,Interval(0,1),Interval(0,2)}));
    copy_test.set(0,0);
    assert(copy_test.all()==Answer{});
}

std::size_t wide_controls() {
    constexpr std::size_t n=145000;
    const int rule[]{0,-1},accept[]{0};
    const std::vector<int> all(n,0);
    const auto tri=[](std::size_t x){return std::uint64_t(x)*(x+1)/2;};
    DynamicRegularSubstringIndex g(all,1,2,0,rule,accept);
    assert((g.all()==Answer{tri(n),Interval(0,1),Interval(0,n)}));
    assert(g.all().count>std::numeric_limits<std::uint32_t>::max());
    g.set(n/2,1);
    assert((g.all()==Answer{tri(n/2)+tri(n-n/2-1),Interval(0,1),Interval(0,n/2)}));
    g.set(n/2-1,1);
    assert((g.all()==Answer{2*tri(n/2-1),Interval(0,1),Interval(0,n/2-1)}));
    std::mt19937_64 rng(22121019);
    for (std::size_t i=0;i<4500;++i) {
        auto l=rng()%(n+1),r=rng()%(n+1);
        if (l>r) std::swap(l,r);
        if (i%5==0) r=std::min(n,l+i%23);
        Answer ans;
        const auto run=[&](std::size_t a,std::size_t b) {
            if (a>=b) return;
            ans.count+=tri(b-a);
            if (!ans.shortest) ans.shortest.emplace(a,a+1);
            if (!ans.longest||b-a>ans.longest->second-ans.longest->first) ans.longest.emplace(a,b);
        };
        run(l,std::min(r,n/2-1));
        run(std::max(l,n/2+1),r);
        assert(g.query(l,r)==ans);
    }
    return 4500;
}

} // namespace

int main() {
    boundary_tests();
    std::size_t tested=wide_controls(),edits=0,static_agree=0;
    for (int enc=0;enc<81;++enc) {
        std::vector<int> delta;
        for (int i=0,k=enc;i<4;++i,k/=3) delta.push_back(k%3-1);
        for (int bits=0;bits<4;++bits) {
            std::vector<int> accept;
            for (int q=0;q<2;++q) if ((bits>>q)&1) accept.push_back(q);
            for (int init=0;init<2;++init) {
                for (std::size_t n=0;n<=4;++n) for (std::size_t v=0;v<(std::size_t{1}<<n);++v) {
                    std::vector<int> a(n);
                    for (std::size_t i=0;i<n;++i) a[i]=static_cast<int>((v>>i)&1);
                    DynamicRegularSubstringIndex g(a,2,2,init,delta,accept,{1+(v+enc)%6});
                    for (std::size_t r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l) {
                        assert(g.query(l,r)==brute(a,2,init,delta,accept,l,r));
                        ++tested;
                    }
                    if (n) {
                        a.back()=1-a.back();g.set(n-1,a.back());
                        assert(g.all()==brute(a,2,init,delta,accept,0,n));
                        ++edits;++tested;
                    }
                }
            }
        }
    }
    std::mt19937_64 rng(221914);
    for (int rep=0;rep<2300;++rep) {
        const int states=1+static_cast<int>(rng()%12),sigma=1+static_cast<int>(rng()%7),
                  init=static_cast<int>(rng()%states);
        const std::size_t n=1+rng()%95;
        std::vector<int> text(n),delta(states*sigma),accept;
        for (auto& c:text) c=static_cast<int>(rng()%sigma);
        for (auto& q:delta) q=static_cast<int>(rng()%(states+1))-1;
        for (int q=0;q<states;++q) if (rng()%3) accept.push_back(q);
        DynamicRegularSubstringIndex index(text,states,sigma,init,delta,accept,{1+rng()%40});
        assert(index.size()==n);
        for (int i=0;i<65;++i) {
            if (i%3==0) {
                const auto pos=rng()%n;
                const int c=static_cast<int>(rng()%sigma);
                index.set(pos,c);text[pos]=c;
                assert(index.symbol(pos)==c);
                ++edits;
            }
            auto l=rng()%(n+1),r=rng()%(n+1);
            if (l>r) std::swap(l,r);
            if (i%6==0) {l=0;r=n;}
            const auto got=index.query(l,r);
            assert(got==brute(text,states,init,delta,accept,l,r));
            if (l==0&&r==n) assert(got==index.all());
            if (rep<180&&i%6==0) {
                const auto old=eez::daily::regular_substring_profile(
                    std::span<const int>(text).subspan(l,r-l),states,init,
                    [&](std::size_t q,int c)->std::optional<std::size_t> {
                        const int target=delta[c*states+q];
                        if (target<0) return std::nullopt;
                        return static_cast<std::size_t>(target);
                    },
                    [&](std::size_t q){return std::find(accept.begin(),accept.end(),static_cast<int>(q))!=accept.end();},
                    std::numeric_limits<std::uint64_t>::max());
                assert(old.total==got.count&&old.shortest==got.shortest&&old.longest==got.longest);
                ++static_agree;
            }
            ++tested;
        }
    }
    std::cout<<tested<<" exact DFA range results, "<<edits<<" edits, "
             <<static_agree<<" previous static profiles\n";
}
