#pragma once
#include <string>
#include <vector>
#include <sstream>
#include "net.hpp"

struct IPTVItem {
    std::string title;
    std::string url;
    std::string groupTitle;
    std::string tvgLogo;
    std::string tvgId;
    bool isMovie = false;
};

class M3UParser {
public:
    static std::vector<IPTVItem> parse(const std::string& content) {
        std::vector<IPTVItem> items;
        std::istringstream stream(content);
        std::string line;
        
        IPTVItem currentItem;
        bool hasExtinf = false;

        while (std::getline(stream, line)) {
            // Trim carriage return if present
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            if (line.rfind("#EXTINF:", 0) == 0) {
                hasExtinf = true;
                currentItem = IPTVItem();
                
                // Parse attributes
                currentItem.groupTitle = extractAttr(line, "group-title");
                currentItem.tvgLogo = extractAttr(line, "tvg-logo");
                currentItem.tvgId = extractAttr(line, "tvg-id");

                // Title is after the last comma
                size_t comma = line.find_last_of(',');
                if (comma != std::string::npos && comma + 1 < line.size()) {
                    currentItem.title = line.substr(comma + 1);
                }
            } else if (!line.empty() && line[0] != '#' && hasExtinf) {
                currentItem.url = line;
                // Simple heuristic: if group contains "Filme" or "Movie", mark as movie
                if (currentItem.groupTitle.find("Filme") != std::string::npos ||
                    currentItem.groupTitle.find("Movie") != std::string::npos ||
                    currentItem.groupTitle.find("VOD") != std::string::npos) {
                    currentItem.isMovie = true;
                }
                items.push_back(currentItem);
                hasExtinf = false;
            }
        }
        return items;
    }

private:
    static std::string extractAttr(const std::string& line, const std::string& attr) {
        std::string search = attr + "=\"";
        size_t pos = line.find(search);
        if (pos == std::string::npos) {
            // Try single quotes or no quotes
            search = attr + "='";
            pos = line.find(search);
            if (pos == std::string::npos) return "";
            size_t end = line.find('\'', pos + search.size());
            if (end == std::string::npos) return "";
            return line.substr(pos + search.size(), end - (pos + search.size()));
        }
        size_t end = line.find('"', pos + search.size());
        if (end == std::string::npos) return "";
        return line.substr(pos + search.size(), end - (pos + search.size()));
    }
};
