#pragma once
#include <string>
#include <vector>
#include "net.hpp"

struct IPTVAccount {
  enum Type { M3U, XTREAM };
  Type type = M3U;
  std::string name;
  std::string url;      // M3U URL or Xtream Base URL
  std::string user;     // Xtream only
  std::string pass;     // Xtream only
  bool active = false;

  bool parse(std::string line) {
    auto f = net::split(line, '\t');
    if (f.size() < 4) return false;
    name = f[0];
    url = f[1];
    if (f.size() >= 4) {
      type = (f[2] == "xtream") ? XTREAM : M3U;
      active = (f[3] == "1");
    }
    if (type == XTREAM && f.size() >= 6) {
      user = f[4];
      pass = f[5];
    }
    return true;
  }

  std::string serialize() const {
    std::string out = name + "\t" + url + "\t" + (type == XTREAM ? "xtream" : "m3u") + "\t" + (active ? "1" : "0");
    if (type == XTREAM) {
      out += "\t" + user + "\t" + pass;
    }
    return out + "\n";
  }
};

struct Account {
  enum State { SIGNED_OUT, PENDING, SIGNED_IN } state = SIGNED_OUT;
  std::string name, code, url, avatar;
  std::vector<IPTVAccount> iptvAccounts;
  int activeIndex = -1;

  bool signedIn() const { return state == SIGNED_IN || activeIndex != -1; }

  bool parse(std::string line) {
    size_t nl = line.find('\n'); if (nl != std::string::npos) line.resize(nl);
    auto f = net::split(line, '\t');
    if (f.size() < 5 || f[0] != "ok") return false;
    state = f[1] == "signed_in" ? SIGNED_IN : f[1] == "pending" ? PENDING : SIGNED_OUT;
    name = f[2]; code = f[3]; url = f[4]; avatar = f.size() > 5 ? f[5] : "";
    return true;
  }
};
