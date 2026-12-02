# Elgato HDR 4KS

在 Mac 上用 **Elgato Game Capture 4K S** 采集并显示 **HDR** 画面，包括官方规格里没有的 **4K 30 HDR（8 位）**。

**典型用法：PS5 玩《GTA 6》，用 MacBook Pro 当屏幕。** 《GTA 6》在主机上是 30 帧，正好对上这里的 4K 30 HDR 档位。工具对游戏本身没有做任何特殊处理，其他 PS5 游戏同样适用。

本仓库是开源项目 [talkaboutdesign/elgato-hdr](https://github.com/talkaboutdesign/elgato-hdr) 的分叉。原版只支持 4K X，这里把它改成支持 4K S。应用的界面和主体功能都是原作者的工作，原版说明见 [`README.upstream.md`](README.upstream.md)。

> **English summary.** A fork of [elgato-hdr](https://github.com/talkaboutdesign/elgato-hdr) that adds Elgato 4K S (0fd9:00af) support on macOS: 10-bit HDR at up to 1080p60, plus an experimental 8-bit "4K 30 HDR" mode made by capturing the card's NV12 4K format with its HDR tone mapping switched off. Tone-mapping protocol details were learned from [elgato4k-linux](https://github.com/13bm/elgato4k-linux). Not affiliated with Elgato or Corsair. See [`NOTICE.md`](NOTICE.md). Typical use: a PS5 running GTA 6 (30 fps on consoles) shown in 4K HDR on a MacBook Pro; nothing in the tool is game-specific.

**4K X 用户请用原版**，本分叉不兼容 4K X。

---

## 它解决什么问题

Elgato 官方规格里，4K S 的 HDR 采集最高是 1080p 60。接到 Mac 上时情况更受限：

- macOS 自带的驱动只向软件开放 8 位格式，Elgato Studio、OBS、QuickTime 拿到的都是普通画面。
- 4K S 默认会把 HDR 转成普通画面再送出来。

这个工具绕过系统驱动，直接和采集卡对话，取出 HDR 信号，并在每次采集前让采集卡不要做 HDR 转换。

## 档位

| 档位 | 分辨率 / 帧率 | 位深 | HDR |
|---|---|---|---|
| 1080p 60 / 50 / 30 | 1920×1080 | 10 位 | 有 |
| 720p 60 | 1280×720 | 10 位 | 有 |
| 4K 30 HDR 8-bit（实验性） | 3840×2160，30 帧 | 8 位 | 有 |
| 4K 30 SDR | 3840×2160，30 帧 | 8 位 | 无 |
| 1440p 60 SDR（未充分测试） | 2560×1440，60 帧 | 8 位 | 无 |

**做不到的：4K 60 HDR，以及 10 位的 4K HDR。** 4K S 的 USB 接口是 5Gbps，10 位 HDR 格式最高只提供 1080p 60。

"4K 30 HDR 8-bit"的做法：用采集卡的 8 位 4K 格式，同时关闭它的 HDR 转换，得到的是原样的 HDR 信号，只是精度是 8 位。

### 8 位够不够用（我们的实测）

在 GTA 6 里把画面定格，和 Elgato 4K X 的 10 位 4K 30 HDR 抓同一帧对比：

- 清晰度、最高亮度、颜色平均值：两者处于同一水平。
- 平滑渐变（黄昏的天空）：8 位的亮度级数明显更少。正常观看时要仔细找才能在亮部边缘看到一点色块；把对比度放大 6 倍后差别才明显。
- 只比较了亮度通道，各测了一个场景、一帧。

## 需要什么

- Elgato Game Capture 4K S（USB 设备号 `0fd9:00af`）。
- Apple 芯片的 Mac。要看到 HDR，需要支持 HDR 的屏幕，例如 MacBook Pro 自带屏幕。
- Xcode（完整版）。
- [Homebrew](https://brew.sh) 和 `libusb`。
- 信号源要关闭 HDCP。

### 用 PS5 时的两个提醒

1. **全新的 PS5 直接接采集卡是黑屏。** PS5 默认开着 HDCP。要先让 PS5 在一块能显示的屏幕上出画面，进 设置 → 系统 → HDMI 关闭"启用 HDCP"，之后才能只接采集卡。
2. **PS5 的 HDR 保持开启**，否则"HDR"档位拿到的不是 HDR 信号。

## 安装与运行

```bash
brew install libusb
git clone https://github.com/cxybiaoge-yyq/elgato-hdr-4ks.git
cd elgato-hdr-4ks
./build.sh
open "dist/Elgato HDR 4KS.app"
```

第一次运行会要求输入管理员密码。

如果编译时报 `plugin for module 'SwiftUIMacros' not found`，说明系统当前用的是"命令行工具"而不是完整版 Xcode。改用下面这条编译：

```bash
DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer ./build.sh
```

### 为什么要管理员密码

工具要把 macOS 自带的视频驱动从采集卡上暂时卸下，才能直接读取采集卡的格式。这一步需要管理员权限。负责这件事的是一个很小的助手程序，应用退出约 20 秒后它会自行退出，把采集卡还给系统。

### 常见情况

- **换档位或重新插拔后提示找不到设备**：等 10 到 30 秒再试。
- **不能和 Elgato Studio、OBS 同时用**：采集卡同一时间只能被一个程序占用。切换前请完全退出另一个程序。
- **画面偏粉、过饱和或发灰**：说明"关闭 HDR 转换"没有生效，切到别的档位再切回来。
- **用完本工具后，其他软件里的画面发灰**：采集卡还处在"不做 HDR 转换"的状态。把采集卡的 USB 线拔下再插上，即恢复出厂行为。

## 它对采集卡做了什么

为了让你清楚风险，这里写明：

- 本工具会向采集卡发送一条设置指令，关闭或打开它内部的 HDR 色调映射。这条设置不会写入采集卡的永久存储，**断电或重新插拔后恢复出厂状态**。
- 不刷写固件，不修改 EDID。
- 指令格式不是 Elgato 公开的，来自社区的逆向分析（见致谢）。使用风险自负。

## 相对原版的改动

基于原版提交 `e491b7e`，共 12 个文件，新增 184 行、删除 33 行。

| 文件 | 改动 |
|---|---|
| `tools/uvc_capture.c` | 设备号、传输端点、格式编号改为 4K S 的；协商长度改为运行时查询；每次采集前发送指令开关采集卡的 HDR 转换；支持 8 位 NV12 采集并加宽成 10 位容器；接受应用传来的 `TM0` / `TM1` |
| `Sources/StudioKit/Capture/CaptureTypes.swift` | 档位表改为 4K S 的；`Mode` 增加 `format`、`sdr`、`rawHDR` |
| `Sources/StudioKit/App/AppDelegate.swift` | 启动指令带上格式编号和 `TM0`；8 位 SDR 档位自动切到 SDR 显示 |
| `Sources/StudioKit/Capture/Camera.swift` | 摄像头列表里同时排除 4K S |
| `Sources/StudioKit/Record/Recorder.swift` | 修复录制时成串丢帧 |
| `Sources/StudioKit/App/StudioState.swift`、`Resources/Info.plist`、`build.sh`、`package.sh` | 应用名改为 Elgato HDR 4KS |
| `tools/ks_ctl.c`（新增） | 单独读取和开关 4K S 设置的小工具 |
| `tools/xu_dump.c`（新增） | 读取采集卡扩展单元信息的诊断工具 |
| `tools/edr_probe.swift`（新增） | 列出各显示器的 HDR 余量 |

### 关于录制丢帧的修复

原版把每一帧的到达时间四舍五入到固定的帧格子上。到达时刻漂到两格正中间时，相邻两帧会被归到同一格，其中一帧被丢弃。我们实测 72 秒的录像丢了 24 帧，集中成两串。修改后同样条件下 162 秒只剩 5 处单帧空位，间隔约 33 秒，原因是 PS5 的信号实际是 29.97 帧而录制按 30 帧排时间。这个修复与采集卡型号无关，但没有在 4K X 上验证过。

## 已知问题

- "4K 30 HDR 8-bit"录出的文件标记为 10 位 HDR10，实际精度只有 8 位。
- 录制文件里标注的最高亮度固定为 1000 尼特，不是实测值（沿用原版做法）。
- 录制按 30 帧排时间，而 PS5 的信号是 29.97 帧，所以每 33 秒左右有一帧多停留一格。
- 切到"4K 30 HDR 8-bit"时等待时间比其他档位长。
- 通过 HID 读取采集卡当前设置不可靠，`ks_ctl status` 的读数仅供参考。
- 延迟没有做过仪器测量。
- 只在一台 MacBook Pro（M5 Max，macOS 27）、一台 PS5、一张 4K S 上测试过。

## 致谢

- **[elgato-hdr](https://github.com/talkaboutdesign/elgato-hdr)**，作者 talkaboutdesign，MIT 许可。本项目的全部主体。
- **[elgato4k-linux](https://github.com/13bm/elgato4k-linux)**，作者 13bm，GPL-3.0-or-later。4K S 开关 HDR 色调映射的指令格式是从这个项目了解到的。
- **[libusb](https://libusb.info)**，LGPL-2.1-or-later。

完整的第三方声明见 [`NOTICE.md`](NOTICE.md)。

## 许可

[MIT](LICENSE)，保留原项目的版权声明。

本项目是独立项目，与 Elgato、Corsair、Sony、Apple 无关，未获其认可或支持。
