/*
  APS_EZTASK — AppStack Easy Task for Arduino
  A tiny cooperative (non-preemptive) task scheduler: register callbacks to run
  at fixed millisecond intervals, then call run() from loop().

  Author : ultra_mcu (AppStack)
  License: MIT (see LICENSE)
*/
#ifndef APS_EZTASK_H
#define APS_EZTASK_H

#include <Arduino.h>
#include <stdint.h>

class APS_EZTASK {
 public:
  // Returned by add() when the scheduler is full or the callback is null.
  static const int INVALID_INDEX = -1;

  // Create a scheduler that can hold up to maxTasks tasks.
  explicit APS_EZTASK(uint8_t maxTasks);
  ~APS_EZTASK();

  // Register a task to call fn() roughly every interval_ms milliseconds.
  // The first call happens interval_ms after add(). Returns the task index,
  // or INVALID_INDEX if the scheduler is full or fn is null.
  int add(void (*fn)(void), uint32_t interval_ms, bool enable = true);

  // Change a task's interval. Returns false if index is out of range.
  bool set_interval(uint8_t index, uint32_t interval_ms);
  // Get a task's interval, or 0 if index is out of range.
  uint32_t get_interval(uint8_t index) const;

  // Enable/disable a task. Enabling restarts its interval from now.
  bool set_enable(uint8_t index, bool enable);
  // Returns the task's enabled state, or false if index is out of range.
  bool get_enable(uint8_t index) const;

  uint8_t count() const;     // number of tasks added
  uint8_t capacity() const;  // maximum number of tasks
  bool is_running() const;    // whether run() will dispatch tasks

  // Dispatch any due, enabled tasks. Call this from loop(). Does nothing while
  // stopped. Overflow-safe across the ~49.7-day millis() wrap.
  void run();
  void start();  // allow run() to dispatch
  void stop();   // pause dispatching (tasks and intervals are kept)

 private:
  struct Task {
    void (*fn)(void);
    uint32_t last_ms;
    uint32_t interval_ms;
    bool enable;
  };

  Task* _tasks;
  uint8_t _count;
  uint8_t _capacity;
  bool _running;

  // non-copyable (owns a heap buffer)
  APS_EZTASK(const APS_EZTASK&);
  APS_EZTASK& operator=(const APS_EZTASK&);
};

#endif  // APS_EZTASK_H
