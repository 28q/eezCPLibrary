#include "../daily/string/PlacedPatternsAndDyckChoices.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool balanced(const S&s){int h=0;for(char c:s){h+=c=='('?1:-1;if(h<0)return false;}return !h;}
static void placements(){
    std::mt19937 rng(9125);W bank{"a","b","ab","aab","baba","bab","ba","abb","aaa",""};
    for(int z=0;z<1500;++z){unsigned n=rng()%8;std::vector<RequiredWordPlacement> req;for(unsigned q=0,m=rng()%8;q<m;++q){
        unsigned id=rng()%bank.size();auto len=bank[id].size();if(len<=n)req.push_back({rng()%(n-len+1),id});}
        std::optional<S> best;words("ab",int(n),[&](auto s){if(s.size()!=n)return;for(auto [p,id]:req)if(s.substr(p,bank[id].size())!=bank[id])return;if(!best||s<*best)best=s;});
        assert(least_word_with_placed_patterns(n,bank,req)==best);++tests;}
    for(unsigned n=0;n<=8;++n)words("()",4,[&](auto p){std::vector<std::uint32_t> count(n<p.size()?0:n-p.size()+1);
        words("()",int(n),[&](auto s){if(s.size()!=n||!balanced(s))return;for(std::size_t j=0;j+p.size()<=s.size();++j)if(s.compare(j,p.size(),p)==0)count[j]=(count[j]+1)%7;});
        assert(balanced_word_placements_by_start(n,p,7)==count);++tests;});
    words("()?",7,[](auto s){W all;int m=int(std::count(s.begin(),s.end(),'?'));for(int mask=0;mask<(1<<m);++mask){auto w=s;int j=0;for(char& c:w)if(c=='?')c=(mask>>j++&1)?'(':')';if(balanced(w))all.push_back(w);}
        auto p=distinguish_balanced_wildcard_completions(s);assert(bool(p.first)==!all.empty()&&bool(p.second)==(all.size()>=2));
        if(p.first)assert(std::find(all.begin(),all.end(),*p.first)!=all.end());
        if(p.second)assert(*p.second!=*p.first&&std::find(all.begin(),all.end(),*p.second)!=all.end());
        ++tests;});
    words("ab",9,[](auto s){for(std::size_t skip=0;skip<=std::min<std::size_t>(5,s.size());++skip){std::set<S> good;
        for(std::size_t l=skip;l<s.size();++l){auto suffix=s.substr(l);for(unsigned mask=0;mask<(1u<<(suffix.size()-1));++mask){
            W parts;std::size_t start=0;bool ok=true;for(std::size_t j=0;j<suffix.size();++j)if((mask>>j&1)||j+1==suffix.size()){
                auto w=suffix.substr(start,j+1-start);if(w.size()<2||w.size()>3||(!parts.empty()&&parts.back()==w))ok=false;parts.push_back(w);start=j+1;}
            if(ok)good.insert(parts.begin(),parts.end());}}
        auto actual=possible_unequal_suffix_chunks(s,skip);assert(W(good.begin(),good.end())==actual);++tests;}});
}
static void selection(){
    words("ab",6,[](auto s){for(int k=0;k<=5;++k){std::size_t best=0;words("ab",k,[&](auto ext){if(ext.size()!=std::size_t(k))return;auto x=s+ext;
        for(std::size_t i=0;i<x.size();++i)for(std::size_t h=1;i+2*h<=x.size();++h)if(x.compare(i,h,x,i+h,h)==0)best=std::max(best,h);});
        auto p=max_tandem_after_appending(s,k);assert(p.half==best&&p.start+2*p.half<=s.size()+std::size_t(k));for(std::size_t j=0;j<p.half;++j)if(p.start+j+p.half<s.size())assert(s[p.start+j]==s[p.start+j+p.half]);++tests;}});
    for(int n=0;n<=3;++n){W w;words("01",n,[&](auto s){if(int(s.size())==n)w.push_back(s);});
        for(std::size_t l=0;l<w.size();++l)for(std::size_t r=l;r<w.size();++r)for(std::size_t k=0;k<=r-l+2;++k){
            std::size_t best=0;for(unsigned m=0;m<(1u<<(r-l+1));++m){std::size_t chosen=0;std::set<S> keys;
                for(std::size_t j=l;j<=r;++j)if(m>>(j-l)&1){++chosen;for(int i=1;i<=n;++i)keys.insert(w[j].substr(0,std::size_t(i)));}
                if(chosen<=k)best=std::max(best,keys.size());}
            assert(maximum_prefix_diversity_in_binary_interval(w[l],w[r],k)==best);++tests;}}
    words("ab",7,[](auto s){words("ab",3,[&](auto p){if(p.empty())return;std::vector<std::size_t> occ;
        for(std::size_t i=0;i+p.size()<=s.size();++i)if(s.compare(i,p.size(),p)==0)occ.push_back(i);
        std::size_t best=s.size()+1,ways=0;for(unsigned m=0;m<(1u<<occ.size());++m){bool ok=true;std::size_t count=0;
            for(std::size_t i=0;i<occ.size();++i){bool pick=(m>>i)&1;count+=pick;int intersections=0;
                for(std::size_t j=0;j<occ.size();++j)if(m>>j&1)intersections+=std::max(occ[i],occ[j])-std::min(occ[i],occ[j])<p.size();
                if(!intersections||(pick&&intersections!=1))ok=false;}if(ok&&count<=best){if(count<best)ways=0;best=count;++ways;}}
        auto ans=erase_all_occurrences_by_disjoint_marks(s,p,17);assert(ans.minimum==best&&ans.ways==ways%17);++tests;});});
}
static void local(){
    words("0189",6,[](auto s){if(s.size()<2)return;S best;for(std::size_t i=0;i+1<s.size();++i){auto w=s.substr(0,i)+std::to_string(s[i]-'0'+s[i+1]-'0')+s.substr(i+2);
        if(w.size()>best.size()||(w.size()==best.size()&&w>best))best=w;}assert(maximum_after_one_decimal_neighbor_sum(s)==best);++tests;});
    words("abc",8,[](auto s){if(s.empty())return;S best;for(std::size_t k=1;k<=s.size();++k){auto w=s.substr(0,k);w+=S(w.rbegin(),w.rend());if(best.empty()||w<best)best=w;}
        assert(least_prefix_and_its_mirror(s)==best);++tests;S t=s;std::size_t rounds=0;
        while(true){S nx;for(std::size_t j=0;j<t.size();++j)if(j+1==t.size()||t[j+1]!='a')nx+=t[j];if(nx==t)break;t=nx;++rounds;}
        auto p=parallel_erase_before_special(s,'a');assert(p.rounds==rounds&&p.remaining==t);++tests;});
}
int main(){placements();selection();local();std::cout<<tests<<" independent comparisons\n";}
