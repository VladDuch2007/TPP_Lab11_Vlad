#include <algorithm>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <optional>
#include <ranges>
#include <vector>

// Part 5.1: remove_if only moves the logical end; erase changes vector.size().
void errorOne() {
    std::vector<int> original{1,-2,3,-4,5};
    auto wrong = original;
    const auto newEnd = std::remove_if(wrong.begin(), wrong.end(),
                                       [](int x){ return x < 0; });
    std::cout << "5.1 original algorithm: physical size=" << wrong.size()
              << ", logical size=" << std::distance(wrong.begin(),newEnd) << '\n';
    auto fixed = original;
    fixed.erase(std::remove_if(fixed.begin(), fixed.end(),
                               [](int x){ return x < 0; }), fixed.end());
    std::cout << "5.1 corrected size=" << fixed.size() << " values:";
    for (int x : fixed) std::cout << ' ' << x;
    std::cout << '\n';
}

// Part 5.2: [k] freezes a copy; [&k] sees the modified variable.
void errorTwo() {
    int k = 2;
    auto byValue = [k](int x){ return x * k; };
    auto byRef = [&k](int x){ return x * k; };
    k = 10;
    std::cout << "5.2 value=" << byValue(3) << " reference=" << byRef(3) << '\n';
}

// Part 5.3: a temporary vector is destroyed after the full expression.
// std::ranges::max_element(make()) returns std::ranges::dangling for an rvalue vector.
// The fixed version owns the vector while its iterator is being used.
std::vector<int> make() { return {3,1,4}; }
void errorThree() {
    const auto values = make();
    const auto it = std::ranges::max_element(values);
    if (it != values.end())
        std::cout << "5.3 maximum=" << *it << '\n';
}

struct Summary { double sum=0.0; std::size_t count=0; };
// Part 5.4: filter_view may have no const begin(). R&& accepts both views and vectors.
// std::optional explicitly marks an undefined mean for empty ranges.
template <std::ranges::input_range R>
std::optional<double> average(R&& range) {
    // std::accumulate is suitable for the common-iterator ranges used here.
    const auto stats = std::accumulate(std::ranges::begin(range), std::ranges::end(range),
        Summary{}, [](Summary s, auto x) {
            s.sum += static_cast<double>(x);
            ++s.count;
            return s;
        });
    if (stats.count == 0) return std::nullopt;
    return stats.sum / static_cast<double>(stats.count);
}
void errorFour() {
    auto range = std::views::iota(1,31)
        | std::views::filter([](int x){ return x % 3 == 0; })
        | std::views::transform([](int x){ return x * x; });
    const auto result = average(range);
    auto empty = std::views::iota(1,5)
        | std::views::filter([](int x){ return x > 10; });
    const auto emptyResult = average(empty);
    std::cout << "5.4 average=";
    if (result) std::cout << *result; else std::cout << "undefined";
    std::cout << " empty=" << (emptyResult ? "unexpected" : "nullopt") << '\n';
}
int main() {
    errorOne(); errorTwo(); errorThree(); errorFour();
}
