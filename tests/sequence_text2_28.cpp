#include "../daily/string/WordMorphismsAndCutProfiles.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using U=std::uint64_t;using Z=std::size_t;static Z checks;
template<class F>static void words(const S& a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static Z best_swaps(S s,const S& t,Z pos){if(pos==s.size()){Z d=0;for(Z i=0;i<s.size();++i)d+=s[i]!=t[i];return d;}
    // Enumerate all involutions by permuting unhandled positions in tandem with the target.
    auto a=s.substr(pos+1),b=t.substr(pos+1);Z res=Z(s[pos]!=t[pos])+best_swaps(a,b,0);
    for(Z j=pos+1;j<s.size();++j){auto x=a,y=b;x.erase(j-pos-1,1);y.erase(j-pos-1,1);
        res=std::min(res,1+Z(s[pos]!=t[j])+Z(s[j]!=t[pos])+best_swaps(x,y,0));}return res;}
static Z segment(S s,const S& t,bool reverse){if(reverse)std::reverse(s.begin(),s.end());return Z(reverse)+best_swaps(s,t,0);}
static void small(){std::mt19937 rng(31828);for(int i=0;i<250;++i){std::array<unsigned,26> width;for(auto& x:width)x=rng()%4;S s;for(int j=0;j<7;++j)s+=char('a'+rng()%26);S cur=s;
    for(int r=0;r<5;++r){auto got=cyclic_successor_expansion_histogram(s,r,width,7);std::array<std::uint32_t,26> expected{};S next;for(char c:cur){++expected[c-'a'];expected[c-'a']%=7;for(unsigned k=1;k<=width[c-'a'];++k)next+=char('a'+(c-'a'+k)%26);}assert(got==expected);++checks;cur=next;}}
    words("ab",8,[](S s){for(Z k=1;k<=6;++k){std::vector<Z> best(s.size()+1);for(Z a=s.size();a-- >0;){best[a]=best[a+1];for(Z b=a+k;b<=s.size();++b)if(s[a]==s[b-1])best[a]=std::max(best[a],1+best[b]);}
            auto out=pack_same_ends_with_length_floor(s,k);assert(out.size()==best[0]);Z start=0;for(auto [l,r]:out){assert(start<=l&&r<=s.size()&&r-l>=k&&s[l]==s[r-1]);start=r;}++checks;}});
    words("ab",5,[](S s){words("ab",int(s.size()),[&](S t){if(t.size()!=s.size())return;Z best=s.size();for(unsigned cuts=0;cuts<(1u<<s.size());++cuts){Z start=0,total=0;
                for(Z j=1;j<=s.size();++j)if(j==s.size()||(cuts&(1u<<j))){auto a=s.substr(start,j-start),b=t.substr(start,j-start);total+=std::min(segment(a,b,false),segment(a,b,true));start=j;}
                best=std::min(best,total);}
            auto plan=minimize_segment_replace_swap_reverse(s,t);assert(plan&&plan->cost==best);Z score=0,start=0;for(auto [l,r,back]:plan->parts){assert(l==start&&l<r&&r<=s.size());score+=segment(s.substr(l,r-l),t.substr(l,r-l),back);start=r;}assert(start==s.size()&&score==best);++checks;});});
    words("abc",7,[](S s){auto p=parse_shortest_novel_phrases(s);std::vector<S> list{""};std::set<S> seen;S cur;for(char c:s){cur+=c;if(seen.insert(cur).second){list.push_back(cur);cur.clear();}}
        assert(p.tokens.size()+1==list.size()&&list.at(p.residual)==cur&&expand_novel_phrase_parse(p)==s);for(Z i=0;i<p.tokens.size();++i)assert(list.at(p.tokens[i].parent)+p.tokens[i].letter==list[i+1]);++checks;});
    for(int it=0;it<1000;++it){std::vector<S>w(rng()%10);for(auto& a:w){Z len=rng()%8;for(Z j=0;j<len;++j)a+=char('a'+rng()%3);}auto v=maximum_adjacent_lcp_after_omitting_each(w);assert(v.size()==w.size());
        for(Z i=0;i<v.size();++i){auto y=w;y.erase(y.begin()+i);Z m=0;for(Z j=1;j<y.size();++j){Z l=0;while(l<y[j].size()&&l<y[j-1].size()&&y[j][l]==y[j-1][l])++l;m=std::max(m,l);}assert(m==v[i]);++checks;}}
    words("ab*#%",6,[](S s){S show;for(char c:s){if(c=='*'){if(!show.empty())show.pop_back();}else if(c=='#')show+=show;else if(c=='%')std::reverse(show.begin(),show.end());else show+=c;}
        ThreeKeyDisplayIndex idx(s);assert(idx.size()==show.size()&&!idx.at(show.size()));for(Z i=0;i<show.size();++i)assert(idx.at(i)==show[i]);++checks;});
    auto triples=[](const S& s,const S& p){U v=0;for(Z i=0;i<s.size();++i)for(Z j=i+1;j<s.size();++j)for(Z k=j+1;k<s.size();++k)v+=s[i]==p[0]&&s[j]==p[1]&&s[k]==p[2];return v;};
    words("ab",6,[&](S s){words("ab",3,[&](S p){if(p.size()!=3)return;U m=0;for(Z i=0;i<=s.size();++i)for(char c:p)m=std::max(m,triples(s.substr(0,i)+c+s.substr(i),p));auto a=maximize_triple_embeddings_one_insert(s,p);assert(a.count==m&&triples(s.substr(0,a.position)+a.letter+s.substr(a.position),p)==m);++checks;});});
    for(int it=0;it<400;++it){Z n=1+rng()%8;std::vector<Z> q(rng()%12);for(auto& p:q)p=rng()%n;
        for(U k=0;k<=n*(n+1)/2+1;++k){std::optional<Z> expected;std::set<Z> marked;for(Z t=0;t<=q.size();++t){if(t)marked.insert(q[t-1]);U cnt=0;for(Z l=0;l<n;++l)for(Z r=l;r<n;++r){auto p=marked.lower_bound(l);cnt+=p!=marked.end()&&*p<=r;}if(cnt>=k){expected=t;break;}}assert(first_mark_round_covering_substrings(n,q,k)==expected);++checks;}}
    words("abc",7,[](S s){std::pair<Z,Z> expected{};for(Z i=0;i<s.size();++i){std::map<char,int> cnt;for(Z j=i;j<s.size();++j){++cnt[s[j]];bool ok=true;for(auto v:cnt)ok&=v.second==cnt.begin()->second;if(ok&&j+1-i>expected.second-expected.first)expected={i,j+1};}}
        assert(longest_balanced_ternary_factor(s)==expected);++checks;});
    for(Z n=0;n<=6;++n){words("abc",int(n),[&](S bag){if(bag.size()!=n||!std::is_sorted(bag.begin(),bag.end()))return;std::vector<S> p;do{if(std::equal(bag.begin(),bag.end(),bag.rbegin()))p.push_back(bag);}while(std::next_permutation(bag.begin(),bag.end()));
            words("abc",int(n),[&](S t){if(t.size()!=n)return;auto it=std::upper_bound(p.begin(),p.end(),t);std::optional<S> target;if(it!=p.end())target=*it;assert(least_palindromic_bag_above_target(bag,t)==target);++checks;});});}
}
static void divisible_palindrome_oracle(){
    int first=1;for(int n=1;n<=5;++n){
        std::array<std::optional<S>,81> best;
        for(int x=first;x<10*first;++x){S s=std::to_string(x);if(!std::equal(s.begin(),s.end(),s.rbegin()))continue;for(int k=1;k<=80;++k)if(x%k==0)best[k]=s;}
        for(int k=1;k<=80;++k){assert(largest_divisible_decimal_palindrome(n,k)==best[k]);++checks;}first*=10;
    }
    auto big=largest_divisible_decimal_palindrome(100000,9);assert(big&&*big==S(100000,'9'));++checks;
}
int main(){divisible_palindrome_oracle();small();assert(!minimize_segment_replace_swap_reverse("a","")&&!first_mark_round_covering_substrings(0,{},1));bool threw=false;try{ThreeKeyDisplayIndex x("a"+S(64,'#'));}catch(const std::length_error&){threw=true;}assert(threw);std::cout<<checks<<" independent checks\n";}
