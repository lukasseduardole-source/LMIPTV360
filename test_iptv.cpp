#include <iostream>
#include <cassert>
#include "client/src/iptv_library.hpp"

int main() {
    std::string sampleM3U = 
        "#EXTINF:-1 group-title=\"Filmes Acao\",Filme Exemplo 1\n"
        "http://example.com/movie1.ts\n"
        "#EXTINF:-1 group-title=\"Filmes Acao\",Outro Filme 2\n"
        "http://example.com/movie2.ts\n"
        "#EXTINF:-1 group-title=\"Canais Abertos\",Globo HD\n"
        "http://example.com/tv1.ts\n"
        "#EXTINF:-1 group-title=\"Series\",Breaking Bad S01E01\n"
        "http://example.com/serie1.ts\n";

    IPTVLibrary lib;
    bool loaded = lib.loadFromString(sampleM3U);
    assert(loaded && "Failed to load M3U string");

    auto movies = lib.getItemsByMainCategory(MainCategory::MOVIES);
    std::cout << "Movies found: " << movies.size() << std::endl;
    assert(movies.size() == 2);

    auto allMoviesSubgroups = lib.getSubGroups(MainCategory::MOVIES);
    std::cout << "Movie subgroups count: " << allMoviesSubgroups.size() << std::endl;
    assert(allMoviesSubgroups[0] == "TODOS");

    auto searchResults = lib.searchInCategory(MainCategory::MOVIES, "Exemplo");
    std::cout << "Search results for 'Exemplo': " << searchResults.size() << std::endl;
    assert(searchResults.size() == 1);
    assert(searchResults[0].title == "Filme Exemplo 1");

    std::cout << "ALL TESTS PASSED SUCCESSFULLY!" << std::endl;
    return 0;
}
