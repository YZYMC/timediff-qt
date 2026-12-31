# timediff-qt

[English](README.md) | [简体中文](README.zh-CN.md)

`timediff-qt` is a Qt GUI for calculating the difference between two
[RFC 3339](https://www.rfc-editor.org/rfc/rfc3339) timestamps. It uses the
[timediff](https://github.com/YZYMC/timediff) library for parsing and
calculation.

## Features

- RFC 3339 timestamps with timezone offsets, converted to UTC
- Calendar-aware mixed durations
- Negative differences shown with a single leading minus sign
- Customizable display format, including whether zero-valued units are shown
- Display text automatically scales to fit the window; maximum font size is
  configurable
- Display settings are saved between runs
- Works with Qt 5 or Qt 6 (Widgets)
- Debian packaging using the native source format

## Requirements

- A C++17 compiler
- CMake 3.16 or newer
- Qt 5 or Qt 6 with the Widgets module
- `timediff` 1.1.0 or newer (headers and CMake package)

## Building

Build and install `timediff` first, then point CMake at it:

```sh
cmake -S ../timediff -B ../timediff/build
cmake --build ../timediff/build
cmake --install ../timediff/build --prefix /path/to/prefix

cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/prefix
cmake --build build
```

If `timediff` is installed in a standard location, you can omit
`CMAKE_PREFIX_PATH`. Install this application with:

```sh
cmake --install build --prefix /usr/local
```

## Usage

Run:

```sh
timediff-qt
```

The first timestamp is initially set to the current UTC time and can be changed
in the settings dialog. The second timestamp uses the current UTC time unless
**Use custom Time 2** is enabled.

Both timestamps use RFC 3339 input, for example `2025-01-01T00:00:00Z` or
`2025-01-01T08:00:00+08:00`.

### Display format

The display format is a string containing the following tokens:

| Token | Unit | Example |
| --- | --- | --- |
| `{y}` / `{years}` | years | `1 y` / `1 year` |
| `{mo}` / `{months}` | months | `2 mo` / `2 months` |
| `{d}` / `{days}` | days | `3 d` / `3 days` |
| `{h}` / `{hours}` | hours | `4 h` / `4 hours` |
| `{mi}` / `{minutes}` | minutes | `5 mi` / `5 minutes` |
| `{s}` / `{seconds}` | seconds | `6 s` / `6 seconds` |

The short tokens use abbreviated unit names; the long tokens use full names.
Each token expands to a value and its unit. Zero-valued tokens are omitted unless
**Show units whose value is zero** is enabled. If all units are omitted, the
display falls back to `0 seconds`. The default format is:

```text
{y} {mo} {d} {h} {mi} {s}
```

A negative difference is displayed with a single minus sign at the beginning, for
example `-1 y 2 mo`.

### Font size

The display text automatically shrinks to fit the window. **Maximum font size**
sets the largest size the text may use; increase it to allow larger text in a
large window. The text is recalculated when the window is resized.

## Debian packaging

The Debian packaging uses the native source format (`3.0 (native)`):

```sh
dpkg-buildpackage -us -uc
```

The build depends on `libtimediff-dev` 1.1.0 or newer, so build and install the
`timediff` packages first. The resulting package is `timediff-qt`.

## Related projects

- [timediff](https://github.com/YZYMC/timediff) - library and command-line tool

## License

`timediff-qt` is licensed under the GNU General Public License v3.0 or later.
See [COPYING](COPYING).
