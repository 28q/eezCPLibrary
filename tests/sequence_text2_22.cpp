#include "../daily/string/WildcardEmbeddingsAndShuffles.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;static std::size_t checks;
template<class F>static void words(S a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool sub(const S& a,const S& b){std::size_t k=0;for(char c:b)if(k<a.size()&&a[k]==c)++k;return k==a.size();}
static bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void transforms(){
    W query;words("ab",4,[&](auto s){query.push_back(s);});
    words("ab?",5,[&](auto s){W poss;words("ab",int(s.size()),[&](auto w){if(w.size()!=s.size())return;for(std::size_t i=0;i<s.size();++i)if(s[i]!='?'&&s[i]!=w[i])return;poss.push_back(w);});
        for(auto& t:query){std::optional<S> ans;for(auto& w:poss)if(sub(t,w)&&(!ans||w<*ans))ans=w;assert(least_wildcard_filling_embedding(s,t)==ans);++checks;}});
    words("abc",6,[&](auto s){std::vector<std::size_t> v;for(std::size_t k=s.size();k-- >1;){for(std::size_t shared=1;shared<k;++shared){auto a=s.substr(0,k);
            if(a.substr(0,shared)==a.substr(k-shared)&&a+a.substr(shared)==s){v.push_back(k);break;}}}
        assert(overlapping_twin_factor_lengths(s)==v);++checks;
        std::optional<std::pair<std::size_t,std::size_t>> best;
        for(std::size_t w=0;w<=s.size()&&!best;++w)for(std::size_t l=0;l+w<=s.size()&&!best;++l){auto t=s;std::sort(t.begin()+l,t.begin()+l+w);do{if(pal(t)){best=std::pair{l,l+w};break;}}while(std::next_permutation(t.begin()+l,t.begin()+l+w));}
        assert(shortest_interval_shuffle_to_palindrome(s)==best);++checks;
        for(auto& t:query){auto w=s;std::sort(w.begin(),w.end());std::optional<S> x;do{if(sub(t,w)){x=w;break;}}while(std::next_permutation(w.begin(),w.end()));
            assert(least_bag_order_embedding(t,s)==x);++checks;}});
    std::mt19937 rng(1387);for(int z=0;z<2000;++z){W w;for(unsigned n=rng()%8;n--;){S s;for(unsigned m=rng()%9;m--;)s+="abcx"[rng()%4];w.push_back(s);}
        long long best=0;for(unsigned mask=0;mask<(1u<<w.size());++mask){S all;for(std::size_t i=0;i<w.size();++i)if(mask>>i&1)all+=w[i];
            std::size_t j=0,relevant=0;for(char c:all){relevant+=c!='x';if(c=="abc"[j%3])++j;}best=std::max(best,6LL*static_cast<long long>(j/3)-static_cast<long long>(relevant));}
        assert(maximum_completed_cycle_block_score(w,"abc")==best);++checks;}
}
static void strings(){
    W b;words("ab",3,[&](auto s){b.push_back(s);});for(auto& x:b)for(auto& y:b){std::set<S> all;auto mix=[&](auto&& self,std::size_t i,std::size_t j,S s)->void{
        if(i==x.size()&&j==y.size())all.insert(s);
        if(i<x.size())self(self,i+1,j,s+x[i]);
        if(j<y.size())self(self,i,j+1,s+y[j]);};mix(mix,0,0,"");
        words("ab",int(x.size()+y.size()),[&](auto t){if(t.size()!=x.size()+y.size())return;auto best=t.size();for(auto& w:all){std::size_t d=0;for(std::size_t i=0;i<w.size();++i)d+=w[i]!=t[i];best=std::min(best,d);}
            auto v=repair_ordered_two_source_interleaving(x,y,t);assert(v&&v->changes==best&&all.count(v->word));S a,b0;for(std::size_t i=0;i<t.size();++i)(v->sources[i]=='A'?a:b0)+=v->word[i];assert(a==x&&b0==y);++checks;});}
    auto span=[](const S& s){int best=0;for(std::size_t l=0;l<s.size();++l){int d=0;for(std::size_t r=l;r<s.size();++r){d+=(s[r]=='0'?1:-1);best=std::max(best,d<0?-d:d);}}return best;};
    for(int z=0;z<=7;++z)for(int o=0;o<=7;++o){std::set<int> ok;S w(z,'0');w.append(o,'1');do{ok.insert(span(w));}while(std::next_permutation(w.begin(),w.end()));
        for(int k=0;k<=std::max(z,o)+1;++k){auto a=binary_inventory_at_exact_balance_span(z,o,k);assert(bool(a)==bool(ok.count(k)));if(a){assert(span(*a)==k&&std::count(a->begin(),a->end(),'0')==z&&std::count(a->begin(),a->end(),'1')==o);}++checks;}}
    auto dyck=[](const S& s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return h==0;};words("()",12,[&](S s){if(!dyck(s))return;std::uint64_t cnt=0;
        for(std::size_t i=0;i<s.size();++i)if(s[i]=='(')for(std::size_t j=0;j<s.size();++j)if(s[j]==')'){
            S w;for(std::size_t p=0;p<s.size();++p)if(p!=i&&p!=j)w+=s[p];cnt+=!dyck(w);}
        assert(count_open_close_erasures_breaking_dyck(s)==cnt);++checks;});
    words("ab",7,[&](auto s){ShortestAbsentAppendIndex idx(s,2);for(auto& q:b){S ext=idx.extension(q);assert(!sub(q+ext,s));std::size_t opt=s.size()+1;
        words("ab",int(ext.size()),[&](auto t){if(!sub(q+t,s))opt=std::min(opt,t.size());});assert(idx.minimum(q)==opt&&ext.size()==opt);++checks;}});
    for(int n=1;n<=9;++n){std::vector<int> d(1<<n,10000);d.back()=0;for(int mask=(1<<n)-2;mask>=1;--mask)for(int k=1;k<=n;++k){auto to=mask|((mask<<k)&((1<<n)-1))|(mask>>(n-k));d[mask]=std::min(d[mask],k+d[to]);}
        for(int mask=0;mask<(1<<n);++mask){S s;for(int i=0;i<n;++i)s+=char('0'+((mask>>i)&1));auto v=minimum_cyclic_shift_union_price(s);assert(bool(v)==bool(mask));if(v)assert(*v==std::size_t(d[mask]));++checks;}}
}
int main(){transforms();strings();std::cout<<checks<<" independent comparisons\n";}
