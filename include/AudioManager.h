#pragma once
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>

class AudioManager {
public:
    AudioManager();
    ~AudioManager();
    
    bool loadAudio();
    void playAnnouncement(int linesCleared);
    void playGunshot();
    void playExplosion();
    
private:
    std::unordered_map<std::string, sf::SoundBuffer> soundBuffers;
    sf::Sound announcementSound;
    sf::Sound gunshotSound;    // Dedicated sound object for gunshot
    sf::Sound headshotSound;   // Dedicated sound object for headshot
    
    bool loadSound(const std::string& filename, const std::string& key);
};
