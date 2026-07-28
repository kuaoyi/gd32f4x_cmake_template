# GD32F4xx 固件库工程模板

基于 GigaDevice GD32F4xx 标准外设库（Firmware Library V3.3.3）的裸机工程模板，同时支持 EIDE 和 CMake 两套构建系统。

## 目录结构

```
gd32f4/
├── Driver/
│   ├── CMSIS/                          # CMSIS 核心文件 + GD32F4xx 系统头文件
│   │   └── GD/GD32F4xx/
│   │       ├── Include/                # gd32f4xx.h, system_gd32f4xx.h
│   │       └── Source/
│   │           └── system_gd32f4xx.c   # 系统时钟初始化
│   └── GD32F4xx_standard_peripheral/
│       ├── Include/                    # 外设驱动头文件 (29 个)
│       └── Source/                     # 外设驱动源文件 (29 个)
├── Inc/                                # 用户头文件
│   ├── gd32f4xx_it.h                   # 中断服务函数声明
│   ├── gd32f4xx_libopt.h              # 外设库可选包含
│   ├── main.h                          # 主函数声明
│   └── systick.h                       # SysTick 配置
├── Src/                                # 用户源文件
│   ├── main.c                          # 主程序
│   ├── systick.c                       # SysTick 初始化
│   ├── gd32f4xx_it.c                   # 中断服务函数
│   ├── syscalls.c                      # newlib syscalls 实现
│   └── startup/                        # 启动文件（所有芯片型号）
│       ├── startup_gd32f405_425.S      # GD32F405 / GD32F425
│       ├── startup_gd32f407_427.S      # GD32F407 / GD32F427  ← 当前使用
│       └── startup_gd32f450_470.S      # GD32F450 / GD32F470
├── LD/                                 # 链接脚本（所有芯片型号）
│   ├── gd32f405_407_xE_flash.ld        # 512K Flash  ← 当前使用
│   ├── gd32f405_407_xG_flash.ld        # 1024K Flash
│   ├── gd32f405_407_xK_flash.ld        # 3072K Flash
│   ├── gd32f425_427_xE_flash.ld
│   ├── ...
│   ├── gd32f450xE_flash.ld
│   └── ...
├── cmake/
│   └── toolchain.cmake                 # ARM GCC 交叉编译工具链
├── gd32f405_407_xE_flash.ld            # 当前使用的链接脚本（根目录副本）
├── CMakeLists.txt                       # CMake 构建文件
├── RTE_Components.h                    # CMSIS RTE 组件配置
└── .vscode/                            # VS Code 配置
    ├── launch.json                     # Cortex-Debug 调试配置
    ├── settings.json                   # 编辑器 + 构建配置
    └── tasks.json                      # EIDE / CMake 任务
```

## 支持的 MCU 型号

| 系列 | 具体型号 |
|------|----------|
| GD32F405 | F405VG, F405ZG, F405RG |
| GD32F407 | F407VE, F407ZE, F407RE, F407VG, F407ZG, F407RG |
| GD32F425 | F425VG, F425ZG, F425RG |
| GD32F427 | F427VE, F427ZE, F427RE, F427VG, F427ZG, F427RG |
| GD32F450 | F450VE, F450ZE, F450RE, F450VG, F450ZG, F450RG, F450VI, F450ZI, F450RI, F450VK, F450ZK, F450RK |
| GD32F470 | F470VE, F470ZE, F470RE, F470VG, F470ZG, F470RG, F470VI, F470ZI, F470RI, F470VK, F470ZK, F470RK |

## 前置条件

### 必需

- **ARM GCC 工具链** (`arm-none-eabi-`)
  - Ubuntu/Debian: `sudo apt install gcc-arm-none-eabi`
  - [ARM 官网下载](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain)

### VS Code 插件（推荐）

