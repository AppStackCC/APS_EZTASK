# APS_EZTASK

**A tiny cooperative task scheduler for Arduino** — run callbacks at fixed
millisecond intervals from `loop()`, without `delay()`.

ตัวจัดคิวงานแบบ cooperative ขนาดเล็กสำหรับ Arduino — สั่งให้ฟังก์ชันทำงานทุก ๆ
กี่มิลลิวินาทีก็ได้ โดยไม่ต้องใช้ `delay()`

[![CI](https://github.com/AppStackCC/APS_EZTASK/actions/workflows/ci.yml/badge.svg)](https://github.com/AppStackCC/APS_EZTASK/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

- Pure C++, **no dependencies**, works on any Arduino-compatible core (AVR, ESP32, ESP8266, RP2040, …).
- **Overflow-safe** timing across the ~49.7-day `millis()` wrap.
- Enable/disable tasks at runtime; change intervals on the fly.
- Intervals are `uint32_t` (up to ~49 days) — not truncated on 16-bit `int` AVR boards.

## Install

- **Arduino IDE / Library Manager:** search for `APS_EZTASK`.
- **PlatformIO:** add `AppStackCC/APS_EZTASK` to `lib_deps`.
- **Manual:** copy this folder into your `libraries/` directory.

## Quick start

```cpp
#include <aps_eztask.h>

APS_EZTASK tasks(4);   // hold up to 4 tasks

void blink()     { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); }
void heartbeat() { Serial.println(millis()); }

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  tasks.add(blink, 500);        // every 500 ms
  tasks.add(heartbeat, 2000);   // every 2 s
  tasks.start();
}

void loop() {
  tasks.run();   // dispatches due tasks; never blocks
}
```

## API

| Method | Description |
| --- | --- |
| `APS_EZTASK(uint8_t maxTasks)` | Create a scheduler holding up to `maxTasks` tasks. |
| `int add(void (*fn)(), uint32_t interval_ms, bool enable = true)` | Register a task; returns its index or `APS_EZTASK::INVALID_INDEX` if full / `fn` is null. First run is `interval_ms` after `add()`. |
| `bool set_interval(uint8_t i, uint32_t ms)` / `uint32_t get_interval(uint8_t i)` | Change / read a task's interval. |
| `bool set_enable(uint8_t i, bool en)` / `bool get_enable(uint8_t i)` | Enable/disable a task (enabling restarts its interval). |
| `uint8_t count()` / `uint8_t capacity()` | Number of tasks added / maximum. |
| `void run()` | Call from `loop()`; dispatches any due, enabled tasks. |
| `void start()` / `void stop()` / `bool is_running()` | Pause/resume dispatching. |

## Notes

- `run()` is cooperative: each task callback should return quickly (no long
  `delay()` loops), since one slow task delays the others.
- Timing is "at least `interval_ms` between runs"; a task that isn't serviced in
  time does not try to catch up with bursts.

## Testing

Logic is covered by host unit tests (no hardware needed):

```sh
pio test -e native
```

## License

MIT — see [LICENSE](LICENSE).
