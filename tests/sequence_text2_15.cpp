#include "../daily/string/EditableWordSchedules.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static int occurrences(const S&w,const S&p){int count=0;for(std::size_t i=0;i+p.size()<=w.size();++i)count+=w.compare(i,p.size(),p)==0;return count;}
static int degree(const S&s){if(s.empty())return 0;if(!std::equal(s.begin(),s.end(),s.rbegin()))return 0;return 1+degree(s.substr(0,s.size()/2));}
static S rot(S w,std::size_t k){std::rotate(w.begin(),w.begin()+k,w.end());return w;}
static void factors(){
    W patterns;words("ab",2,[&](auto w){if(!w.empty())patterns.push_back(w);});words("ab*",5,[&](auto s){for(auto& a:patterns)for(auto& b:patterns){int best=-99;
        for(int m=0;m<(1<<std::count(s.begin(),s.end(),'*'));++m){S w=s;int k=0;for(char& c:w)if(c=='*')c=char('a'+((m>>k++)&1));best=std::max(best,occurrences(w,a)-occurrences(w,b));}
        assert(best==max_wildcard_occurrence_difference(s,a,b,"ab"));++tests;}});
    words("abc",6,[&](auto s){for(auto& p:patterns){auto w=s;std::sort(w.begin(),w.end());int best=0;do{best=std::max(best,occurrences(w,p));}while(std::next_permutation(w.begin(),w.end()));
        auto plan=arrange_for_most_substring_occurrences(s,p);assert(plan.count==std::size_t(best)&&occurrences(plan.arrangement,p)==best);
        auto copy=plan.arrangement;std::sort(copy.begin(),copy.end());assert(w==copy);++tests;}
        U count=0;std::vector<U> hist(s.size());for(std::size_t j=0;j<s.size();++j)for(std::size_t r=j+1;r<=s.size();++r){
            auto w=s;w.erase(j,r-j);count+=w.empty()||w.find_first_not_of(w[0])==S::npos;
            auto d=degree(s.substr(j,r-j));for(int i=0;i<d;++i)++hist[std::size_t(i)];}
        assert(count_single_erasure_to_constant(s)==count);assert(palindromic_characteristic_histogram(s)==hist);tests+=2;});
    std::mt19937 rng(687);for(int z=0;z<1100;++z){
        S s;for(unsigned i=0,n=rng()%35;i<n;++i)s+=char('a'+rng()%5);S w=s;std::vector<LiveLetterErase> ops;
        for(unsigned j=0;j<10;++j){auto l=rng()%(w.size()+1),r=rng()%(w.size()+1);if(l>r)std::swap(l,r);char c=char('a'+rng()%6);
            ops.push_back({l,r,c});auto t=w.substr(l,r-l);std::erase(t,c);w.replace(l,r-l,t);}
        assert(w==erase_letters_in_live_ranges(s,ops));++tests;}
}
static void lex(){
    std::mt19937 rng(558);for(int z=0;z<5000;++z){
        unsigned n=1+rng()%5;S seed(1+rng()%7,'a');for(char& c:seed)c=char('a'+rng()%3);W w(n);
        for(auto& s:w){s=rot(seed,rng()%seed.size());if(rng()%8==0)s[rng()%s.size()]='q';}
        std::optional<std::size_t> best;for(std::size_t k=0;k<seed.size();++k){S g=rot(w[0],k);std::size_t cost=0;bool ok=true;
            for(auto& s:w){std::size_t h=0;while(h<s.size()&&rot(s,h)!=g)++h;if(h==s.size())ok=false;cost+=h;}if(ok&&(!best||cost<*best))best=cost;}
        auto plan=align_by_unit_left_rotations(w);assert(bool(plan)==bool(best));if(plan){assert(plan->cost==*best);for(unsigned i=0;i<n;++i)assert(rot(w[i],plan->left_steps[i])==plan->target);}++tests;
        W src;std::vector<std::uint32_t> costs;for(unsigned i=0;i<n;++i){S s(rng()%4,'a');for(char& c:s)c=char('a'+rng()%3);src.push_back(s);costs.push_back(rng()%8);}
        std::optional<std::size_t> min;for(unsigned m=0;m<(1u<<n);++m){auto a=src;std::size_t cost=0;for(unsigned j=0;j<n;++j)if(m>>j&1){std::reverse(a[j].begin(),a[j].end());cost+=costs[j];}
            if(std::is_sorted(a.begin(),a.end())&&(!min||cost<*min))min=cost;}
        auto p=sort_by_optional_word_reversals(src,costs);assert(bool(p)==bool(min));if(p){auto a=src;std::size_t cost=0;for(auto i:p->reversed){std::reverse(a[i].begin(),a[i].end());cost+=costs[i];}
            assert(std::is_sorted(a.begin(),a.end())&&p->cost==*min&&cost==*min);}++tests;
        auto trims=greatest_suffix_truncations_for_order(src);assert(std::is_sorted(trims.begin(),trims.end()));
        std::vector<std::size_t> lens(n);bool finish=false;while(!finish){W x;for(unsigned i=0;i<n;++i)x.push_back(src[i].substr(0,lens[i]));
            if(std::is_sorted(x.begin(),x.end()))for(unsigned i=0;i<n;++i)assert(trims[i].starts_with(x[i]));
            for(unsigned i=0;i<n;++i){if(++lens[i]<=src[i].size())break;lens[i]=0;if(i+1==n)finish=true;}}
        ++tests;}
}
static void profiles(){
    words("abc",6,[](auto s){for(unsigned code=0;code<27;++code){
        unsigned t=code;std::array<std::size_t,256> lim{};for(char c='a';c<='c';++c){lim[std::size_t(c)]=t%3;t/=3;}
        std::uint32_t count=0;std::size_t width=0;std::optional<std::size_t> best;
        for(unsigned m=0;m<(1u<<(s.empty()?0:s.size()-1));++m){std::size_t l=0,w=0,p=0;bool ok=true;for(std::size_t j=0;j<s.size();++j)if((m>>j&1)||j+1==s.size()){
            auto len=j+1-l;for(std::size_t k=l;k<=j;++k)if(lim[std::size_t(s[k])]<len)ok=false;l=j+1;w=std::max(w,len);++p;}
            if(ok){++count;width=std::max(width,w);if(!best||p<*best)best=p;}}
        auto result=segment_by_per_letter_length_cap(s,lim,11);assert(result.min_parts==best&&result.longest==width&&result.count_mod==count%11);++tests;}});
    std::mt19937 rng(667);for(int z=0;z<2500;++z){S w;for(int t=0;t<1+int(rng()%9);++t){auto j=rng()%(w.size()+1);w.insert(j,"()");}
        auto s=w;std::size_t p=rng()%s.size(),start=p;S cmd;for(unsigned i=0;i<20&&!w.empty();++i){
            auto d=rng()%3;if(d==0&&p){cmd+='L';--p;}else if(d==1&&p+1<w.size()){cmd+='R';++p;}else{
                cmd+='D';std::size_t q=p;int bal=0;if(w[p]=='('){do{bal+=w[q++]=='('?1:-1;}while(bal);--q;}
                else{++q;do{bal+=w[--q]==')'?1:-1;}while(bal);}auto l=std::min(p,q),r=std::max(p,q);w.erase(l,r+1-l);if(!w.empty())p=std::min(l,w.size()-1);}}
        auto result=edit_parentheses_by_matched_scope(s,start,cmd);assert(result.text==w&&result.cursor==(w.empty()?std::nullopt:std::optional{p}));++tests;}
}
int main(){factors();lex();profiles();std::cout<<tests<<" independent comparisons\n";}
