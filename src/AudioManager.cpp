#include "AudioManager.h"
#include <iostream>

AudioManager::AudioManager() {
    // Constructor
}

AudioManager::~AudioManager() {
    // Destructor
}

bool AudioManager::loadAudio() {
    bool success = true;
    
    // Load the announcement sounds
    success &= loadSound("assets/double_kill.wav", "double_kill");
    success &= loadSound("assets/triple_kill.wav", "triple_kill");
    success &= loadSound("assets/killing_spree.wav", "killing_spree");
    
    // Load the effect sounds
    // Try MP3 first, fall back to OGG if MP3 is not supported
    if (!loadSound("assets/gunshot.mp3", "gunshot")) {
        loadSound("assets/gunshot.ogg", "gunshot");
    }
    // Try headshot MP3 first, fall back to OGG if MP3 is not supported
    if (!loadSound("assets/headshot.mp3", "headshot")) {
        loadSound("assets/headshot.ogg", "headshot");
    }
    
    // Pre-assign sound buffers to dedicated sound objects for minimal latency
    auto gunshotIt = soundBuffers.find("gunshot");
    if (gunshotIt != soundBuffers.end()) {
        gunshotSound.setBuffer(gunshotIt->second);
        gunshotSound.setVolume(60.0f); // Lower volume for gunshot
    }
    
    auto headshotIt = soundBuffers.find("headshot");
    if (headshotIt != soundBuffers.end()) {
        headshotSound.setBuffer(headshotIt->second);
        headshotSound.setVolume(80.0f); // Higher volume for headshot
    }
    
    if (!success) {
        std::cerr << "Warning: Failed to load some audio files" << std::endl;
    }
    
    return success;
}

void AudioManager::playAnnouncement(int linesCleared) {
    std::string soundKey;
    
    switch (linesCleared) {
        case 2:
            soundKey = "double_kill";
            break;
        case 3:
            soundKey = "triple_kill";
            break;
        case 4:
            soundKey = "killing_spree";
            break;
        default:
            return; // No announcement for 1 line
    }
    
    auto it = soundBuffers.find(soundKey);
    if (it != soundBuffers.end()) {
        announcementSound.setBuffer(it->second);
        announcementSound.setVolume(75.0f); // Slightly lower volume
        announcementSound.play();
    }
}

void AudioManager::playGunshot() {
    // Stop any currently playing gunshot to avoid overlap, then play immediately
    if (gunshotSound.getStatus() == sf::Sound::Playing) {
        gunshotSound.stop();
    }
    gunshotSound.play();
}

void AudioManager::playExplosion() {
    // Stop any currently playing headshot to avoid overlap, then play immediately
    if (headshotSound.getStatus() == sf::Sound::Playing) {
        headshotSound.stop();
    }
    headshotSound.play();
}

bool AudioManager::loadSound(const std::string& filename, const std::string& key) {
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filename)) {
        std::cerr << "Failed to load audio file: " << filename << std::endl;
        return false;
    }
    
    soundBuffers[key] = std::move(buffer);
    return true;
}
