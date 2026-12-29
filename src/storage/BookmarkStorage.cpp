#include "storage/BookmarkStorage.hpp"
#include <nlohmann/json.hpp>
#include <chrono>
#include <string>
#include <fstream>
#include <system_error>

using json = nlohmann::json;
namespace wb {
static const char* dimensionName(Dimension d) {
    switch (d) { case Dimension::Overworld: return "overworld"; case Dimension::Nether: return "nether"; case Dimension::End: return "end"; default: return "unknown"; }
}
static Dimension parseDimension(const std::string& s) {
    if (s == "overworld") return Dimension::Overworld;
    if (s == "nether") return Dimension::Nether;
    if (s == "end") return Dimension::End;
    return Dimension::Unknown;
}
static json encode(const Bookmark& b) {
    return {{"id",b.id},{"worldId",b.worldId},{"name",b.name},{"description",b.description},
      {"category",b.category},{"icon",b.icon},{"color",b.color},{"screenshotRef",b.screenshotRef},
      {"x",b.x},{"y",b.y},{"z",b.z},{"dimension",dimensionName(b.dimension)},
      {"createdAt",b.createdAt},{"updatedAt",b.updatedAt},{"markerEnabled",b.markerEnabled}};
}
static bool decode(const json& j, Bookmark& b) {
    try {
        b.id=j.at("id").get<std::string>(); b.worldId=j.at("worldId").get<std::string>();
        b.name=j.at("name").get<std::string>(); b.description=j.value("description","");
        b.category=j.value("category","General"); b.icon=j.value("icon","pin");
        b.color=j.value("color","#4F8CFF"); b.screenshotRef=j.value("screenshotRef","");
        b.x=j.at("x").get<double>(); b.y=j.at("y").get<double>(); b.z=j.at("z").get<double>();
        b.dimension=parseDimension(j.value("dimension","unknown"));
        b.createdAt=j.value("createdAt",std::int64_t{}); b.updatedAt=j.value("updatedAt",std::int64_t{});
        b.markerEnabled=j.value("markerEnabled",true); return !b.id.empty() && !b.worldId.empty() && !b.name.empty();
    } catch (...) { return false; }
}
BookmarkStorage::BookmarkStorage(std::filesystem::path file):file_(std::move(file)){}
bool BookmarkStorage::load(std::vector<Bookmark>& out, std::string& error) const {
    out.clear(); if (!std::filesystem::exists(file_)) return true;
    try {
        std::ifstream in(file_); if (!in) { error="Cannot open bookmark database"; return false; }
        json root; in >> root;
        if (!root.is_object() || root.value("schemaVersion",0) != 1 || !root.contains("bookmarks") || !root["bookmarks"].is_array()) { error="Unsupported or corrupted bookmark database"; return false; }
        bool damaged = false;
        for (const auto& item: root["bookmarks"]) {
            Bookmark b;
            if (decode(item,b)) out.push_back(std::move(b));
            else damaged = true;
        }
        if (damaged) {
            // Keep a copy of the original: the next save drops the damaged entries.
            const auto stamp = std::chrono::system_clock::now().time_since_epoch().count();
            auto backup = file_; backup += ".damaged-" + std::to_string(stamp);
            std::error_code ec; std::filesystem::copy_file(file_, backup, ec);
            if (ec) { out.clear(); error="Cannot back up damaged bookmark database: "+ec.message(); return false; }
        }
        return true;
    } catch (const std::exception& e) { error=std::string("Invalid JSON: ")+e.what(); return false; }
}
bool BookmarkStorage::save(const std::vector<Bookmark>& bookmarks, std::string& error) const {
    try {
        std::filesystem::create_directories(file_.parent_path()); json root={{"schemaVersion",1},{"bookmarks",json::array()}};
        for (const auto& b:bookmarks) root["bookmarks"].push_back(encode(b));
        auto temp=file_; temp += ".tmp";
        { std::ofstream out(temp,std::ios::trunc); if (!out) { error="Cannot create temporary database"; return false; } out << root.dump(2); out.flush(); if (!out) { error="Failed writing temporary database"; return false; } }
        // Android/Linux rename replaces the destination atomically. Do not delete the
        // previous database first: that would risk losing it if the second rename failed.
        std::error_code ec; std::filesystem::rename(temp,file_,ec);
        if (ec) { error="Cannot replace bookmark database: "+ec.message(); return false; }
        return true;
    } catch (const std::exception& e) { error=e.what(); return false; }
}
bool BookmarkStorage::exportTo(const std::filesystem::path& destination,const std::vector<Bookmark>& bookmarks,std::string& error) const {
    try { std::filesystem::create_directories(destination.parent_path()); json root={{"schemaVersion",1},{"bookmarks",json::array()}}; for(const auto& b:bookmarks) root["bookmarks"].push_back(encode(b)); std::ofstream out(destination); if(!out){error="Cannot create export file";return false;} out<<root.dump(2); return bool(out); } catch(const std::exception& e){error=e.what();return false;}
}
bool BookmarkStorage::importFrom(const std::filesystem::path& source,std::vector<Bookmark>& out,std::string& error) const {
    auto previous=file_; (void)previous;
    try { std::ifstream in(source); if(!in){error="Cannot open import file";return false;} json root; in>>root; if(!root.is_object()||root.value("schemaVersion",0)!=1||!root.contains("bookmarks")||!root["bookmarks"].is_array()){error="Invalid import format";return false;} std::vector<Bookmark> parsed; for(const auto& item:root["bookmarks"]){Bookmark b;if(!decode(item,b)){error="Import contains an invalid bookmark";return false;}parsed.push_back(std::move(b));} out=std::move(parsed); return true;}catch(const std::exception& e){error=e.what();return false;}
}
}
