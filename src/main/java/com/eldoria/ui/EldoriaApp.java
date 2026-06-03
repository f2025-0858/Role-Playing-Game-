package com.eldoria.ui;

import com.eldoria.audio.MusicManager;
import com.eldoria.characters.Enemy;
import com.eldoria.characters.GameCharacter;
import com.eldoria.combat.CombatSystem;
import com.eldoria.items.Item;
import com.eldoria.items.ItemFactory;
import com.eldoria.save.SaveManager;
import com.eldoria.voice.VoiceNarrator;
import com.eldoria.world.GameMap;
import com.eldoria.world.Room;
import javafx.application.Application;
import javafx.application.Platform;
import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Node;
import javafx.scene.Scene;
import javafx.scene.control.*;
import javafx.scene.layout.*;
import javafx.stage.Modality;
import javafx.stage.Stage;

import java.util.ArrayList;
import java.util.List;

public class EldoriaApp extends Application {
    private Stage stage;
    private GameCharacter player;
    private GameMap gameMap;
    private Enemy activeEnemy;

    private final CombatSystem combatSystem = new CombatSystem();
    private final SaveManager saveManager = new SaveManager();
    private final VoiceNarrator narrator = new VoiceNarrator();
    private final MusicManager musicManager = new MusicManager();

    private Label statsLabel;
    private Label roomTitleLabel;
    private TextArea roomText;
    private TextArea logArea;
    private VBox actionBox;
    private ProgressBar playerHpBar;
    private ProgressBar enemyHpBar;
    private Label playerHpText;
    private Label enemyHpText;

    public static void main(String[] args) { launch(args); }

    @Override
    public void start(Stage primaryStage) {
        stage = primaryStage;
        stage.setTitle("Eldoria - The Dark Lord's Curse");
        showStartScreen();
        musicManager.playDefaultMusic();
        stage.show();
    }

    private void showStartScreen() {
        BorderPane root = themedRoot("start-menu-bg");

        VBox menuPanel = new VBox(16);
        menuPanel.setAlignment(Pos.CENTER);
        menuPanel.getStyleClass().add("main-menu-panel");
        menuPanel.setMaxWidth(440);

        Label title = new Label("ELDORIA");
        title.getStyleClass().add("title");
        Label subtitle = new Label("The Dark Lord's Curse");
        subtitle.getStyleClass().add("subtitle");

        Button newGameButton = createMenuButton("New Game");
        newGameButton.setOnAction(event -> showIntroScreen());

        Button loadButton = createMenuButton("Load Game");
        loadButton.setDisable(!saveManager.saveExists());
        loadButton.setOnAction(event -> loadLastGame());

        Button settingsButton = createMenuButton("Settings");
        settingsButton.setOnAction(event -> showSettingsScreen());

        Button creditsButton = createMenuButton("Credits");
        creditsButton.setOnAction(event -> showCreditsScreen());

        Button exitButton = createMenuButton("Exit");
        exitButton.setOnAction(event -> Platform.exit());

        Label hint = new Label("Press a button to begin your journey");
        hint.getStyleClass().add("small-hint");

        menuPanel.getChildren().addAll(title, subtitle, newGameButton, loadButton, settingsButton, creditsButton, exitButton, hint);
        root.setCenter(menuPanel);
        setScene(root);
    }


    private void showIntroScreen() {
        BorderPane root = themedRoot("intro-bg");
        VBox panel = new VBox(18);
        panel.setAlignment(Pos.CENTER);
        panel.setMaxWidth(760);
        panel.getStyleClass().add("glass-panel");

        Label heading = new Label("The World of Eldoria");
        heading.getStyleClass().add("screen-heading");
        Label story = new Label("Eldoria was once a peaceful kingdom, but Malachar's curse has twisted its forests, mines, swamps and castle into places of danger. Your journey begins now: enter your hero's name, choose a class, follow the map, gather armour and weapons, then face Malachar in his castle.");
        story.getStyleClass().add("image-note");
        story.setWrapText(true);
        story.setMaxWidth(680);

        Button continueButton = createMenuButton("Continue to Hero Name");
        continueButton.setOnAction(event -> showCharacterSelectScreen());
        Button backButton = createMenuButton("Back");
        backButton.setOnAction(event -> showStartScreen());

        panel.getChildren().addAll(heading, story, continueButton, backButton);
        root.setCenter(panel);
        setScene(root);
    }

