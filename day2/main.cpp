#include <cstdint>
#include <array>
#include <algorithm>
#include <charconv>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <stdexcept>
#include <type_traits>
#include <vector>

enum class Color : std::int8_t {
    red,
    orange,
    yellow,
    green,
    blue,
    violet,
};

constexpr std::array<Color, 6> pattern{
    Color::red,
    Color::orange,
    Color::yellow,
    Color::green,
    Color::blue,
    Color::violet,
};

constexpr auto calculate_distances() {
    constexpr auto pattern_size = pattern.size();
    std::array<std::array<std::uint8_t, pattern_size>, pattern_size> distances{};
    for (std::size_t i = 0; i < pattern_size; ++i) {
        for (std::size_t j = 0; j < pattern_size; ++j) {
            const auto distance = (j + pattern_size - i) % pattern_size;
            distances.data()[i].data()[j] = static_cast<std::uint8_t>(
                distance == 0 ? pattern_size : distance);
        }
    }
    return distances;
}

constexpr auto distances = calculate_distances();
static_assert(distances[0][0] == pattern.size());
static_assert(distances[5][0] == 1);

template <std::size_t Depth>
struct DistanceTable {
    using type = std::array<typename DistanceTable<Depth - 1>::type, pattern.size()>;
};

template <>
struct DistanceTable<1> {
    using type = std::array<std::uint8_t, pattern.size()>;
};

template <typename Destination, typename Source>
constexpr void add_to_leaves(
    Destination& destination,
    const Source& source,
    std::uint8_t offset) {
    if constexpr (std::is_same_v<Source, std::uint8_t>) {
        destination = static_cast<std::uint8_t>(source + offset);
    } else {
        for (std::size_t i = 0; i < pattern.size(); ++i) {
            add_to_leaves(destination.data()[i], source.data()[i], offset);
        }
    }
}

template <std::size_t PreviousDepth>
constexpr auto extend_distance_table(const typename DistanceTable<PreviousDepth>::type& previous) {
    static_assert(PreviousDepth >= 2 && PreviousDepth < 8);
    typename DistanceTable<PreviousDepth + 1>::type table{};
    for (std::size_t i = 0; i < pattern.size(); ++i) {
        for (std::size_t j = 0; j < pattern.size(); ++j) {
            add_to_leaves(
                table.data()[i].data()[j],
                previous.data()[j],
                distances.data()[i].data()[j]);
        }
    }
    return table;
}

constexpr auto distances_3 = extend_distance_table<2>(distances);
constexpr auto distances_4 = extend_distance_table<3>(distances_3);
constexpr auto distances_5 = extend_distance_table<4>(distances_4);
constexpr auto distances_6 = extend_distance_table<5>(distances_5);
constexpr auto distances_7 = extend_distance_table<6>(distances_6);
static_assert(distances_3[0][1][2] == distances[0][1] + distances[1][2]);

inline bool read_input(std::istream& input, std::vector<std::int8_t>& sequence) {
    char character;
    while (input >> character) {
        Color color;
        switch (character) {
        case 'r':
            color = Color::red;
            break;
        case 'o':
            color = Color::orange;
            break;
        case 'y':
            color = Color::yellow;
            break;
        case 'g':
            color = Color::green;
            break;
        case 'b':
            color = Color::blue;
            break;
        case 'v':
            color = Color::violet;
            break;
        default:
            return false;
        }
        sequence.push_back(static_cast<std::int8_t>(color));
    }
    return true;
}

template <typename Table>
std::uint64_t lookup_path_distance(
    const Table& table,
    const std::vector<std::int8_t>& sequence,
    std::size_t position) {
    if constexpr (std::is_same_v<Table, std::uint8_t>) {
        return table;
    } else {
        const auto color_index = static_cast<std::size_t>(sequence[position]);
        return lookup_path_distance(table[color_index], sequence, position + 1);
    }
}

std::uint64_t lookup_chunk_distance(
    std::size_t chunk_depth,
    const std::vector<std::int8_t>& sequence,
    std::size_t start) {
    switch (chunk_depth) {
    case 2: return lookup_path_distance(distances, sequence, start);
    case 3: return lookup_path_distance(distances_3, sequence, start);
    case 4: return lookup_path_distance(distances_4, sequence, start);
    case 5: return lookup_path_distance(distances_5, sequence, start);
    case 6: return lookup_path_distance(distances_6, sequence, start);
    case 7: return lookup_path_distance(distances_7, sequence, start);
    default: throw std::logic_error("Unsupported chunk depth");
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <depth: 2-7>\n";
        return 1;
    }

    const std::string_view argument{argv[1]};
    std::size_t depth = 0;
    const auto [end, error] = std::from_chars(
        argument.data(), argument.data() + argument.size(), depth);
    if (error != std::errc{} || end != argument.data() + argument.size() ||
        depth < 2 || depth > 7) {
        std::cerr << "Depth must be between 2 and 7\n";
        return 1;
    }

    std::vector<std::int8_t> sequence;
    const auto input_start = std::chrono::steady_clock::now();
    read_input(std::cin, sequence);
    const auto input_end = std::chrono::steady_clock::now();

    const int sequence_length = static_cast<int>(sequence.size());
    const int chunk_size = static_cast<int>(depth);
    std::uint64_t total_distance = 0;
    const auto processing_start = std::chrono::steady_clock::now();
    if (sequence_length > 0) {
        const auto red_index = static_cast<std::size_t>(Color::red);
        const auto first_color_index = static_cast<std::size_t>(sequence[0]);
        const auto delta = distances[red_index][first_color_index];
        total_distance += delta;
    }

    for (int i = 0; i < sequence_length - 1;) {
        const int remaining = sequence_length - i;
        const int chunk_depth = std::min(chunk_size, remaining);
        const auto delta = lookup_chunk_distance(
            static_cast<std::size_t>(chunk_depth),
            sequence,
            static_cast<std::size_t>(i));
        total_distance += delta;
        i += chunk_depth - 1;
    }
    const auto processing_end = std::chrono::steady_clock::now();

    const auto output_start = std::chrono::steady_clock::now();
    std::cout << total_distance << '\n';
    std::cout.flush();
    const auto output_end = std::chrono::steady_clock::now();

    const auto input_ms = std::chrono::duration<double, std::milli>(input_end - input_start).count();
    const auto processing_ms =
        std::chrono::duration<double, std::milli>(processing_end - processing_start).count();
    const auto output_ms =
        std::chrono::duration<double, std::milli>(output_end - output_start).count();
    std::cerr << std::fixed << std::setprecision(3)
              << "Input I/O: " << input_ms << " ms\n"
              << "Processing: " << processing_ms << " ms\n"
              << "Output I/O: " << output_ms << " ms\n";
}
