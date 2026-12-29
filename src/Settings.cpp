#include "Settings.h"
#include <gglobal.h>
#include <vector>

using namespace Log;


void Settings::load(std::string const &filename) {
  auto buf = load_file(filename);
  warn << "Settings buf:\n" << buf;

  parse(buf);
}

void Settings::parse(const std::string &msg, bool allow_add) {

  auto check_pair = [] (std::vector<std::string> const &pair, std::string const &line) -> bool {
    if (pair.size() != 2) {
      std::stringstream buf;
      buf << "line '";

      if (line.size() > 40) {
        buf << line.substr(0, 10) << "..." << line.substr(line.size() - 10);
      } else {
        buf << line;
      }
      buf << "' is not a key/value pair, skipping.";
      warn << buf.str();

      return false;
    }

    return true;
  };

  if (!allow_add && !m_items.empty()) {
    warn << "Settings::parse(): Already items present"; 
  }

  std::istringstream stream{msg};
  bool has_errors = false;
  std::string line;

  while (getline(stream, line)) {
    line = string::trim(line);
    if (line.empty())   continue;  // Skip empty line
    if (line[0] == '#') continue;  // Skip comment

    // Remove comments at end of line
    int last_quote   = string::find_substring(line, "\"", true);

    // Taking last allows '#" in string
    // This will fail if comment itself contains '#'
    int last_comment = string::find_substring(line, "#", true);

    if ((last_comment >= 0) && (last_quote < last_comment)) {
      line = line.substr(0, last_comment - 1);
      line = string::trim(line);
    }

    auto tmp = string::split(line, "=", false);

    if (!check_pair(tmp, line)) {
      has_errors = true;
      continue;
    }

    auto key   = string::trim(tmp[0]);
    auto value = string::trim(tmp[1]);

    assertq(!key.empty(),   "Key can not be empty");
    assertq(!value.empty(), "Value can not be empty");

    if (string::has_whitespace(key)) {
      warn << "parse(): key '" + key + "' contains whitespace, not adding.";
      has_errors = true;
      continue;
    }

    if (m_items.find(key) != m_items.end()) {
      warn  << "Settings::parse(): key '" << key << "' already present, not adding again.";
      debug << "Settings::parse() input: " << msg;
      breakpoint;
      has_errors = true;
      continue;
    }

    // Remove quotes from value
    if (value[0] == '"' && value[value.size() - 1] == '"') {
      value = value.substr(1, value.size() - 2);
    }

    m_items[key] = value;
  }

  if (has_errors) {
    cerr << "Header::parse() errors parsing msg, input:\n"
         << msg.substr(0,20) << "..." << msg.substr(msg.size() - 20);
  }
}


std::string Settings::str() const {
  std::stringstream ret;

  for (auto const& [key, val] : m_items) {
    ret << key << "=" << val <<  "\n";
  }

  return ret.str();
}


bool Settings::has_key(const std::string &key) const {
  return (m_items.find(key) != m_items.end());
}


void Settings::add(std::string const &key, std::string const &value) {
  m_items[key] = value;
}


std::string Settings::item(std::string const &key) const {
  auto it = m_items.find(key);
  if (it == m_items.end()) return "";
  return it->second;
}


int Settings::item_int(const std::string &key) const {
  std::string val = item(key);
  assertq(!val.empty(), "item_int() key does not exist");

  int ret = std::stoi(val);   // throws std::invalid_argument 
  return ret;
}
