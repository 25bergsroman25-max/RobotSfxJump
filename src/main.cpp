#include <Geode/Bindings.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/utils/file.hpp>
#include <asp/fs.hpp>

using namespace geode::prelude;

class $modify(MyRobotJump, PlayerObject) {
    float m_maxRobotYVel = 0.0f;
    bool m_isRobotJumping = false;

    void update(float dt) {
        PlayerObject::update(dt);

        if (!this->m_isRobot) {
            m_isRobotJumping = false;
            m_maxRobotYVel = 0.0f;
            return;
        }

        if (!this->m_isOnGround) {
            if (!m_isRobotJumping) {
                m_isRobotJumping = true;
                m_maxRobotYVel = 0.0f;
            }
            if (this->m_yVelocity > m_maxRobotYVel) {
                m_maxRobotYVel = this->m_yVelocity;
            }
        } else {
            if (m_isRobotJumping) {
                m_isRobotJumping = false;
                classifyAndPlay(m_maxRobotYVel);
            }
        }
    }

    void classifyAndPlay(float maxVel) {
        // Пороги требуют калибровки в игре
        float lowThreshold = 5.4f;
        float highThreshold = 5.6f;

        auto mod = Mod::get();
        std::string sfx;
        float delayMs;

        if (maxVel < lowThreshold) {
            sfx = mod->getSettingValue<std::string>("low-jump-sfx");
            delayMs = mod->getSettingValue<float>("low-jump-delay");
        } else if (maxVel < highThreshold) {
            sfx = mod->getSettingValue<std::string>("mid-jump-sfx");
            delayMs = mod->getSettingValue<float>("mid-jump-delay");
        } else {
            sfx = mod->getSettingValue<std::string>("high-jump-sfx");
            delayMs = mod->getSettingValue<float>("high-jump-delay");
        }

        if (!sfx.empty()) {
            playCustomSound(sfx, delayMs);
        }
    }

    void playCustomSound(const std::string& filename, float delayMs) {
        auto configDir = Mod::get()->getConfigDir();
        auto fullPath = configDir / filename;

        // Geode 6.0 использует asp::fs вместо std::filesystem
        auto existsResult = asp::fs::exists(fullPath);
        if (!existsResult) {
            return; // файл не существует, пропускаем
        }

        if (delayMs <= 0.0f) {
            FMODAudioEngine::sharedEngine()->playEffect(fullPath.string());
        } else {
            // Отложенное воспроизведение: требуется сохранить путь и использовать scheduleOnce
            // Здесь нужна дополнительная логика для обратного вызова
        }
    }
};
