#include "../daily/data-structure/DynamicFrequencySpectrum.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using eez::daily::DynamicFrequencySpectrum;
using S=std::int64_t;
using U=std::uint64_t;
std::mt19937_64 rng(841903);
int pick(int n) { return static_cast<int>(rng()%n); }

void randomized() {
    for(int t=0;t<430;++t) {
        const int cap=pick(300);
        DynamicFrequencySpectrum<S> ds(cap);
        std::map<S,std::size_t> ref;
        std::size_t size=0;
        auto key=[&]() -> S {
            int x=pick(35);
            if(x==0) return std::numeric_limits<S>::min();
            if(x==1) return std::numeric_limits<S>::max();
            if(x<5) return static_cast<S>(rng());
            return x-19;
        };
        for(int q=0;q<870;++q) {
            const auto x=key();
            const auto old=ref.contains(x)?ref.at(x):0;
            std::size_t amount=q%17==0?0:pick(40);
            const auto k=pick(3);
            if(k==0) {
                bool allowed=amount<=old;
                assert(ds.erase(x,amount)==allowed);
                if(allowed) {
                    if(amount==old) ref.erase(x); else ref[x]-=amount;
                    size-=amount;
                }
            } else {
                const auto target=k==1?amount:old+amount;
                const bool allowed=target<=static_cast<std::size_t>(cap)-size+old;
                bool success=true;
                try {
                    if(k==1) ds.set_frequency(x,amount);
                    else ds.add(x,amount);
                } catch(const std::length_error&) { success=false; }
                assert(success==allowed);
                if(allowed) {
                    if(target) ref[x]=target; else ref.erase(x);
                    size=size-old+target;
                }
            }
            assert(ds.size()==size && ds.distinct()==ref.size() && ds.frequency(x)==(ref.contains(x)?ref.at(x):0));
            std::vector<std::size_t> freq;
            U squares=0,pairs=0;
            for(auto [x,y]:ref) { freq.push_back(y); squares+=U(y)*y; pairs+=U(y)*(y-1)/2; }
            std::sort(freq.begin(),freq.end());
            std::size_t h=0;
            for(std::size_t i=0;i<freq.size();++i) if(freq[freq.size()-i-1]>=i+1) h=i+1;
            assert(ds.h_index()==h && ds.equal_pairs()==pairs && ds.square_sum()==squares);
            auto mode=ds.mode();
            if(ref.empty()) assert(!mode);
            else {
                auto i=std::find_if(ref.begin(),ref.end(),[&](const auto& p){return p.second==freq.back();});
                assert(mode && mode->frequency==i->second && mode->key==i->first);
            }
            const auto idx=static_cast<std::size_t>(pick(ref.size()+1));
            auto r=ds.kth_frequency(idx);
            if(idx>=freq.size()) assert(!r); else assert(r==freq[idx]);
            const auto f=q%19==0?0:q%5==0?static_cast<std::size_t>(cap)+1:pick(50);
            std::vector<S> actual,expected;
            std::size_t at_least=0;
            for(auto [x,y]:ref) {
                if(y==f) expected.push_back(x);
                at_least+=(y>=f);
            }
            ds.visit_keys(f,[&](S v){actual.push_back(v);});
            assert(actual==expected && ds.count_exactly(f)==expected.size() && ds.count_at_least(f)==at_least);
        }
    }
}
void boundary() {
    DynamicFrequencySpectrum<int> s(300000);
    s.add(9,299999); s.add(-10,1);
    assert(s.h_index()==1 && s.mode()->key==9 && s.kth_frequency(1)==299999);
    assert(s.square_sum()==U{299999}*299999+1 && s.count_at_least(1)==2);
    assert(s.erase(9,299998) && s.mode()->key==-10);
    for(int i=0;i<100000;++i) s.set_frequency(i,2);
    assert(s.h_index()==2 && s.mode()->key==0 && s.count_exactly(2)==100000);
    assert(s.count_at_least(0)==100001 && s.count_exactly(0)==0);
    auto clone=s;
    clone.set_frequency(-10,50000);
    assert(clone.mode()->key==-10 && s.mode()->key==0);
    struct Compare {
        bool operator()(const std::string& a,const std::string& b) const { return a.size()>b.size(); }
    };
    DynamicFrequencySpectrum<std::string,Compare> names(15);
    names.add("abc",2); names.add("xyz",2); names.add("z",4);
    assert(names.distinct()==2 && names.mode()->key=="abc");
    names.set_frequency("aaa",6);
    assert(names.frequency("XXX")==6 && names.mode()->key=="abc");
}
int main(){ randomized(); boundary(); }
