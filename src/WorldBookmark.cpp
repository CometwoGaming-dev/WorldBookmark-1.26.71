#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

#include "core/BookmarkManager.hpp"

namespace {
class WorldBookmarkMod {
public:
    static WorldBookmarkMod& instance() {
        static WorldBookmarkMod mod;
        return mod;
    }

    bool load(pl::mod::ModContext& context) {
        mModId = context.id();
        mConfigDir = context.configDir();

        std::error_code ec;
        std::filesystem::create_directories(mConfigDir, ec);
        if (ec) return false;

        mManager = std::make_unique<wb::BookmarkManager>(
            wb::BookmarkStorage(mConfigDir / "bookmarks.json"));
        std::string error;
        if (!mManager->load(error)) {
            mManager.reset();
            return false;
        }

        mDraft = {
            {"world_id", "default-world"},
            {"bookmark_name", ""},
            {"description", ""},
            {"category", "General"},
            {"x", "0"},
            {"y", "0"},
            {"z", "0"},
            {"dimension", "overworld"}
        };
        return true;
    }

    bool enable(pl::mod::ModContext&) {
        using pl::modmenu::ConfigType;
        const bool registered = pl::modmenu::ModuleBuilder("world_bookmark_main", "World Bookmark")
            .modId(mModId)
            .description("Save and manage named coordinates for each Minecraft world. Coordinates and world ID are manual in this development build.")
            .defaultEnabled(true)
            .config("world_id", "World ID", ConfigType::Text, "default-world")
            .config("bookmark_name", "Bookmark name", ConfigType::Text, "")
            .config("description", "Description", ConfigType::Text, "")
            .config("category", "Category", ConfigType::Text, "General")
            .config("x", "X coordinate", ConfigType::Text, "0")
            .config("y", "Y coordinate", ConfigType::Text, "0")
            .config("z", "Z coordinate", ConfigType::Text, "0")
            .config("dimension", "Dimension (overworld/nether/end)", ConfigType::Text, "overworld")
            .config("save_bookmark", "Save bookmark", ConfigType::Button, "Save")
            .onConfigChanged([this](std::string_view, std::string_view key, std::string_view value) {
                onConfigChanged(key, value);
            })
            .registerModule();
        return registered;
    }

    bool disable(pl::mod::ModContext&) {
        pl::modmenu::unregisterModule("world_bookmark_main");
        return true;
    }

    bool unload(pl::mod::ModContext&) {
        mManager.reset();
        return true;
    }

private:
    void onConfigChanged(std::string_view key, std::string_view value) {
        std::lock_guard lock(mMutex);
        mDraft[std::string(key)] = std::string(value);
        if (key != "save_bookmark" || !mManager) return;

        try {
            wb::Bookmark bookmark;
            bookmark.worldId = mDraft["world_id"];
            bookmark.name = mDraft["bookmark_name"];
            bookmark.description = mDraft["description"];
            bookmark.category = mDraft["category"];
            bookmark.x = std::stod(mDraft["x"]);
            bookmark.y = std::stod(mDraft["y"]);
            bookmark.z = std::stod(mDraft["z"]);

            const auto& dimension = mDraft["dimension"];
            if (dimension == "nether") bookmark.dimension = wb::Dimension::Nether;
            else if (dimension == "end") bookmark.dimension = wb::Dimension::End;
            else if (dimension == "overworld") bookmark.dimension = wb::Dimension::Overworld;
            else bookmark.dimension = wb::Dimension::Unknown;

            std::string error;
            mManager->add(std::move(bookmark), error);
        } catch (...) {
            // Invalid user-entered coordinates are ignored; no game state is changed.
        }
    }

    std::string mModId;
    std::filesystem::path mConfigDir;
    std::unique_ptr<wb::BookmarkManager> mManager;
    std::mutex mMutex;
    std::unordered_map<std::string, std::string> mDraft;
};
}

PL_REGISTER_MOD(WorldBookmarkMod, WorldBookmarkMod::instance())
