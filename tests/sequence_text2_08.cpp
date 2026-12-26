#include "../daily/string/WordRepetitionAndSelection.hpp"
#include <cassert>
#include <iostream>
#include <random>
using namespace eez::daily;using S=std::string;using W=std::vector<S>;using U=std::uint64_t;static std::size_t tests;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool pal(const S&s){return std::equal(s.begin(),s.end(),s.rbegin());}
static S subset(const S&s,unsigned m){S t;for(std::size_t i=0;i<s.size();++i)if(m>>i&1)t+=s[i];return t;}
static void strings(){
    words("ab",9,[](const S&s){std::optional<S> min;for(unsigned m=0;m<(1u<<s.size());++m){S t;for(std::size_t i=0;i<s.size();++i){t+=s[i];if(m>>i&1)t+=s[i];}
            if(!min||t<*min)min=t;}assert(smallest_optional_duplication(s)==min);++tests;
        S b=s;for(auto&c:b)c=char(c-'a'+'0');std::set<S> positive;for(unsigned m=1;m<(1u<<s.size());++m){auto v=subset(b,m);if(v=="0"||v[0]!='0')positive.insert(v);}
        assert(distinct_canonical_binary_subsequences(b)==positive.size());++tests;
        for(S target:{"a","ab","ba","aba","bbb"}){U sum=0;for(std::size_t i=0;i<s.size();++i)for(std::size_t j=i+1;j<=s.size();++j){S v=s.substr(i,j-i);std::size_t best=0;
            for(unsigned m=0;m<(1u<<v.size());++m){auto x=subset(v,m);if(x.size()%target.size())continue;
                bool ok=true;for(std::size_t z=0;z<x.size();++z)ok&=x[z]==target[z%target.size()];if(ok)best=std::max(best,x.size()/target.size());}sum+=best;}
            assert(sum_substring_pattern_harvest(s,target)==sum);++tests;}
    });
    words("ab",5,[](const S&a){words("ab",5,[&](const S&b){U one=0;for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j){int d=0;
            for(std::size_t len=0;i+len<a.size()&&j+len<b.size();++len){d+=a[i+len]!=b[j+len];one+=d==1;}}
        assert(single_substitution_substring_pairs(a,b)==one);++tests;
        std::size_t best=0;for(unsigned x=1;x<(1u<<a.size());++x)for(unsigned y=1;y<(1u<<b.size());++y){
            auto s=subset(a,x)+subset(b,y);if(pal(s))best=std::max(best,s.size());}
        assert(longest_two_source_palindromic_subsequence(a,b)==best);++tests;
    });});
}
static void constraints(){
    for(unsigned mask=0;mask<64;++mask){S bad;for(unsigned i=0;i<6;++i)if(mask>>i&1)bad+=char('1'+i);
        auto good=[&](int v){return std::to_string(v).find_first_of(bad)==S::npos;};
        for(int n=0;n<=240;++n){bool ok=false;for(int x=1;x<n;++x)if(good(x)&&good(n-x))ok=true;
            auto res=split_sum_avoiding_digits(std::to_string(n),bad);assert(bool(res)==ok);if(ok){int x=std::stoi(res->first),y=std::stoi(res->second);assert(x>0&&y>0&&x+y==n&&good(x)&&good(y));}++tests;}}
    std::mt19937 gen(33581);for(int rep=0;rep<8000;++rep){int n=gen()%7;W dict,forbid,all;words("01",n,[&](const S&s){if(int(s.size())==n)all.push_back(s);});
        for(int i=0,k=int(gen()%10);i<k;++i)dict.push_back(all[gen()%all.size()]);
        for(auto&w:all)if(gen()%3)forbid.push_back(w);
        std::set<S> blocked(forbid.begin(),forbid.end());
        std::optional<std::pair<U,S>> best;for(auto&w:all)if(!blocked.contains(w)){U score=0;for(auto&p:dict)for(int i=0;i<n;++i)score+=w[i]!=p[i];
            std::pair<U,S> now{score,w};if(!best||now<*best)best=now;}
        auto got=least_complaint_unlisted_word(n,dict,blocked);assert(bool(got)==bool(best));if(got)assert(got->word==best->second&&got->cost==best->first);++tests;
    }
    W paths{"/","/a","/a/b","/a/b/d","/a!","/a!/b","/a/x","/a-","/b","/z.x"};
    for(unsigned m=0;m<(1u<<paths.size());++m){W set;for(std::size_t i=0;i<paths.size();++i)if(m>>i&1)set.push_back(paths[i]);
        W expected;for(auto&p:set){bool covered=false;for(auto&q:set)if(q!=p&&(q=="/"||p.starts_with(q+"/")))covered=true;if(!covered)expected.push_back(p);}
        std::reverse(set.begin(),set.end());if(!set.empty())set.push_back(set.front());auto got=minimal_listed_directory_roots(set);std::sort(got.begin(),got.end());std::sort(expected.begin(),expected.end());assert(got==expected);++tests;
    }
}
static void brackets(){
    words("()",14,[](const S&s){std::vector<std::size_t> stack,ends;bool ok=true;for(std::size_t i=0;i<s.size();++i){if(s[i]=='(')stack.push_back(i);else if(stack.empty()){ok=false;break;}
        else{stack.pop_back();if(stack.empty())ends.push_back(i+1);}}
        ok&=stack.empty();if(!ok){try{(void)strip_outer_primitive_pairs(s);assert(false);}catch(const std::invalid_argument&){}try{(void)nested_pair_reduction_score(s);assert(false);}catch(const std::invalid_argument&){}tests+=2;return;}
        auto rec=[&](auto&& f,const S&w)->U{if(w.empty())return 0;int d=0;std::size_t cut=0;for(char c:w){++cut;d+=c=='('?1:-1;if(!d)break;}
            if(cut==2)return 1+f(f,w.substr(2));
            return 2*f(f,w.substr(1,cut-2))+f(f,w.substr(cut));};
        S stripped;std::size_t p=0;for(auto e:ends){stripped+=s.substr(p+1,e-p-2);p=e;}assert(strip_outer_primitive_pairs(s)==stripped&&nested_pair_reduction_score(s)==rec(rec,s));tests+=2;
    });
    assert(nested_pair_reduction_score(S(64,'(')+S(64,')'))==(U(1)<<63));bool overflow=false;try{(void)nested_pair_reduction_score(S(65,'(')+S(65,')'));}catch(const std::overflow_error&){overflow=true;}assert(overflow);
}
int main(){strings();constraints();brackets();std::cout<<tests<<" independent checks\n";}
