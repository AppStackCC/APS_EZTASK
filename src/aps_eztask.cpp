/*
  APS_EZTASK — AppStack Easy Task for Arduino
  License: MIT (see LICENSE)
*/
#include "aps_eztask.h"

APS_EZTASK::APS_EZTASK(uint8_t maxTasks)
    : _tasks(nullptr), _count(0), _capacity(0), _running(false) {
  if (maxTasks > 0) {
    _tasks = new Task[maxTasks]();  // value-initialised (zeroed)
    if (_tasks != nullptr) {
      _capacity = maxTasks;
    }
  }
}

APS_EZTASK::~APS_EZTASK() {
  delete[] _tasks;
}

int APS_EZTASK::add(void (*fn)(void), uint32_t interval_ms, bool enable) {
  if (fn == nullptr || _count >= _capacity) {
    return INVALID_INDEX;
  }
  const uint8_t index = _count;
  _tasks[index].fn = fn;
  _tasks[index].interval_ms = interval_ms;
  _tasks[index].enable = enable;
  _tasks[index].last_ms = millis();  // first run is interval_ms from now
  _count++;
  return index;
}

bool APS_EZTASK::set_interval(uint8_t index, uint32_t interval_ms) {
  if (index >= _count) {
    return false;
  }
  _tasks[index].interval_ms = interval_ms;
  return true;
}

uint32_t APS_EZTASK::get_interval(uint8_t index) const {
  if (index >= _count) {
    return 0;
  }
  return _tasks[index].interval_ms;
}

bool APS_EZTASK::set_enable(uint8_t index, bool enable) {
  if (index >= _count) {
    return false;
  }
  if (enable && !_tasks[index].enable) {
    _tasks[index].last_ms = millis();  // restart the interval on re-enable
  }
  _tasks[index].enable = enable;
  return true;
}

bool APS_EZTASK::get_enable(uint8_t index) const {
  if (index >= _count) {
    return false;
  }
  return _tasks[index].enable;
}

uint8_t APS_EZTASK::count() const { return _count; }
uint8_t APS_EZTASK::capacity() const { return _capacity; }
bool APS_EZTASK::is_running() const { return _running; }

void APS_EZTASK::run() {
  if (!_running) {
    return;
  }
  const uint32_t now = millis();
  for (uint8_t i = 0; i < _count; i++) {
    Task& t = _tasks[i];
    if (!t.enable) {
      continue;
    }
    // Unsigned subtraction is correct across the millis() overflow.
    if ((now - t.last_ms) >= t.interval_ms) {
      t.last_ms = now;
      t.fn();
    }
  }
}

void APS_EZTASK::start() { _running = true; }
void APS_EZTASK::stop() { _running = false; }
