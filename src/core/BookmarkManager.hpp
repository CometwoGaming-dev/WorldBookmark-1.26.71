#pragma once
#include "core/Bookmark.hpp"
#include "storage/BookmarkStorage.hpp"
#include <mutex>
#include <optional>
#include <vector>

namespace wb {
class BookmarkManager {
public:
    explicit BookmarkManager(BookmarkStorage storage);
    bool load(std::string& error);
    bool add(Bookmark bookmark, std::string& error);
    bool update(const Bookmark& bookmark, std::string& error);
    bool erase(const std::string& id, std::string& error);
    std::vector<Bookmark> list(const std::string& worldId, const std::string& query = {}) const;
    bool replaceAll(std::vector<Bookmark> values, std::string& error);
private:
    bool persist(std::string& error) const;
    BookmarkStorage storage_; mutable std::mutex mutex_; std::vector<Bookmark> items_;
};
}
