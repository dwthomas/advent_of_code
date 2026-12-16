#include <iostream>
#include <array>
#include <chrono>
#include <boost/unordered/unordered_flat_map.hpp>

inline std::array<std::pair<int, int>, 3> sort3(boost::unordered_flat_map<int, int>::iterator& it){
    const auto a = *it++;
    const auto b = *it++;
    const auto c = *it++;
    
    if (a.second >= b.second && b.second >= c.second){
        return {a, b, c};
    }
    else if (b.second >= a.second && a.second >= c.second){
        return {b, a, c};
    }
    else if (a.second >= c.second && c.second >= b.second){
        return {a, c, b};
    }
    else if (c.second >= a.second && a.second >= b.second){
        return {c, a, b};
    }
    else if (b.second >= c.second && c.second >= a.second){
        return {b, c, a};
    }
    else{
        return {c, b, a};
    }
}

int main() {
    const auto start = std::chrono::steady_clock::now();
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int value;
    boost::unordered_flat_map<int, int> counts;
    while (std::cin >> value) {
        ++counts[value];
    }

    const auto processingStart = std::chrono::steady_clock::now();
    auto it = counts.begin();
    auto best3 = sort3(it);


    
    while(it != counts.end()){
        auto count = *it++;
        if (count.second <= best3[2].second){
            continue;
        }
        best3[2] = count;
        for (int i = 2; i > 0; i--){
            if (best3[i].second > best3[i-1].second){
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
    std::cout << prod << "\n";

    const auto elapsed = std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - start);
    std::cerr << "Non-I/O processing time: " << processingElapsed.count() << " ms\n";
    std::cerr << "Runtime: " << elapsed.count() << " ms\n";
}
