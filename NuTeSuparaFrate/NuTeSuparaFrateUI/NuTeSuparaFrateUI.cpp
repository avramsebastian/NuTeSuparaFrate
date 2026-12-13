#include "NuTeSuparaFrateUI.h"
#include "BoardWidget.h"
#include "BoardConstants.h"
#include "EColor.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QSizePolicy>
#include <QMessageBox>
#include <QTimer>

#include <exception>

namespace
{
    constexpr int kGameWindowWidth = 1100;
    constexpr int kGameWindowHeight = 850;
    constexpr int kComputerTurnDelayMs = 1000;
    constexpr EColor kComputerColor = EColor::Blue;

    const QString kDarkBackground = "#20232A";
    const QString kAccentGreen = "#58D68D";
    const QString kWinnerGreen = "#27AE60";
    const QString kLightGray = "#CCCCCC";

    QString textStyle(const QString& color, int fontSize, bool isBold = false, int padding = 0)
    {
        QString style = QString("color: %1; font-size: %2px;").arg(color).arg(fontSize);
        if (isBold)
        {
            style += "font-weight: bold;";
        }
        if (padding > 0)
        {
            style += QString("padding: %1px;").arg(padding);
        }
        return style;
    }

    QString actionButtonStyle(const QString& color, const QString& hoverColor, const QString& pressedColor, int fontSize)
    {
        return QString(
            "QPushButton {"
            "background-color: %1;"
            "color: white;"
            "border: none;"
            "border-radius: 10px;"
            "font-size: %4px;"
            "font-weight: bold;"
            "}"
            "QPushButton:hover { background-color: %2; }"
            "QPushButton:pressed { background-color: %3; }"
            "QPushButton:disabled { background-color: #555B68; color: #AAAAAA; }")
            .arg(color, hoverColor, pressedColor)
            .arg(fontSize);
    }

    const QString kChoiceButtonStyle =
        "QPushButton {"
        "background-color: #3A3F4B;"
        "color: white;"
        "border: 2px solid #555B68;"
        "border-radius: 12px;"
        "font-size: 18px;"
        "font-weight: bold;"
        "}"
        "QPushButton:checked {"
        "background-color: #2878D0;"
        "border: 3px solid white;"
        "}"
        "QPushButton:hover {"
        "background-color: #4B5362;"
        "}";

    QPushButton* createChoiceButton(const QString& text)
    {
        auto* button = new QPushButton(text);
        button->setMinimumSize(150, 100);
        button->setStyleSheet(kChoiceButtonStyle);
        return button;
    }
}

