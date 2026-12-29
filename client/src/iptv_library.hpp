#pragma once
#include <string>
#include <vector>
#include <fstream>
#include "m3u_parser.hpp"

class IPTVLibrary {
private:
    std::vector<IPTVItem> items;
    std::string currentPlaylistPath;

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

    std::vector<std::string> getGroups() const {
        std::vector<std::string> groups;
        for (const auto& item : items) {
            if (!item.groupTitle.empty()) {
                bool found = false;
                for (const auto& g : groups) {
                    if (g == item.groupTitle) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    groups.push_back(item.groupTitle);
                }
            }
        }
        return groups;
    }

    std::vector<IPTVItem> getItemsByGroup(const std::string& group) const {
        std::vector<IPTVItem> filtered;
        for (const auto& item : items) {
            if (item.groupTitle == group) {
                filtered.push_back(item);
            }
        }
        return filtered;
    }
};
