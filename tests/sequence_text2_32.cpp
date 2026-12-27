#include "../daily/string/ConstrainedWordBagsAndPrefixes.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
using namespace eez::daily;using S=std::string;using Z=std::size_t;static Z checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S& s){return std::equal(s.begin(),s.end(),s.rbegin());}
static std::vector<Z> profile(const S& s){std::set<S> seen;std::vector<Z> p;for(Z r=1;r<=s.size();++r){for(Z l=0;l<r;++l){auto w=s.substr(l,r-l);if(pal(w))seen.insert(w);}p.push_back(seen.size());}return p;}
static void one(){for(Z n=1;n<=6;++n){std::set<std::vector<Z>> profiles;words("abcd",int(n),[&](S s){if(s.size()==n)profiles.insert(profile(s));});
        for(unsigned m=0;m<(1u<<n);++m){std::vector<std::pair<Z,Z>> q;Z last=0;std::vector<Z> expected;for(Z i=0;i<n;++i){last+=(m>>i)&1;q.emplace_back(i+1,last);expected.push_back(last);}
            auto got=realize_distinct_palindrome_prefix_counts(n,q);assert(bool(got)==bool(profiles.count(expected)));if(got)assert(profile(*got)==expected);++checks;}}
    words("AB",8,[](S s){std::uint64_t total=0;for(Z l=0;l<s.size();++l)for(Z r=l+1;r<=s.size();++r){std::set<Z> covered;for(Z i=l;i<r;++i)for(Z j=i+2;j<=r;++j)if(pal(s.substr(i,j-i)))for(Z k=i;k<j;++k)covered.insert(k);total+=covered.size()==r-l;}
        assert(count_binary_factors_covered_by_nonsingle_palindromes(s)==total);++checks;});
    words("abc",8,[](S s){std::optional<std::pair<Z,Z>> best;for(Z l=0;l<s.size();++l)for(Z r=l+2;r<=s.size();++r){auto w=s.substr(l,r-l);auto a=std::count(w.begin(),w.end(),'a');if(a>std::count(w.begin(),w.end(),'b')&&a>std::count(w.begin(),w.end(),'c')&&(!best||r-l<best->second-best->first))best=std::pair{l,r};}
        assert(shortest_factor_with_strictly_dominant_first_letter(s)==best);++checks;});
    std::mt19937 g(32);for(int z=0;z<500;++z){S bag,x,y;int n=g()%7,l=1+g()%3,k=1+g()%3;while(n--)bag+=char('a'+g()%2);while(l--)x+=char('a'+g()%2);while(k--)y+=char('a'+g()%2);
        auto p=maximize_two_literal_copies_by_bag_reordering(bag,x,y);S v=p.word,w=bag;std::sort(v.begin(),v.end());std::sort(w.begin(),w.end());assert(v==w);Z best=0;do{std::vector<Z>d(w.size()+1);for(Z i=w.size();i-- >0;){d[i]=d[i+1];for(auto& t:{x,y})if(w.compare(i,t.size(),t)==0)d[i]=std::max(d[i],1+d[i+t.size()]);}best=std::max(best,d[0]);}while(std::next_permutation(w.begin(),w.end()));
        assert(p.first+p.second==best);++checks;}
    words("abAB",5,[](S s){for(Z k=0;k<=3;++k){auto score=[](const S& w){Z n=0;for(char c:{'a','b'})n+=std::min(std::count(w.begin(),w.end(),c),std::count(w.begin(),w.end(),char(c-'a'+'A')));return n;};Z best=0;
        for(unsigned m=0;m<(1u<<s.size());++m){Z used=0;auto w=s;for(Z j=0;j<s.size();++j)if(m&(1u<<j)){++used;w[j]=w[j]>='a'?char(w[j]-'a'+'A'):char(w[j]-'A'+'a');}if(used<=k)best=std::max(best,score(w));}auto p=maximize_opposite_case_pairs_with_budget(s,k);auto w=s;for(auto j:p.flip)w[j]=w[j]>='a'?char(w[j]-'a'+'A'):char(w[j]-'A'+'a');assert(p.flip.size()<=k&&p.pairs==best&&score(w)==best);++checks;}});
}
static void two(){words("abc",7,[](S s){auto p=strip_longest_prefix_occurring_again(s);Z at=0,count=0;while(at<s.size()){Z best=0;for(Z j=at+1;j<s.size();++j){Z k=0;while(j+k<s.size()&&s[at+k]==s[j+k])++k;best=std::max(best,k);}if(!best)break;
            auto [l,r,j]=p.steps.at(count++);assert(l==at&&r==at+best&&j>at&&s.substr(at,best)==s.substr(j,best));at+=best;}assert(p.remaining_from==at&&p.steps.size()==count);++checks;});
    for(Z n=1;n<=4;++n)for(Z w=1;n*w<=8;++w)words("abc",int(n*w),[&](S bag){if(bag.size()!=n*w||!std::is_sorted(bag.begin(),bag.end()))return;std::vector<std::optional<S>> best(n);
        auto copy=bag;do{std::vector<S> part;for(Z i=0;i<n;++i)part.push_back(copy.substr(i*w,w));std::sort(part.begin(),part.end());for(Z i=0;i<n;++i)if(!best[i]||part[i]<*best[i])best[i]=part[i];}while(std::next_permutation(copy.begin(),copy.end()));
        for(Z k=1;k<=n;++k){auto p=allocate_fixed_width_words_minimizing_rank(bag,n,w,k);auto sorted=*p;std::sort(sorted.begin(),sorted.end());S letters;for(auto& v:*p){assert(v.size()==w);letters+=v;}std::sort(letters.begin(),letters.end());assert(*p==sorted&&letters==bag&&(*p)[k-1]==*best[k-1]);++checks;}});
    for(int n=0;n<=6;n+=2){words("01",n,[&](S a){if(a.size()!=Z(n))return;words("01",n,[&](S b){if(a.size()!=b.size())return;bool yes=false;for(unsigned m=0;m<(1u<<n);++m){Z x=0,y=0,h=0;for(int j=0;j<n;++j)if(m&(1u<<j)){++h;x+=a[j]=='1';}else y+=b[j]=='1';yes|=x==y&&2*h==a.size();}
                auto p=equal_size_complementary_role_split(a,b);assert(bool(p)==yes);if(p){std::set<Z> which(p->begin(),p->end());Z x=0,y=0;for(int j=0;j<n;++j){if(which.count(j))x+=a[j]=='1';else y+=b[j]=='1';}assert(x==y&&which.size()*2==a.size());}++checks;});});}
    std::map<S,char> cache;auto go=[&](auto&& self,S s)->char{if(s.size()==1)return s[0];if(cache.count(s))return cache.at(s);char best='9';for(Z i=0;i<s.size();++i)for(Z j=i+1;j<s.size();++j){auto w=s;std::swap(w[i],w[j]);w.pop_back();best=std::min(best,self(self,w));}cache[s]=best;return best;};
    words("123",5,[&](S s){if(!s.empty()){assert(go(go,s)==minimum_last_survivor_after_mandatory_digit_swap_and_pop(s));++checks;}});
    words("abcxyz",4,[](S s){bool yes=false;auto f=[&](auto&& self,S w,Z i)->void{if(i==w.size()){yes|=pal(w);return;}for(int c:{int(s[i])-1,int(s[i])+1})if(c>='a'&&c<='z'){w[i]=char(c);self(self,w,i+1);}};f(f,s,0);
        auto p=palindrome_after_every_letter_steps_exactly_once(s);assert(bool(p)==yes);if(p){assert(pal(*p));for(Z i=0;i<s.size();++i)assert((*p)[i]-s[i]==1||s[i]-(*p)[i]==1);}++checks;});
}
int main(){one();two();std::cout<<checks<<" independent checks\n";}