    private void showSettingsScreen() {
        BorderPane root = themedRoot("settings-bg");
        VBox panel = new VBox(18);
        panel.setAlignment(Pos.CENTER_LEFT);
        panel.setMaxWidth(620);
        panel.getStyleClass().add("glass-panel");

        Label heading = new Label("Settings");
        heading.getStyleClass().add("screen-heading");

        Label musicLabel = new Label("Music Track");
        musicLabel.getStyleClass().add("setting-label");
        Button armourButton = createMenuButton("Play Armour by TENDER");
        armourButton.setOnAction(e -> musicManager.playArmour());
        Button stopMusicButton = createMenuButton("Stop Music");
        stopMusicButton.setOnAction(e -> musicManager.stop());

        Slider musicSlider = new Slider(0, 1, musicManager.getVolume());
        musicSlider.setShowTickLabels(true);
        musicSlider.setShowTickMarks(true);
        musicSlider.valueProperty().addListener((obs, oldValue, newValue) -> musicManager.setVolume(newValue.doubleValue()));

        Label narratorLabel = new Label("Narrator Voice");
        narratorLabel.getStyleClass().add("setting-label");
        CheckBox narratorAudio = new CheckBox("Enable spoken narrator audio");
        narratorAudio.setSelected(narrator.isAudioEnabled());
        narratorAudio.setOnAction(e -> narrator.setAudioEnabled(narratorAudio.isSelected()));

        ComboBox<VoiceNarrator.VoiceGender> genderBox = new ComboBox<>();
        genderBox.getItems().addAll(VoiceNarrator.VoiceGender.MALE, VoiceNarrator.VoiceGender.FEMALE);
        genderBox.setValue(narrator.getVoiceGender());
        genderBox.valueProperty().addListener((obs, oldValue, newValue) -> narrator.setVoiceGender(newValue));

        Slider narratorSlider = new Slider(0, 1, narrator.getVolume());
        narratorSlider.setShowTickLabels(true);
        narratorSlider.setShowTickMarks(true);
        narratorSlider.valueProperty().addListener((obs, oldValue, newValue) -> narrator.setVolume(newValue.doubleValue()));

        Button testVoice = createMenuButton("Test Narrator");
        testVoice.setOnAction(e -> narrator.speak("Welcome to Eldoria. Your choices will decide the fate of the kingdom."));

        Button backButton = createMenuButton("Back");
        backButton.setOnAction(e -> showStartScreen());

        panel.getChildren().addAll(
                heading, musicLabel, armourButton, stopMusicButton,
                new Label("Music Volume"), musicSlider,
                narratorLabel, narratorAudio, new Label("Choose Male or Female Voice"), genderBox,
                new Label("Narrator Volume"), narratorSlider, testVoice, backButton
        );
        root.setCenter(panel);
        setScene(root);
    }

    private void showCreditsScreen() {
        BorderPane root = themedRoot("settings-bg");
        VBox panel = new VBox(14);
        panel.setAlignment(Pos.CENTER);
        panel.setMaxWidth(600);
        panel.getStyleClass().add("glass-panel");

        Label heading = new Label("Credits");
        heading.getStyleClass().add("screen-heading");
        Label names = new Label("Hashir Ibrahim Abbasi\nMuhammad Atif Ullah\nUsman Jan\nInshal Asmat\nRao Ali");
        names.getStyleClass().add("credits-text");
        Button back = createMenuButton("Back");
        back.setOnAction(e -> showStartScreen());
        panel.getChildren().addAll(heading, names, back);
        root.setCenter(panel);
        setScene(root);
    }

