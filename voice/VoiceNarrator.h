#ifndef VOICENARRATOR_H
#define VOICENARRATOR_H

#include <string>
#include <vector>
using namespace std;

class VoiceNarrator {
private:
    bool audioEnabled;

    string cleanTextForCommand(const string& text) const;
    void speakWithSystemVoice(const string& text) const;

public:
    VoiceNarrator();

    void setAudioEnabled(bool enabled);
    bool isAudioEnabled() const;
    void toggleAudio();

    void speak(const string& text) const;
    void announceLevel(const string& levelName) const;
    void askForChoice(const string& levelName, const vector<string>& choices) const;
};

#endif
