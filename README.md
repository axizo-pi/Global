# Global library

**Version: 0.0.22**

This contains generic components extracted from `V3DLib`, which can be used in any project.

Extracted these when I found a use for them in other (related) projects.

## Components (not complete)


- [Log](#log)
- [Timer](#timer)
- [Settings](#settings)


### Log

API to log items and values to standard output and/or file.

- Has global objects for various logging levels
- Uses `<<` operator for output.
- Takes certain modifiers, e.g. 'hex', 'thrw'
- Performs rollover of logfiles.

Example:

```
Log::warn << "epoch: " << epoch << " ======== acc: " << (1 - sum)*100;
```

Output:

```
[2026-12-27 16:41:39]  WARN: epoch: 500 ======== acc: 99.999954
```

### Timer

Defines Timer objects, basically for profiling.

- Tracks number of times called and average over calls.

It also includes a global timers list, which can be used for intrusive profiling.

Example:

```
// Somewhere in code
timers.start("forward");
...
timers.stop("forward");


// At end of program
std::cout << timers.dump() << std::endl;
```

Output:

```
Global Timers:
  Label                        Total Steps    Average 
  ======================= ========== ===== ========== 
                    Total 24.730027s     1 24.730027s 
                  forward  2.749069s  5010  0.000548s 
  ...

```

### Settings

 Handles files and string buffers containing key/value pairs in the following form:

 ```
 a = 1
 b = Hello          # Some comment
 c = 123.456e-7f
 ```

 - Whitespace around the keys and values is disregarded.
 - Comments are ignored.
 - The layout is also used as message headers in remote communication.

 Double quotes can be used for the value part. Advantages:
   - Preceding and following whitespace preserved
   - Special format characters (eg. '=', '#') can be used
   - Double quotes allow a file to be used in both `c++` and `ruby`.
 
 The following are equivalent:
 ```
 key =A simple string
        key     =       A simple string
     key = "A simple string"
 ```

------------------------------------------------------------------------------

## Version history

This registers just the lowest version number.

  - 22:
    * List of timers in Timers from vector to map. Only 1% improvement :-(
  - 21:
    * Moved tabbing and indent routines to Global.
  - 20:
    * Moved Log unit tests from V3DLib to Global
    * Removed V3DLib log init
    * Tweaks and refactoring in Log
  - 19:
    * Moved Exception from V3DLib to global
    * Added namespace 'string' to string functions
  - 18:
    * Refactored Time
    * adjusted formatting for global timers
    * Added TimeOut, working but not yet properly
    * For split(), selected option a over b; faster and more flexible
    * Timers in from_file()
  - 17: Moved more helper functions from Granlund to global
  - 16: Moved more helper functions from V3DLib to global
  - 15:
    * moved string functions to `string`
    * Added dump(vector)
    * merged split()
  - 14: 
    * Added Timer class.
    * Renamed files of class `log` to `Log`.
    * `global` is now officially an internal library. It will also be used in project `Granlund`.
    * Added this README
  - 13 - Isolated log and constituent files. There are no more dependencies whatsoever on V3DLib.
  - 12 - removed `void assertq(const std::string &msg)`, didn't fire
  - 11 - Added call enable_log_file() to init default file logging
  - 10 - Added parameter `do_break` to assertq()
  -  9 - Prevent segfault on global shutdown, see Note 1 of Logger:msg()
  -  8 - Added globals 'global', 'fixed' and associated
         Modifier flags moved to anon namespace; they are now global over all log calls
         Pretty extensive refactoring to make this work
         Added unit tests for logging, especially for new modifiers
  -  7 - Added rollover, improved file permissions
  -  6 - restored log_to_cout()
  -  5 - Added logging to file
  -  4 - Added thrw flag, option to suppres console output
  -  3 - Added hex flag

