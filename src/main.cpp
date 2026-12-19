#include <Geode/Bindings.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/utils/file.hpp>
#include <asp/fs.hpp>

using namespace geode::prelude;

class $modify(MyRobotJump, PlayerObject) {
    struct Fields {
        float m_maxRobotYVel = 0.0f;
        bool m_isRobotJumping = false;
        std::string m_pendingSfx;
        float m_pendingDelay = 0.0f;
        bool m_hasPendingSfx = false;
    };

    void update(float dt) {
        PlayerObject::update(dt);

        if (!this->m_isRobot) {
            m_fields->m_isRobotJumping = false;
            m_fields->m_maxRobotYVel = 0.0f;
            return;
        }

        if (!this->m_isOnGround) {
            if (!m_fields->m_isRobotJumping) {
                m_fields->m_isRobotJumping = true;
                m_fields->m_maxRobotYVel = 0.0f;
            }
            if (this->m_yVelocity > m_fields->m_maxRobotYVel) {
                m_fields->m_maxRobotYVel = this->m_yVelocity;
            }
        } else {
            if (m_fields->m_isRobotJumping) {
                m_fields->m_isRobotJumping = false;
                classifyAndPlay(m_fields->m_maxRobotYVel);
            }
        }
    }

    void classifyAndPlay(float maxVel) {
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

        auto existsResult = asp::fs::exists(fullPath);
        if (!existsResult || !existsResult.unwrap()) {
            log::warn("Robot Jump SFX: file not found: {}", fullPath.string());
            return;
        }

        if (delayMs <= 0.0f) {
            FMODAudioEngine::sharedEngine()->playEffect(fullPath.string());
        } else {
            m_fields->m_pendingSfx = fullPath.string();
            m_fields->m_pendingDelay = delayMs / 1000.0f;
            m_fields->m_hasPendingSfx = true;
            this->scheduleOnce(schedule_selector(MyRobotJump::playPendingSfx), m_fields->m_pendingDelay);
        }
    }

    void playPendingSfx(float dt) {
        if (m_fields->m_hasPendingSfx && !m_fields->m_pendingSfx.empty()) {
            FMODAudioEngine::sharedEngine()->playEffect(m_fields->m_pendingSfx);
            m_fields->m_hasPendingSfx = false;
            m_fields->m_pendingSfx.clear();
        }
    }
};