NuTeSuparaFrateUI::NuTeSuparaFrateUI(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    setWindowTitle("Nu te supara, frate!");
    setMinimumSize(900, 650);

    m_pages = new QStackedWidget(ui.centralWidget);

    auto* mainLayout = new QVBoxLayout(ui.centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(m_pages);

    m_modeMenu = createModeMenu();
    m_playerCountMenu = createPlayerCountMenu();
    m_difficultyMenu = createDifficultyMenu();
    m_gamePage = createGamePage();

    m_pages->addWidget(m_modeMenu);
    m_pages->addWidget(m_playerCountMenu);
    m_pages->addWidget(m_difficultyMenu);
    m_pages->addWidget(m_gamePage);
    m_pages->setCurrentWidget(m_modeMenu);
}

NuTeSuparaFrateUI::~NuTeSuparaFrateUI()
{
    if (m_game)
    {
        m_game->RemoveListener(this);
    }
}

QVBoxLayout* NuTeSuparaFrateUI::createMenuLayout(QWidget* menuPage, const QString& subtitle)
{
    menuPage->setStyleSheet(QString("QWidget { background-color: %1; }").arg(kDarkBackground));

    auto* layout = new QVBoxLayout(menuPage);
    layout->setContentsMargins(50, 40, 50, 40);
    layout->setSpacing(25);

    auto* titleLabel = new QLabel("NU TE SUPARA, FRATE!");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(textStyle("white", 34, true));

    auto* subtitleLabel = new QLabel(subtitle);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setStyleSheet(textStyle(kLightGray, 20));

    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addWidget(subtitleLabel);

    return layout;
}

QPushButton* NuTeSuparaFrateUI::createBackButton()
{
    auto* backButton = new QPushButton("BACK");
    backButton->setMinimumSize(160, 45);
    backButton->setStyleSheet(actionButtonStyle("#555B68", "#656C7A", "#44495A", 16));
    connect(backButton, &QPushButton::clicked, this, [this]()
        {
            m_pages->setCurrentWidget(m_modeMenu);
        });
    return backButton;
}

QWidget* NuTeSuparaFrateUI::createModeMenu()
{
    auto* menuPage = new QWidget();
    QVBoxLayout* layout = createMenuLayout(menuPage, "Choose the game mode");

    auto* modeLayout = new QHBoxLayout();
    modeLayout->setSpacing(20);

    QPushButton* playerVsPlayerButton = createChoiceButton("PLAYER VS PLAYER");
    QPushButton* playerVsComputerButton = createChoiceButton("PLAYER VS AI");
    modeLayout->addWidget(playerVsPlayerButton);
    modeLayout->addWidget(playerVsComputerButton);
    layout->addLayout(modeLayout);
    layout->addStretch();

    connect(playerVsPlayerButton, &QPushButton::clicked, this, [this]()
        {
            m_pages->setCurrentWidget(m_playerCountMenu);
        });
    connect(playerVsComputerButton, &QPushButton::clicked, this, [this]()
        {
            m_pages->setCurrentWidget(m_difficultyMenu);
        });

    return menuPage;
}

QWidget* NuTeSuparaFrateUI::createPlayerCountMenu()
{
    auto* menuPage = new QWidget();
    QVBoxLayout* layout = createMenuLayout(menuPage, "Choose the number of players");

    auto* playerCountLayout = new QHBoxLayout();
    playerCountLayout->setSpacing(20);

    auto* playerCountGroup = new QButtonGroup(menuPage);
    playerCountGroup->setExclusive(true);

    for (int playerCount = IGame::kMinPlayerCount; playerCount <= IGame::kMaxPlayerCount; ++playerCount)
    {
        QPushButton* button = createChoiceButton(QString("%1 PLAYERS").arg(playerCount));
        button->setCheckable(true);
        button->setChecked(playerCount == m_selectedPlayerCount);

        playerCountGroup->addButton(button, playerCount);
        playerCountLayout->addWidget(button);
    }

    connect(playerCountGroup, &QButtonGroup::idClicked, this, [this](int playerCount)
        {
            m_selectedPlayerCount = playerCount;
        });

    layout->addLayout(playerCountLayout);

    auto* startButton = new QPushButton("START GAME");
    startButton->setMinimumSize(220, 60);
    startButton->setStyleSheet(actionButtonStyle("#27AE60", "#219653", "#196F3D", 20));
    connect(startButton, &QPushButton::clicked, this, [this]()
        {
            startGame(m_selectedPlayerCount, EPlayerType::Human);
        });

    layout->addWidget(startButton, 0, Qt::AlignHCenter);
    layout->addWidget(createBackButton(), 0, Qt::AlignHCenter);
    layout->addStretch();

    return menuPage;
}

QWidget* NuTeSuparaFrateUI::createDifficultyMenu()
{
    auto* menuPage = new QWidget();
    QVBoxLayout* layout = createMenuLayout(menuPage, "Choose the difficulty");

    auto* difficultyLayout = new QHBoxLayout();
    difficultyLayout->setSpacing(20);

    QPushButton* easyButton = createChoiceButton("EASY");
    QPushButton* hardButton = createChoiceButton("HARD");
    difficultyLayout->addWidget(easyButton);
    difficultyLayout->addWidget(hardButton);
    layout->addLayout(difficultyLayout);

    layout->addWidget(createBackButton(), 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(easyButton, &QPushButton::clicked, this, [this]()
        {
            startGame(IGame::kMinPlayerCount, EPlayerType::EasyAI);
        });
    connect(hardButton, &QPushButton::clicked, this, [this]()
        {
            startGame(IGame::kMinPlayerCount, EPlayerType::HardAI);
        });

    return menuPage;
}

QWidget* NuTeSuparaFrateUI::createGamePage()
{
    auto* gamePage = new QWidget();

    auto* mainLayout = new QHBoxLayout(gamePage);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(20);

    m_boardWidget = new BoardWidget();
    connect(m_boardWidget, &BoardWidget::moveMessage, this, [this](const QString& message)
        {
            m_statusLabel->setText(message);
        });

    mainLayout->addWidget(m_boardWidget, 3);
    mainLayout->addWidget(createInfoPanel(), 1);

    return gamePage;
}

QWidget* NuTeSuparaFrateUI::createInfoPanel()
{
    auto* infoPanel = new QWidget();
    infoPanel->setMinimumWidth(220);
    infoPanel->setMaximumWidth(300);
    infoPanel->setStyleSheet(QString("background-color: %1; border-radius: 10px;").arg(kDarkBackground));

    auto* infoLayout = new QVBoxLayout(infoPanel);
    infoLayout->setContentsMargins(15, 20, 15, 20);
    infoLayout->setSpacing(15);

    auto* infoTitle = new QLabel("GAME INFO");
    infoTitle->setAlignment(Qt::AlignCenter);
    infoTitle->setStyleSheet(textStyle("white", 20, true));
    infoLayout->addWidget(infoTitle);

    m_playerCountLabel = new QLabel();
    m_playerCountLabel->setStyleSheet(textStyle("white", 15));
    infoLayout->addWidget(m_playerCountLabel);

    auto* playersTitle = new QLabel("Players:");
    playersTitle->setStyleSheet(textStyle("white", 17, true));
    infoLayout->addWidget(playersTitle);

    for (int colorIndex = 0; colorIndex < BoardConstants::kColorCount; ++colorIndex)
    {
        auto* playerLabel = new QLabel();
        playerLabel->setStyleSheet(textStyle("white", 16, false, 5));
        playerLabel->hide();
        infoLayout->addWidget(playerLabel);
        m_playerLabels.push_back(playerLabel);
    }

    m_currentPlayerLabel = new QLabel("Current player: -");
    m_currentPlayerLabel->setWordWrap(true);
    m_currentPlayerLabel->setStyleSheet(textStyle(kAccentGreen, 16, true, 10));
    infoLayout->addWidget(m_currentPlayerLabel);

    m_diceLabel = new QLabel("Dice: -");
    m_diceLabel->setStyleSheet(textStyle("white", 17, false, 10));
    infoLayout->addWidget(m_diceLabel);

    m_rollDiceButton = new QPushButton("ROLL THE DICE");
    m_rollDiceButton->setMinimumHeight(55);
    m_rollDiceButton->setStyleSheet(actionButtonStyle("#2878D0", "#1F65B5", "#174D8A", 17));
    connect(m_rollDiceButton, &QPushButton::clicked, this, &NuTeSuparaFrateUI::rollDice);
    infoLayout->addWidget(m_rollDiceButton);

    m_statusLabel = new QLabel("Setting up the game...");
    m_statusLabel->setWordWrap(true);
    m_statusLabel->setStyleSheet(textStyle(kLightGray, 15, false, 10));
    infoLayout->addWidget(m_statusLabel);

    infoLayout->addStretch();

    return infoPanel;
}

void NuTeSuparaFrateUI::startGame(int playerCount, EPlayerType opponentType)
{
    try
    {
        if (m_game)
        {
            m_game->RemoveListener(this);
        }
        m_game = IGame::Produce();
        m_game->SetPlayerType(kComputerColor, opponentType);
        m_game->AddListener(this);
        m_game->Start(playerCount);
    }
    catch (const std::exception& e)
    {
        m_game.reset();
        QMessageBox::critical(this, "Could not start the game", QString::fromUtf8(e.what()));
        return;
    }

    m_boardWidget->setGame(m_game.get());
    showPlayers();

    m_currentPlayerLabel->setText("Current player: " + playerName(m_game->GetCurrentPlayer()));
    m_diceLabel->setText("Dice: -");
    m_statusLabel->setText("The game has started!");
    updateTurnControls();

    m_pages->setCurrentWidget(m_gamePage);
    resize(kGameWindowWidth, kGameWindowHeight);
}

void NuTeSuparaFrateUI::rollDice()
{
    if (!m_game)
    {
        return;
    }

    try
    {
        m_game->RollDice();
    }
    catch (const std::exception& e)
    {
        QMessageBox::warning(this, "Roll the dice", QString::fromUtf8(e.what()));
    }
}

void NuTeSuparaFrateUI::playComputerTurn()
{
    m_isComputerTurnScheduled = false;
    if (!m_game || !m_game->IsComputerTurn())
    {
        return;
    }

    try
    {
        m_game->PlayComputerTurn();
    }
    catch (const std::exception& e)
    {
        QMessageBox::warning(this, "Computer turn", QString::fromUtf8(e.what()));
    }
}

void NuTeSuparaFrateUI::showPlayers()
{
    const std::vector<EColor> players = m_game->GetPlayers();
    m_playerCountLabel->setText(QString("Number of players: %1").arg(players.size()));

    for (std::size_t labelIndex = 0; labelIndex < m_playerLabels.size(); ++labelIndex)
    {
        const bool isPlaying = labelIndex < players.size();
        m_playerLabels[labelIndex]->setVisible(isPlaying);
        if (isPlaying)
        {
            m_playerLabels[labelIndex]->setText(playerName(players[labelIndex]));
        }
    }
}

void NuTeSuparaFrateUI::updateTurnControls()
{
    const bool isComputerTurn = m_game && m_game->IsComputerTurn();
    m_rollDiceButton->setEnabled(m_game && m_game->GetState() == EGameState::WaitingForRoll && !isComputerTurn);

    if (isComputerTurn && !m_isComputerTurnScheduled)
    {
        m_isComputerTurnScheduled = true;
        QTimer::singleShot(kComputerTurnDelayMs, this, &NuTeSuparaFrateUI::playComputerTurn);
    }
}

QString NuTeSuparaFrateUI::playerName(EColor player) const
{
    const EPlayerType playerType = m_game ? m_game->GetPlayerType(player) : EPlayerType::Human;
    if (playerType == EPlayerType::Human)
    {
        return colorToString(player);
    }
    return QString("%1 (%2)").arg(colorToString(player), playerTypeToString(playerType));
}

QString NuTeSuparaFrateUI::colorToString(EColor color)
{
    switch (color)
    {
    case EColor::Red:
        return "Red";

    case EColor::Blue:
        return "Blue";

    case EColor::Green:
        return "Green";

    case EColor::Yellow:
        return "Yellow";
    }

    return "Unknown";
}

QString NuTeSuparaFrateUI::playerTypeToString(EPlayerType playerType)
{
    switch (playerType)
    {
    case EPlayerType::Human:
        return "Human";

    case EPlayerType::EasyAI:
        return "Easy AI";

    case EPlayerType::HardAI:
        return "Hard AI";
    }

    return "Unknown";
}

int NuTeSuparaFrateUI::selectedPlayerCount() const
{
    return m_selectedPlayerCount;
}

void NuTeSuparaFrateUI::OnDiceRolled(EColor player, int diceValue)
{
    m_diceLabel->setText(QString("Dice: %1 (%2)").arg(diceValue).arg(colorToString(player)));
    m_boardWidget->setDiceValue(diceValue);
    m_statusLabel->setText(playerName(player) + " rolled the dice.");
    updateTurnControls();
}

void NuTeSuparaFrateUI::OnPieceMoved(PieceId id, int newProgress)
{
    Q_UNUSED(newProgress);

    m_boardWidget->update();
    m_statusLabel->setText(playerName(id.color) + " moved a piece.");
    updateTurnControls();
}

void NuTeSuparaFrateUI::OnPieceCaptured(PieceId capturedId)
{
    Q_UNUSED(capturedId);

    m_boardWidget->update();
    m_statusLabel->setText("A piece was captured!");
}

void NuTeSuparaFrateUI::OnTurnChanged(EColor newPlayer)
{
    const QString name = playerName(newPlayer);
    const bool isComputer = m_game && m_game->GetPlayerType(newPlayer) != EPlayerType::Human;

    m_currentPlayerLabel->setText("CURRENT TURN:\n" + name);
    m_statusLabel->setText(isComputer
        ? "It is " + name + "'s turn. The computer is playing..."
        : "It is " + name + "'s turn. Roll the dice!");
    m_statusLabel->setStyleSheet(textStyle(kAccentGreen, 17, true, 10));
    updateTurnControls();
}

void NuTeSuparaFrateUI::OnGameOver(EColor winner)
{
    const QString winnerName = playerName(winner);

    m_currentPlayerLabel->setText("GAME OVER!");
    m_statusLabel->setText("WINNER:\n" + winnerName + "!");
    m_statusLabel->setStyleSheet(textStyle(kWinnerGreen, 22, true, 15));
    updateTurnControls();

    QMessageBox::information(this, "Game over!", "Congratulations!\n\nThe winner is: " + winnerName + "!");
}
