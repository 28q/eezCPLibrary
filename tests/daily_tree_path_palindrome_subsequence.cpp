#include "../daily/tree/TreePathPalindromeSubsequence.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
int main() {
    using E=std::pair<int,int>;
    std::mt19937 rng(420985);
    assert(TreePathPalindromeSubsequence(std::vector<int>{},{}).maximum_length()==0);
    for (int trial=0;trial<2200;++trial) {
        int n=1+rng()%12;
        std::vector<int> labels(n);
        std::vector<E> edges;
        std::vector<std::vector<int>> g(n);
        for (int v=0;v<n;++v) {
            labels[v]=rng()%5;
            if (v) {
                int p=trial%5==0?v-1:static_cast<int>(rng()%v);
                edges.emplace_back(p,v);
                g[p].push_back(v); g[v].push_back(p);
            }
        }
        TreePathPalindromeSubsequence x(labels,edges);
        int maximum=0;
        for (int s=0;s<n;++s) {
            std::vector<int> q{s}, prev(n,-1); prev[s]=s;
            for (std::size_t i=0;i<q.size();++i) for (int v:g[q[i]]) if (prev[v]<0) {
                prev[v]=q[i]; q.push_back(v);
            }
            for (int t=0;t<n;++t) {
                std::vector<int> path{t};
                while (path.back()!=s) path.push_back(prev[path.back()]);
                std::reverse(path.begin(),path.end());
                std::vector<int> sub;
                int best=0;
                for (int mask=1;mask<(1<<path.size());++mask) {
                    sub.clear();
                    for (std::size_t i=0;i<path.size();++i) if (mask>>i&1) sub.push_back(labels[path[i]]);
                    if (static_cast<int>(sub.size())>best && std::equal(sub.begin(),sub.end(),sub.rbegin()))
                        best=static_cast<int>(sub.size());
                }
                maximum=std::max(maximum,best);
                assert(x.length(s,t)==best);
                const auto got=x.subsequence(s,t);
                assert(static_cast<int>(got.size())==best);
                auto path_it=path.begin();
                for (int i=0;i<best;++i) {
                    const int v=got[i];
                    path_it=std::find(path_it,path.end(),v);
                    assert(path_it!=path.end() && labels[v]==labels[got[best-1-i]]);
                    ++path_it;
                }
            }
        }
        assert(x.maximum_length()==maximum);
    }
    assert(TreePathPalindromeSubsequence(std::string("abaca"),std::vector<E>{ {0,1},{0,2},{2,3},{3,4} }).maximum_length()==3);
    assert(TreePathPalindromeSubsequence(std::string("caabadedb"),
        std::vector<E>{ {0,1},{1,2},{1,3},{0,4},{4,5},{4,6},{4,7},{7,8} }).maximum_length()==5);
    constexpr int n=2000;
    std::vector<E> line;
    for(int v=1;v<n;++v) line.emplace_back(v-1,v);
    const TreePathPalindromeSubsequence chain(std::vector<int>(n,7),line);
    assert(chain.maximum_length()==n && chain.subsequence(n-1,0).size()==n);
    try {
        TreePathPalindromeSubsequence bad(std::vector<int>(3),std::vector<E>{ {0,1},{1,0} });
        assert(false);
    } catch (const std::invalid_argument&) {}
}
