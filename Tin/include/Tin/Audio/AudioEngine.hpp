#pragma once

#include "miniaudio/miniaudio.h"

#include <memory>

namespace Tin {
    class AudioEngine {
    public:
        AudioEngine();
        ~AudioEngine();

        // Plays a sound once
        void PlayOnce(const std::string& filename);

        // Returns miniaudio engine
        [[nodiscard]] ma_engine* GetMiniaudioEngine() const;
    private:
        std::unique_ptr<ma_engine> m_engine;
    };
}
