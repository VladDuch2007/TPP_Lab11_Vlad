#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iterator>
#include <numeric>
#include <optional>
#include <ranges>
#include <vector>

namespace lab11vlad {
// Part 1 / variant 8: copy_if creates a new collection; source is unchanged.
inline std::vector<int> oddOnly(const std::vector<int>& source) {
    std::vector<int> result;
    std::copy_if(source.begin(),source.end(),std::back_inserter(result),
                 [](int x){ return x % 2 != 0; });
    return result;
}

// Part 2 / variant 8: exponent is a parameter stored by a reusable functor.
struct Power {
    unsigned exponent;
    long long operator()(int value) const {
        long long result=1;
        for(unsigned n=0;n<exponent;++n) result*=value;
        return result;
    }
};
inline std::vector<long long> powerFunctor(const std::vector<int>& a,unsigned p) {
    std::vector<long long> result(a.size());
    std::transform(a.begin(),a.end(),result.begin(),Power{p});
    return result;
}
inline std::vector<long long> powerLambda(const std::vector<int>& a,unsigned p) {
    std::vector<long long> result(a.size());
    std::transform(a.begin(),a.end(),result.begin(),[p](int x){
        long long value=1;
        for(unsigned n=0;n<p;++n) value*=x;
        return value;
    });
    return result;
}

// Part 3 / variant 8: sort only a copy, never mutate source.
inline std::vector<int> sortedCopy(const std::vector<int>& source) {
    auto copy=source;
    std::sort(copy.begin(),copy.end());
    return copy;
}

struct SumCount{ long double sum=0; std::size_t count=0; };
// Part 4 / variant 8: filter -> widened absolute values -> accumulate.
// Casting to int64_t BEFORE negation also handles INT_MIN.
inline std::optional<double> negativeAbsoluteAverageClassic(const std::vector<int>& a){
    std::vector<int> selected;
    std::copy_if(a.begin(),a.end(),std::back_inserter(selected),
                 [](int x){return x<0;});
    std::vector<std::int64_t> absValues(selected.size());
    std::transform(selected.begin(),selected.end(),absValues.begin(),
                   [](int x){return -static_cast<std::int64_t>(x);});
    auto stats=std::accumulate(absValues.begin(),absValues.end(),SumCount{},
        [](SumCount s,std::int64_t x){ s.sum+=x; ++s.count; return s; });
    if(stats.count==0) return std::nullopt;
    return static_cast<double>(stats.sum/static_cast<long double>(stats.count));
}
inline std::optional<double> negativeAbsoluteAverageRanges(const std::vector<int>& a){
    // The views are lazy: filter and transform run during accumulate, not at construction.
    auto view=a | std::views::filter([](int x){return x<0;})
                | std::views::transform([](int x){return -static_cast<std::int64_t>(x);});
    auto stats=std::accumulate(view.begin(),view.end(),SumCount{},
        [](SumCount s,std::int64_t x){s.sum+=x; ++s.count; return s;});
    if(stats.count==0) return std::nullopt;
    return static_cast<double>(stats.sum/static_cast<long double>(stats.count));
}
}
