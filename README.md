# Tank Battle（坦克大战）

一个使用 **C++17** 和 **ncurses** 开发的终端坦克对战游戏。（一个大一学生的神秘期末作业）

本项目是 C++ 课程设计项目，主要涉及面向对象程序设计、游戏逻辑、碰撞检测以及多文件项目组织。

## 功能特性

- 多种具有不同移动行为的坦克类型。
- 玩家控制坦克与敌方 AI。
- 基于地图的地形与障碍物碰撞检测。
- 子弹及其他游戏对象。
- 多关卡游戏结构。
- 基于 ncurses 的终端画面绘制。
- 游戏得分与状态显示。

## 环境要求

- 支持 C++17 的 C++ 编译器
- GNU Make
- ncurses 开发库

在 Ubuntu / WSL 环境下，可以通过以下命令安装依赖：

```bash
sudo apt update
sudo apt install g++ make libncurses-dev
```

## 编译与运行

克隆仓库：

```bash
git clone YOUR_REPOSITORY_URL
cd YOUR_REPOSITORY_NAME
```

编译项目：

```bash
make
```

运行游戏：

```bash
./main
```

清理编译文件：

```bash
make clean
```

## 项目结构

```text
.
├── heads/          # 头文件
├── objects/        # 游戏对象及坦克类
├── collision/      # 碰撞检测
├── maps/           # 地图相关文件
├── Game.C
├── Gui.C
├── Map.C
├── main.C
└── Makefile
```

## 游戏操作

通过方向键控制移动，其他具体键盘操作请参考游戏内的操作提示。

## 开发与学习内容

通过本项目，实践了以下内容：

- C++ 类、继承与多态
- 面向对象的游戏架构设计
- STL 容器与对象管理
- 碰撞检测与坐标系统
- 随机对象生成
- ncurses 终端图形绘制
- Makefile 与多文件编译
- 程序调试与迭代开发

---

**项目状态：** C++ 课程设计项目已完成。
