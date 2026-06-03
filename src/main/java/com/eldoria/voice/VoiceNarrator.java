package com.eldoria.voice;

import java.util.List;
import java.util.concurrent.CompletableFuture;
import java.util.function.Consumer;

public class VoiceNarrator {
    public enum VoiceGender { MALE, FEMALE }

    private boolean audioEnabled;
    private VoiceGender voiceGender = VoiceGender.MALE;
    private double volume = 0.80;
    private Consumer<String> logConsumer = message -> {};

    public boolean isAudioEnabled() { return audioEnabled; }
    public void setAudioEnabled(boolean audioEnabled) { this.audioEnabled = audioEnabled; }
    public VoiceGender getVoiceGender() { return voiceGender; }
    public void setVoiceGender(VoiceGender voiceGender) { this.voiceGender = voiceGender == null ? VoiceGender.MALE : voiceGender; }
    public double getVolume() { return volume; }
    public void setVolume(double volume) { this.volume = Math.max(0.0, Math.min(1.0, volume)); }

    public void setLogConsumer(Consumer<String> logConsumer) {
        this.logConsumer = logConsumer == null ? message -> {} : logConsumer;
    }

    public void speak(String text) {
        String speaker = voiceGender == VoiceGender.MALE ? "Deep Male Narrator" : "Female Narrator";
        logConsumer.accept("[" + speaker + "]: " + text);
        if (audioEnabled) CompletableFuture.runAsync(() -> speakWithSystemVoice(text));
    }

    public void announceLevel(String levelName) {
        switch (levelName) {
            case "Ashvale Village" -> speak("Ashvale Village. The last safe place in Eldoria. Your journey begins here.");
            case "Dark Forest" -> speak("Dark Forest. Goblins and wolves hunt between the trees. Choose carefully.");
            case "Abandoned Mine" -> speak("Abandoned Mine. Treasure waits below, but the dead still guard the tunnels.");
            case "Cursed Swamp" -> speak("Cursed Swamp. Poison hangs in the air. Move fast or the swamp will drink your strength.");
            case "Malachar's Castle" -> speak("Malachar's Castle. The dark lord waits. This is the final road.");
            default -> speak("You enter " + levelName + ". Choose your next action.");
        }
    }

    public void askForChoice(String levelName, List<String> choices) {
        speak("In " + levelName + ", your available choices are: " + String.join(", ", choices) + ". Make your choice.");
    }

    private void speakWithSystemVoice(String text) {
        String os = System.getProperty("os.name").toLowerCase();
        try {
            if (os.contains("win")) {
                String gender = voiceGender == VoiceGender.MALE ? "Male" : "Female";
                int winVolume = (int) Math.round(volume * 100);
                String command = "Add-Type -AssemblyName System.Speech; "
                        + "$voice = New-Object System.Speech.Synthesis.SpeechSynthesizer; "
                        + "$voice.SelectVoiceByHints([System.Speech.Synthesis.VoiceGender]::" + gender + "); "
                        + "$voice.Rate = -2; $voice.Volume = " + winVolume + "; "
                        + "$voice.Speak('" + clean(text) + "')";
                new ProcessBuilder("powershell", "-NoProfile", "-Command", command).start();
            } else if (os.contains("mac")) {
                String voice = voiceGender == VoiceGender.MALE ? "Daniel" : "Samantha";
                new ProcessBuilder("say", "-v", voice, text).start();
            } else {
                new ProcessBuilder("spd-say", text).start();
            }
        } catch (Exception ignored) {
            // Narrator text remains visible, so audio failure never breaks the project.
        }
    }

    private String clean(String text) {
        return text.replace("'", "").replace("\"", "");
    }
}
