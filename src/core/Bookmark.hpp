#pragma once
#include <cstdint>
#include <string>

namespace wb {
enum class Dimension : int { Unknown = -1, Overworld = 0, Nether = 1, End = 2 };

struct Bookmark {
    std::string id;
    std::string worldId;
    std::string name;
    std::string description;
    std::string category{"General"};
    std::string icon{"pin"};
    std::string color{"#4F8CFF"};
    std::string screenshotRef;
    double x{};
    double y{};
    double z{};
    Dimension dimension{Dimension::Unknown};
    std::int64_t createdAt{};
    std::int64_t updatedAt{};
    bool markerEnabled{true};
};
}
