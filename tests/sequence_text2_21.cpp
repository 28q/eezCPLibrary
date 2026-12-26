#include "../daily/string/PrefixErasureAndScreenPlans.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <set>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static void erasures(){
    words("abc",6,[](auto s){std::set<S> all{s};W q{s};for(std::size_t j=0;j<q.size();++j)for(std::size_t i=0;i<2&&i<q[j].size();++i){auto w=q[j];w.erase(i,1);if(all.insert(w).second)q.push_back(w);}
        std::vector<std::size_t> count(s.size()+1);for(auto& w:all)++count[w.size()];assert(count_first_or_second_erasure_words_by_length(s)==count);++tests;
        std::size_t longest=0;auto t=s;std::sort(t.begin(),t.end());do{std::size_t h=0;while(h<t.size()&&t[h]!=s[h])++h;longest=std::max(longest,h);}while(std::next_permutation(t.begin(),t.end()));
        auto plan=minimum_deletions_to_disagree_with_prefix(s);assert(plan.word.size()==longest&&plan.deletions==s.size()-longest);
        auto bag=s;for(std::size_t i=0;i<plan.word.size();++i){assert(plan.word[i]!=s[i]);auto j=bag.find(plan.word[i]);assert(j!=bag.npos);bag.erase(j,1);}++tests;
        auto rot=[](S w){S best;std::vector<std::size_t> ids;for(unsigned m=1;m<(1u<<w.size());++m){S sub;std::vector<std::size_t> p;
            for(std::size_t i=0;i<w.size();++i)if(m>>i&1){sub+=w[i];p.push_back(i);}
            if(sub>best){best=sub;ids=std::move(p);}}
            S y=w;for(std::size_t i=0;i<ids.size();++i)y[ids[(i+1)%ids.size()]]=w[ids[i]];return y;};
        auto cur=s;std::size_t t0=0;std::set<S> used;while(!std::is_sorted(cur.begin(),cur.end())&&used.insert(cur).second){cur=rot(cur);++t0;}
        auto out=sort_by_largest_subsequence_rotations(s);assert(bool(out)==std::is_sorted(cur.begin(),cur.end()));if(out){assert(out->moves==t0);auto u=s;
            for(std::size_t j=0;j<out->moves;++j){auto old=u;auto& p=out->first_indices;for(std::size_t i=j;i<p.size();++i)u[p[(i+1==p.size()?j:i+1)]]=old[p[i]];assert(rot(old)==u);}assert(std::is_sorted(u.begin(),u.end()));}++tests;});
    words("xabBXY",6,[](auto s){S w;for(char c:s){if(c!='b'&&c!='B'){w+=c;continue;}for(std::size_t i=w.size();i-- >0;)if((c=='B')==(w[i]>='A'&&w[i]<='Z')){w.erase(i,1);break;}}
        assert(edit_by_case_sensitive_backspaces(s)==w);++tests;});
    std::mt19937 rng(139);W bank;words("abc",3,[&](auto s){bank.push_back(s);});for(int z=0;z<2200;++z){W w;for(unsigned n=rng()%8;n--;)w.push_back(bank[rng()%bank.size()]);
        U sum=0;for(auto& a:w)for(auto& b:w){auto v=a,u=b;while(!v.empty()&&!u.empty()&&v.back()==u.front()){v.pop_back();u.erase(0,1);}sum+=v.size()+u.size();}
        assert(total_lengths_after_boundary_pair_collapses(w)==sum);++tests;}
}
static void optimized(){
    words("abc",7,[](auto s){NonpalindromicLengthSumIndex idx(s);for(std::size_t l=0;l<=s.size();++l)for(std::size_t r=l;r<=s.size();++r){U total=0;
        for(std::size_t k=1;k<=r-l;++k)for(std::size_t p=l;p+k<=r;++p){auto t=s.substr(p,k);if(!std::equal(t.begin(),t.end(),t.rbegin())){total+=k;break;}}
        assert(idx.sum(l,r)==total);++tests;}});
    words("01",7,[](auto s){std::size_t best=s.size();for(unsigned m=0;m<(1u<<(s.empty()?0:s.size()-1));++m){W p;std::size_t st=0;for(std::size_t j=0;j<s.size();++j)if(m>>j&1||j+1==s.size()){p.push_back(s.substr(st,j+1-st));st=j+1;}
        if(p.size()>=best)continue;
        std::sort(p.begin(),p.end());do{S w;for(auto& x:p)w+=x;if(std::is_sorted(w.begin(),w.end())){best=p.size();break;}}while(std::next_permutation(p.begin(),p.end()));}
        auto q=minimum_pieces_for_sorted_binary_rearrangement(s);assert(q.pieces.size()==best&&q.order.size()==best);S x;for(auto p:q.order){auto [l,r]=q.pieces.at(p);x+=s.substr(l,r-l);}assert(x.size()==s.size()&&std::is_sorted(x.begin(),x.end()));++tests;});
    W bank;words("ab",3,[&](auto s){bank.push_back(s);});for(auto& a:bank)for(auto& b:bank){
        std::size_t best=a.size()+b.size();words("ab",int(best),[&](auto s){if(s.size()>=best||s.find(a)==s.npos)return;std::size_t h=0;for(char c:s)if(h<b.size()&&b[h]==c)++h;if(h==b.size())best=s.size();});
        auto q=shortest_containing_factor_and_subsequence(a,b);assert(q.word.size()==best&&q.word.substr(q.factor_start,a.size())==a);std::size_t h=0;for(char c:q.word)if(h<b.size()&&c==b[h])++h;assert(h==b.size());++tests;
        using P=std::pair<S,S>;std::set<P> vis;std::vector<P> front{P{}};vis.insert(P{});std::size_t d=0;while(std::find(front.begin(),front.end(),P{a,b})==front.end()){std::vector<P> next;
            for(auto [x,y]:front){std::vector<P> cand{{x,x},{y,y}};for(char c:{'a','b'}){cand.emplace_back(x+c,y);cand.emplace_back(x,y+c);}for(auto& u:cand){
                    if(u.first.size()>std::max(a.size(),b.size())||u.second.size()>std::max(a.size(),b.size()))continue;
                    if(vis.insert(u).second)next.push_back(u);}}front=std::move(next);++d;assert(!front.empty());}
        assert(minimum_two_display_typing(a,b).seconds==d);++tests;}
    words("01234",5,[](auto s){std::set<S> seen{s};W q{s};for(std::size_t h=0;h<q.size();++h)for(std::size_t i=1;i<s.size();++i)if(q[h][i]!='0'){
        auto t=q[h];--t[i];std::swap(t[i],t[i-1]);if(seen.insert(t).second)q.push_back(t);}
        auto plan=greatest_decimal_by_paid_left_steps(s);assert(plan.word==*seen.rbegin());auto w=s;for(auto [j,i]:plan.moves)while(j>i){assert(w[j]>'0');--w[j];std::swap(w[j],w[j-1]);--j;}assert(w==plan.word);++tests;});
}
int main(){erasures();optimized();std::cout<<tests<<" independent comparisons\n";}