| 插件 | 用途 |
|------|------|
| [EIDE](https://marketplace.visualstudio.com/items?itemName=cl.eide) | EIDE 项目管理/构建 |
| [CMake Tools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) | CMake 集成 |
| [Cortex-Debug](https://marketplace.visualstudio.com/items?itemName=marus25.cortex-debug) | ARM 调试 |
| [clangd](https://marketplace.visualstudio.com/items?itemName=llvm-vs-code-extensions.vscode-clangd) | C/C++ 代码补全 |

### 调试/烧录

- **OpenOCD** + 调试器 (J-Link / ST-Link / DAP-Link)
- 在项目根目录创建 `openocd.cfg` 配置文件

## 更换目标芯片

### CMake

编辑 `CMakeLists.txt` 顶部三行：

```cmake
set(GD32_MCU          GD32F450)              # 芯片宏定义
set(GD32_STARTUP      startup_gd32f450_470.S) # Src/startup/ 下的启动文件
set(GD32_LINKER       LD/gd32f450xE_flash.ld) # LD/ 下对应的链接脚本
```

### EIDE

1. 修改 `build/Debug/builder.params`：
   - `defines`: 改为对应的 `GD32F450` 等宏
   - `sourceList`: 将 `Src/startup/startup_gd32f407_427.S` 替换为对应启动文件
   - `linker.link-scatter`: 改为对应的 `.ld` 路径

### 启动文件和链接脚本汇总

```
启动文件                        → 芯片          → 链接脚本 (root)
─────────────────────────────────────────────────────────────────
startup_gd32f405_425.S         → GD32F405/425  → LD/gd32f405_407_xE_flash.ld
startup_gd32f407_427.S         → GD32F407/427  → LD/gd32f407_xE_flash.ld
startup_gd32f450_470.S         → GD32F450/470  → LD/gd32f450xE_flash.ld
```

## 构建

### EIDE 构建 (VS Code)

- `Ctrl+Shift+B` → 选择 **EIDE: build**
- 或者在 EIDE 侧边栏点击 Build 按钮

### CMake 构建 (命令行)

```bash
# 配置 (Debug)
cmake -B build/cmake -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain.cmake

# 构建
cmake --build build/cmake

# 烧录 (需要 openocd.cfg)
cmake --build build/cmake --target flash
```

### CMake 构建 (VS Code)

1. `Ctrl+Shift+P` → `CMake: Configure`
2. `Ctrl+Shift+P` → `CMake: Build`
3. 或使用 `Ctrl+Shift+B` → 选择 CMake 任务

### 构建产物

| 文件 | 路径 |
|------|------|
| ELF | `build/cmake/gd32f4.elf` (CMake) / `build/Debug/gd32f4.elf` (EIDE) |
| HEX | `build/cmake/gd32f4.hex` (CMake 自动生成) |
| BIN | `build/cmake/gd32f4.bin` (CMake 自动生成) |

## 调试

### OpenOCD 配置

在项目根目录创建 `openocd.cfg`，根据你的调试器选择：

**J-Link 示例：**
```
source [find interface/jlink.cfg]
transport select swd
source [find target/gd32f4xx.cfg]
```

**ST-Link 示例：**
```
source [find interface/stlink.cfg]
transport select hla_swd
source [find target/gd32f4xx.cfg]
```

### 调试 (VS Code)

1. 确保已连接调试器
2. 按 `F5` 选择 **Debug (Flash & Launch)** 烧录并调试
3. 或选择 **Attach (No Flash)** 仅附加调试

## 如何作为模板使用

1. 将此仓库作为模板创建新项目
2. 修改 `Src/main.c` 中的代码
3. 根据你的芯片型号修改 MCU 配置（见上方「更换目标芯片」）
4. 创建你的 `openocd.cfg`
5. 开始开发

## 注意事项

- `Src/startup/` 目录包含所有芯片的启动文件，**构建系统只会编译被选中的那个**
- `LD/` 目录包含所有芯片的链接脚本，仅用于备用参考
- 根目录的 `.ld` 文件和 `Src/startup/` 中对应的 `.S` 文件是当前激活的
- EIDE 输出目录：`build/Debug/`；CMake 输出目录：`build/cmake/`
- 如使用 EIDE，请勿通过 git 忽略 `build/Debug/builder.params`（EIDE 项目配置文件）

## 许可

- GD32F4xx 固件库文件 &copy; GigaDevice Semiconductor Inc.
- 其余文件按项目需要添加许可
