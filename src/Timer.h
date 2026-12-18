#ifndef _EXAMPLE_SUPPORT_TIMER_H
#define _EXAMPLE_SUPPORT_TIMER_H
#include <sys/time.h>
#include <vector>
#include <map>
#include <string>

class MaxWidths;  // Forward declaration

class TimeOut {
public:
  TimeOut(int seconds);

  void set(int seconds);
  bool timed_out(bool do_reset = false);

private:
  int     interval = -1;
  timeval start;

  void reset();
};


/**
 * @brief Simple wrapper class for outputting run times for specific code.
 */
class Timer {
public:
  Timer(std::string const &label = "Run time", bool disp_in_dtor = false);
  ~Timer();

  float diff() const { return m_diff; }
  void start();
  void stop();
  bool started() const { return m_started; }

  std::string const &label() const { return m_label; }
  long total() const;
  std::string total_str() const;
  long average() const;
  std::string avg_str() const;
  int count() const { return m_count; }
  std::string min_str() const;
  std::string max_str() const;

  std::string dump_g(MaxWidths const &widths, bool show_extended);
  std::string dump(bool show_extended);
  std::string dump();

private:
  const int HISTORY_SIZE = 0;

  bool m_disp_in_dtor = false;
  std::string m_label;

  timeval tvStart;
  timeval tvTotal   = {0,0};
  int     m_count   = 0;
  bool    m_started = false;
  float   m_diff;

  timeval tvMin;
  timeval tvMax = {0,0};
  timeval diff_time();

  std::vector<timeval> m_history;
};


/**
 * @brief Global timers for internal profiling
 *
 * Usage:
 *
 *    timers.start("label");
 *    ...
 *    timers.stop("label");
 *    ...
 *    timers.end();         // Display recorded values
 *
 * Timers can be started and stopped as often as needed.
 *
 * =========================================================
 * Notes
 * =====
 *
 * 1. Replacing vector timer list with map did not result in the hoped for timing improvement.
 *    In a stress test, with 3 timers being used 95 million times, the timing improvement
 *    is about 1%.
 *
 * 2. Timers in intensive loops can have a significant impact on profile timing. E.g.:
 *
 * ```
 * for (int i = 0; i < i_size; i++) {
 *   for (int j = 0; j < j_size; j++) {
 *			timers.start("dummy");
 *			// Nothing happens here
 *			timers.stop("dummy");
 *			...
 *   }
 * }
 * ```
 *
 *   Profiling with dummy timer:
 *
 * ```
 *  Label                      Total    Steps     Average
 *  ==================== =========== ======== ===========
 *                 Total 263.386253s        1 263.386253s
 *                 dummy  24.145792s 95071680   0.000000s
 *	...
 * ```
 *
 *   Turns out that the timing itself is highly dynamic, i.e. a small change will render the
 *   time of the timer itself to insignificance.
 */
class Timers {
public:
	using Map = std::map<std::string, Timer>;

  enum SortColumn {
    None,
    Label,
    Total,
    Average
  };

  Timers() : m_total("Total") {}
  ~Timers();
  Timer &start(std::string const &label);
  void stop(std::string const &label);
  void end(bool log_info = false, bool show_minmax = false);
  std::string dump(bool show_minmax = false);
  Timers &sort(SortColumn sort_column, bool desc = false);
  Map const &map() const { return m_list; }

private:
  struct SortData {
    SortColumn sort_column = None;
    bool       desc        = false;
    bool       ignore_case = true;
  } m_sort_data;

  Timer m_total;
  Map m_list;

  std::vector<Timer> to_vector() const;
  Timer *find(std::string const &label);
  std::vector<int> sort_indexes();
  std::string emit_headers(MaxWidths &widths, bool show_minmax);
};

extern Timers timers;

#endif  // _EXAMPLE_SUPPORT_TIMER_H