    private void showCharacterSelectScreen() {
        BorderPane root = themedRoot("character-bg");
        VBox panel = new VBox(18);
        panel.setAlignment(Pos.CENTER);
        panel.getStyleClass().add("glass-panel");
        panel.setMaxWidth(940);

        Label title = new Label("Choose Your Hero");
        title.getStyleClass().add("screen-heading");

        TextField nameField = new TextField("Hero");
        nameField.setMaxWidth(320);
        nameField.setPromptText("Enter hero name");

        ToggleGroup classGroup = new ToggleGroup();
        HBox cards = new HBox(18);
        cards.setAlignment(Pos.CENTER);
        RadioButton warrior = classCard("Warrior", "Strong sword and shield fighter. High attack and defense. Best for beginners.", classGroup);
        RadioButton mage = classCard("Mage", "Powerful spell caster. Very high damage, but weaker defense. Best for strategy.", classGroup);
        RadioButton archer = classCard("Archer", "Fast ranged fighter. Good speed and can strike quickly before enemies.", classGroup);
        warrior.setSelected(true);
        cards.getChildren().addAll(warrior, mage, archer);

        HBox buttons = new HBox(12);
        buttons.setAlignment(Pos.CENTER);
        Button startButton = createMenuButton("Begin Journey");
        startButton.setOnAction(event -> {
            String heroName = nameField.getText().trim().isEmpty() ? "Hero" : nameField.getText().trim();
            String selectedClass = selectedClassName(classGroup);
            player = saveManager.createPlayer(selectedClass, heroName);
            gameMap = new GameMap();
            activeEnemy = null;
            showGameScreen();
            appendLog("Welcome, " + heroName + " the " + selectedClass + ".");
            narrator.announceLevel(gameMap.getCurrentRoom().getName());
            narrator.askForChoice(gameMap.getCurrentRoom().getName(), availableChoiceText());
            saveCurrentGame(false);
        });
        Button backButton = createMenuButton("Back");
        backButton.setOnAction(event -> showStartScreen());
        buttons.getChildren().addAll(startButton, backButton);
        panel.getChildren().addAll(title, nameField, cards, buttons);
        root.setCenter(panel);
        setScene(root);
    }

    private RadioButton classCard(String className, String description, ToggleGroup group) {
        RadioButton card = new RadioButton(className + "\n\n" + description);
        card.setToggleGroup(group);
        card.setWrapText(true);
        card.setMinSize(250, 210);
        card.setMaxSize(250, 210);
        card.getStyleClass().add("class-card");
        return card;
    }

    private String selectedClassName(ToggleGroup group) {
        RadioButton selected = (RadioButton) group.getSelectedToggle();
        if (selected == null) return "Warrior";
        String text = selected.getText();
        if (text.startsWith("Mage")) return "Mage";
        if (text.startsWith("Archer")) return "Archer";
        return "Warrior";
    }

