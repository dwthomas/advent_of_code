#include <iostream>
#include <array>
#include <chrono>
#include <string>
#include <boost/unordered/unordered_flat_map.hpp>

struct GreaterEqual {
    bool operator()(int lhs, int rhs) const {
        return lhs >= rhs;
    }
};

struct LessEqual {
    bool operator()(int lhs, int rhs) const {
        return lhs <= rhs;
    }
};

template <typename Ordering = GreaterEqual>
inline std::array<std::pair<int, int>, 3> sort3(
    boost::unordered_flat_map<int, int>::iterator& it) {
    const Ordering ordering{};
    const auto a = *it++;
    const auto b = *it++;
    const auto c = *it++;
    
    if (ordering(a.second, b.second) && ordering(b.second, c.second)){
        return {a, b, c};
    }
    else if (ordering(b.second, a.second) && ordering(a.second, c.second)){
        return {b, a, c};
    }
    else if (ordering(a.second, c.second) && ordering(c.second, b.second)){
        return {a, c, b};
    }
    else if (ordering(c.second, a.second) && ordering(a.second, b.second)){
        return {c, a, b};
    }
    else if (ordering(b.second, c.second) && ordering(c.second, a.second)){
        return {b, c, a};
    }
    else {
        return {c, b, a};
    }
}

template <typename Ordering = GreaterEqual>
inline double run(std::istream& input, std::ostream& output) {
    const Ordering ordering{};
    std::ios::sync_with_stdio(false);
    input.tie(nullptr);

    int value;
    boost::unordered_flat_map<int, int> counts;
    while (input >> value) {
        ++counts[value];
    }

    const auto processingStart = std::chrono::steady_clock::now();
    auto it = counts.begin();
    auto best3 = sort3<Ordering>(it);
    
    while(it != counts.end()){
        auto count = *it++;
        if (ordering(best3[2].second, count.second)){
            continue;
        }
        best3[2] = count;
        for (int i = 2; i > 0; i--){
            if (ordering(best3[i].second, best3[i-1].second) &&
                !ordering(best3[i-1].second, best3[i].second)){
                std::swap(best3[i], best3[i-1]);
            }
        }
    }
    long prod = best3[0].first;
    for (int i = 1; i <3; i++){
        prod *= best3[i].first;
    }
    const auto processingElapsed = std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - processingStart);
    output << prod << "\n";
    return processingElapsed.count();
}

int main(int argc, char* argv[]) {
    const auto start = std::chrono::steady_clock::now();
    double processingMilliseconds;
    if (argc > 1 && std::string(argv[1]) == "--part2") {
        processingMilliseconds = run<LessEqual>(std::cin, std::cout);
    } else {
        processingMilliseconds = run(std::cin, std::cout);
    }
    const auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start);
    std::cerr << "Non-I/O processing time: " << processingMilliseconds << " ms\n";
    std::cerr << "Runtime: " << elapsed.count() << " ms\n";
}
