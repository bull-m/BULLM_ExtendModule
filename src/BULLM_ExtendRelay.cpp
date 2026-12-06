#include "BULLM_ExtendRelay.h"

namespace {
    constexpr int RELAY_DEFAULT_ADDRESS = -1;
    constexpr uint8_t RELAY_COUNT_PCA9536 = 4;
    constexpr uint8_t RELAY_COUNT_PCA9554 = 8;
    constexpr uint8_t RELAY_COUNT_PCA9555 = 16;
}

BULLM_ExtendRelay::BULLM_ExtendRelay() {
    create(BULLM_RELAY_PCA9536, RELAY_DEFAULT_ADDRESS, nullptr);
}

BULLM_ExtendRelay::BULLM_ExtendRelay(const uint8_t addr) {
    create(BULLM_RELAY_PCA9536, addr, nullptr);
}

BULLM_ExtendRelay::BULLM_ExtendRelay(const uint8_t addr, TwoWire &i2c) {
    create(BULLM_RELAY_PCA9536, addr, &i2c);
}

BULLM_ExtendRelay::BULLM_ExtendRelay(BULLM_RelayModel model) {
    create(model, RELAY_DEFAULT_ADDRESS, nullptr);
}

BULLM_ExtendRelay::BULLM_ExtendRelay(BULLM_RelayModel model, const uint8_t addr) {
    create(model, addr, nullptr);
}

BULLM_ExtendRelay::BULLM_ExtendRelay(BULLM_RelayModel model, const uint8_t addr, TwoWire &i2c) {
    create(model, addr, &i2c);
}

BULLM_ExtendRelay::~BULLM_ExtendRelay() {
    if (pca9536) delete pca9536;
    if (pca9554) delete pca9554;
    if (pca9555) delete pca9555;
    pca9536 = nullptr;
    pca9554 = nullptr;
    pca9555 = nullptr;
}

// 根据型号创建对应的芯片对象
void BULLM_ExtendRelay::create(BULLM_RelayModel model, int addr, TwoWire *i2c) {
    this->model = model;
    pca9536 = nullptr;
    pca9554 = nullptr;
    pca9555 = nullptr;

    switch (model) {
        case BULLM_RELAY_PCA9536:
            if (addr < 0) pca9536 = new BULLM_PCA9536();
            else if (i2c) pca9536 = new BULLM_PCA9536(static_cast<uint8_t>(addr), *i2c);
            else pca9536 = new BULLM_PCA9536(static_cast<uint8_t>(addr));
            break;
        case BULLM_RELAY_PCA9554:
            if (addr < 0) pca9554 = new BULLM_PCA9554();
            else if (i2c) pca9554 = new BULLM_PCA9554(static_cast<uint8_t>(addr), *i2c);
            else pca9554 = new BULLM_PCA9554(static_cast<uint8_t>(addr));
            break;
        case BULLM_RELAY_PCA9555:
            if (addr < 0) pca9555 = new BULLM_PCA9555();
            else if (i2c) pca9555 = new BULLM_PCA9555(static_cast<uint8_t>(addr), *i2c);
            else pca9555 = new BULLM_PCA9555(static_cast<uint8_t>(addr));
            break;
    }
}

uint8_t BULLM_ExtendRelay::relayCount() const {
    switch (model) {
        case BULLM_RELAY_PCA9536: return RELAY_COUNT_PCA9536;
        case BULLM_RELAY_PCA9554: return RELAY_COUNT_PCA9554;
        case BULLM_RELAY_PCA9555: return RELAY_COUNT_PCA9555;
    }
    return 0;
}

/*!
 *  @brief  设置I2C接口和硬件
 *  @return 如果成功则为true，否则为false
 */
bool BULLM_ExtendRelay::begin() {
    switch (model) {
        case BULLM_RELAY_PCA9536:
            if (!pca9536 || !pca9536->begin()) return false;
            // 先清除极性反转，再全部配置为输出
            return pca9536->setPolarity(0b00000000) && pca9536->setConfig(0b00000000);
        case BULLM_RELAY_PCA9554:
            if (!pca9554 || !pca9554->begin()) return false;
            // 先清除极性反转，再全部配置为输出
            return pca9554->setPolarity(0b00000000) && pca9554->setConfig(0b00000000);
        case BULLM_RELAY_PCA9555:
            if (!pca9555 || !pca9555->begin()) return false;
            return pca9555->setPolarity(0, 0b00000000) && pca9555->setPolarity(1, 0b00000000)
                   && pca9555->setConfig(0, 0b00000000) && pca9555->setConfig(1, 0b00000000);
    }
    return false;
}

