#include "../daily/string/WordSplicesAndWindowCovers.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(S a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void word_edits(){
    W b;words("ab",2,[&](S s){b.push_back(s);});for(auto& x:b)for(auto& y:b)for(auto& z:b){S w;for(auto& h:W{x,y,z}){S t=h;for(char c:w){t+=c;t+=h;}w=std::move(t);}
        std::array<U,26> stat{};for(std::size_t i=0;i<w.size();++i){std::size_t j=i;while(j<w.size()&&w[j]==w[i])++j;auto& v=stat[w[i]-'a'];v=std::max(v,U(j-i));}assert(run_profile_after_gap_insertions({x,y,z})==stat);++tests;}
    W large(100,"a");large.push_back("bc");assert(run_profile_after_gap_insertions(large)[0]==1);large.pop_back();bool overflow=false;try{(void)run_profile_after_gap_insertions(large);}catch(const std::overflow_error&){overflow=true;}assert(overflow);
    words("ab",6,[&](S s){std::set<std::pair<S,std::size_t>> all;auto mark=[&](auto&& self,std::size_t i,S a,S c)->void{if(i==s.size()){all.emplace(a+c,a.size());return;}self(self,i+1,a,c);self(self,i+1,a+s[i],c);self(self,i+1,a,c+s[i]);};mark(mark,0,"","");
        words("ab",5,[&](S t){auto i=all.lower_bound({t,0});auto ans=split_for_two_extracted_subsequences(s,t);bool ok=i!=all.end()&&i->first==t;assert(ok==bool(ans));if(ans)assert(all.count({t,*ans}));++tests;});});
    words("abc",6,[&](S s){IrreducibleAnagramIndex idx(s);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){auto w=s.substr(l,r-l),a=w;
        auto irreducible=[&](S y){S u=w,v=y;std::sort(u.begin(),u.end());std::sort(v.begin(),v.end());if(u!=v)return false;
            for(std::size_t j=1;j<w.size();++j){auto u0=w.substr(0,j),v0=y.substr(0,j);std::sort(u0.begin(),u0.end());std::sort(v0.begin(),v0.end());if(u0==v0)return false;}return true;};
        std::sort(a.begin(),a.end());bool ok=false;do{if(irreducible(a)){ok=true;break;}}while(std::next_permutation(a.begin(),a.end()));
        auto moves=idx.swaps(l,r);assert(ok==bool(moves));if(moves){S out=w;for(auto [i,j]:*moves)std::swap(out.at(i-l),out.at(j-l));assert(irreducible(out));}++tests;}});
}
static void digits(){
    auto digits=[](int x){return std::to_string(100+x).substr(1);};for(int a=0;a<100;++a)for(int b=a;b<100;++b){auto l=digits(a),r=digits(b);int best=10;S winner;
        for(int x=a;x<=b;++x){auto t=digits(x);int cost=0;for(int j=0;j<2;++j)cost+=(t[j]==l[j])+(t[j]==r[j]);if(cost<best){best=cost;winner=t;}}
        auto ans=minimize_endpoint_digit_agreement(l,r);assert(ans.word==winner&&ans.cost==std::size_t(best));++tests;}
    auto results=[](S s){std::set<S> seen{s};W q{s};for(std::size_t i=0;i<q.size();++i)for(std::size_t j=1;j<q[i].size();++j){auto w=q[i];w[j-1]=char('0'+((w[j]-'0')+(w[j-1]-'0'))%10);w.erase(j,1);if(seen.insert(w).second)q.push_back(w);}return seen;};
    W small;words("019",4,[&](S s){small.push_back(s);});std::vector<std::set<S>> all;for(auto& s:small)all.push_back(results(s));
    for(std::size_t i=0;i<small.size();++i)for(std::size_t j=0;j<small.size();++j){std::optional<std::size_t> best;for(auto& t:all[i])if(all[j].count(t))best=std::max(best.value_or(0),t.size());
        assert(longest_equal_decimal_merge_result(small[i],small[j])==best);++tests;}
    std::mt19937 rng(9711);for(int z=0;z<100;++z){S a(128+rng()%40,'0'),b(129+rng()%40,'0');for(auto& w:{&a,&b})for(char& c:*w)c+=rng()%10;
        auto p=[](S s){std::vector<int> x;int v=0;for(char c:s){v=(v+c-'0')%10;x.push_back(v);}return x;};auto x=p(a),y=p(b);if(x.back()!=y.back())continue;
        std::vector<std::size_t> dp(y.size());for(std::size_t i=0;i+1<x.size();++i){auto prev=dp;for(std::size_t j=0;j+1<y.size();++j)dp[j+1]=x[i]==y[j]?prev[j]+1:std::max(dp[j],prev[j+1]);}
        assert(longest_equal_decimal_merge_result(a,b)==dp.back()+1);++tests;}
    words("012",5,[](S s){for(int l:{0,1,2,10,20})for(int r:{0,2,10,21,100,250})if(l<=r){int count=0;auto rec=[&](auto&& self,std::size_t i)->void{
            if(i==s.size()){++count;return;}int val=0;for(std::size_t j=i;j<s.size();++j){if(j>i&&s[i]=='0')break;val=10*val+(s[j]-'0');if(val>=l&&val<=r)self(self,j+1);}};rec(rec,0);
        assert(decimal_bounded_piece_partitions(s,std::to_string(l),std::to_string(r),3)==unsigned(count%3));++tests;}});
}
static void windows(){
    words("abc",6,[](S s){for(std::size_t k=1;k<=std::min<std::size_t>(3,s.size());++k){std::optional<S> opt;std::vector<S> w(k);auto assign=[&](auto&& self,std::size_t i)->void{
            if(i==s.size()){auto a=w;for(auto& t:a){if(t.empty())return;std::sort(t.begin(),t.end());}auto top=*std::max_element(a.begin(),a.end());if(!opt||*opt>top)opt=top;return;}
            for(auto& t:w){t+=s[i];self(self,i+1);t.pop_back();}};assign(assign,0);auto plan=minimize_largest_distributed_word(s,k);assert(plan&&plan->maximum==opt&&plan->words.size()==k);
            S concat;for(auto& t:plan->words){assert(t.size()&&t<=*opt);concat+=t;}std::sort(concat.begin(),concat.end());auto a=s;std::sort(a.begin(),a.end());assert(a==concat);++tests;}
        for(std::size_t m=1;m<=s.size()+1;++m){std::optional<S> opt;for(unsigned q=0;q<(1u<<s.size());++q){S w;std::size_t run=0;bool ok=true;for(std::size_t i=0;i<s.size();++i){if(q>>i&1){run=0;w+=s[i];}else if(++run>=m)ok=false;}
                if(ok){std::sort(w.begin(),w.end());if(!opt||w<*opt)opt=w;}}auto plan=least_sorted_window_hitting_bag(s,m);assert(plan.sorted_word==opt);S w;for(auto i:plan.selected)w+=s.at(i);std::sort(w.begin(),w.end());assert(w==*opt);++tests;}});
    words("ab?",6,[](S s){for(std::size_t m=1;m<=s.size()+1;++m){std::size_t best=0,cost=0;
            auto rec=[&](auto&& self,std::size_t i,std::size_t num,std::size_t c)->void{if(i+m>s.size()){if(num>best||(num==best&&c<cost)){best=num;cost=c;}return;}
                self(self,i+1,num,c);auto cc=c;for(std::size_t j=0;j<m;++j){if(s[i+j]=='?')++cc;else if(s[i+j]!=char('a'+int(j%2)))return;}self(self,i+m,num+1,cc);};rec(rec,0,0,0);
            auto p=maximum_alternating_word_packing(s,m);assert(p.starts.size()==best&&p.writes==cost);std::size_t end=0,w=0;for(auto i:p.starts){assert(i>=end);for(std::size_t d=0;d<m;++d){assert(s[i+d]=='?'||s[i+d]==char('a'+int(d%2)));w+=s[i+d]=='?';}end=i+m;}assert(w==cost);++tests;}});
    words("LIT",8,[](S s){auto n=s.size();auto p=equalize_by_insert_missing_third(s);bool feasible=s.empty()||s.find_first_not_of(s[0])!=s.npos;assert(bool(p)==feasible);
        if(p){assert(p->writes.size()<=2*n);for(auto [i,c]:p->writes){assert(i&&i<s.size()&&s[i]!=s[i-1]&&s[i]!=c&&s[i-1]!=c);s.insert(i,1,c);}assert(std::count(s.begin(),s.end(),'L')==std::count(s.begin(),s.end(),'I')&&std::count(s.begin(),s.end(),'T')==std::count(s.begin(),s.end(),'I'));}++tests;});
}
int main(){word_edits();digits();windows();std::cout<<tests<<" independent comparisons\n";}