    private void showGameScreen() {
        BorderPane root = themedRoot(backgroundClassForRoom());

        Label header = new Label("Eldoria - The Dark Lord's Curse");
        header.getStyleClass().add("game-header");
        BorderPane.setAlignment(header, Pos.CENTER);
        root.setTop(header);

        VBox leftPanel = new VBox(12);
        leftPanel.getStyleClass().add("side-panel");
        statsLabel = new Label();
        statsLabel.getStyleClass().add("stats-box");
        statsLabel.setWrapText(true);
        playerHpText = new Label();
        playerHpText.getStyleClass().add("hp-text");
        playerHpBar = new ProgressBar(1);
        playerHpBar.setMaxWidth(Double.MAX_VALUE);
        Button inventoryButton = createActionButton("Inventory");
        inventoryButton.setOnAction(e -> showInventoryScreen());
        Button mapButton = createActionButton("World Map");
        mapButton.setOnAction(e -> showWorldMapScreen());
        Button saveButton = createActionButton("Save Game");
        saveButton.setOnAction(event -> saveCurrentGame(true));
        Button loadButton = createActionButton("Load Game");
        loadButton.setOnAction(event -> loadLastGame());
        Button settingsButton = createActionButton("Settings");
        settingsButton.setOnAction(event -> showSettingsScreen());
        leftPanel.getChildren().addAll(statsLabel, playerHpText, playerHpBar, inventoryButton, mapButton, saveButton, loadButton, settingsButton);
        root.setLeft(leftPanel);
        BorderPane.setMargin(leftPanel, new Insets(15));

        VBox centerPanel = new VBox(12);
        centerPanel.getStyleClass().add("center-panel");
        roomTitleLabel = new Label();
        roomTitleLabel.getStyleClass().add("room-title");
        roomText = new TextArea();
        roomText.setEditable(false);
        roomText.setWrapText(true);
        roomText.getStyleClass().add("room-box");
        enemyHpText = new Label("No enemy selected");
        enemyHpText.getStyleClass().add("hp-text");
        enemyHpBar = new ProgressBar(0);
        enemyHpBar.setMaxWidth(Double.MAX_VALUE);
        centerPanel.getChildren().addAll(roomTitleLabel, roomText, enemyHpText, enemyHpBar);
        VBox.setVgrow(roomText, Priority.ALWAYS);
        root.setCenter(centerPanel);
        BorderPane.setMargin(centerPanel, new Insets(15, 5, 15, 5));

        logArea = new TextArea();
        logArea.setEditable(false);
        logArea.setWrapText(true);
        logArea.getStyleClass().add("log-box");
        logArea.setPrefWidth(340);
        narrator.setLogConsumer(message -> Platform.runLater(() -> appendLog(message)));
        musicManager.setLogConsumer(message -> Platform.runLater(() -> appendLog(message)));
        root.setRight(logArea);
        BorderPane.setMargin(logArea, new Insets(15));

        actionBox = new VBox(10);
        actionBox.setPadding(new Insets(15));
        actionBox.getStyleClass().add("action-box");
        ScrollPane actionScroll = new ScrollPane(actionBox);
        actionScroll.setFitToWidth(true);
        actionScroll.setPrefHeight(185);
        actionScroll.getStyleClass().add("scroll-area");
        root.setBottom(actionScroll);

        setScene(root);
        updateGameScreen();
    }

    private void updateGameScreen() {
        if (player == null || gameMap == null) return;
        statsLabel.setText(player.display());
        playerHpText.setText("Player HP: " + player.getHp() + " / " + player.getMaxHp());
        playerHpBar.setProgress((double) player.getHp() / player.getMaxHp());
        Room room = gameMap.getCurrentRoom();
        roomTitleLabel.setText(room.getName());
        if (activeEnemy == null) {
            roomText.setText(room.display());
            enemyHpText.setText("No active enemy");
            enemyHpBar.setProgress(0);
            buildExplorationActions();
        } else {
            roomText.setText(room.display() + "\n\nCOMBAT MODE\n" + activeEnemy.display());
            enemyHpText.setText(activeEnemy.getName() + " HP: " + activeEnemy.getHp() + " / " + activeEnemy.getMaxHp());
            enemyHpBar.setProgress((double) activeEnemy.getHp() / activeEnemy.getMaxHp());
            buildCombatActions();
        }
    }

    private void buildExplorationActions() {
        actionBox.getChildren().clear();
        Room room = gameMap.getCurrentRoom();
        Label label = new Label("Available Actions");
        label.getStyleClass().add("action-heading");
        actionBox.getChildren().add(label);

        GridPane grid = actionGrid();
        int row = 0;
        if (!room.getEnemies().isEmpty()) {
            Button fightButton = createActionButton("Fight " + room.getEnemies().get(0));
            fightButton.setOnAction(event -> startCombat());
            grid.add(fightButton, 0, row++, 2, 1);
        }
        if (!room.getItems().isEmpty()) {
            Button pickUpButton = createActionButton("Pick Up " + room.getItems().get(0));
            pickUpButton.setOnAction(event -> pickUpItem());
            grid.add(pickUpButton, 0, row++, 2, 1);
        }
        int directionColumn = 0;
        for (String direction : room.availableDirections()) {
            Button button = createActionButton("Move " + direction);
            button.setOnAction(event -> move(direction));
            grid.add(button, directionColumn % 2, row + directionColumn / 2);
            directionColumn++;
        }
        row += Math.max(1, (directionColumn + 1) / 2);
        Button saveButton = createActionButton("Save Game");
        saveButton.setOnAction(event -> saveCurrentGame(true));
        Button menuButton = createActionButton("Main Menu");
        menuButton.setOnAction(event -> showStartScreen());
        grid.add(saveButton, 0, row);
        grid.add(menuButton, 1, row);
        actionBox.getChildren().add(grid);
    }

