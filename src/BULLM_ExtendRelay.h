#ifndef BULLM_EXTEND_RELAY_H
#define BULLM_EXTEND_RELAY_H
#include "utils/BULLM_I2CDevice.h"
#include "utils/BULLM_PCA9536.h"
#include "utils/BULLM_PCA9554.h"
#include "utils/BULLM_PCA9555.h"

// 继电器扩展芯片型号
enum BULLM_RelayModel {
    BULLM_RELAY_PCA9536, // 4路
    BULLM_RELAY_PCA9554, // 8路
    BULLM_RELAY_PCA9555, // 16路
    // 按通道数命名的别名（CH 即 channel）
    BULLM_RELAY_CH4 = BULLM_RELAY_PCA9536,
    BULLM_RELAY_CH8 = BULLM_RELAY_PCA9554,
    BULLM_RELAY_CH16 = BULLM_RELAY_PCA9555
};

class BULLM_ExtendRelay {
public:
    BULLM_ExtendRelay(); // 默认 PCA9536
    BULLM_ExtendRelay(uint8_t addr); // 默认 PCA9536
    BULLM_ExtendRelay(uint8_t addr, TwoWire &i2c); // 默认 PCA9536
    BULLM_ExtendRelay(BULLM_RelayModel model);
    BULLM_ExtendRelay(BULLM_RelayModel model, uint8_t addr);
    BULLM_ExtendRelay(BULLM_RelayModel model, uint8_t addr, TwoWire &i2c);
    ~BULLM_ExtendRelay();
    bool begin();

    bool closeAllRelay();
    bool openAllRelay();
    bool setRelay(uint8_t pin, bool state);
    bool setRelayAll(uint16_t states);
    bool getRelay(uint8_t pin);
    uint16_t getRelayAll();

private:
    void create(BULLM_RelayModel model, int addr, TwoWire *i2c);
    uint8_t relayCount() const;

    BULLM_RelayModel model;
    BULLM_PCA9536 *pca9536;
    BULLM_PCA9554 *pca9554;
    BULLM_PCA9555 *pca9555;
};


#endif //BULLM_EXTEND_RELAY_H
