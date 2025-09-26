<h1 align="center">MQTT JSON 客户端</h1>

<p align="center">
  <img alt="Github top language" src="https://img.shields.io/github/languages/top/karmueo/mqtt_template?color=56BEB8">
  <img alt="Github language count" src="https://img.shields.io/github/languages/count/karmueo/mqtt_template?color=56BEB8">
  <img alt="Repository size" src="https://img.shields.io/github/repo-size/karmueo/mqtt_template?color=56BEB8">
  <img alt="License" src="https://img.shields.io/github/license/karmueo/mqtt_template?color=56BEB8">
</p>

## :dart: 项目简介 ##

一个 C++ MQTT 客户端，用于向 Mosquitto 代理发送 JSON 消息。该项目演示了如何将 MQTT 通信与 JSON 数据序列化集成，并提供交互式命令行界面来发送不同类型的命令。

## :sparkles: 功能特性 ##

:heavy_check_mark: 使用 libmosquitto 实现的 MQTT 客户端;\\\n:heavy_check_mark: 使用 nlohmann/json 进行 JSON 消息序列化;\\\n:heavy_check_mark: 交互式命令行界面;\\\n:heavy_check_mark: 支持多种命令类型;\\\n:heavy_check_mark: 跨平台 CMake 构建系统;\\\n:heavy_check_mark: 错误处理和连接管理;

## :rocket: 技术栈 ##

项目使用了以下技术:

- [Mosquitto](https://mosquitto.org/)
- [nlohmann/json](https://github.com/nlohmann/json)

## :white_check_mark: 环境要求 ##

开始之前 :checkered_flag:，需要安装以下依赖:

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install -y libmosquitto-dev mosquitto-clients nlohmann-json3-dev cmake g++ ninja-build
```

### CentOS/RHEL
```bash
sudo yum install -y mosquitto-devel cmake gcc-c++
# 对于 nlohmann/json，可能需要通过 vcpkg 安装或作为子模块包含
```

### macOS (Homebrew)
```bash
brew install mosquitto cmake nlohmann-json
```

## :checkered_flag: 快速开始 ##

```bash
# 克隆项目
$ git clone https://github.com/karmueo/mqtt_template
$ cd mqtt_template

# 创建构建目录
$ mkdir build
$ cd build

# 配置和构建
$ cmake ..
$ ninja

# 运行 MQTT JSON 客户端
$ ./mqtt_json_client
```

## :keyboard: 交互式命令 ##

程序提供交互式命令行界面:

```
MQTT JSON 客户端已启动。输入 'h' 获取帮助。

输入命令 (s/e/h/q):
```

### 可用命令:

- **s** - 发送开始录音命令
- **e** - 发送停止录音命令
- **h** - 显示帮助信息
- **q** - 退出程序

### JSON 消息示例:

**开始录音命令:**
```json
{
  "command": "start-recording",
  "start": "2020-09-25T9:00:00.000+08:00",
  "end": "2020-09-25T10:00:00.000+08:00",
  "sensor": {
    "id": "0"
  }
}
```

**停止录音命令:**
```json
{
  "command": "stop-recording",
  "start": "2020-09-25T9:00:00.000+08:00",
  "end": "2020-09-25T10:00:00.000+08:00",
  "sensor": {
    "id": "0"
  }
}
```

### 使用 Mosquitto Broker 测试

1. **启动 Mosquitto broker**:
```bash
# 在后台启动 mosquitto
mosquitto -d

# 或使用详细日志
mosquitto -v
```

2. **订阅命令主题**:
```bash
mosquitto_sub -t "command" -v
```

3. **运行客户端**:
```bash
./mqtt_json_client
```

4. **输入命令** (s 开始, e 停止) 并查看订阅者接收到的 JSON 消息。

## :memo: 配置说明 ##

您可以在 `src/main.cpp` 中修改以下参数:

- `host`: MQTT broker 地址 (默认: localhost)
- `port`: MQTT broker 端口 (默认: 1883)
- `topic`: MQTT 发布主题 (默认: command)
- 开始/停止命令的 JSON 数据结构

## :wrench: 使用不同的 JSON 库 ##

如果您更喜欢使用 RapidJSON 而不是 nlohmann/json:

1. 安装 RapidJSON:
```bash
sudo apt-get install -y rapidjson-dev
```

2. 修改 CMakeLists.txt 以包含 RapidJSON 头文件

由 <a href="https://github.com/karmueo" target="_blank">karmueo</a> 用 :heart: 制作

&#xa0;

<a href="#top">返回顶部</a>