    private void buildCombatActions() {
        actionBox.getChildren().clear();
        Label label = new Label("Combat Actions");
        label.getStyleClass().add("action-heading");
        actionBox.getChildren().add(label);
        HBox buttons = new HBox(10);
        buttons.setAlignment(Pos.CENTER_LEFT);
        Button attackButton = createActionButton("Attack");
        attackButton.setOnAction(event -> playerAttack());
        Button defendButton = createActionButton("Defend");
        defendButton.setOnAction(event -> playerDefend());
        Button healthPotionButton = createActionButton("Use Health Potion");
        healthPotionButton.setOnAction(event -> useHealthPotion());
        Button manaPotionButton = createActionButton("Use Mana Potion");
        manaPotionButton.setOnAction(event -> useManaPotion());
        Button runButton = createActionButton("Run Away");
        runButton.setOnAction(event -> runAway());
        buttons.getChildren().addAll(attackButton, defendButton, healthPotionButton, manaPotionButton, runButton);
        actionBox.getChildren().add(buttons);
    }

    private GridPane actionGrid() {
        GridPane grid = new GridPane();
        grid.setHgap(10);
        grid.setVgap(10);
        ColumnConstraints c1 = new ColumnConstraints();
        c1.setHgrow(Priority.ALWAYS);
        ColumnConstraints c2 = new ColumnConstraints();
        c2.setHgrow(Priority.ALWAYS);
        grid.getColumnConstraints().addAll(c1, c2);
        return grid;
    }

    private void startCombat() {
        String enemyName = gameMap.getCurrentRoom().getEnemies().get(0);
        activeEnemy = Enemy.create(enemyName);
        narrator.speak(enemyName + " appears. Choose attack, defend, potion, or run.");
        appendLog("Combat started against " + enemyName + ".");
        updateGameScreen();
    }

    private void playerAttack() {
        appendLog(combatSystem.playerAttack(player, activeEnemy));
        if (!activeEnemy.isAlive()) { finishCombat(); return; }
        enemyTurn();
    }

    private void playerDefend() { appendLog(combatSystem.playerDefend(player)); enemyTurn(); }

    private void useHealthPotion() {
        if (!player.useHealthPotion()) { appendLog("No Health Potion available."); return; }
        appendLog(player.getName() + " used a Health Potion and restored 30 HP.");
        enemyTurn();
    }

    private void useManaPotion() {
        if (!player.useManaPotion()) { appendLog("No Mana Potion available."); return; }
        appendLog(player.getName() + " used a Mana Potion and restored 30 MP.");
        enemyTurn();
    }

    private void enemyTurn() {
        appendLog(combatSystem.enemyTurn(player, activeEnemy));
        if (!player.isAlive()) { showGameOverScreen(); return; }
        updateGameScreen();
    }

    private void finishCombat() {
        String enemyName = activeEnemy.getName();
        gameMap.getCurrentRoom().removeEnemy(enemyName);
        appendLog(enemyName + " was defeated.");
        appendLog(combatSystem.rewardPlayer(player, activeEnemy));
        activeEnemy = null;
        if (enemyName.equals("Malachar")) showWinScreen();
        else { saveCurrentGame(false); updateGameScreen(); }
    }

    private void runAway() { appendLog(player.getName() + " escaped combat and returned to exploring."); activeEnemy = null; updateGameScreen(); }

