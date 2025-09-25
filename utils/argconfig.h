#pragma once

#include <string>
#include <vector>

struct ArgConfig {
  std::vector<std::string> m_options{};
  std::string m_default_val{};
  std::string m_help{};
  char m_quantifier{};
  int m_nargs     = 1;
  bool m_required = false;

  // Builder
  ArgConfig &options(std::vector<std::string> val) {
    m_options = val;
    return *this;
  }
  ArgConfig &default_val(std::string val) {
    m_default_val = val;
    return *this;
  }
  ArgConfig &help(std::string val) {
    m_help = val;
    return *this;
  }
  ArgConfig &narg(int val) {
    m_nargs = val;
    return *this;
  }
  ArgConfig &narg(char val) {
    switch (val) {
    case '+':
    case '?': m_quantifier = val; break;
    default:  m_quantifier = '\0';
    }
    return *this;
  }
  ArgConfig &required(bool val) {
    m_required = val;
    return *this;
  }

  // Getters
  std::vector<std::string> get_opts() const { return m_options; }
  std::string get_default_val() const { return m_default_val; }
  std::string get_help() const { return m_help; }
  char get_quantifier() const { return m_quantifier; }
  int get_nargs() const { return m_nargs; }
  bool get_required() const { return m_required; }
};
