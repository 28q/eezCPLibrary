#include "../daily/string/RankedWordFamiliesAndRhymePlans.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using U=std::uint64_t;static U checks;
template<class F>static void words(S abc,int n,F f,S s={}){f(s);if(n)for(char c:abc)words(abc,n-1,f,s+c);}
static bool runword(S s){for(std::size_t l=0,r;l<s.size();l=r){r=l+1;while(r<s.size()&&s[r]==s[l])++r;if(int(r-l)!=s[l]-'0')return false;}return !s.empty();}
static void subseq(){
    words("123",7,[](S s){std::set<S> subsequences,factors;for(unsigned m=1;m<(1u<<s.size());++m){S p;for(unsigned j=0;j<s.size();++j)if(m>>j&1)p+=s[j];if(runword(p))subsequences.insert(p);}
        for(std::size_t l=0;l<s.size();++l)for(auto r=l+1;r<=s.size();++r){auto p=s.substr(l,r-l);if(runword(p))factors.insert(p);}
        std::vector<int> a;for(char c:s)a.push_back(c-'0');assert(SelfDescribingRunWords::distinct_subsequences(a)==int(subsequences.size()));assert(SelfDescribingRunWords::distinct_factors(a)==factors.size());checks+=2;});
    auto bin=[](int x){S s;while(x){s+=char('0'+x%2);x/=2;}std::reverse(s.begin(),s.end());return s;};
    for(int n=0;n<=10;++n){std::vector<S> w;for(int i=1;i<(1<<n);++i)w.push_back(bin(i));std::sort(w.begin(),w.end());for(int i=1;i<=1<<n;++i){auto v=kth_bounded_width_binary_word(n,bin(i));if(i<1<<n)assert(v==w[i-1]);else assert(!v);++checks;}}
    auto last=kth_bounded_width_binary_word(100000,S(100000,'1'));assert(last&&*last==S(100000,'1'));
    words("abc",6,[](S s){std::vector<int> best(4);for(unsigned mask=0;mask<(1u<<s.size());++mask){S v;for(unsigned j=0;j<s.size();++j)if(mask>>j&1)v+=s[j];int mismatches=0;for(std::size_t i=0;i<v.size()/2;++i)mismatches+=v[i]!=v[v.size()-1-i];for(int i=mismatches;i<=3;++i)best[i]=std::max(best[i],int(v.size()));}
        for(int i=0;i<=3;++i){assert(longest_palindromic_subsequence_after_replacements(s,i)==best[i]);++checks;}});
}
static void edits(){
    std::mt19937 g(35117);for(int t=0;t<300;++t){int n=g()%4,k=1+g()%4;std::vector<std::pair<int,int>> ws;for(int i=0;i<n;++i)ws.emplace_back(1+int(g()%3),int(g()%3));S scheme;unsigned m=g()%4;while(m--)scheme+=char('A'+g()%3);
        std::vector<int> lines;auto make=[&](auto&& self,int left)->void{for(auto [v,c]:ws)if(v<=left){if(v==left)lines.push_back(c);else self(self,left-v);}};make(make,k);
        std::vector<int> tags(3,-1);int poems=0;auto go=[&](auto&& self,unsigned i)->void{if(i==scheme.size()){++poems;return;}int tag=scheme[i]-'A',init=tags[tag];for(auto c:lines)if(init<0||init==c){tags[tag]=c;self(self,i+1);}tags[tag]=init;};go(go,0);assert(count_rhyme_class_poems(ws,k,scheme)==poems);++checks;}
    words("COW",4,[](S s){ThreeLetterFissionIndex ix(s);for(unsigned l=0;l<=s.size();++l)for(unsigned r=l;r<=s.size();++r){std::vector<S> q{s.substr(l,r-l)};std::set<S> seen(q.begin(),q.end());std::set<char> singles;
            for(unsigned j=0;j<q.size();++j){auto v=q[j];if(v.size()==1)singles.insert(v[0]);auto put=[&](S w){if(seen.insert(w).second)q.push_back(w);};
                for(unsigned i=0;i<v.size();++i){if(i+1<v.size()&&v[i]==v[i+1])put(v.substr(0,i)+v.substr(i+2));if(v.size()<r-l+1){S w="COW";w.erase(w.find(v[i]),1);put(v.substr(0,i)+w+v.substr(i+1));std::reverse(w.begin(),w.end());put(v.substr(0,i)+w+v.substr(i+1));}}}
            auto v=ix.single(l,r);assert(singles.size()==(v?1u:0u)&&(!v||singles.contains(*v)));++checks;}});
    words("ab",6,[](S s){std::vector<S>q{s};std::map<S,int>d{{s,0}};for(unsigned j=0;j<q.size();++j){auto w=q[j];if(w.empty())continue;auto push=[&](S v){if(d.emplace(v,d[w]+1).second)q.push_back(v);};push(w.substr(1));push(w.substr(0,w.size()-1));auto v=w;v[0]=w.front()=='a'?'b':'a';push(v);v=w;v.back()=w.back()=='a'?'b':'a';push(v);}
        words("ab",4,[&](S t){auto p=cheapest_end_trims_and_replacements(s,t);assert(bool(p)==d.contains(t));if(p){auto v=s.substr(p->begin,p->end-p->begin);if(p->change_left)v.front()=t.front();if(p->change_right)v.back()=t.back();assert(v==t&&p->cost==std::size_t(d[t]));}++checks;});});
}
static void words_and_lists(){
    std::mt19937 g(835);for(int it=0;it<600;++it){int n=1+int(g()%4),m=int(g()%7);auto rows=[&](){std::vector<S> ws(n);for(auto& s:ws)for(int i=0;i<m;++i)s+=char('a'+g()%3);return ws;};auto a=rows(),b=rows();std::optional<std::pair<int,int>>best;
        for(int l=0;l<m;++l)for(int r=l+1;r<=m;++r){bool ok=true;for(auto& x:a)for(auto& y:b)if(x.substr(l,r-l)==y.substr(l,r-l))ok=false;if(ok&&(!best||r-l<best->second-best->first))best={l,r};}
        assert(shortest_separating_aligned_block(a,b)==best);++checks;}
    for(int it=0;it<1000;++it){std::vector<S>ws(1+g()%8);for(auto& s:ws){unsigned n=g()%6;while(n--)s+=char('a'+g()%4);}S alphabet="abcd";std::set<unsigned> first;
        do{auto rec=[&](S s){for(auto& c:s)c=char('a'+alphabet.find(c));return s;};S best=rec(ws[0]);for(auto& w:ws)best=std::min(best,rec(w));for(unsigned j=0;j<ws.size();++j)if(rec(ws[j])==best)first.insert(j);}while(std::next_permutation(alphabet.begin(),alphabet.end()));
        auto p=possible_first_words_by_alphabet(ws);assert(std::vector<std::size_t>(first.begin(),first.end())==p);++checks;}
    words("abc",7,[](S s){S abc="abc";auto passes=[&](S alpha){int n=!s.empty();for(unsigned i=1;i<s.size();++i)n+=alpha.find(s[i])<=alpha.find(s[i-1]);return n;};int best=int(s.size());do{best=std::min(best,passes(abc));}while(std::next_permutation(abc.begin(),abc.end()));auto p=minimum_passes_over_a_chosen_alphabet(s);assert(best==p.passes&&passes(p.alphabet)==best);++checks;});
    for(int it=0;it<800;++it){std::vector<S> ws(1+g()%5);for(auto& w:ws){unsigned n=1+g()%3;while(n--)w+=char('a'+g()%3);}
        std::vector<S> chosen;std::set<S> used;std::vector<std::pair<std::size_t,std::size_t>> bounds(ws.size(),{ws.size()+1,0});bool possible=false;
        auto rec=[&](auto&& self,unsigned i)->void{if(i==ws.size()){possible=true;for(unsigned j=0;j<ws.size();++j){auto rank=std::size_t(1+std::count_if(chosen.begin(),chosen.end(),[&](const S& u){return u<chosen[j];}));bounds[j].first=std::min(bounds[j].first,rank);bounds[j].second=std::max(bounds[j].second,rank);}return;}
            S key=ws[i];std::sort(key.begin(),key.end());do{if(used.insert(key).second){chosen.push_back(key);self(self,i+1);chosen.pop_back();used.erase(key);}}while(std::next_permutation(key.begin(),key.end()));};rec(rec,0);
        auto v=possible_unique_anagram_list_ranks(ws);assert(bool(v)==possible&&(!v||*v==bounds));++checks;}
}
int main(){subseq();edits();words_and_lists();std::cout<<checks<<" independent checks\n";}
