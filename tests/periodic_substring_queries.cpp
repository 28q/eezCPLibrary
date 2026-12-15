#include "../daily/string/PeriodicSubstringQueries.hpp"

#include <cassert>
#include <climits>
#include <random>
#include <string>

using eez::daily::Run;
using eez::daily::periodic_substring_queries;
using Query=std::pair<int,int>;

template<class I,std::size_t E> static int naive(std::span<I,E> a,int l,int r) {
    for(int p=1;p<=(r-l)/2;++p) {
        bool ok=true;
        for(int i=l+p;i<r;++i) if(a[i]!=a[i-p]) {ok=false;break;}
        if(ok) return p;
    }
    return 0;
}
template<class I,std::size_t E>
static void check(std::span<I,E> text,const std::vector<Query>& qs,
                  const std::vector<std::optional<Run>>& answers) {
    assert(qs.size()==answers.size());
    for(std::size_t i=0;i<qs.size();++i) {
        auto [l,r]=qs[i];
        int p=naive(text,l,r);
        assert(answers[i].has_value()==(p!=0));
        if(auto a=answers[i]) {
            assert(a->period==p && a->left<=l && r<=a->right);
            assert(naive(text,a->left,a->right)==p);
            assert(a->left==0 || text[a->left-1]!=text[a->left-1+p]);
            assert(a->right==int(text.size()) || text[a->right]!=text[a->right-p]);
        }
    }
}

int main() {
    for(int alphabet:{2,3}) {
        const int max_n=alphabet==2?11:8;
        for(int n=0,count=1;n<=max_n;++n,count*=alphabet) {
            std::vector<Query> qs;
            for(int r=n;r>=0;--r) for(int l=0;l<=r;++l) qs.emplace_back(l,r);
            for(int v=0;v<count;++v) {
                std::string text(n,'a');
                int k=v;
                for(char& c:text) { c=char(c+k%alphabet); k/=alphabet; }
                check(std::span<const char>(text.data(),text.size()),qs,
                      periodic_substring_queries(text,qs));
            }
        }
    }
    std::mt19937 rng(95178);
    for(int t=0;t<900;++t) {
        int n=1+rng()%85;
        std::vector<long long> text(n);
        for(auto& x:text) {
            int k=rng()%7;
            x=k==0?LLONG_MIN:k==1?LLONG_MAX:k;
        }
        std::vector<Query> qs;
        for(int i=0;i<90;++i) {
            int l=rng()%(n+1),r=rng()%(n+1);
            if(l>r) std::swap(l,r);
            qs.emplace_back(l,r);
        }
        auto runs=eez::daily::enumerate_runs(std::span(text));
        std::shuffle(runs.begin(),runs.end(),rng);
        for(int i=0;i<3 && !runs.empty();++i) runs.push_back(runs.front());
        check(std::span(text),qs,periodic_substring_queries(n,runs,qs));
    }
    const int n=200000;
    std::string text(n,'a');
    for(int i=0;i<n;++i) text[i]=char('a'+i%3);
    std::vector<Query> qs;
    for(int i=0;i<500000;++i) {
        int l=rng()%(n+1),r=rng()%(n+1);
        if(i%5==0) r=std::min(n,l+int(rng()%9));
        if(l>r) std::swap(l,r);
        qs.emplace_back(l,r);
    }
    auto ans=periodic_substring_queries(text,qs);
    for(std::size_t i=0;i<qs.size();++i) {
        auto [l,r]=qs[i];
        assert(ans[i].has_value()==(r-l>=6));
        if(ans[i]) assert((*ans[i]==Run{3,0,n}));
    }
    // Conceptual integer sequence 0,0,1,1,...: each identical pair is a run.
    std::vector<Run> many;
    std::vector<Query> range_queries;
    for(int i=0;i<n;i+=2) {
        many.push_back({1,i,i+2});
        range_queries.emplace_back(i,i+2);
        range_queries.emplace_back(i,std::min(n,i+21));
    }
    std::shuffle(many.begin(),many.end(),rng);
    std::shuffle(range_queries.begin(),range_queries.end(),rng);
    auto many_answer=periodic_substring_queries(n,many,range_queries);
    for(std::size_t i=0;i<range_queries.size();++i) {
        auto [l,r]=range_queries[i];
        if(r-l==2) assert((many_answer[i]==Run{1,l,r}));
        else assert(!many_answer[i]);
    }
    const std::vector<Run> rare{{2,INT_MAX-5,INT_MAX}};
    const std::vector<Query> interval{{INT_MAX-4,INT_MAX}};
    assert((periodic_substring_queries(INT_MAX,rare,interval)[0]==rare[0]));
    const std::vector<Run> malformed{{3,0,4}};
    bool rejected=false;
    try { periodic_substring_queries(4,malformed,{}); }
    catch(const std::invalid_argument&) {rejected=true;}
    assert(rejected);
    rejected=false;
    const std::vector<Query> bad{{2,1}};
    try { periodic_substring_queries(3,{},bad); }
    catch(const std::out_of_range&) {rejected=true;}
    assert(rejected);
}
