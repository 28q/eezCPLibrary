#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeachOneSharedLanguage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TeachOneSharedLanguage.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SharedLanguagePlan{std::optional<std::size_t> language;std::vector<std::size_t> teach;};
inline std::optional<SharedLanguagePlan> teach_one_shared_language(std::size_t languages,std::span<const std::vector<std::size_t>> known,std::span<const std::pair<std::size_t,std::size_t>> friends_){
    std::vector<std::vector<std::size_t>> a(known.begin(),known.end());for(auto&v:a){for(auto x:v)if(x>=languages)throw std::out_of_range("language");std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());}
    std::vector<bool> need(a.size());for(auto [u,v]:friends_){if(u>=a.size()||v>=a.size())throw std::out_of_range("friend");
        std::size_t i=0,j=0;while(i<a[u].size()&&j<a[v].size()&&a[u][i]!=a[v][j]){if(a[u][i]<a[v][j])++i;else ++j;}if(i==a[u].size()||j==a[v].size()){need[u]=true;need[v]=true;}}
    if(std::none_of(need.begin(),need.end(),[](bool x){return x;}))return SharedLanguagePlan{};
    if(!languages)return std::nullopt;
    std::vector<std::size_t> count(languages);for(std::size_t i=0;i<a.size();++i)if(need[i])for(auto x:a[i])++count[x];
    auto lang=std::size_t(std::max_element(count.begin(),count.end())-count.begin());SharedLanguagePlan out{lang,{}};for(std::size_t i=0;i<a.size();++i)if(need[i]&&!std::binary_search(a[i].begin(),a[i].end(),lang))out.teach.push_back(i);return out;
}
} // namespace eez::daily
