#pragma once
#include <string>
#include <vector>
#include <curl/curl.h>

class IPTVLoader {
private:
    static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
        userp->append((char*)contents, size * nmemb);
        return size * nmemb;
    }

public:
    static std::string downloadUrl(const std::string& url) {
        CURL* curl = curl_easy_init();
        if (!curl) return "";

        std::string readBuffer;
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

        CURLcode res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) return "";
        return readBuffer;
    }

    static std::string getXtreamPlaylistUrl(const std::string& baseUrl, const std::string& username, const std::string& password) {
        // Xtream Codes API link for M3U playlist download
        std::string base = baseUrl;
        if (!base.empty() && base.back() == '/') {
            base.pop_back();
        }
        return base + "/get.php?username=" + username + "&password=" + password + "&type=m3u_plus&output=mpegts";
    }
};
