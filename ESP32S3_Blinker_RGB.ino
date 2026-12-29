/*
  点灯科技 Blinker：手机互联网控制 ESP32-S3 板载 RGB 大灯（WS2812）
  开发板：ESP32S3 Dev Module（S3-N16R8）   端口：COM6
  注意：ESP32 只支持 2.4GHz WiFi

  凭据说明：WiFi 名/密码和 Blinker 设备密钥放在 secrets.h 里（不进仓库）。
  首次使用请把 secrets.h.example 复制成 secrets.h 并填入自己的配置。

  —— 与旧版（ESP32 Dev Module + ledPin=2）的区别 ——
  S3 开发板上那颗最大的灯不是普通 LED，是 WS2812 可编程 RGB 灯。
  它不能用 digitalWrite() 直接点亮，必须按 WS2812 时序发数据。
  Arduino-ESP32 3.x 内核自带 rgbLedWrite()，不需要另装 NeoPixel 库。
*/

#define BLINKER_WIFI
#include <Blinker.h>

#include "secrets.h"   // auth / ssid / pswd 定义在这里，不进仓库

/* ---------- 板载 RGB 灯引脚 ----------
   多数 S3-N16R8 / ESP32-S3-DevKitC-1 v1.0 板：GPIO48
   若是 DevKitC-1 v1.1 版：GPIO38
   如果烧录后灯完全不亮，把 48 改成 38 再烧一次。
*/
#define RGB_PIN 48

const uint8_t BRIGHT = 40;   // 亮度 0~255；WS2812 很刺眼，40 左右刚好

BlinkerButton Button1("btn-abc");   // 键名必须和 App 里组件键名一致
bool ledState = false;              // 记录灯当前状态

// 统一在这里控制灯：亮 = 暖白光，灭 = 全黑
void setLed(bool on) {
  if (on) {
    rgbLedWrite(RGB_PIN,
                (uint8_t)(255 * BRIGHT / 255),
                (uint8_t)(180 * BRIGHT / 255),
                (uint8_t)(80  * BRIGHT / 255));
  } else {
    rgbLedWrite(RGB_PIN, 0, 0, 0);
  }
}

// App 按键回调：点一下翻转一次，不依赖下发 on/off
void button1_callback(const String & state) {
  String s = state;
  s.toLowerCase();
  BLINKER_LOG("get button state: ", state);

  // 忽略长按/松手，避免一次点击翻转两次
  if (s == "press" || s == "pressup") return;

  ledState = !ledState;
  setLed(ledState);
  Button1.print(ledState ? "on" : "off");
}

void setup() {
  Serial.begin(115200);
  BLINKER_DEBUG.stream(Serial);

  // 开机自检：红→绿→蓝，看到三色闪过说明灯和引脚都对
  rgbLedWrite(RGB_PIN, BRIGHT, 0, 0); delay(300);
  rgbLedWrite(RGB_PIN, 0, BRIGHT, 0); delay(300);
  rgbLedWrite(RGB_PIN, 0, 0, BRIGHT); delay(300);
  setLed(false);

  Blinker.begin(auth, ssid, pswd);
  Button1.attach(button1_callback);
  Button1.print("off");    // 上报初始状态，避免 App 与实际不一致
}

void loop() {
  Blinker.run();
}

/*
  —— App 端操作（点灯科技 Blinker）——
  1. 进入申请密钥的那个设备 → 编辑/自定义界面。
  2. 添加一个“按键/开关”组件，数据键名填：btn-abc。
  3. 保存后点它即可控制板载 RGB 大灯；手机切 4G/5G 也能远程控制。

  —— Arduino IDE 设置（S3 必看）——
  · 开发板：ESP32S3 Dev Module
  · 端口：COM6
  · Flash Size：16MB（N16R8 的 16 就是 16MB Flash）
  · PSRAM：OPI PSRAM（R8 是 8MB OPI PSRAM，不选会少 8MB 内存）
  · USB CDC On Boot：Disabled（这样 Serial 走 UART，才能从 CH343 看到日志）

  —— 排查 ——
  · 灯全不亮：先把 RGB_PIN 改成 38 重烧；仍不亮说明这颗灯不是 WS2812，改回 digitalWrite 方案。
  · 开机三色闪过、但按键没反应：检查 App 组件键名是否 btn-abc、WiFi 是否 2.4GHz、密码是否正确。
  · 上传报 Failed to connect：关掉串口监视器；或按住 BOOT 键，看到 Connecting... 再松手。
*/