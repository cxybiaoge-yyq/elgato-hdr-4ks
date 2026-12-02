# NOTICE / 致谢与第三方声明

This repository is a fork of **elgato-hdr** adding support for the Elgato Game Capture 4K S.
本仓库是 **elgato-hdr** 的分叉，增加了对 Elgato Game Capture 4K S 的支持。

## 1. elgato-hdr（原项目）

- 地址：https://github.com/talkaboutdesign/elgato-hdr
- 基于提交：e491b7e
- 许可证：MIT，Copyright (c) 2026 talkaboutdesign
- 应用的界面、采集、显示、录制等全部主体代码来自原项目。本分叉保留原版权声明与许可全文（见 `LICENSE`），原版说明保留为 `README.upstream.md`。

## 2. elgato4k-linux（协议信息来源）

- 地址：https://github.com/13bm/elgato4k-linux
- 参考版本：v0.2.5（提交 f654c66）
- 许可证：GPL-3.0-or-later
- 用途：4K S 通过 HID 报告开关 HDR 色调映射、视频缩放等设置的指令格式，以及 4K X 通过 UVC 扩展单元发送设置的格式，是从该项目的文档和源码中了解到的。这些协议由该项目的作者通过抓包和逆向分析得到。
- 本仓库没有包含该项目的任何源文件。`tools/ks_ctl.c` 以及 `tools/uvc_capture.c` 中的相关部分是用 C 另行编写的。

Protocol details for the 4K S HID settings interface and the 4K X UVC extension unit were learned from the elgato4k-linux project. No source files from that project are included here; the C code in this repository was written separately.

## 3. libusb

- 地址：https://libusb.info ，源码：https://github.com/libusb/libusb
- 许可证：LGPL-2.1-or-later
- 用途：采集助手 `uvc_capture` 和小工具通过它与采集卡通信，采用动态链接。
- 从源码编译时，libusb 由使用者自己通过 Homebrew 安装。
- 如果发布编译好的应用，应用包内的 `Contents/Frameworks/libusb-1.0.0.dylib` 是未经修改的 Homebrew 版本，可以自行替换；随应用附带 LGPL-2.1 许可全文，并在发布说明中写明所用 libusb 的版本及其源码地址。

## 4. 商标与关系声明

本项目是独立的社区项目，与 Elgato Systems GmbH、Corsair Gaming, Inc.、Sony Interactive Entertainment、Apple Inc. 均无关联，也未获其认可或支持。相关产品名称和商标归各自所有者所有。

This is an independent community project. It is not affiliated with, endorsed by, or supported by Elgato, Corsair, Sony, or Apple.
