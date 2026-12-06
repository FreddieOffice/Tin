#pragma once

#include "Tin/Audio/AudioEngine.hpp"

#include <string>

namespace Tin {
    class Sound {
    public:
        Sound(AudioEngine& engine, const std::string& filename);

        // Destroys the sound
        void Destroy();

        // Plays the sound
        void Play(float volume = 1.0f, float pitch = 1.0f, bool loop = false);
        // Pauses the sound
        void Pause();
        // Stops the sound
        void Stop();

        // Checks if the sound is playing
        [[nodiscard]] bool IsPlaying() const;
        // Checks if the sound is looping
        [[nodiscard]] bool IsLooping() const;

        // Sets the sound volume
        void SetVolume(float volume);
        // Sets the sound pitch
        void SetPitch(float pitch);
        // Sets sound looping
        void SetLooping(bool looping);

        // Returns the sound volume
        [[nodiscard]] float GetVolume() const;
        // Returns the sound pitch
        [[nodiscard]] float GetPitch() const;
        // Returns the length in seconds
        [[nodiscard]] float GetLength() const;
        // Returns the miniaudio sound handle
        [[nodiscard]] ma_sound GetMiniaudioHandle() const;
    private:
        ma_sound m_handle;

        std::string m_filename;
    };
}
