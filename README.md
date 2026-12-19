# Compositor for Windows（中文汉化版）

> 本项目是 [Cengokill/CompositorWindows](https://github.com/Cengokill/CompositorWindows) 的**简体中文汉化版**。界面文案已全部汉化，功能、代码结构与项目格式与上游 1.6.6 保持一致；汉化范围与细节见 [汉化说明.md](汉化说明.md)。

一张图片，就是一连串决定的结果：主体放在哪里，哪里保持清晰，什么融入背景。

Compositor 是 [Robbie Tilton](https://robbietilton.com/compositor) 为 Mac 打造的图像编辑器。这里是它的 Windows 11 版本：图层、蒙版、选区、绘画、调整、滤镜，以及在本机离线运行的背景移除。

<img width="1024" alt="Windows 上的 Compositor 编辑器，包含画布、图层面板与工具栏" src="docs/images/editor.png" />

我们希望在 Windows 上保留同样的合成工作流，同时沿用你熟悉的窗口、文件对话框和快捷键。画布、图层堆栈和保存的项目，依然应该像 Compositor。

窗口默认使用 Windows 标题栏和系统按钮。如果你更喜欢左侧的彩色控制按钮，可以打开 **视图 → 外观 → Mac 风格标题栏**。该选择会被保存，只改变窗口边框，编辑器的其余部分保持不变。

## 打开它，开始创作

**[下载最新版本](https://github.com/tanker420/CompositorWindows-ZH/releases)** · **[用户指南](docs/user-guide.md)** · **[试试示例](demo/README.md)** · **[反馈问题](https://github.com/tanker420/CompositorWindows-ZH/issues)**

安装 setup EXE 或 x64 MSI，或者解压便携版 ZIP 后运行 `Compositor.exe`。然后选择 **文件 → 新建画布** 或 **文件 → 导入图像**，也可以直接把图片拖到窗口上。[示例](demo/README.md) 会带你完成一次从导入到导出的完整编辑。

<img width="1024" alt="欢迎界面中的新建画布面板：预设、打印单位、分辨率与背景" src="docs/images/new-canvas.png" />

## 功能

[用户指南](docs/user-guide.md) 介绍了每个工作流程及其限制。

### 图层

- 图层与文件夹，支持不透明度和混合模式。文件夹的不透明度会淡化其中的全部内容。
- 图层蒙版、剪贴堆栈，以及可继续编辑的调整图层，包括暗角、明暗对比、镜头效果、锐化、降噪、渐进模糊、辉光/发光和 RGB 分离。
- 图层效果：投影、内阴影、外发光、内发光、描边和颜色叠加。
- 通过拖放复制、重命名、排序和嵌套图层，放置指示线会显示图层落下的位置。可以搜索图层列表，或只显示选中的图层。
- 合并、编组、取消编组和复制图层，并支持对齐与分布。

### 变换

- 移动、缩放、旋转和翻转图层而不丢失源像素，并可精确设置位置、尺寸、缩放和角度。
- 自由扭曲，带有应用和取消步骤。
- 吸附到画布、图层边缘和中心、参考线以及布局网格。支持标尺和可拖动的参考线。
- 移动图层时，在指针旁显示到附近图层和画布边缘的像素距离（**视图 → 距离**）；按住 Ctrl 可显示到指针下方图层的距离。
- 拖出选框、形状或直线，或用移动工具调整图层大小时，指针旁会实时显示尺寸。
- 按 90° 旋转整个画布、修改画布或图像大小，以及按比例或自定义比例裁剪。

### 选区

- 矩形与椭圆选框、自由套索、多边形套索、魔棒和对象选择。
- 增加或减去选区。扩展、收缩和羽化选区。
- 移动选区轮廓，或移动和复制选区内的像素。

### 绘画与修饰

- 画笔和橡皮擦，支持大小、硬度、不透明度，以及数位板的笔压。
- 仿制图章、污点修复、液化、模糊和涂抹。
- 渐变、形状和直线工具，创建后仍可编辑。
- 文字工具，支持实时编辑的文字、段落框，以及混合字体和颜色。
- 吸管、前景色与背景色，以及 Windows 颜色对话框。

### 调整与滤镜

- 色阶、曲线、色相/饱和度、曝光、渐变映射、颗粒、黑白、色彩平衡和反相，可作为破坏性编辑或调整图层。
- Camera Raw 滤镜、高斯模糊、动感模糊、渐进模糊、锐化、降噪、杂色、暗角、辉光、明暗对比、镜头效果、轮廓光、体积光（配合提取深度）、镜头校正、抖动和扫描线。
- 移除背景，在本机离线运行。
- 带应用和取消的实时预览。**滤镜 → 上一个滤镜**（**Ctrl+Alt+F**）会以相同设置重复上一个滤镜。

### 画布与文件

- 同时打开多个项目，每个项目位于独立标签页。
- 项目是一个 `.comp` 文件夹，可以整体复制或备份。**文件 → 打开项目** 可一次打开多个文件夹。
- 导入 PNG、JPEG、TIFF、HEIC、PDF（每页一个图层）、动态 GIF、需要显影步骤的相机 RAW、SVG、EXR 和 Radiance HDR，以及 Photoshop PSD 和 PSB。
- 导出 PNG、JPEG、TIFF、PDF、动态 GIF 和 OpenEXR，并实时预览尺寸。通道打包会把图层写入 PNG 的红、绿、蓝和 Alpha 通道。
- 焦点堆栈可合成在不同对焦距离拍摄的照片。
- CMYK 配置文件，支持色彩校样和 CMYK 导出。
- 仅画布全屏（**F11**）、放大时显示的导航缩略图，以及高倍缩放下的像素网格。
- 可在 **帮助 → 键盘快捷键** 中重新映射快捷键。

本版本存在一些[已知限制](KNOWN-ISSUES.md)。大尺寸软边画笔可能会停顿；毛发、绒毛和透明主体可能需要配合蒙版工具再处理一遍。与 Mac 版交换项目、以及与 Mac 版逐像素一致仍未经证实，尝试时请保留完整的 `.comp` 文件夹副本。

## 系统要求

- Windows 11 x64。
- 无需账号、无需管理员权限，首次启动也不下载模型。运行库和前景移除模型都包含在发行包内。
- 构建产物未签名，Windows 可能显示未知发布者警告。Compositor 会在启动时及运行期间定期检查 GitHub 上的最新稳定版，并给出页面链接供手动安装。可在 **帮助 → 检查更新…** 中关闭检查。
- 从源码构建需要：PowerShell 7、Visual Studio 2022 C++ 工具、Windows SDK 10.0.26100.0，以及首次转换模型时使用的 Python 3.12。

## 构建

依赖输入均已锁定版本。对于锁定的编解码器二进制文件，请保留与便携版对应的解压副本。

```powershell
. ./scripts/bootstrap.ps1 -Python C:\Python312\python.exe -RuntimeDirectory C:\Extracted\CompositorWindows
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release --target Compositor --parallel 4
```

[构建说明](docs/source-package.md) 介绍了运行时资源和测试。[文档索引](docs/README.md) 汇总了教程、操作指南、参考与说明。这些页面同时面向用户和编程代理：代码是行为实现方式的权威依据，文档只解释如何使用，以及需要了解背景的设计决策。

## 发布

每个版本都会在 [`docs/release-notes.md`](docs/release-notes.md) 中新增一条 `# Compositor Windows X.Y.Z` 记录，并与 `CMakeLists.txt` 中的版本一致。应用内的 **更新内容** 窗口会显示该条目。

随后运行 `scripts/package.ps1` 构建 Release 可执行文件，并生成新的 `dist/CompositorWindows-<version>-<timestamp>` 目录，其中包含 setup EXE、MSI、便携版 ZIP、源码 ZIP、示例 ZIP、SHA256 校验值和记录 Git 版本的清单。`tests/packaging/run_checks.ps1` 会检查打包结果。发行包未签名，需要手动发布到 GitHub Releases 页面。完整流程与要求见 [打包说明](docs/packaging.md)。

本仓库通过 GitHub Actions 的 Windows 运行器自动完成构建与发布，工作流见 [.github/workflows/build-release.yml](.github/workflows/build-release.yml)。

## Robbie 创造了 Compositor

编辑理念、设计以及原始应用都来自 Robbie。这个移植版之所以存在，是因为他创造了 Compositor 并公开了源码。他的作品是这一切的基础，也始终是我们参照的标准。

**[原始源码](https://github.com/robbietilton/Compositor)** · **[Mac 版 Compositor](https://robbietilton.com/compositor)** · **[Robbie 的 X](https://x.com/robbietilton)**

Windows 移植工作由 **[IAmTheBlurr](https://github.com/IAmTheBlurr)** 发起并主导，大部分实现由基于 Codex 的 AI 代理完成。我们独立维护该项目，Robbie 并未为这个移植版背书。原始版权与 MIT 声明保留在代码树中。中文界面由本仓库额外完成。

## 与原始版保持同步

我们希望这个编辑器始终跟随 Robbie 的 Compositor：核心工具、编辑行为、设计以及项目格式。符合这一基础的 Windows 改进都受欢迎。

依赖锁定在 Mac 版 Compositor **1.0.4**，对应 [`a19db90`](https://github.com/robbietilton/Compositor/tree/a19db9011282399785dc18efcfded904627bdcc2)。在 Windows 适用的范围内，移植版跟随该基线到 1.4.5 的可观察行为，包括后续的混合模式、文件夹不透明度、参考线、收尾调整与滤镜、CPU 图层效果、DirectWrite 文本、直线形状，以及 PSD、SVG 和 RAW 导入。在能够读取 Mac 1.4.5 版本生成的项目之前，锁定版本仍保持为 `a19db90`。Windows 版本号与 Mac 应用相互独立。

## 一起动手

Fork 它，修好让你不爽的地方，做出漂亮的作品，或者试试奇怪的点子。

小的修复和大的实验都欢迎。提 issue、发 PR，或者 fork 到我们都没想到的方向。告诉我们改了什么、你是怎么验证的。**欢迎 PR，合并取决于是否合适。** 我们最乐意接受的，是既保持核心又让 Windows 编辑器更好的改动。有用的发现也可能适合贡献给原始项目。

代码开发的简要说明见[贡献指南](CONTRIBUTING.md)。

## 许可证

应用源码采用 [MIT 许可证](LICENSE)，保留 **Copyright (c) 2026 Wonder Assembly LLC**。Qt、图像编解码器、ONNX Runtime、模型权重和 Inter 字体各有自己的许可证与声明，见 `dependencies/` 和 `assets/`。下载包中包含相应的声明和对应源码。示例图片与摄影作品有[单独的署名说明](demo/README.md#image-permissions)。

本软件部分基于 Independent JPEG Group 的工作。

如果画笔、蒙版或项目文件出现了意料之外的行为，请[告诉我](https://github.com/tanker420/CompositorWindows-ZH/issues)，并附上版本号与复现步骤。
