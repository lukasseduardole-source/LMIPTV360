#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cctype>
#include "m3u_parser.hpp"

enum class MainCategory {
    LIVE_TV,
    MOVIES,
    SERIES,
    UNKNOWN
};

class IPTVLibrary {
private:
    std::vector<IPTVItem> items;
    std::string currentPlaylistPath;

    static std::string toLower(const std::string& str) {
        std::string lower = str;
        std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        return lower;
    }

public:
    bool loadFromFile(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) return false;

        std::string content((std::istreambuf_iterator<char>(file)),
                             std::istreambuf_iterator<char>());
        file.close();

        items = M3UParser::parse(content);
        currentPlaylistPath = filepath;
        return !items.empty();
    }

    bool loadFromString(const std::string& content) {
        items = M3UParser::parse(content);
        return !items.empty();
    }

    const std::vector<IPTVItem>& getItems() const {
        return items;
    }

    static MainCategory classifyItem(const IPTVItem& item) {
        std::string g = toLower(item.groupTitle);
        std::string t = toLower(item.title);

        // Heuristics for Series
        if (g.find("serie") != std::string::npos || 
            g.find("series") != std::string::npos || 
            t.find("s0") != std::string::npos || 
            t.find("season") != std::string::npos || 
            t.find("temporada") != std::string::npos) {
            return MainCategory::SERIES;
        }

        // Heuristics for Movies
        if (item.isMovie || 
            g.find("filme") != std::string::npos || 
            g.find("movie") != std::string::npos || 
            g.find("vod") != std::string::npos || 
            g.find("lancamento") != std::string::npos) {
            return MainCategory::MOVIES;
        }

        // Otherwise Live TV / Channels
        return MainCategory::LIVE_TV;
    }

    std::vector<IPTVItem> getItemsByMainCategory(MainCategory cat) const {
        std::vector<IPTVItem> filtered;
        for (const auto& item : items) {
            if (classifyItem(item) == cat) {
                filtered.push_back(item);
            }
        }
        return filtered;
    }

    std::vector<IPTVItem> searchInCategory(MainCategory cat, const std::string& query) const {
        std::vector<IPTVItem> results;
        std::string q = toLower(query);
        auto catItems = getItemsByMainCategory(cat);
        
        for (const auto& item : catItems) {
            if (toLower(item.title).find(q) != std::string::npos) {
                results.push_back(item);
            }
        }
        return results;
    }

    std::vector<std::string> getSubGroups(MainCategory cat) const {
        std::vector<std::string> groups;
        groups.push_back("TODOS"); // Virtual "ALL" group requested by user
        
        auto catItems = getItemsByMainCategory(cat);
        for (const auto& item : catItems) {
            std::string g = item.groupTitle.empty() ? "Outros" : item.groupTitle;
            if (std::find(groups.begin(), groups.end(), g) == groups.end()) {
                groups.push_back(g);
            }
        }
        return groups;
    }

    std::vector<IPTVItem> getItemsBySubGroup(MainCategory cat, const std::string& subgroup) const {
        if (subgroup == "TODOS") {
            return getItemsByMainCategory(cat);
        }
        std::vector<IPTVItem> filtered;
        auto catItems = getItemsByMainCategory(cat);
        for (const auto& item : catItems) {
            std::string g = item.groupTitle.empty() ? "Outros" : item.groupTitle;
            if (g == subgroup) {
                filtered.push_back(item);
            }
        }
        return filtered;
    }
};
