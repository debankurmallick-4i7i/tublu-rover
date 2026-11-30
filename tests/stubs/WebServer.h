#pragma once
#include "Arduino.h"
#include <functional>
struct WebServer {
  std::map<std::string, std::string> args;
  WebServer(int) {}
  String arg(const char *k) { return String(args[k].c_str()); }
  bool hasArg(const char *k) { return args.count(k); }
  void send(int, const char*, const char*) {}
  void send_P(int, const char*, const char*) {}
  void on(const char*, void(*)()) {} void begin() {} void handleClient() {}
};
