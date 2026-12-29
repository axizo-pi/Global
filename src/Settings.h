#ifndef GLOBAL_SETTINGS_H
#define GLOBAL_SETTINGS_H
#include <string>
#include <map>

/**
 * @brief Handler for files containing simple key/value pairs.
 *
 * Handles files and string buffers containing key/value pairs in the following form:
 *
 * ```
 * a = 1
 * b = Hello          # Some comment
 * c = 123.456e-7f
 * ```
 *
 * - Whitespace around the keys and values is disregarded.
 * - Comments are ignored.
 * - The layout is also used as message headers in remote communication.
 *
 * Double quotes can be used for the value part. Advantages:
 *   - Preceding and following whitespace preserved
 *   - Special format characters (eg. '=', '#') can be used
 *   - Double quotes allow a file to be used in both `c++` and `ruby`.
 * 
 * The following are equivalent:
 * ```
 * key =A simple string
 *        key     =       A simple string
 *     key = "A simple string"
 * ```
 *
 * _Generalized from project `Granlund`._
 */
class Settings {
public:
  void load(std::string const &filename);
  void parse(const std::string &msg, bool allow_add = false);
  std::string str() const;

  bool has_key(const std::string &key) const;
  void remove_key(const std::string &key) { m_items.erase(key); }
  std::string item(const std::string &key) const;
  int item_int(const std::string &key) const;
  void clear() { m_items.clear(); }
  bool empty() const { return m_items.empty(); }

protected:
  std::map<std::string, std::string> m_items;

  void add(std::string const &key, std::string const &value);
};

#endif  // GLOBAL_SETTINGS_H
