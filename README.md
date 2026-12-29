# ESP32S3_Blinker_RGB

用点灯科技（Blinker）App 通过互联网远程控制 ESP32-S3 开发板板载 RGB 灯（WS2812）。

## 硬件

| 项目 | 参数 |
|---|---|
| 开发板 | ESP32-S3-N16R8（16MB Flash / 8MB OPI PSRAM） |
| 板载 RGB 灯 | WS2812，信号脚 GPIO48（DevKitC-1 v1.1 版为 GPIO38） |
| 烧录口 | CH343 USB 转串口（VID_1A86 / PID_55D3），Windows 自带 CDC 驱动 |
| 串口 | COM6 |

## Arduino IDE 设置

| 菜单项 | 值 |
|---|---|
| 开发板 | ESP32S3 Dev Module |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
| PSRAM | OPI PSRAM |
| USB CDC On Boot | Disabled |

> Partition Scheme 必须改成 3MB APP 方案。默认 4MB 方案下本程序占 95%，
> 再加功能就会超出 1.2MB 上限；换方案后只占 39%。

## 配置（首次使用必做）

WiFi 名、密码和 Blinker 设备密钥**不写在代码里**，单独放在 `secrets.h`，该文件已被 `.gitignore` 排除。

1. 把 `secrets.h.example` 复制为 `secrets.h`
2. 填入自己的设备密钥、2.4GHz WiFi 名和密码
3. 编译上传

```cpp
char auth[] = "你的点灯科技设备密钥";
char ssid[] = "你的2.4GHz WiFi名称";
char pswd[] = "你的WiFi密码";
```

## 依赖

- ESP32 Arduino 内核 ≥ 3.0（本项目验证于 3.3.12），`rgbLedWrite()` 由内核提供，无需 NeoPixel 库
- Blinker 库（Arduino 库管理器安装）

## App 端

在设备自定义界面添加一个按键/开关组件，数据键名填 `btn-abc`，与代码中 `BlinkerButton Button1("btn-abc")` 一致。

## 已知注意事项

- 只支持 2.4GHz WiFi
- WS2812 关灯需发送 `(0,0,0)`，不能靠断电或停止发信号
- `loop()` 内不可使用 `delay()`，否则 Blinker 心跳超时、App 显示设备离线
- 上传前须关闭串口监视器，否则 COM6 被占用导致 `Failed to connect`
