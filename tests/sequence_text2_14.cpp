#include "../daily/string/WordSelectionsAndEmbeddings.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;
static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void edits(){
    words("01?",7,[](auto s){U want=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){
        bool alive[2]={true,true};for(std::size_t k=i;k<j;++k)for(int v=0;v<2;++v)if(s[k]!='?'&&s[k]!=char('0'+(v^int((k-i)%2))))alive[v]=false;
        want+=alive[0]||alive[1];}assert(want==alternating_completable_substring_count(s));++tests;});
    W patterns;words("ab",3,[&](auto s){patterns.push_back(s);});words("ab?",5,[&](auto s){for(auto& t:patterns){U ans=0;
        int z=int(std::count(s.begin(),s.end(),'?'));for(int mask=0;mask<(1<<z);++mask){S w=s;int pos=0;for(char& c:w)if(c=='?')c=char('a'+((mask>>pos++)&1));
            for(unsigned m=0;m<(1u<<w.size());++m){S sub;for(std::size_t i=0;i<w.size();++i)if(m>>i&1)sub+=w[i];ans+=sub==t;}}
        assert(sum_embeddings_over_wildcard_fillings(s,t,"ab",'?',73)==ans%73);++tests;}});
    words("abc",5,[](auto s){std::vector<U> a(s.size()+1),b(a);words("abc",int(s.size()),[&](auto w){if(w.size()!=s.size())return;
        std::size_t cost=0;U ab=0,aa=0;for(std::size_t i=0;i<w.size();++i){cost+=w[i]!=s[i];for(std::size_t j=0;j<i;++j)if(w[j]=='a'){ab+=w[i]=='b';aa+=w[i]=='a';}}
        for(std::size_t k=cost;k<=s.size();++k){a[k]=std::max(a[k],ab);b[k]=std::max(b[k],aa);}});
        for(std::size_t k=0;k<=s.size();++k){assert(most_pair_embeddings_after_changes(s,'a','b',k)==a[k]);assert(most_pair_embeddings_after_changes(s,'a','a',k)==b[k]);tests+=2;}});
    words("abc",7,[](auto s){S best=s;std::size_t width=s.empty()?0:1;
        for(std::size_t k=1;k<=s.size();++k){auto t=s;for(std::size_t j=0;j+k<=s.size();++j)std::reverse(t.begin()+j,t.begin()+j+k);if(t<best){best=t;width=k;}}
        auto p=least_word_after_window_reversal_sweep(s);assert(p.width==width&&p.result==best);++tests;});
    words("vow",8,[](auto s){U ans=0;for(std::size_t j=0;j<s.size();++j)if(s[j]=='o')for(std::size_t i=1;i<j;++i)if(s[i-1]=='v'&&s[i]=='v'){
        for(std::size_t k=j+2;k<s.size();++k)ans+=s[k]=='v'&&s[k-1]=='v';}
        assert(count_adjacent_pair_separator_pair(s)==ans);++tests;});
    words("abcde",5,[](auto s){auto t=s;std::sort(t.begin(),t.end());auto ok=[](const S&w){for(std::size_t i=1;i<w.size();++i)if(std::abs(w[i]-w[i-1])==1)return false;return true;};
        bool yes=false;do{if(ok(t)){yes=true;break;}}while(std::next_permutation(t.begin(),t.end()));auto p=rearrange_without_consecutive_letters(s);assert(bool(p)==yes);
        if(p){assert(ok(*p));std::sort(s.begin(),s.end());std::sort(p->begin(),p->end());assert(s==*p);}++tests;});
}
static void sets(){
    std::mt19937 rng(18288);W input{"ab","aac","cb","b","bbd","bb","adde","caa","eg","dfg","","deee"};
    for(int z=0;z<1000;++z){W a;unsigned n=rng()%10;for(unsigned i=0;i<n;++i)a.push_back(input[rng()%input.size()]);
        std::size_t opt=0;for(unsigned m=1;m<(1u<<n);++m){S w;std::size_t amt=0;for(unsigned j=0;j<n;++j)if(m>>j&1){w+=a[j];++amt;}
            for(char c='a';c<='g';++c)if(std::size_t(std::count(w.begin(),w.end(),c))*2>w.size())opt=std::max(opt,amt);}
        auto p=largest_strict_majority_word_subset(a);assert(p.indices.size()==opt);if(opt){S w;for(auto j:p.indices)w+=a.at(j);assert(2*std::size_t(std::count(w.begin(),w.end(),char(*p.majority)))>w.size());}++tests;}
    W band;words("ab",3,[&](auto s){band.push_back(s);});for(auto& s:band)for(auto& bag:band)words("ab",4,[&](auto goal){bool yes=false;
        for(unsigned mask=0;mask<(1u<<goal.size());++mask){S orig,added;for(std::size_t j=0;j<goal.size();++j)((mask>>j&1)?orig:added)+=goal[j];
            auto v=bag;bool fits=true;for(char c:added){auto at=v.find(c);if(at==S::npos){fits=false;break;}v.erase(at,1);}if(fits&&orig==s)yes=true;}
        auto p=expand_with_letter_inventory(s,goal,bag);assert(bool(p)==yes);if(p){S w;std::vector<bool> used(goal.size());for(auto j:p->original_at){w+=goal.at(j);assert(!used.at(j));used[j]=true;}assert(w==s);
            auto spare=bag;for(auto j:p->supplied_at){assert(!used.at(j));used[j]=true;auto at=spare.find(goal.at(j));assert(at!=S::npos);spare.erase(at,1);}assert(std::find(used.begin(),used.end(),false)==used.end());}++tests;});
    W vs{"a","e","ee","bea","pea","pep","aea","abae","bi","tine","tea"};
    auto key=[](const S& w){int n=0;char last=0;for(char c:w)if(S("aeiou").find(c)!=S::npos){last=c;++n;}return std::pair{n,last};};
    for(int z=0;z<350;++z){unsigned n=rng()%10;W a;for(unsigned j=0;j<n;++j)a.push_back(vs[rng()%vs.size()]);std::vector<unsigned> parts;
        for(unsigned m=0;m<(1u<<n);++m){std::vector<unsigned> v;for(unsigned j=0;j<n;++j)if(m>>j&1)v.push_back(j);
            if(v.size()!=4)continue;
            do{if(key(a[v[0]]).first==key(a[v[2]]).first&&key(a[v[1]])==key(a[v[3]])){parts.push_back(m);break;}}while(std::next_permutation(v.begin(),v.end()));}
        std::size_t best=parts.empty()?0:1;for(auto x:parts)for(auto y:parts)if(!(x&y))best=2;
        auto out=maximum_vowel_pair_quartets(a);assert(out.size()==best);std::vector<bool> used(n);for(auto [l,r,t,b]:out){assert(key(a[l]).first==key(a[t]).first&&key(a[r])==key(a[b]));
            for(auto j:{l,r,t,b}){assert(!used.at(j));used[j]=true;}}++tests;}
    auto encode=[](int rank){S s(3,'a');for(int i=2;i>=0;--i){s[i]=char('a'+rank%26);rank/=26;}return s;};
    for(int i=0;i<5000;++i){int a=int(rng()%17576),b=int(rng()%17576);assert(midpoint_alphabet_words(encode(a),encode(b))==encode((a+b)/2));++tests;}
}
int main(){edits();sets();std::cout<<tests<<" independent comparisons\n";}
