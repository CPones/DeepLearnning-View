# LabelMe-DeepLearning

一个基于Qt和OpenCV的图像标注工具，支持2D/3D图像标注和深度学习模型集成。

## 📋 项目简介

LabelMe-DeepLearning是一个功能强大的图像标注软件，专为计算机视觉和深度学习项目设计。它提供了直观的用户界面，支持多种标注形状，并集成了ONNX深度学习模型进行智能标注。

![](D:\ProjectCode\Labelme-DeepLearning\docs\DL1.1界面.png)

## 🧭 运行版本与更新

- 当前可执行版本：
  - `bin/LabelMe.exe`
  - `DeepLearnning-Windows-X64/Labelme-DeepLearning.exe`
- 模型文件位置：
  - `bin/onnxFile/*.onnx`
  - `onnxFile/*.onnx`
- 运行依赖动态库已打包在对应目录（`bin/` 或 `DeepLearnning-Windows-X64/`）内。

### 更新与部署（Windows）

- 使用 windeployqt 打包（Qt 5.14.2 示例）：

```cmake
C:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\bin\\windeployqt.exe `
--release `
--compiler-runtime `
--dir "D:\\ProjectCode\\Labelme-DeepLearning\\DeepLearnning-Windows-X64" `
"D:\\ProjectCode\\Labelme-DeepLearning\\Labelme-DeepLearning\\x64\\Release\\Labelme-DeepLearning.exe"
```

- 版本策略：语义化版本号 MAJOR.MINOR.PATCH（例如 DL1.0）
- 变更记录：见文末“更新日志”章节

> 提示：若更新了 ONNX 模型或 OpenCV/ONNX Runtime 版本，请同步替换可执行目录下对应 `.onnx`、`.dll` 文件。

## ✨ 主要特性

### 🎯 标注功能
- **多种标注形状**：矩形、圆形、多边形、曲线、笔刷、点、线条、折线
- **2D/3D标注**：支持2D图像标注和3D体数据标注
- **智能标注**：集成深度学习模型进行自动标注
- **批量处理**：支持批量图像标注和播放功能

### 🤖 AI集成
- **ONNX模型支持**：检测、分割、姿态估计模型
- **自动标注**：基于预训练模型的智能标注
- **模型管理**：支持多种深度学习模型切换

### 🎨 用户体验
- **直观界面**：友好的交互设计和快捷键支持
- **实时预览**：实时显示标注结果
- **撤销/重做**：完整的操作历史管理
- **多语言支持**：国际化界面

## 🧩 功能介绍

### 文件管理
- 打开单张/文件夹图像、最近打开、导入/导出标注、删除/关闭文件
- 批量浏览（上一张/下一张）、播放/暂停（空格）

### 标注工具
- 形状：矩形、圆形、多边形、曲线、笔刷、点、线、折线
- 标签编辑：编辑标签、复制/删除标注、显示/隐藏标注、颜色编辑
- 视图：放大/缩小、适应窗口、原始尺寸、放大镜

### 3D 标注
- 读取连续 2D 切片构建 3D 视图，支持 3D 上的标注与导航

### AI 智能标注（ONNX）
- 检测、分割、姿态估计模型加载与切换
- 一键自动标注并支持人工修订

## 🚀 快速开始

### 系统要求

- **操作系统**：Windows 10/11 (64位)
- **内存**：建议8GB以上
- **显卡**：支持OpenGL的显卡（3D功能需要）

### 安装方式

#### 方式一：直接运行（推荐）
1. 下载最新版本的 `Labelme-DeepLearning.exe`
2. 双击运行即可使用

#### 方式二：从源码编译
1. 安装Qt 5.14.2或更高版本
2. 安装OpenCV 4.x
3. 安装Visual Studio 2017或更高版本
4. 克隆项目并编译：

```bash
git clone <repository-url>
cd Labelme-DeepLearning/src
qmake LabelMe.pro
make
```

## 📖 使用指南

### 基本操作

1. **打开图像**
   - 点击 `File` → `Open` 选择单张图像
   - 点击 `File` → `Open Dir` 打开图像目录

2. **创建标注**
   - 选择标注工具（矩形、圆形、多边形等）
   - 在图像上绘制标注区域
   - 输入标签名称

