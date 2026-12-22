#include "../fast/string/OfflineDistinctSubstringRanges.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using S=eez::fast::OfflineDistinctSubstringRanges;
using Q=std::vector<S::Query>;using I=std::int64_t;using W=__int128_t;
template<class T> concept SymbolSpan = requires(std::span<const T> a,std::span<const S::Query> q){
    S::solve(a,q);
    S::solve(a,q,S::Options{});
};
static_assert(SymbolSpan<std::uint64_t>);
static_assert(!SymbolSpan<__int128_t> && !SymbolSpan<__uint128_t>);
template<class T> static S::Result brute(const std::vector<T>& a,S::Query q,S::Options o){
    std::set<std::vector<T>> unique;
    for(int l=q.l;l<q.r;++l)for(int r=l+o.min_length;r<=q.r && r-l<=o.max_length;++r)
        unique.emplace(a.begin()+l,a.begin()+r);
    W len=0;for(const auto& x:unique)len+=x.size();
    return {I(unique.size()),o.sum_lengths?len:0};
}
template<class T> static S::Result trie(const std::vector<T>& a,S::Query q,S::Options o){
    std::vector<std::map<T,int>> t(1);S::Result ret;
    for(int l=q.l;l<q.r;++l){
        int v=0;
        for(int r=l;r<q.r && r-l<o.max_length;++r){
            int candidate=int(t.size());
            auto [it,new_]=t[v].emplace(a[r],candidate);
            v=it->second;
            if(new_){
                t.emplace_back();
                const int len=r-l+1;
                if(len>=o.min_length){++ret.count;if(o.sum_lengths)ret.total_length+=len;}
            }
        }
    }
    return ret;
}
template<class T> static void check(const std::vector<T>& a,const Q& q,S::Options o,bool medium=false){
    auto res=S::solve(std::span<const T>(a),q,o);
    for(std::size_t i=0;i<q.size();++i)
        assert(res[i]==(medium?trie(a,q[i],o):brute(a,q[i],o)));
}
static S::Result periodic(int w,int lo,int hi){
    S::Result r;
    int full=std::min(w-2,hi);
    if(lo<=full){
        r.count=I(full-lo+1)*3;
        r.total_length=(W(lo)+full)*(full-lo+1)*3/2;
    }
    if(w-1>=lo && w-1<=hi){r.count+=2;r.total_length+=2*W(w-1);}
    if(w>=lo && w<=hi){++r.count;r.total_length+=w;}
    return r;
}
int main(){
    std::mt19937_64 gen(552769761);
    for(int n=0;n<=8;++n)for(int k=0;k<(1<<n);++k){
        std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=(k>>i)&1;
        Q q;for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)q.push_back({l,r});
        check(a,q,{1,n+1});check(a,q,{2,n+2,false});
    }
    for(int t=0;t<1700;++t){
        int n=gen()%23,m=1+gen()%11;
        std::vector<I>a(n);Q q(10+gen()%38);
        I off=t%7==0?INT64_MIN:t%9==0?INT64_MAX-97:-2;
        for(auto& x:a)x=off+I(gen()%m);
        for(auto& x:q){x.l=gen()%(n+1);x.r=x.l+gen()%(n+1-x.l);}
        int k=1+gen()%7;check(a,q,{k,k+int(gen()%17),t%5!=0});
    }
    for(int t=0;t<15;++t){
        const int n=110;
        std::vector<std::uint64_t>a(n);Q q;
        for(int j=0;j<n;++j)a[j]=t%2?gen()%7:gen();
        if(t%5==0){a[0]=UINT64_MAX;a[9]=0;}
        for(int i=0;i<181;++i)q.push_back({i%41,61+(i*23)%50});
        check(a,q,t%7==0?S::Options{1,1}:t%5==0?S::Options{11,11}:S::Options{2,95,t%3!=0},true);
    }
    {
        Q q{ {1,2},{1,5},{1,2},{1,5},{0,3} };
        auto ans=S::solve("aabaa",q);
        const int expected[]{1,8,1,8,5};
        for(int i=0;i<5;++i)assert(ans[i].count==expected[i]);
        Q bytes{ {0,5},{1,4},{2,2} };
        std::string_view str("\xff\0" "a\xff\0",5);
        std::vector<int> raw{255,0,97,255,0};
        assert(S::solve(str,bytes)==S::solve(std::span<const int>(raw),bytes));
    }
    {
        int n=18000;std::string s(n,'a');Q q(n);
        for(int i=0;i<n;++i){s[i]=char('a'+i%3);q[i].l=gen()%(n-1400);q[i].r=q[i].l+1400+gen()%(n-q[i].l-1399);}
        const int low=7,hi=12000;
        auto r=S::solve(s,q,{low,hi});
        for(int i=0;i<n;++i)assert(r[i]==periodic(q[i].r-q[i].l,low,hi));
    }
    bool caught=false;
    try{(void)S::solve("a",Q{ {1,0} });}catch(const std::out_of_range&){caught=true;}
    assert(caught);caught=false;
    try{(void)S::solve("a",Q{}, {2,1});}catch(const std::invalid_argument&){caught=true;}
    assert(caught);caught=false;
    try{(void)S::solve("abc",Q{ {0,3} },{1,3,false,1});}catch(const std::length_error&){caught=true;}
    assert(caught);
    std::cout<<"1022 exhaustive, 1700 signed and 15 HLD/fixed-length batch oracles, official sample and 18k periodic controls passed\n";
}
