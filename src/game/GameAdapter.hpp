#pragma once
#include "core/Bookmark.hpp"
#include <optional>
#include <string>

namespace wb {
struct PlayerSnapshot { double x{},y{},z{}; Dimension dimension{Dimension::Unknown}; std::string worldId; };
// The public Preloader SDK surface inspected for this starter does not expose a verified
// player/world accessor. Keep this adapter unavailable rather than guessing game symbols.
class GameAdapter {
public:
    static std::optional<PlayerSnapshot> currentPlayer();
    static constexpr bool available() noexcept { return false; }
};
}
