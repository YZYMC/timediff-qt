# timediff-qt

[English](README.md) | 简体中文

`timediff-qt` 是一个 Qt 图形界面程序，用于计算两个
[RFC 3339](https://www.rfc-editor.org/rfc/rfc3339) 时间戳之间的差值。
它使用 [timediff](https://github.com/YZYMC/timediff) 库进行解析和计算。

## 功能

- 解析 RFC 3339 时间戳，支持时区偏移并转换为 UTC
- 按日历计算的混合时长
- 负差值只在最前面显示一个负号
- 可自定义显示格式，并可选择是否显示值为 0 的单位
- 显示文字会自动缩放以适配窗口，最大字号可调
- 显示设置会在多次运行之间保存
- 支持 Qt 5 或 Qt 6（Widgets）
- 使用 native 源格式的 Debian 打包

## 依赖

- 支持 C++17 的编译器
- CMake 3.16 或更高版本
- Qt 5 或 Qt 6，需要 Widgets 模块
- `timediff` 1.1.0 或更高版本（头文件和 CMake 包配置）

## 构建

先构建并安装 `timediff`，然后让 CMake 找到它：

```sh
cmake -S ../timediff -B ../timediff/build
cmake --build ../timediff/build
cmake --install ../timediff/build --prefix /path/to/prefix

cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/prefix
cmake --build build
```

如果 `timediff` 安装在标准路径，可以省略 `CMAKE_PREFIX_PATH`。
安装本程序：

```sh
cmake --install build --prefix /usr/local
```

## 使用

运行：

```sh
timediff-qt
```

第一个时间初始为当前 UTC 时间，可以在设置对话框中修改。第二个时间默认使用
当前 UTC 时间，除非启用了 **Use custom Time 2**。

两个时间都使用 RFC 3339 格式输入，例如 `2025-01-01T00:00:00Z` 或
`2025-01-01T08:00:00+08:00`。

### 显示格式

显示格式是一个字符串，支持以下占位符：

| 占位符 | 单位 | 示例 |
| --- | --- | --- |
| `{y}` / `{years}` | 年 | `1 y` / `1 year` |
| `{mo}` / `{months}` | 月 | `2 mo` / `2 months` |
| `{d}` / `{days}` | 天 | `3 d` / `3 days` |
| `{h}` / `{hours}` | 时 | `4 h` / `4 hours` |
| `{mi}` / `{minutes}` | 分 | `5 mi` / `5 minutes` |
| `{s}` / `{seconds}` | 秒 | `6 s` / `6 seconds` |

短占位符使用单位缩写，长占位符使用单位全称。每个占位符会展开为数值和单位。值为 0 的单位默认不显示，除非启用了
**Show units whose value is zero**。如果所有单位都被省略，则显示
`0 seconds`。默认格式为：

```text
{y} {mo} {d} {h} {mi} {s}
```

负差值只在最前面显示一个负号，例如 `-1 y 2 mo`。

### 字号

显示文字会自动缩小以适配窗口。**Maximum font size** 设置文字可用的最大字号；
在较大的窗口中调大该值可以显示更大的文字。窗口大小变化时会重新计算文字大小。

## Debian 打包

Debian 打包使用 native 源格式（`3.0 (native)`）：

```sh
dpkg-buildpackage -us -uc
```

构建依赖 `libtimediff-dev` 1.1.0 或更高版本，因此请先构建并安装 `timediff`
相关软件包。生成的软件包为 `timediff-qt`。

## 相关项目

- [timediff](https://github.com/YZYMC/timediff) - 库和命令行工具

## 许可证

`timediff-qt` 使用 GNU General Public License v3.0 或更高版本授权。
参见 [COPYING](COPYING)。
