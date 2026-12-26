#include "../daily/string/WordRepairsAndWeights.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c); }
static S take(const S&s,unsigned m){S w;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)w+=s[i];return w;}
static int dist(const S&a,const S&b){int d=0;for(std::size_t j=0;j<a.size();++j)d+=a[j]!=b[j];return d;}
static bool balanced(const S&s){int d=0;for(char c:s){d+=c=='('?1:-1;if(d<0)return false;}return d==0;}
static void shape(){
    W pairs;for(char a:S("abc"))for(char b:S("abc"))pairs.push_back(S(1,a)+b);
    for(unsigned n=0;n<=7;++n)for(auto& p:pairs)for(auto& q:pairs){auto w=balanced_abc_without_two_pairs(n,p,q);
        assert(w.size()==3*n&&w.find(p)==w.npos&&w.find(q)==w.npos);for(char c:S("abc"))assert(std::size_t(std::count(w.begin(),w.end(),c))==n);++tests;}
    words("abc",6,[](const S&s){
        for(std::size_t k=1;k<=s.size()+1;++k){auto got=repair_palindromic_period(s,k);std::optional<std::pair<int,S>> best;words("abc",int(std::min(k,s.size())),[&](const S&p){
            if(p.size()!=std::min(k,s.size()))return;
            S full;while(full.size()<s.size())full+=p;full.resize(s.size());if(S(full.rbegin(),full.rend())!=full)return;
            auto score=std::pair{dist(full,s),full};if(!best||score<*best)best=score;});
            assert(best&&best->first==int(got.changes)&&best->second==got.word);++tests;}
        auto got=bracket_by_symbol_class(s);bool possible=false;for(unsigned m=0;m<8;++m){S w;for(char c:s)w+=(m>>(c-'a')&1)?'(':')';possible|=balanced(w);}
        assert(bool(got)==possible);if(got){assert(got->size()==s.size()&&balanced(*got));std::map<char,char> image;for(std::size_t i=0;i<s.size();++i){
            image.try_emplace(s[i],(*got)[i]);assert(image[s[i]]==(*got)[i]);}}++tests;
        for(S cycle:{"abc","ac","a","cba"}){S inf;for(std::size_t i=0;i<=s.size()+1;++i)inf+=cycle;
            std::set<S> unique;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){auto t=s.substr(i,j-i);if(inf.find(t)!=inf.npos)unique.insert(t);}
            assert(unique.size()==distinct_cyclic_alphabet_factors(s,cycle));++tests;}
    });
}
static void moves(){
    words("079",5,[](const S&s){S best=s;for(unsigned mask=0;mask<(1u<<s.size());++mask){
        std::vector<unsigned> p(s.size());for(unsigned i=0;i<p.size();++i)p[i]=i;
        do{bool ok=true;int prev=-1;S w;for(auto j:p){bool moved=(mask>>j)&1;
            if(!moved){ok&=int(j)>prev;prev=int(j);}w+=moved?std::min('9',char(s[j]+1)):s[j];}
            if(ok)best=std::min(best,w);
        }while(std::next_permutation(p.begin(),p.end()));
    }assert(minimum_increment_reinserted_digits(s)==best);++tests;});
    words("01",9,[](const S&s){std::size_t best=s.size();for(std::size_t i=0;i<=s.size();++i)for(std::size_t j=i;j<=s.size();++j){
            std::size_t left=0,right=0;for(std::size_t v=0;v<s.size();++v)if(i<=v&&v<j)left+=s[v]=='0';else right+=s[v]=='1';best=std::min(best,std::max(left,right));}
        auto c=min_zero_inside_one_outside(s);assert(c.l<=c.r&&c.r<=s.size()&&best==c.cost);auto inner=s.substr(c.l,c.r-c.l),outer=s.substr(0,c.l)+s.substr(c.r);
        assert(c.cost==std::size_t(std::max(std::count(inner.begin(),inner.end(),'0'),std::count(outer.begin(),outer.end(),'1'))));++tests;
        if(s.size()<=6)words("01",int(s.size()),[&](const S&t){if(t.size()!=s.size())return;std::optional<S> want;words("01",int(s.size()),[&](const S&w){
            if(w.size()==s.size()&&dist(w,s)==dist(w,t)&&(!want||w<*want))want=w;});assert(want==least_equidistant_binary_word(s,t));++tests;});
    });
}
static void collect(){
    words("ab",8,[](const S&s){for(unsigned k=1;k<=4;++k){S best;
        std::set<S> subs;for(unsigned m=0;m<(1u<<s.size());++m)subs.insert(take(s,m));
        for(const auto& w:subs){S v;for(unsigned i=0;i<k;++i)v+=w;if(subs.contains(v)&&(w.size()>best.size()||(w.size()==best.size()&&w>best)))best=w;}
        assert(longest_repeatable_subsequence_word(s,k)==best);++tests;}
        for(S p:{"a","ab","aa","baa","bbb"}){std::vector<U> fees(s.size());for(std::size_t i=0;i<s.size();++i)fees[i]=(i*i+7*i+1)%31;
            std::pair<int,U> best{0,0};for(unsigned m=0;m<(1u<<s.size());++m){auto w=take(s,m);U cost=0;for(std::size_t i=0;i<fees.size();++i)if(!(m>>i&1))cost+=fees[i];
                std::size_t pos=0;int count=0;while((pos=w.find(p,pos))!=w.npos){++count;pos+=p.size();}best=std::min(best,std::pair{-count,cost});}
            auto got=best_costed_literal_harvest(s,p,fees);assert(int(got.copies)==-best.first&&got.deleted_cost==best.second);++tests;}
    });
    words("012",6,[](const S&s){std::vector<int> notes;for(char c:s)notes.push_back(c-'0');
        auto sign=[](int a,int b){return (a>b)-(a<b);};for(unsigned K=1;K<=3;++K){std::size_t best=s.size();auto score=[&](const auto& x){
            std::size_t wrong=0;for(std::size_t i=1;i<x.size();++i)wrong+=sign(x[i-1],x[i])!=sign(notes[i-1],notes[i]);return wrong;};
            words(S("012").substr(0,K),int(s.size()),[&](const S&v){if(v.size()==s.size())best=std::min(best,score(v));});
            auto got=fewest_key_direction_breaks(notes,K);assert(got.keys.size()==s.size()&&got.violations==best&&score(got.keys)==best);for(auto j:got.keys)assert(j<K);++tests;}
    });
}
int main(){shape();moves();collect();std::cout<<tests<<" independent checks\n";}
