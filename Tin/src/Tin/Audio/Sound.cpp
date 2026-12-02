#include "Tin/TinPCH.hpp"
#include "Tin/Audio/Sound.hpp"

#include "Tin/Core/Logger.hpp"

namespace Tin {
    Sound::Sound(AudioEngine& engine, const std::string& filename) : m_filename(filename) {
        // Load the sound
        ma_result result = ma_sound_init_from_file(engine.GetMiniaudioEngine(), filename.c_str(), MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_ASYNC, nullptr, nullptr, &m_handle);
        if (result != MA_SUCCESS) {
            Logger::Log(Logger::Level::Error, "Failed to load sound with filename " + filename + ": " + ma_result_description(result));
            return;
        }

        Logger::Log(Logger::Level::Info, "Successfully loaded sound with filename " + filename);
    }

    void Sound::Destroy() {
        ma_sound_uninit(&m_handle);
    }

    void Sound::Play(float volume, float pitch, bool loop) {
        ma_sound_set_volume(&m_handle, volume);
        ma_sound_set_pitch(&m_handle, pitch);
        ma_sound_set_looping(&m_handle, loop ? true : false);
        ma_sound_start(&m_handle);
    }

    void Sound::Pause() {
        ma_sound_stop(&m_handle);
    }

    void Sound::Stop() {
        ma_sound_stop(&m_handle);
        ma_sound_seek_to_pcm_frame(&m_handle, 0);
    }

    bool Sound::IsPlaying() const {
        return ma_sound_is_playing(&m_handle);
    }

    bool Sound::IsLooping() const {
        return ma_sound_is_looping(&m_handle);
    }

    void Sound::SetVolume(float volume) {
        ma_sound_set_volume(&m_handle, volume);
    }

    void Sound::SetPitch(float pitch) {
        ma_sound_set_pitch(&m_handle, pitch);
    }

    void Sound::SetLooping(bool looping) {
        ma_sound_set_looping(&m_handle, looping ? true : false);
    }

    float Sound::GetVolume() const {
        return ma_sound_get_volume(&m_handle);
    }

    float Sound::GetPitch() const {
        return ma_sound_get_pitch(&m_handle);
    }

    float Sound::GetLength() const {
        float length;
        ma_sound_get_length_in_seconds(&m_handle, &length);

        return length;
    }

    ma_sound Sound::GetMiniaudioHandle() const {
        return m_handle;
    }
}
