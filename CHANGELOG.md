# Changelog

## [1.0.0] - 2026-05-25

A modernization pass. The public API is cleaned up (some calls change shape —
see "Changed"); behaviour is more correct and the library now follows the
Arduino/PlatformIO library conventions.

### Fixed
- **Long intervals no longer truncate on AVR.** `add`/`set_interval` now take
  `uint32_t` instead of `int`; on 16-bit-`int` boards (Uno/Nano/Mega) intervals
  above 32767 ms (e.g. one minute) previously wrapped.
- **`add()` no longer fires immediately.** A task's timer now starts at `add()`,
  so the first run happens one full interval later (important for tasks added at
  runtime, not just at boot).
- **No crash on allocation failure.** A zero/failed allocation yields a valid,
  empty scheduler instead of dereferencing a null pointer.

### Changed
- **`enable` is now a `bool`** (default `true`). Previously a task only ran when
  `enable == 99` (`_TASK_ENABLE_`), so `add(fn, ms, true)` silently never ran.
- The library now lives under `src/`; include it with `#include <aps_eztask.h>`.
- Disabled tasks are skipped entirely; enabling a task restarts its interval.

### Added
- `set_enable` / `get_enable`, `count`, `capacity`, and `INVALID_INDEX`.
- A destructor that frees the task buffer.
- `library.properties` (Arduino Library Manager) and `library.json`
  (PlatformIO), `keywords.txt`, a `README`, an MIT `LICENSE`, an updated
  example, and native unit tests (`pio test -e native`) with CI.

## [0.2] - 2015-01-07
- Original release.
