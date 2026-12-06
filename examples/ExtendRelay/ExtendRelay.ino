// 新版继电器控制示例：通过 RELAY_CHANNELS 切换 4/8/16 路测试

#include <Arduino.h>
#include <Wire.h>
#include "BULLM_ExtendRelay.h"

// ==== 测试配置 ====
// 可选值: 4 (PCA9536) / 8 (PCA9554) / 16 (PCA9555)
#define RELAY_CHANNELS 4

#if RELAY_CHANNELS == 4
#define RELAY_MODEL BULLM_RELAY_CH4
#define RELAY_ADDR  0x41
#elif RELAY_CHANNELS == 8
#define RELAY_MODEL BULLM_RELAY_CH8
#define RELAY_ADDR  0x18
#elif RELAY_CHANNELS == 16
#define RELAY_MODEL BULLM_RELAY_CH16
#define RELAY_ADDR  0x20
#else
#error "RELAY_CHANNELS must be 4, 8 or 16"
#endif

BULLM_ExtendRelay extend(RELAY_MODEL, RELAY_ADDR);

// 打印所有通道状态
void printAllState() {
    Serial.print("All channels -> ");
    Serial.println(extend.getRelayAll(), BIN);
}

void setup() {
    Wire.begin(); // 初始化I2C
    Serial.begin(9600);

    Serial.print("Relay channels: ");
    Serial.println(RELAY_CHANNELS);

    if (!extend.begin()) {
        Serial.println("BULLM_ExtendRelay not found");
        return;
    }
    Serial.println("BULLM_ExtendRelay found");
    Serial.print("State before power -> ");
    printAllState(); // 断电前的继电器状态

    extend.closeAllRelay(); // 关闭所有继电器
}

void loop() {
    // 全部打开 / 全部关闭
    Serial.println("Open all");
    extend.openAllRelay();
    printAllState();
    delay(800);

    Serial.println("Close all");
    extend.closeAllRelay();
    printAllState();
    delay(800);

    // 逐个通道打开再关闭
    for (int i = 0; i < RELAY_CHANNELS; ++i) {
        extend.setRelay(i, true);
        Serial.print("Channel ");
        Serial.print(i);
        Serial.print(" on -> ");
        Serial.println(extend.getRelayAll(), BIN);
        delay(200);
        extend.setRelay(i, false);
    }

    delay(500);
}