/*!
 *  @brief  关闭所有输出
 *  @return 如果成功则为true，否则为false
 */
bool BULLM_ExtendRelay::closeAllRelay() {
    switch (model) {
        case BULLM_RELAY_PCA9536:
            return pca9536->writePort(0b00000000);
        case BULLM_RELAY_PCA9554:
            return pca9554->writePort(0b00000000);
        case BULLM_RELAY_PCA9555:
            return pca9555->writePort(0, 0b00000000) && pca9555->writePort(1, 0b00000000);
    }
    return false;
}

/*!
 *  @brief  打开所有输出
 *  @return 如果成功则为true，否则为false
 */
bool BULLM_ExtendRelay::openAllRelay() {
    switch (model) {
        case BULLM_RELAY_PCA9536:
            return pca9536->writePort(0b11111111);
        case BULLM_RELAY_PCA9554:
            return pca9554->writePort(0b11111111);
        case BULLM_RELAY_PCA9555:
            return pca9555->writePort(0, 0b11111111) && pca9555->writePort(1, 0b11111111);
    }
    return false;
}

/*!
 *  @brief  设置继电器状态
 *  @param  pin 继电器序号 (PCA9555 为 0~15, 其中 8~15 对应端口1)
 *  @param  state
 *  @return 如果成功则为true，否则为false
 */
bool BULLM_ExtendRelay::setRelay(uint8_t pin, bool state) {
    if (pin >= relayCount()) return false;

    switch (model) {
        case BULLM_RELAY_PCA9536:
            return pca9536->writePin(pin, state);
        case BULLM_RELAY_PCA9554:
            return pca9554->writePin(pin, state);
        case BULLM_RELAY_PCA9555:
            return pca9555->writePin(pin / 8, pin % 8, state);
    }
    return false;
}

/*!
 *  @brief  设置所有继电器状态
 *  @param  states 每一位对应一个继电器，1 为打开，0 为关闭 (PCA9555 低8位为端口0, 高8位为端口1)
 *  @return 如果成功则为true，否则为false
 */
bool BULLM_ExtendRelay::setRelayAll(uint16_t states) {
    switch (model) {
        case BULLM_RELAY_PCA9536:
            return pca9536->writePort(states & 0x0F);
        case BULLM_RELAY_PCA9554:
            return pca9554->writePort(states);
        case BULLM_RELAY_PCA9555:
            return pca9555->writePort(0, states)
                   && pca9555->writePort(1, states >> 8);
    }
    return false;
}

/*!
*  @brief  获取一个继电器状态（读取输出寄存器，即最后一次写入的状态）
*  @param  pin 继电器序号 (PCA9555 为 0~15, 其中 8~15 对应端口1)
*  @return 继电器状态，true 为打开
*/
bool BULLM_ExtendRelay::getRelay(uint8_t pin) {
    if (pin >= relayCount()) return false;

    return (getRelayAll() >> pin) & 0x01;
}

/*!
 *  @brief  获取所有继电器状态（读取输出寄存器，即最后一次写入的状态）
 *  @return 所有继电器状态，每一位 1 为打开 (PCA9555 低8位为端口0, 高8位为端口1)
 */
uint16_t BULLM_ExtendRelay::getRelayAll() {
    switch (model) {
        case BULLM_RELAY_PCA9536:
            return pca9536->readRegister(PCA9536_OUTPUT) & 0x0F;
        case BULLM_RELAY_PCA9554:
            return pca9554->readRegister(PCA9554_OUTPUT);
        case BULLM_RELAY_PCA9555:
            return (static_cast<uint16_t>(pca9555->readRegister(PCA9555_OUTPUT1)) << 8)
                   | pca9555->readRegister(PCA9555_OUTPUT0);
    }
    return 0;
}
