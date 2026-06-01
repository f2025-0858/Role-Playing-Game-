#include "VoiceNarrator.h"
#include <iostream>
#include <cstdlib>
using namespace std;

VoiceNarrator::VoiceNarrator() : audioEnabled(false) {}

void VoiceNarrator::setAudioEnabled(bool enabled) {
    audioEnabled = enabled;
}

bool VoiceNarrator::isAudioEnabled() const {
    return audioEnabled;
}

void VoiceNarrator::toggleAudio() {
    audioEnabled = !audioEnabled;
}

string VoiceNarrator::cleanTextForCommand(const string& text) const {
    string cleaned;
    for (char c : text) {
        if (c == '"' || c == '\'' || c == '&' || c == '|' || c == '<' || c == '>') {
            cleaned += ' ';
        } else {
            cleaned += c;
        }
    }
    return cleaned;
}

void VoiceNarrator::speakWithSystemVoice(const string& text) const {
#ifdef _WIN32
    string safeText = cleanTextForCommand(text);
    string command = "powershell -NoProfile -Command \"Add-Type -AssemblyName System.Speech; "
                     "$voice = New-Object System.Speech.Synthesis.SpeechSynthesizer; "
                     "$voice.SelectVoiceByHints([System.Speech.Synthesis.VoiceGender]::Male); "
                     "$voice.Rate = -2; $voice.Volume = 90; "
                     "$voice.Speak('" + safeText + "')\"";
    system(command.c_str());
#else
    // On non-Windows systems this project keeps the visible narrator text.
    // That way the program still compiles and runs during submission.
    (void)text;
#endif
}

void VoiceNarrator::speak(const string& text) const {
    cout << "\n  [Deep Male Narrator]: " << text << "\n";

    if (audioEnabled) {
        speakWithSystemVoice(text);
    }
}

void VoiceNarrator::announceLevel(const string& levelName) const {
    if (levelName == "Ashvale Village") {
        speak("Ashvale Village. The last safe place in Eldoria. Your journey begins here.");
    } else if (levelName == "Dark Forest") {
        speak("Dark Forest. Goblins and wolves hunt between the trees. Choose carefully.");
    } else if (levelName == "Abandoned Mine") {
        speak("Abandoned Mine. The stones remember old screams. Treasure and danger wait below.");
    } else if (levelName == "Cursed Swamp") {
        speak("Cursed Swamp. Poison hangs in the air. Move fast, or the swamp will drink your strength.");
    } else if (levelName == "Malachar's Castle") {
        speak("Malachar's Castle. The dark lord waits. This is the final road.");
    } else {
        speak("You enter " + levelName + ". Choose your next action.");
    }
}

void VoiceNarrator::askForChoice(const string& levelName, const vector<string>& choices) const {
    string line = "In " + levelName + ", your available choices are: ";
    for (size_t i = 0; i < choices.size(); i++) {
        line += choices[i];
        if (i + 1 < choices.size()) {
            line += ", ";
        }
    }
    line += ". Make your choice.";
    speak(line);
}
