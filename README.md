# TinyML 课程项目工程说明

这是嵌入式课程最终项目 `4. 端设备 tinyML 应用开发` 的工程骨架。

目标不是再走一遍 `lab3-tinyml` 的 `model.h` 直出路线，而是改成老师要求的完整链路：

`Edge Impulse -> library export -> PlatformIO -> Wokwi`

## 当前实现

- 板卡：`Raspberry Pi Pico`
- 仿真：`Wokwi`
- 输入：两个滑动电位器，分别接 `GP26` 和 `GP27`
- 输出：蓝色 LED，接 `GP22`
- 推理方式：调用 `Edge Impulse` 导出的推理库

## 目录

- `src/main.cpp`：Wokwi 运行入口
- `include/project_config.h`：阈值与正类标签配置
- `include/edge_impulse_project.h`：自动生成的 Edge Impulse 头文件包装器
- `tools/generate_edge_impulse_tabular_csv.py`：生成可上传到 CSV Wizard 的示例数据
- `tools/import_edge_impulse_zip.py`：导入 Edge Impulse 导出库
- `diagram.json` / `wokwi.toml`：Wokwi 电路与仿真配置

## 推荐选题口径

本工程默认口径：

`基于 Edge Impulse 的双传感器端侧状态识别系统`

说明：

- 使用两个模拟量输入代替真实硬件采集
- 在 Edge Impulse 中上传 CSV 数据并训练 2 特征分类模型
- 导出 Arduino Library 到本工程
- 在 Wokwi 中实时运行推理并通过 LED 显示识别结果

## 你还需要做的事

1. 在 Edge Impulse Studio 创建项目。
2. 先生成一份可直接上传的示例 CSV：

```powershell
python tools/generate_edge_impulse_tabular_csv.py
```

3. 在 Edge Impulse Studio 里用 `CSV Wizard` 上传 `data/edge-impulse-tabular-demo.csv`。
4. 确认标签列是 `label`，特征列是 `sensor1`、`sensor2`。
5. 训练一个 `2-feature` 分类模型。
6. 在 `Deployment` 页面导出库 zip。
   推荐直接导出 `C++ library`，本工程也兼容 `Arduino library`。
7. 运行下面命令导入导出库：

```powershell
python tools/import_edge_impulse_zip.py "D:\path\to\your-edge-impulse-export.zip"
```

8. 如果你的正类标签不是 `trigger`，修改 `include/project_config.h`。
9. 编译工程：

```powershell
pio run
```

10. 在 VSCode/Wokwi 中启动仿真并录制视频、截图。

## 为什么这样做

因为课程项目 4 的本质要求不是“做一个能亮灯的 demo”，而是证明你完成了：

- 纯软件仿真
- TinyML 模型训练
- Edge Impulse 平台使用
- PlatformIO 工程集成
- Wokwi 端侧部署

这个工程把最难出错的本地集成部分先固定住，避免你后面在提交前临时拼接。
