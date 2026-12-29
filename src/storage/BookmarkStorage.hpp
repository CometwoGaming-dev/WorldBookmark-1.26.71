#pragma once
#include "core/Bookmark.hpp"
#include <filesystem>
#include <optional>
#include <vector>

namespace wb {
class BookmarkStorage {
public:
    explicit BookmarkStorage(std::filesystem::path file);
    bool load(std::vector<Bookmark>& out, std::string& error) const;
    bool save(const std::vector<Bookmark>& bookmarks, std::string& error) const;
    bool exportTo(const std::filesystem::path& destination, const std::vector<Bookmark>& bookmarks, std::string& error) const;
    bool importFrom(const std::filesystem::path& source, std::vector<Bookmark>& out, std::string& error) const;
private:
    std::filesystem::path file_;
};
}
