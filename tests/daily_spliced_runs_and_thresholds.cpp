#include "../daily/algorithm/SubarraySumThreshold.hpp"
#include "../daily/data-structure/SpliceableRunSequence.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using S=std::int64_t;
std::mt19937_64 rng(472892);
int pick(int n) { return static_cast<int>(rng()%n); }
void runs() {
    using Seq=SpliceableRunSequence<int>;
    for(int t=0;t<310;++t) {
        std::vector<Seq> actual(12);
        std::vector<std::vector<int>> expected(12);
        for(int q=0;q<700;++q) {
            int i=pick(12),j=(i+1+pick(11))%12;
            auto& a=actual[i]; auto& b=actual[j];
            auto& x=expected[i]; auto& y=expected[j];
            int l=pick(x.size()+1),r=pick(x.size()+1),v=pick(7);
            if(l>r) std::swap(l,r);
            if(q%7==0 && x.size()<210) {
                int n=pick(23);
                a.insert(l,n,v); x.insert(x.begin()+l,n,v);
            } else if(q%7==1) {
                a.fill(l,r,v);
                std::fill(x.begin()+l,x.begin()+r,v);
            } else if(q%7==2) {
                a.erase(l,r);
                x.erase(x.begin()+l,x.begin()+r);
            } else if(q%7==3) {
                b=a.cut(l,r);
                y.assign(x.begin()+l,x.begin()+r);
                x.erase(x.begin()+l,x.begin()+r);
            } else if(q%7==4 && x.size()+y.size()<250) {
                a.splice(l,b);
                x.insert(x.begin()+l,y.begin(),y.end());
                y.clear();
                assert(b.size()==0 && b.runs()==0);
            } else {
                std::vector<std::tuple<U,U,int>> found,want;
                U max_len=0,start=0;
                int value=-1;
                for(int p=l;p<r;) {
                    int k=p+1;
                    while(k<r && x[k]==x[p]) ++k;
                    want.emplace_back(p,k,x[p]);
                    if(U(k-p)>max_len) { max_len=k-p; start=p; value=x[p]; }
                    p=k;
                }
                a.visit_runs(l,r,[&](U s,U e,int value){found.emplace_back(s,e,value);});
                assert(found==want);
                auto z=a.longest_run(l,r);
                if(!max_len) assert(!z);
                else assert(z && z->l==start && z->r==start+max_len && z->value==value);
            }
            assert(a.size()==x.size() && b.size()==y.size());
            U cnt=0;
            for(std::size_t k=0;k<x.size();++k) cnt+=(k==0 || x[k]!=x[k-1]);
            assert(a.runs()==cnt);
            if(!x.empty()) {
                int k=pick(x.size()),s=k,e=k+1;
                auto z=a.run_at(k);
                while(s && x[s-1]==x[k]) --s;
                while(e<static_cast<int>(x.size()) && x[e]==x[k]) ++e;
                assert(z.l==U(s) && z.r==U(e) && z.value==x[k]);
            }
        }
    }
    constexpr U m=std::numeric_limits<U>::max();
    Seq huge(m,5);
    huge.fill(9,m-2,7);
    assert(huge.size()==m && huge.runs()==3 && huge.longest_run(0,m)->l==9);
    auto mid=huge.cut(9,m-2);
    assert(huge.size()==11 && huge.runs()==1 && mid.size()==m-11);
    huge.splice(4,mid);
    assert(huge.size()==m && huge.runs()==3 && huge.at(4)==7 && huge.at(m-1)==5);
    bool bad=false;
    try { huge.insert(9,1,8); } catch (const std::length_error&) { bad=true; }
    assert(bad && huge.size()==m);
    for (int i=0;i<20000;++i) {
        // Independent one-run lists must not all share an initial priority.
        Seq x(1,i%2);
        if(!i) mid=std::move(x); else mid.splice(mid.size(),x);
    }
    assert(mid.runs()==20000 && mid.longest_run(8,4000)->l==8);
    auto parity=[](int a,int b) { return a%2==b%2; };
    SpliceableRunSequence<int,decltype(parity)> equivalent(3,2,parity);
    equivalent.insert(1,4,4);
    assert(equivalent.runs()==1 && equivalent.size()==7 && equivalent.at(3)%2==0);
}
SubarrayThresholdExtrema brute(const std::vector<S>& a,S k,bool lower) {
    SubarrayThresholdExtrema result;
    for(std::size_t l=0;l<a.size();++l) {
        S sum=0;
        for(auto r=l+1;r<=a.size();++r) {
            sum+=a[r-1];
            if(lower?sum<k:sum>k) continue;
            if(!result.shortest || r-l<result.shortest->r-result.shortest->l) result.shortest=SubarrayThresholdWitness{l,r};
            if(!result.longest || r-l>result.longest->r-result.longest->l) result.longest=SubarrayThresholdWitness{l,r};
        }
    }
    return result;
}
void limits() {
    for(int t=0;t<8500;++t) {
        std::vector<S> a(pick(95));
        for(auto& x:a) x=pick(45)-22;
        S k=pick(1100)-550;
        for(bool lower:{false,true}) {
            const auto got=subarray_sum_threshold(a,k,lower?SumThreshold::at_least:SumThreshold::at_most);
            const auto ref=brute(a,k,lower);
            assert(got.shortest==ref.shortest && got.longest==ref.longest);
        }
    }
    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
    const std::vector<S> pos{lo,hi,1},neg{hi,lo,-1};
    auto x=subarray_sum_threshold(pos,hi),y=subarray_sum_threshold(neg,lo,SumThreshold::at_most);
    assert((x.shortest==SubarrayThresholdWitness{1,2} && y.shortest==SubarrayThresholdWitness{1,2}));
    assert((x.longest==SubarrayThresholdWitness{1,3} && y.longest==SubarrayThresholdWitness{1,3}));
    bool bad=false;
    try { (void)subarray_sum_threshold(std::vector<S>{hi,1},3); } catch(const std::overflow_error&) { bad=true; }
    assert(bad);
    std::vector<S> a(300000,1);
    auto full=subarray_sum_threshold(a,1000);
    assert((full.shortest==SubarrayThresholdWitness{0,1000} && full.longest==SubarrayThresholdWitness{0,300000}));
}
int main(){ runs(); limits(); }