    private void pickUpItem() {
        Room room = gameMap.getCurrentRoom();
        if (room.getItems().isEmpty()) return;
        String itemName = room.getItems().get(0);
        Item item = ItemFactory.create(itemName);
        appendLog(item.applyTo(player));
        room.removeItem(itemName);
        saveCurrentGame(false);
        updateGameScreen();
    }

    private void move(String direction) {
        boolean moved = gameMap.move(direction);
        if (!moved) { appendLog("No exit to the " + direction + "."); return; }
        Room room = gameMap.getCurrentRoom();
        showGameScreen();
        appendLog(player.getName() + " moved to " + room.getName() + ".");
        if (room.getName().equals("Cursed Swamp")) {
            player.takeDamage(5);
            appendLog("The poisonous swamp drains 5 HP.");
            if (!player.isAlive()) { showGameOverScreen(); return; }
        }
        narrator.announceLevel(room.getName());
        narrator.askForChoice(room.getName(), availableChoiceText());
        saveCurrentGame(false);
        updateGameScreen();
    }


    private void showWorldMapScreen() {
        Stage dialog = new Stage();
        dialog.initOwner(stage);
        dialog.initModality(Modality.APPLICATION_MODAL);
        dialog.setTitle("World Map");
        BorderPane dialogRoot = themedRoot("map-bg");
        VBox panel = new VBox(16);
        panel.setAlignment(Pos.CENTER);
        panel.setMaxWidth(760);
        panel.getStyleClass().add("glass-panel");
        Label title = new Label("Map of Eldoria");
        title.getStyleClass().add("screen-heading");
        Label note = new Label("Ashvale Village leads to the Dark Forest, then the Abandoned Mine, the Cursed Swamp, and finally Malachar's Castle. Use this map screen to explain the journey during viva.");
        note.getStyleClass().add("image-note");
        note.setWrapText(true);
        note.setMaxWidth(680);
        Button close = createMenuButton("Close Map");
        close.setOnAction(e -> dialog.close());
        panel.getChildren().addAll(title, note, close);
        dialogRoot.setCenter(panel);
        Scene scene = new Scene(dialogRoot, 960, 600);
        scene.getStylesheets().add(getClass().getResource("/com/eldoria/ui/style.css").toExternalForm());
        dialog.setScene(scene);
        dialog.showAndWait();
    }

    private void showInventoryScreen() {
        Stage dialog = new Stage();
        dialog.initOwner(stage);
        dialog.initModality(Modality.APPLICATION_MODAL);
        dialog.setTitle("Inventory");
        BorderPane dialogRoot = themedRoot("inventory-bg");
        VBox box = new VBox(14);
        box.setPadding(new Insets(25));
        box.setAlignment(Pos.CENTER_LEFT);
        box.getStyleClass().add("glass-panel");
        Label title = new Label("Inventory");
        title.getStyleClass().add("screen-heading");
        Label inventory = new Label("Health Potions: " + player.getHealthPotions()
                + "\nMana Potions: " + player.getManaPotions()
                + "\nGold: " + player.getGold()
                + "\nAttack: " + player.getAttack()
                + "\nDefense: " + player.getDefense()
                + "\n\nCollected weapons and armor are applied directly to your stats.");
        inventory.getStyleClass().add("credits-text");
        Button close = createMenuButton("Close");
        close.setOnAction(e -> dialog.close());
        box.getChildren().addAll(title, inventory, close);
        dialogRoot.setCenter(box);
        Scene scene = new Scene(dialogRoot, 720, 500);
        scene.getStylesheets().add(getClass().getResource("/com/eldoria/ui/style.css").toExternalForm());
        dialog.setScene(scene);
        dialog.showAndWait();
    }

    private List<String> availableChoiceText() {
        List<String> choices = new ArrayList<>();
        Room room = gameMap.getCurrentRoom();
        if (!room.getEnemies().isEmpty()) choices.add("fight " + room.getEnemies().get(0));
        if (!room.getItems().isEmpty()) choices.add("pick up " + room.getItems().get(0));
        for (String direction : room.availableDirections()) choices.add("move " + direction);
        choices.add("save game");
        choices.add("open inventory");
        return choices;
    }

