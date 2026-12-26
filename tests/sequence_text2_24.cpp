#include "../daily/string/OneWayCopyAndRunGrammar.hpp"
#include <cassert>
#include <functional>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;static std::size_t checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void moves(){
    words("ab",6,[](S a){auto n=a.size();W frontier{a};std::map<S,std::size_t> d{{a,0}};for(std::size_t h=0;h<frontier.size();++h){auto s=frontier[h];auto dist=d[s];
        for(unsigned mask=0;mask<(1u<<n);++mask){auto t=s;for(std::size_t i=1;i<n;++i)if(mask>>i&1)t[i]=s[i-1];if(d.emplace(t,dist+1).second)frontier.push_back(t);}}
        words("ab",int(n),[&](S b){if(b.size()!=n)return;auto p=shortest_parallel_left_copy(a,b);assert(bool(p)==bool(d.count(b)));if(p){S old=a;auto rounds=emit_parallel_left_copy_rounds(a,b,n,[&](const S& row){for(std::size_t j=0;j<n;++j)assert(row[j]==old[j]||(j&&row[j]==old[j-1]));old=row;});
                assert(old==b&&rounds==d[b]&&p->rounds==d[b]);if(p->rounds)assert(!emit_parallel_left_copy_rounds(a,b,p->rounds-1,[](const S&){assert(false);}));}++checks;});});
    words("abc",8,[](S s){std::optional<std::size_t> opt;if(s.empty())opt=0;
        for(unsigned mask=0;mask<(1u<<s.size());++mask){std::size_t c=0,l=0;bool ok=true;for(std::size_t i=0;i<s.size();++i)if(i+1==s.size()||(mask>>i&1)){if(pal(s.substr(l,i+1-l))){ok=false;break;}++c;l=i+1;}if(ok)opt=std::min(opt.value_or(c),c);}
        auto v=minimum_nonpalindromic_partition(s);assert(bool(v)==bool(opt));if(v){std::size_t end=0;for(auto [l,r]:*v){assert(l==end&&r>l&&!pal(s.substr(l,r-l)));end=r;}assert(end==s.size()&&v->size()==opt);}++checks;});
    words("01",7,[](S a){W q{a};std::map<S,std::size_t> d{{a,0}};for(std::size_t h=0;h<q.size();++h){auto s=q[h];for(std::size_t i=0;i+3<=s.size();++i){
                auto w=s.substr(i,3);if(w!="011"&&w!="110")continue;auto t=s;t.replace(i,3,w=="011"?"110":"011");if(d.emplace(t,d[s]+1).second)q.push_back(t);}}
        words("01",int(a.size()),[&](S b){if(b.size()!=a.size())return;auto v=minimum_double_one_slides(a,b);assert(bool(v)==bool(d.count(b)));if(v)assert(*v==d[b]);++checks;});
        DoubleOneSlideIndex idx(a);for(std::size_t n=0;n<=a.size();++n)for(std::size_t i=0;i+n<=a.size();++i)for(std::size_t j=0;j+n<=a.size();++j){
            assert(idx.equivalent(i,j,n)==bool(minimum_double_one_slides(a.substr(i,n),a.substr(j,n))));++checks;}});
}
static void other(){
    std::mt19937 rng(818);W choices{"a","ant","bee","b","cup"};for(int z=0;z<1300;++z){W w;for(unsigned n=rng()%9;n--;)w.push_back(choices[rng()%choices.size()]);
        std::size_t original=w.empty()?0:w.size()-1;for(auto& s:w)original+=s.size();auto best=original;
        for(std::size_t i=0;i<w.size();++i)for(std::size_t m=1;i+m<=w.size();++m){auto rec=[&](auto&& self,std::size_t p,std::size_t count,std::size_t length)->void{
            if(p==w.size()){if(count>=2)best=std::min(best,length);return;}self(self,p+1,count,length+w[p].size()+(p!=0));
            if(p+m<=w.size()&&std::equal(w.begin()+i,w.begin()+i+m,w.begin()+p))self(self,p+m,count+1,length+m+(p!=0));};rec(rec,0,0,0);}
        auto q=minimum_length_with_one_acronym(w);assert(q.length==best);if(!q.starts.empty()){assert(q.starts.size()>=2);std::size_t end=0,save=0;
            for(auto i:q.starts){assert(i>=end&&std::equal(w.begin()+q.starts[0],w.begin()+q.starts[0]+q.word_count,w.begin()+i));end=i+q.word_count;
                std::size_t bytes=q.word_count-1;for(auto j=i;j<end;++j)bytes+=w[j].size();save+=bytes-q.word_count;}assert(original-save==best);}++checks;}
    words("0123",5,[](S s){if(s.empty())return;for(unsigned b:{2u,3u,10u,12u,22u,31u,100u}){std::optional<std::uint64_t> opt;
        std::function<void(std::size_t,std::uint64_t)> rec=[&](std::size_t i,std::uint64_t value){if(i==s.size()){opt=std::min(opt.value_or(value),value);return;}for(std::size_t j=i+1;j<=s.size();++j){auto w=s.substr(i,j-i);auto digit=std::stoul(w);if(std::to_string(digit)!=w||digit>=b)continue;rec(j,value*b+digit);}};
        if(s.size()==1||s.front()!='0')rec(0,0);
        auto q=minimum_value_of_joined_radix_digits(s,b);assert(bool(q)==bool(opt));if(q){assert(q->minimum==opt);S w;std::uint64_t add=0;for(auto x:q->digits){w+=std::to_string(x);add=add*b+x;}assert(w==s&&add==opt);}++checks;}});
    words("abc",7,[](S s){std::optional<std::size_t> cut;for(std::size_t i=0;i<=s.size();++i){auto w=s.substr(0,i),v=w;v.erase(std::remove(v.begin(),v.end(),'a'),v.end());if(w+v==s)cut=i;}
        assert(split_at_self_filtered_echo(s)==cut);++checks;auto t=s;S trace;while(!t.empty()){auto p=(t.size()-1)/2;trace+=t[p];t.erase(p,1);}assert(undo_successive_left_median_erasure(trace)==s);++checks;
        std::size_t best=0;std::vector<std::size_t> shifts;if(s.empty())shifts.push_back(0);for(std::size_t i=0;i<s.size();++i){auto w=s.substr(i)+s.substr(0,i);auto e=std::unique(w.begin(),w.end());auto h=std::size_t(e-w.begin());if(h>best){shifts.clear();best=h;}if(h==best)shifts.push_back(i);}
        auto p=rotations_with_most_equal_runs(s);assert(p.blocks==best&&p.starts==shifts);++checks;});
    words("()",10,[](S s){auto p=erase_nested_subsequence_until_none(s);S w,rest;std::size_t k=0;for(std::size_t i=0;i<s.size();++i){if(k<p.size()&&p[k]==i){w+=s[i];++k;}else rest+=s[i];}
        assert(k==p.size()&&w==S(w.size()/2,'(')+S(w.size()/2,')'));auto l=rest.find('(');assert(l==rest.npos||rest.find(')',l)==rest.npos);++checks;});
    words("01",9,[](S s){std::set<S> words0;for(std::size_t j=0;j<std::max<std::size_t>(s.size(),1);++j){auto t=s;if(j>0&&j+1<t.size())t[j]=t[j]=='0'?'1':'0';t.erase(std::unique(t.begin(),t.end()),t.end());words0.insert(t);}
        std::set<std::size_t> lengths;for(auto& w:words0)lengths.insert(w.size());auto sig=binary_run_signatures_after_optional_internal_flip(s);assert(sig==std::vector<std::size_t>(lengths.begin(),lengths.end())&&sig.size()==words0.size());++checks;});
}
int main(){moves();other();std::cout<<checks<<" independent comparisons\n";}
