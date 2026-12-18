#include "../daily/data-structure/FirstFitIntervals.hpp"
#include "../daily/data-structure/OfflineRangeMinGap.hpp"
#include "../daily/data-structure/PersistentMeldableHeap.hpp"
#include "../daily/data-structure/RetroactiveStack.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using S=std::int64_t;
std::mt19937_64 engine(703710);
int randn(int n) { return static_cast<int>(engine()%n); }
void allocator() {
    for(int t=0;t<240;++t) {
        int n=randn(130);
        FirstFitIntervals ds(n,engine());
        std::vector<int> occupied(n,0);
        for(int q=0;q<600;++q) {
            int l=randn(n+1),r=randn(n+1);
            if (l>r) std::swap(l,r);
            auto mark=[&](int a,int b,int x) { std::fill(occupied.begin()+a,occupied.begin()+b,x); };
            if (q%4<2) {
                int len=1+randn(n+2);
                std::optional<U> want;
                for(int a=l;a+len<=n;++a)
                    if(std::find(occupied.begin()+a,occupied.begin()+a+len,1)==occupied.begin()+a+len) {
                        want=a;
                        break;
                    }
                assert(ds.first_fit(l,len)==want);
                if (q%4==1) {
                    assert(ds.allocate(l,len)==want);
                    if (want) mark(*want,*want+len,1);
                }
            } else {
                const bool release=q%4==3;
                const bool allowed=std::all_of(occupied.begin()+l,occupied.begin()+r,[&](int x){return x==release;});
                const bool ok=release?ds.release(l,r):ds.reserve(l,r);
                assert(ok==allowed);
                if(ok) mark(l,r,!release);
            }
            U longest=0,current=0;
            for (int x:occupied) {
                current=x?0:current+1;
                longest=std::max(longest,current);
            }
            assert(ds.longest_free()==longest);
        }
    }
    constexpr auto m=std::numeric_limits<U>::max();
    FirstFitIntervals big(m);
    assert(big.allocate(m-5,5)==m-5 && big.longest_free()==m-5);
    assert(big.allocate(0,m-5)==0 && big.longest_free()==0);
    assert(big.release(m-8,m) && big.release(0,m-8) && big.longest_free()==m);
    assert(big.allocate(0,m)==0 && !big.allocate(0,1));
}
void retro() {
    for (int t=0;t<250;++t) {
        int n=randn(170);
        RetroactiveStack<int> ds(n);
        std::vector<int> op(n,0);
        for (int q=0;q<820;++q) {
            if (n && q%5<3) {
                int i=randn(n);
                if (q%5==0) { op[i]=0; ds.clear(i); }
                if (q%5==1) { op[i]=-1; ds.set_pop(i); }
                if (q%5==2) { op[i]=randn(100)+1; ds.set_push(i,op[i]); }
            } else {
                int p=randn(n+1);
                std::vector<int> st;
                for(int i=0;i<p;++i)
                    if(op[i]>0) st.push_back(i);
                    else if(op[i]<0 && !st.empty()) st.pop_back();
                assert(ds.size(p)==st.size());
                for (int k=0;k<=static_cast<int>(st.size());++k) {
                    auto slot=ds.kth_slot(p,k);
                    auto value=ds.kth(p,k);
                    if (k==static_cast<int>(st.size())) assert(!slot && !value);
                    else {
                        int want=st[st.size()-1-k];
                        assert(slot==static_cast<std::size_t>(want) && value==op[want]);
                    }
                }
            }
        }
    }
    RetroactiveStack<std::string> words(4);
    words.set_pop(1); words.set_push(2,"tail");
    assert(words.kth(3)=="tail");
    words.set_push(0,"head");
    assert(words.kth(3)=="tail" && !words.kth(2));
    words.clear(1);
    assert(words.kth(4,1)=="head");
}
void gaps() {
    constexpr auto min=std::numeric_limits<S>::min(),max=std::numeric_limits<S>::max();
    for(int t=0;t<370;++t) {
        int n=randn(150);
        std::vector<S> a(n);
        for(auto& x:a) {
            auto k=randn(6);
            x=k==0?min:k==1?max:k==2?static_cast<S>(engine()):randn(20)-10;
        }
        std::vector<std::pair<int,int>> query;
        std::vector<std::optional<RangeMinGapAnswer>> ref;
        for(int q=0;q<300;++q) {
            int l=randn(n+1),r=randn(n+1);
            if (l>r) std::swap(l,r);
            query.emplace_back(l,r);
            std::optional<RangeMinGapAnswer> best;
            for(int i=l;i<r;++i) for(int j=i+1;j<r;++j) {
                U d=U(std::max(a[i],a[j]))-U(std::min(a[i],a[j]));
                if(!best || std::tie(d,i,j)<std::tie(best->gap,best->first,best->second))
                    best=RangeMinGapAnswer{d,i,j};
            }
            ref.push_back(best);
        }
        assert(offline_range_min_gap(a,query)==ref);
    }
    std::vector<S> a{min,max};
    const std::vector<std::pair<int,int>> all{{0,2}};
    assert(offline_range_min_gap(a,all).front()->gap==std::numeric_limits<U>::max());
}
void heap() {
    using H=PersistentMeldableHeap<int,std::greater<int>>;
    for (int t=0;t<160;++t) {
        H root;
        std::vector<H> versions{root};
        std::vector<std::multiset<int,std::greater<int>>> ref(1);
        for(int q=0;q<600;++q) {
            int a=randn(versions.size()),b=randn(versions.size());
            auto want=ref[a];
            H next=root;
            if (q%5==0) {
                next=versions[a].empty_version();
                want.clear();
            } else if (q%5==1 && !want.empty()) {
                next=versions[a].pop();
                want.erase(want.begin());
            } else if (q%5==2 && want.size()+ref[b].size()<1500) {
                next=versions[a].meld(versions[b]);
                want.insert(ref[b].begin(),ref[b].end());
            } else {
                int x=randn(21)-10;
                next=versions[a].push(x);
                want.insert(x);
            }
            assert(next.size()==want.size() && next.empty()==want.empty());
            if (!next.empty()) assert(next.top()==*want.begin());
            if (!ref[a].empty()) assert(versions[a].top()==*ref[a].begin());
            if (q%32==0) {
                auto x=next;
                for(int value:want) { assert(x.top()==value); x=x.pop(); }
                assert(x.empty());
            }
            versions.push_back(next);
            ref.push_back(std::move(want));
        }
    }
    PersistentMeldableHeap<int> a;
    auto b=a.push(9);
    for (int i=0;i<std::numeric_limits<std::size_t>::digits-1;++i) b=b.meld(b);
    assert(b.top()==9 && b.size()==(std::size_t{1}<<(std::numeric_limits<std::size_t>::digits-1)));
    bool bad=false;
    try { (void)b.meld(b); } catch (const std::overflow_error&) { bad=true; }
    assert(bad);
    bad=false;
    try { (void)a.meld(PersistentMeldableHeap<int>()); } catch (const std::invalid_argument&) { bad=true; }
    assert(bad);
}
int main() { allocator(); retro(); gaps(); heap(); }