    private void saveCurrentGame(boolean showMessage) {
        boolean saved = player != null && gameMap != null && saveManager.saveGame(player, gameMap);
        if (showMessage) appendLog(saved ? "Game saved successfully." : "Save failed.");
    }

    private void loadLastGame() {
        SaveManager.LoadedGame loadedGame = saveManager.loadGame();
        if (loadedGame == null) { showAlert("No save found", "The save file could not be loaded."); return; }
        player = loadedGame.player();
        gameMap = loadedGame.map();
        activeEnemy = null;
        showGameScreen();
        appendLog("Loaded saved game for " + player.getName() + ".");
        narrator.announceLevel(gameMap.getCurrentRoom().getName());
        narrator.askForChoice(gameMap.getCurrentRoom().getName(), availableChoiceText());
    }

    private void showGameOverScreen() {
        saveManager.deleteSave();
        BorderPane root = themedRoot("game-over-bg");
        root.setCenter(endPanel("GAME OVER", "Your hero has fallen. Start again from Ashvale and try another path."));
        setScene(root);
    }

    private void showWinScreen() {
        saveManager.deleteSave();
        BorderPane root = themedRoot("victory-bg");
        root.setCenter(endPanel("YOU WIN", "Malachar is defeated. The curse over Eldoria is broken."));
        setScene(root);
    }

    private VBox endPanel(String titleText, String message) {
        VBox panel = new VBox(18);
        panel.setAlignment(Pos.CENTER);
        panel.getStyleClass().add("glass-panel");
        Label title = new Label(titleText);
        title.getStyleClass().add("title");
        Label subtitle = new Label(message);
        subtitle.getStyleClass().add("subtitle");
        subtitle.setWrapText(true);
        subtitle.setMaxWidth(680);
        Button mainMenuButton = createMenuButton("Main Menu");
        mainMenuButton.setOnAction(event -> showStartScreen());
        panel.getChildren().addAll(title, subtitle, mainMenuButton);
        return panel;
    }

    private BorderPane themedRoot(String styleClass) {
        BorderPane root = new BorderPane();
        root.getStyleClass().addAll("themed-root", styleClass);
        StackPane overlay = new StackPane();
        return root;
    }

    private String backgroundClassForRoom() {
        if (gameMap == null || gameMap.getCurrentRoom() == null) return "ashvale-bg";
        return switch (gameMap.getCurrentRoom().getName()) {
            case "Ashvale Village" -> "ashvale-bg";
            case "Dark Forest" -> "forest-bg";
            case "Abandoned Mine" -> "mine-bg";
            case "Cursed Swamp" -> "swamp-bg";
            case "Malachar's Castle" -> "castle-bg";
            default -> "ashvale-bg";
        };
    }

    private void appendLog(String message) {
        if (message == null || message.isBlank() || logArea == null) return;
        logArea.appendText(message + "\n\n");
    }

    private Button createMenuButton(String text) {
        Button button = new Button(text);
        button.getStyleClass().add("menu-button");
        button.setMaxWidth(340);
        return button;
    }

    private Button createActionButton(String text) {
        Button button = new Button(text);
        button.getStyleClass().add("action-button");
        button.setMaxWidth(Double.MAX_VALUE);
        HBox.setHgrow(button, Priority.ALWAYS);
        return button;
    }

    private void showAlert(String title, String message) {
        Alert alert = new Alert(Alert.AlertType.INFORMATION);
        alert.setTitle(title);
        alert.setHeaderText(null);
        alert.setContentText(message);
        alert.showAndWait();
    }

    private void setScene(javafx.scene.Parent root) {
        Scene scene = new Scene(root, 1280, 780);
        String css = getClass().getResource("/com/eldoria/ui/style.css").toExternalForm();
        scene.getStylesheets().add(css);
        stage.setScene(scene);
    }
}