3. **编辑标注**
   - 右键点击标注进行编辑
   - 使用 `Edit` 菜单进行批量操作

### 快捷键

| 功能 | 快捷键 |
|------|--------|
| 打开文件 | `Ctrl+O` |
| 保存 | `Ctrl+S` |
| 撤销 | `Ctrl+Z` |
| 重做 | `Ctrl+Shift+Z` |
| 下一张 | `D` |
| 上一张 | `A` |
| 播放/暂停 | `Space` |

### AI智能标注

1. **加载模型**
   - 点击 `Model` → `Select Detection Weights` 加载检测模型
   - 点击 `Model` → `Select Segmentation Weights` 加载分割模型
   - 点击 `Model` → `Select Pose Weights` 加载姿态估计模型

2. **自动标注**
   - 模型加载后，软件会自动进行智能标注
   - 可以手动调整和编辑AI生成的标注

## 🏗️ 项目结构

```
Labelme-DeepLearning/
├── src/                    # 源代码
│   ├── main.cpp           # 主程序入口
│   ├── mainwindow.*       # 主窗口
│   ├── actionsinit.*      # 动作管理
│   ├── centralwidget.*    # 中心组件
│   ├── brush.*            # 笔刷工具
│   ├── circle.*           # 圆形工具
│   ├── rectangle.*        # 矩形工具
│   ├── polygons.*         # 多边形工具
│   ├── curve.*            # 曲线工具
│   ├── inference.*        # 推理引擎
│   └── icons/             # 图标资源
├── examples/              # 示例文件
├── docs/                  # 文档
├── onnxFile/             # ONNX模型文件
└── bin/                   # 可执行文件
```

## 🔧 技术栈

- **GUI框架**：Qt 5.14.2
- **图像处理**：OpenCV 4.11.0
- **深度学习**：ONNX Runtime 1.15.1
- **编程语言**：C++17
- **构建系统**：qmake

## 🧱 环境依赖

| 组件 | 推荐版本 | 备注 |
|---|---|---|
| 操作系统 | Windows 10/11 64-bit | 必需 |
| Qt | 5.14.2（或兼容） | GUI 框架 |
| OpenCV | 4.x（示例含 4.0.1/4.11.0 动态库） | 图像处理 |
| ONNX Runtime | 1.15.1（CPU/GPU 目录均提供） | 推理引擎 |
| MSVC/Build Tools | VS 2017+（或兼容） | 编译（源码方式） |
| 显卡/OpenGL | 支持 OpenGL | 3D 功能需要 |

可执行目录（`bin/`、`DeepLearnning-Windows-X64/`）已包含常用依赖的 `.dll` 文件；从源码构建时需在系统中正确配置上述依赖（含环境变量与库路径）。

## 📁 支持的文件格式

### 输入格式
- **图像**：JPG, PNG, BMP, TIFF, GIF
- **标注**：JSON格式
- **模型**：ONNX格式

### 输出格式
- **标注文件**：JSON格式（兼容LabelMe）
- **图像**：支持多种图像格式导出

## 🤝 贡献指南

欢迎贡献代码！请遵循以下步骤：

1. Fork 项目
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 创建 Pull Request

## 📄 许可证

本项目采用 MIT 许可证 - 查看 [LICENSE](LICENSE) 文件了解详情。

## 👥 作者

- **陈攀** - 主要开发者

## 🙏 致谢

- 感谢 [LabelMe](https://github.com/wkentaro/labelme) 项目的启发
- 感谢 Qt 和 OpenCV 社区的支持
- 感谢所有贡献者的努力

## 🔄 更新日志

### master (2025-10-01)
- ✨ 初始版本发布
- 🤖 集成ONNX深度学习模型
- 🎨 友好的用户界面
- 📝 完整的文档和示例

### v1.0 (2025-10-16)

- ✨ 自动播放与暂停功能
- 🤖 快速定位检测结果
- 🎨 通过冒烟测试

### v1.1 (2025-10-30)

- ✨ 标注文件自动保存（yolo.txt，classes.txt，nodet.csv）
- 🤖 目标检测框的绘制交互
- 🎨 图像显示区域的拖拽和缩放
- 📝 无检测目标的图像信息存储

---

