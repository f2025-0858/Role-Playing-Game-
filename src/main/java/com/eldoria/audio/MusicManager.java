package com.eldoria.audio;

import javafx.scene.media.Media;
import javafx.scene.media.MediaPlayer;
import java.net.URL;
import java.util.function.Consumer;

public class MusicManager {
    private MediaPlayer player;
    private double volume = 0.35;
    private Consumer<String> logConsumer = message -> {};

    public void setLogConsumer(Consumer<String> logConsumer) {
        this.logConsumer = logConsumer == null ? message -> {} : logConsumer;
    }

    public void setVolume(double volume) {
        this.volume = Math.max(0.0, Math.min(1.0, volume));
        if (player != null) player.setVolume(this.volume);
    }

    public double getVolume() { return volume; }

    public void playArmour() {
        playLoop("/com/eldoria/audio/armour_tender.mp3", "Armour by TENDER");
    }

    public void playDefaultMusic() {
        playArmour();
    }

    public void stop() {
        if (player != null) {
            player.stop();
            player.dispose();
            player = null;
        }
    }

    private void playLoop(String resourcePath, String displayName) {
        try {
            URL url = getClass().getResource(resourcePath);
            if (url == null) {
                logConsumer.accept("Music file missing: " + displayName + ". Add the MP3 in src/main/resources/com/eldoria/audio/.");
                return;
            }
            stop();
            Media media = new Media(url.toExternalForm());
            player = new MediaPlayer(media);
            player.setCycleCount(MediaPlayer.INDEFINITE);
            player.setVolume(volume);
            player.play();
            logConsumer.accept("Now playing: " + displayName);
        } catch (Exception ex) {
            logConsumer.accept("Music could not start. The game still works without audio.");
        }
    }
}
