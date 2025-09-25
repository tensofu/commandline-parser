#pragma once

#include <algorithm>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>
#include <string_view>

#include "argconfig.h"

struct ArgParser {
  // Data Members
  std::string m_desc = "";
  std::vector<ArgConfig> arg_cfgs{};

  // Maps options (e.g. -a, --arg1) to the index of the ArgConfig in arg_cfgs
  std::unordered_map<std::string, size_t> cfg_map{};
  std::unordered_map<size_t, std::vector<std::string>> data_map{};
  std::unordered_map<size_t, bool> req_map{};

  // Adding argmuents as ArgConfig, and mapping the options to index of associated ArgConfig
  void add_argument(std::vector<std::string> opts, ArgConfig cfg) {
    cfg.options(opts);
    for (auto opt : opts) {
      int idx      = arg_cfgs.size();
      cfg_map[opt] = idx;
      // adds versions without the hypens (-)
      opt.erase(std::remove(opt.begin(), opt.end(), '-'), opt.end());
      cfg_map[opt] = idx;

      req_map[idx] = false;
    }
    arg_cfgs.push_back(cfg);
  }

  // Returns true if all ArgConfigs that were required are present in the list of args.
  [[nodiscard]] bool check_req() const {
    for (const auto &[key, value] : req_map) {
      if (arg_cfgs[key].get_required() && !value) { return false; }
    }
    return true;
  }

  // Parser
  void parse(const int &argc, const char* const* argv) {
    int i = 1;
    while (i < argc) {
      const std::string opt = argv[i];
      if (!cfg_map.count(opt)) {
        printf("the first argument should be an opt\n");
        return;
      }
      const size_t cfg_idx = cfg_map[opt];
      const ArgConfig cfg  = arg_cfgs[cfg_idx];
      req_map[cfg_idx]     = true;

      // Checks the quantifier for the current ArgConfig
      const char quantifier = cfg.get_quantifier();
      // Data for said opt
      std::vector<std::string> result{};
      switch (quantifier) {
      // Case should contain at least 1 argument
      case '+':
        i++;
        while (i < argc) {
          if (cfg_map.count(argv[i])) { break; }
          result.push_back(argv[i]);
          i++;
        }
        // Verify that we have at least 1 argument.
        if (result.size() < 1) { throw std::runtime_error("Expected one or more arguments, but got none instead.\n"); }
        data_map[cfg_idx] = result;
        result            = {};
        break;
      // Case should be optional (0 or more)
      case '?':
        i++;
        while (i < argc) {
          if (cfg_map.count(argv[i])) { break; }
          result.push_back(argv[i]);
          i++;
        }
        // Default value if empty
        if (result.empty()) {
          if (!cfg.get_default_val().empty()) result.push_back(cfg.get_default_val());
        }
        data_map[cfg_idx] = result;
        result            = {};
        break;
      // This case should simply be the nargs for the opt (default 1)
      default:
        int n = cfg.get_nargs();
        i++;
        while (i < argc) {
          if (cfg_map.count(argv[i])) { break; }
          result.push_back(argv[i]);
          i++;
        }
        // Default value if empty
        if (result.empty()) { result.push_back(cfg.get_default_val()); }
        // Verify that we have the expected amount of arguments.
        if (result.size() != n) {
          printf("Expected %d arguments but got %d instead.\n", n, static_cast<int>(result.size()));
          throw std::runtime_error("Required arguments are missing.");
        }
        data_map[cfg_idx] = result;
        result            = {};
        break;
      }
    }
    // Throws an error if requirements were not fulfilled.
    if (!check_req()) { throw std::runtime_error("Required arguments are missing."); }
  }

  // Gets a guaranteed argument
  template <typename T> T get(const std::string &opt) {
    if (opt.empty())
      throw std::runtime_error("no opt was passed when one was expected (check if your opt has a quantifier).\n");
    if (!cfg_map.count(opt)) throw std::runtime_error("opt <" + opt + "> does not exist. \n");
    int cfg_idx = cfg_map[opt];
    std::stringstream ss(data_map[cfg_idx][0]);
    T val;
    ss >> val;
    return val;
  }

  // Gets a guaranteed argument (vector)
  template <typename T> std::vector<T> get_many(const std::string &opt) {
    if (opt.empty())
      throw std::runtime_error("no opt was passed when at least one was expected (check if your opt is of quantifier "
                               "'+' or specifies nargs).\n");
    if (!cfg_map.count(opt)) throw std::runtime_error("opt <" + opt + "> does not exist. \n");
    std::vector<T> values{};
    int cfg_idx = cfg_map[opt];
    for (const auto &data : data_map[cfg_idx]) {
      std::stringstream ss(data);
      T val;
      ss >> val;
      values.push_back(val);
    }
    return values;
  }

  // Gets an optional argument
  template <typename T> std::optional<T> get_maybe(const std::string &opt) {
    if (opt.empty()) return std::nullopt;
    if (!cfg_map.count(opt)) return std::nullopt;
    int cfg_idx = cfg_map[opt];
    std::stringstream ss(data_map[cfg_idx][0]);
    T val;
    ss >> val;
    return val;
  }

  // Gets an optional argument (vector)
  template <typename T> std::optional<std::vector<T>> get_many_maybe(const std::string &opt) {
    if (opt.empty()) return std::nullopt;
    if (!cfg_map.count(opt)) return std::nullopt;
    std::vector<T> values{};
    int cfg_idx = cfg_map[opt];
    for (const auto &data : data_map[cfg_idx]) {
      std::stringstream ss(data);
      T val;
      ss >> val;
      values.push_back(val);
    }
    return values;
  }

  // Constructor
  ArgParser(const std::string &desc) : m_desc(desc) {}

  // Getters
  [[nodiscard]] std::string description() const { return m_desc; }
};
