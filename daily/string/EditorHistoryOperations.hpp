#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditorHistoryOperations.hpp
// https://28q.github.io/eezCPLibrary/daily/string/EditorHistoryOperations.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <list>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct EndEditBudget {std::size_t drop,append,neutral_pairs,empty_backspaces;};
// Optional empty-buffer backspace; neutral pairs append a byte and immediately erase it.
inline std::optional<EndEditBudget> exact_end_edit_budget(std::string_view p,std::string_view q,
        std::size_t k,bool empty_backspace=true){
    std::size_t h=0;while(h<p.size()&&h<q.size()&&p[h]==q[h])++h;
    const auto d=p.size()-h,a=q.size()-h;
    if(d>k||a>k-d)return std::nullopt;
    auto left=k-d-a;
    if(!(left%2))return EndEditBudget{d,a,left/2,0};
    if(!empty_backspace||p.size()>k||q.size()>k-p.size())return std::nullopt;
    return EndEditBudget{p.size(),q.size(),0,k-p.size()-q.size()};
}
class CopyAppendHistory {
    struct Step{std::uint64_t end,source;bool reversed;};
    std::string base_;std::vector<Step> steps_;
public:
    explicit CopyAppendHistory(std::string_view base):base_(base){}
    std::uint64_t size()const{return steps_.empty()?base_.size():steps_.back().end;}
    // Append a snapshot of current [l,r). Existing positions never change.
    void append(std::uint64_t l,std::uint64_t r,bool reverse=false){
        if(l>r||r>size())throw std::out_of_range("copy interval");
        if(l==r)return;
        auto n=size(),len=r-l;
        if(len>std::numeric_limits<std::uint64_t>::max()-n)throw std::overflow_error("copy log length");
        steps_.push_back({n+len,l,reverse});
    }
    std::optional<std::size_t> origin(std::uint64_t i)const{
        if(i>=size())return std::nullopt;
        while(i>=base_.size()){
            auto it=std::upper_bound(steps_.begin(),steps_.end(),i,[](auto x,const Step& s){return x<s.end;});
            const auto before=it==steps_.begin()?std::uint64_t(base_.size()):(it-1)->end;
            const auto off=it->reversed?it->end-i-1:i-before;
            i=it->source+off;
        }return std::size_t(i);
    }
    std::optional<char> at(std::uint64_t i)const{auto p=origin(i);if(!p)return std::nullopt;return base_[*p];}
};
class UndoCommandEditor {
    struct Node{char c=0;std::size_t depth=0;std::vector<std::size_t> up;};
    std::vector<Node> nodes_{Node{}};std::vector<std::size_t> versions_{0};
public:
    std::size_t commands()const{return versions_.size()-1;}
    std::size_t size()const{return nodes_[versions_.back()].depth;}
    void type(char c){
        const auto u=versions_.back(),v=nodes_.size();
        Node x{c,nodes_[u].depth+1,{u}};
        for(int j=1;j<std::bit_width(x.depth);++j)x.up.push_back(nodes_[x.up.back()].up[j-1]);
        nodes_.push_back(std::move(x));versions_.push_back(v);
    }
    // Undo the last t commands, counting BOTH type and prior undo commands. This itself is a command.
    void undo(std::size_t t){if(t>commands())throw std::out_of_range("undo count");const auto u=versions_[commands()-t];versions_.push_back(u);}
    std::optional<char> at(std::size_t i)const{
        if(i>=size())return std::nullopt;
        auto u=versions_.back(),delta=size()-i-1;for(unsigned j=0;delta;++j,delta>>=1)if(delta&1)u=nodes_[u].up[j];
        return nodes_[u].c;
    }
};
struct PrinterKey {char op,byte;}; // '+' types byte; '-' removes the last byte; '!' prints.
inline std::vector<PrinterKey> print_all_words(const std::vector<std::string_view>& words){
    struct Node{std::map<unsigned char,std::size_t> kids;std::size_t prints=0;bool last=false;};
    std::vector<Node> trie(1);std::string_view deepest;
    for(auto s:words){if(s.size()>deepest.size())deepest=s;std::size_t u=0;
        for(unsigned char c:s){auto it=trie[u].kids.find(c);if(it!=trie[u].kids.end())u=it->second;
            else{auto v=trie.size();trie[u].kids.emplace(c,v);trie.emplace_back();u=v;}}++trie[u].prints;}
    std::size_t u=0;trie[u].last=true;for(unsigned char c:deepest){u=trie[u].kids.at(c);trie[u].last=true;}
    struct Event{std::size_t node;char c;bool exit;};std::vector<Event> work{{0,0,false}};std::vector<PrinterKey> out;
    while(!work.empty()){auto e=work.back();work.pop_back();const auto& node=trie[e.node];
        if(e.exit){out.push_back({'-',0});continue;}
        if(e.node)out.push_back({'+',e.c});
        for(std::size_t j=0;j<node.prints;++j)out.push_back({'!',0});
        if(e.node&&!node.last)work.push_back({e.node,0,true});
        for(auto [c,v]:node.kids)if(trie[v].last)work.push_back({v,static_cast<char>(c),false});
        for(auto it=node.kids.rbegin();it!=node.kids.rend();++it)if(!trie[it->second].last)work.push_back({it->second,static_cast<char>(it->first),false});
    }return out;
}
inline std::string home_end_editor(std::string_view keys,char home='[',char end=']') {
    if(home==end)throw std::invalid_argument("equal controls");
    std::list<char> text;auto cursor=text.end();
    for(char c:keys)if(c==home)cursor=text.begin();else if(c==end)cursor=text.end();else text.insert(cursor,c);
    return {text.begin(),text.end()};
}
inline std::string reversal_key_editor(std::string_view keys,char reverse_key='i'){
    bool flipped=false;std::deque<char> s;for(char c:keys)if(c==reverse_key)flipped=!flipped;else if(flipped)s.push_front(c);else s.push_back(c);
    if(flipped)return {s.rbegin(),s.rend()};
    return {s.begin(),s.end()};
}
} // namespace eez::daily
