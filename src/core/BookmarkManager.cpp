#include "core/BookmarkManager.hpp"
#include <algorithm>
#include <chrono>
#include <random>

namespace wb {
static std::int64_t nowMs(){return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();}
static std::string makeId(){static std::mt19937_64 rng{std::random_device{}()}; return std::to_string(nowMs())+"-"+std::to_string(rng());}
BookmarkManager::BookmarkManager(BookmarkStorage storage):storage_(std::move(storage)){}
bool BookmarkManager::load(std::string& error){std::lock_guard lock(mutex_);return storage_.load(items_,error);}
bool BookmarkManager::persist(std::string& error)const{return storage_.save(items_,error);}
bool BookmarkManager::add(Bookmark b,std::string& error){std::lock_guard lock(mutex_);if(b.worldId.empty()||b.name.empty()){error="World ID and bookmark name are required";return false;}if(b.id.empty())b.id=makeId();b.createdAt=b.updatedAt=nowMs();items_.push_back(std::move(b));if(!persist(error)){items_.pop_back();return false;}return true;}
bool BookmarkManager::update(const Bookmark& b,std::string& error){std::lock_guard lock(mutex_);auto it=std::find_if(items_.begin(),items_.end(),[&](const auto& x){return x.id==b.id;});if(it==items_.end()){error="Bookmark not found";return false;}auto old=*it;auto next=b;next.createdAt=old.createdAt;next.updatedAt=nowMs();*it=std::move(next);if(!persist(error)){*it=std::move(old);return false;}return true;}
bool BookmarkManager::erase(const std::string& id,std::string& error){std::lock_guard lock(mutex_);auto it=std::find_if(items_.begin(),items_.end(),[&](const auto& x){return x.id==id;});if(it==items_.end()){error="Bookmark not found";return false;}auto old=*it;auto index=std::distance(items_.begin(),it);items_.erase(it);if(!persist(error)){items_.insert(items_.begin()+index,std::move(old));return false;}return true;}
std::vector<Bookmark> BookmarkManager::list(const std::string& worldId,const std::string& query)const{std::lock_guard lock(mutex_);std::vector<Bookmark> out;for(const auto& b:items_){if(b.worldId!=worldId)continue;if(!query.empty()&&b.name.find(query)==std::string::npos)continue;out.push_back(b);}return out;}
bool BookmarkManager::replaceAll(std::vector<Bookmark> values,std::string& error){std::lock_guard lock(mutex_);auto old=items_;items_=std::move(values);if(!persist(error)){items_=std::move(old);return false;}return true;}
}
