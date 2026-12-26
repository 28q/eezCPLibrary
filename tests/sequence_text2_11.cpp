#include "../daily/string/AtCoderWordTransformations.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t cnt;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
static void orders(){
    W choices{"","(",")","()","((", "))","())","())(","(("};std::mt19937 g(3728);
    for(int trial=0;trial<4500;++trial){W w(g()%8);for(auto&v:w)v=choices[g()%choices.size()];std::vector<std::size_t> ids(w.size());std::iota(ids.begin(),ids.end(),0);
        auto ok=[&](const auto& v){int d=0;std::set<std::size_t> used;for(auto i:v){assert(i<w.size()&&used.insert(i).second);for(char c:w[i]){d+=(c=='(')?1:-1;if(d<0)return false;}}return d==0&&v.size()==w.size();};
        bool possible=false;do{possible|=ok(ids);}while(!possible&&std::next_permutation(ids.begin(),ids.end()));auto out=order_into_balanced_parentheses(w);assert(bool(out)==possible);if(out)assert(ok(*out));++cnt;}
    for(S a:{"a","ab","abc","abcd","qxya"}){W all;
        auto generate=[&](auto&& f,const S&s)->void{all.push_back(s);for(char c:a)if(s.find(c)==s.npos)f(f,s+c);};generate(generate,"");
        for(std::size_t i=0;i<all.size();++i){auto got=next_nonrepeating_word(all[i],a);
            if(i+1<all.size())assert(got==all[i+1]);else assert(!got);++cnt;}}
    words("ab",10,[](const S&s){if(s.size()%2)return;
        U count=0;for(unsigned m=0;m<(1u<<s.size());++m){S a,b;for(std::size_t i=0;i<s.size();++i)(m>>i&1?a:b)+=s[i];std::reverse(b.begin(),b.end());count+=a==b;}
        assert(count_reverse_two_color_readings(s)==count);++cnt;});
    words("123",6,[&](const S&s){std::vector<std::size_t> lengths;for(char c:s)lengths.push_back(c-'0');
        unsigned k=lengths.empty()?0:1;for(;k<=lengths.size()&&k>0;++k){S alphabet="abcdef";W all;words(alphabet.substr(0,k),3,[&](const S&w){all.push_back(w);});
            S prev;bool ok=true;for(auto n:lengths){auto it=std::find_if(all.begin(),all.end(),[&](const S&w){return w.size()==n&&w>prev;});if(it==all.end()){ok=false;break;}prev=*it;}if(ok)break;}
        assert(min_alphabet_for_increasing_lengths(lengths)==k);++cnt;});
    assert(min_alphabet_for_increasing_lengths({~std::size_t(0),~std::size_t(0),~std::size_t(0)})==2);
}
static void edits(){
    std::map<S,int> best_delete,best_invasion;
    auto del=[&](auto&& rec,const S&s)->int{if(s.empty())return 0;if(best_delete.contains(s))return best_delete[s];int ans=999;
        for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<s.size();++j)if(s[i]!=s[j])ans=std::min(ans,1+rec(rec,s.substr(0,i)+s.substr(j+1)));
        return best_delete[s]=ans;};
    auto invade=[&](auto&& rec,const S&s)->int{if(best_invasion.contains(s))return best_invasion[s];int ans=0;
        for(std::size_t i=2;i<s.size();++i)if(s[i-2]==s[i-1]&&s[i-1]!=s[i]){auto t=s;t[i]=t[i-1];ans=std::max(ans,1+rec(rec,t));}
        return best_invasion[s]=ans;};
    words("abc",8,[&](const S&s){std::size_t best=0;
        if(!s.empty())for(unsigned m=0;m<(1u<<(s.size()-1));++m){std::size_t p=0,k=0;bool ok=true;S prev;
            for(std::size_t j=1;j<=s.size();++j){if(j==s.size()||(m>>(j-1)&1)){
            auto t=s.substr(p,j-p);ok&=t!=prev;prev=t;p=j;++k;}}
            if(ok)best=std::max(best,k);}
        auto got=maximum_adjacent_distinct_factor_ends(s);assert(got.size()==best);std::size_t p=0;S prev;for(auto e:got){assert(p<e&&e<=s.size());auto t=s.substr(p,e-p);assert(t!=prev);prev=t;p=e;}assert(p==s.size());++cnt;
        auto cost=del(del,s);auto plan=erase_unequal_endpoint_intervals(s);assert(bool(plan)==(cost<999));if(plan){auto t=s;assert(plan->size()==std::size_t(cost));for(auto[l,r]:*plan){assert(l<r&&r<=t.size()&&t[l]!=t[r-1]);t.erase(l,r-l);}assert(t.empty());}++cnt;
        assert(maximum_following_pair_overwrites(s)==U(invade(invade,s)));++cnt;
    });
    words("AB",8,[](const S&s){std::set<S> seen{s};W q{s};bool ok=false;for(std::size_t i=0;!ok&&i<q.size();++i){auto t=q[i];if(pal(t)){ok=true;break;}
            for(std::size_t j=1;j<t.size();++j){auto v=t;v[j-1]='A';v[j]='B';if(seen.insert(v).second)q.push_back(v);}}
        auto got=overwrite_ab_to_palindrome(s);assert(bool(got)==ok);if(got){auto t=s;for(auto j:*got){assert(j+1<t.size());t[j]='A';t[j+1]='B';}assert(pal(t));}++cnt;});
}
static void cyclic(){
    words("ab",6,[](const S&s){for(unsigned k=0;k<=12;++k){bool good=false;
        for(unsigned m=0;m<(1u<<k)&&!good;++m){S w(k,'a');for(unsigned i=0;i<k;++i)if(m>>i&1)w[i]='b';good=pal(w+s)&&pal(s+w);}
        assert(palindrome_in_both_concatenation_orders(s,k)==good);++cnt;}
        for(std::size_t k=0;k<=s.size();++k){std::size_t best=s.empty()?1:s.size();
            words("ab",int(s.size()),[&](const S&w){if(w.size()!=s.size())return;
                std::size_t d=0;for(std::size_t i=0;i<s.size();++i)d+=w[i]!=s[i];if(d>k)return;
                std::set<S> rotations{w};for(std::size_t i=1;i<w.size();++i)rotations.insert(w.substr(i)+w.substr(0,i));best=std::min(best,rotations.size());});
            auto got=minimize_rotations_after_substitution(s,k);assert(got.rotations==best&&got.word.size()==s.size());std::size_t d=0;
            for(std::size_t i=0;i<s.size();++i)d+=got.word[i]!=s[i];
            std::set<S> rot{got.word};for(std::size_t i=1;i<s.size();++i)rot.insert(got.word.substr(i)+got.word.substr(0,i));assert(d==got.edits&&d<=k&&rot.size()==best);++cnt;}
    });
}
int main(){orders();edits();cyclic();std::cout<<cnt<<" independent checks\n";}
