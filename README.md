# 便利性扩展 · 窗口与 HUD 布局

技能说明过长，战斗状态数量突然减少，或上次保存的窗口比当前屏幕还大，都会让关键内容跑出视野。这个仓库把便利性扩展 v2.0.1 中的三组布局计算单独拿出来，输入尺寸和状态序列就能看结果。

| 文件 | 处理的问题 |
| --- | --- |
| [WindowLayoutModel.hpp](include/WindowLayoutModel.hpp) | 首次打开时按视口等比缩放，手调后的宽高分别保留在可见边界内 |
| [SkillTooltipLayout.hpp](include/SkillTooltipLayout.hpp) | 标题保留原高，正文需要滚动时给滚动条和底部提示留位置 |
| [PortraitBuffPage.hpp](include/PortraitBuffPage.hpp) | 只统计可见状态，翻页后条目减少时退回最后一页 |

## 运行

需要 CMake 3.20 及以上和支持 C++20 的编译器。在源码目录中执行

```shell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

在 Windows 上使用 Visual Studio 多配置生成器时运行 `build\Release\layout_demo.exe`。使用 Ninja 或 Make 单配置生成器时运行 `./build/layout_demo`。

[示例](demo.cpp)使用 1280 × 720 的视口，四周留 24 个布局单位。窗口按 3∶2 收到 1008 × 672。技能正文只显示 552 个单位，余下的 408 个单位可滚动。

```text
window 1008 x 672
tooltip 552, scroll 408
page 2/2, indices 8 10 12
```

分页示例在 13 条状态中保留偶数下标，每页四条。请求第三页时只剩两页，因此返回最后三个有效下标。读取 `sources` 时只遍历 `size` 项。

## 验证

[窗口和分页测试](tests/LayoutTests.cpp)用先过滤再切片的简单实现核对分页结果。[提示框测试](tests/SkillTooltipLayoutTests.cpp)检查滚动范围、不同滚动条宽度及视口边缘。所有尺寸均使用统一布局单位，输入像素前需先换算 DPI。

## 同系列

[核心扩展系统](https://github.com/OpenJosiah/yijian-quest-extender-public)　/　[蓝图工坊](https://github.com/OpenJosiah/yijian-blueprint-workshop-public)　/　[万象工坊](https://github.com/OpenJosiah/yijian-fx-studio-public)　/　[联机扩展](https://github.com/OpenJosiah/yijian-online-extender-public)

本仓库收录《逸剑风云决》非官方 Mod 工具链的部分源码。不包含游戏资源、渲染后端或角色控制功能。可以离线运行示例和测试。未附开源许可证，其他用途请先联系作者。
