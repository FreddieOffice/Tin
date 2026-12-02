#include "Tin/TinPCH.hpp"
#include "Tin/Audio/AudioEngine.hpp"

#include "Tin/Core/Logger.hpp"

namespace Tin {
    AudioEngine::AudioEngine() : m_engine(std::make_unique<ma_engine>()) {
        ma_result result = ma_engine_init(nullptr, m_engine.get());
        if (result != MA_SUCCESS) {
            Logger::Log(Logger::Level::Error, "Failed to initialize the audio engine");
            return;
        }

        Logger::Log(Logger::Level::Info, "Successfully initialized the audio engine");
    }

    void AudioEngine::PlayOnce(const std::string& filename) {
        ma_engine_play_sound(m_engine.get(), filename.c_str(), nullptr);
    }

    AudioEngine::~AudioEngine() {
        ma_engine_uninit(m_engine.get());
    }

    ma_engine* AudioEngine::GetMiniaudioEngine() const {
        return m_engine.get();
    }
}
