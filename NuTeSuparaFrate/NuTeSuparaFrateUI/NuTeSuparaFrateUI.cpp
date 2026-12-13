#include "NuTeSuparaFrateUI.h"
#include "BoardWidget.h"
#include "IGame.h"
#include "IGameListener.h"
#include "EColor.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QSizePolicy>
#include <QMessageBox>

#include <exception>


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

    createStartMenu();
}


NuTeSuparaFrateUI::~NuTeSuparaFrateUI()
{
    if (m_game && m_listenerRegistered)
    {
        m_game->RemoveListener(this);
        m_listenerRegistered = false;
    }
}


void NuTeSuparaFrateUI::createStartMenu()
{
    auto* menuPage = new QWidget();

    menuPage->setStyleSheet(
        "QWidget { background-color: #20232A; }"
    );

    auto* layout = new QVBoxLayout(menuPage);
    layout->setContentsMargins(50, 40, 50, 40);
    layout->setSpacing(25);

    auto* title = new QLabel("NU TE SUPARA, FRATE!");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "color: white;"
        "font-size: 34px;"
        "font-weight: bold;"
    );

    layout->addStretch();
    layout->addWidget(title);

    auto* subtitle = new QLabel("Alege numarul de jucatori");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "color: #CCCCCC;"
        "font-size: 20px;"
    );

    layout->addWidget(subtitle);

    auto* playerLayout = new QHBoxLayout();
    playerLayout->setSpacing(20);

    auto* playerGroup = new QButtonGroup(menuPage);
    playerGroup->setExclusive(true);

    for (int i = 2; i <= 4; ++i)
    {
        auto* button = new QPushButton(
            QString::number(i) + " JUCATORI"
        );

        button->setCheckable(true);
        button->setMinimumSize(150, 100);

        button->setStyleSheet(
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
            "}"
        );

        playerGroup->addButton(button, i);
        playerLayout->addWidget(button);

        if (i == 2)
            button->setChecked(true);
    }

    connect(
        playerGroup,
        &QButtonGroup::idClicked,
        this,
        [this](int playerCount)
        {
            m_selectedPlayerCount = playerCount;
        }
    );

    layout->addLayout(playerLayout);

    auto* startButton = new QPushButton("START JOC");
    startButton->setMinimumSize(220, 60);

    startButton->setStyleSheet(
        "QPushButton {"
        "background-color: #27AE60;"
        "color: white;"
        "border: none;"
        "border-radius: 10px;"
        "font-size: 20px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #219653;"
        "}"
        "QPushButton:pressed {"
        "background-color: #196F3D;"
        "}"
    );

    layout->addWidget(startButton, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(
        startButton,
        &QPushButton::clicked,
        this,
        &NuTeSuparaFrateUI::startGame
    );

    m_pages->addWidget(menuPage);
    m_pages->setCurrentWidget(menuPage);
}


void NuTeSuparaFrateUI::startGame()
{
    try
    {
        m_game = IGame::Produce();

        if (!m_game)
        {
            QMessageBox::critical(
                this,
                "Eroare",
                "Nu s-a putut crea jocul."
            );
            return;
        }

        auto* gamePage = new QWidget();

        auto* mainLayout = new QHBoxLayout(gamePage);
        mainLayout->setContentsMargins(15, 15, 15, 15);
        mainLayout->setSpacing(20);

        m_boardWidget = new BoardWidget();
        m_boardWidget->setGame(m_game.get());

        connect(
            m_boardWidget,
            &BoardWidget::moveMessage,
            this,
            [this](const QString& message)
            {
                if (m_statusLabel)
                    m_statusLabel->setText(message);
            }
        );

        m_boardWidget->setMinimumSize(500, 500);
        m_boardWidget->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        mainLayout->addWidget(m_boardWidget, 3);

        auto* infoPanel = new QWidget();
        infoPanel->setMinimumWidth(220);
        infoPanel->setMaximumWidth(300);

        infoPanel->setStyleSheet(
            "background-color: #20232A;"
            "border-radius: 10px;"
        );

        auto* infoLayout = new QVBoxLayout(infoPanel);
        infoLayout->setContentsMargins(15, 20, 15, 20);
        infoLayout->setSpacing(15);

        auto* infoTitle = new QLabel("INFORMATII JOC");
        infoTitle->setAlignment(Qt::AlignCenter);
        infoTitle->setStyleSheet(
            "color: white;"
            "font-size: 20px;"
            "font-weight: bold;"
        );

        infoLayout->addWidget(infoTitle);

        auto* countLabel = new QLabel(
            QString("Numar jucatori: %1")
            .arg(m_selectedPlayerCount)
        );

        countLabel->setStyleSheet(
            "color: white;"
            "font-size: 15px;"
        );

        infoLayout->addWidget(countLabel);

        auto* playersTitle = new QLabel("Jucatori:");

        playersTitle->setStyleSheet(
            "color: white;"
            "font-size: 17px;"
            "font-weight: bold;"
        );

        infoLayout->addWidget(playersTitle);

        for (int i = 0; i < m_selectedPlayerCount; ++i)
        {
            auto* playerLabel = new QLabel("Jucator...");
            playerLabel->setStyleSheet(
                "color: white;"
                "font-size: 16px;"
                "padding: 5px;"
            );

            infoLayout->addWidget(playerLabel);
        }

        m_gameInfoLabel = new QLabel("Jucator curent: -");

        m_gameInfoLabel->setWordWrap(true);
        m_gameInfoLabel->setStyleSheet(
            "color: #58D68D;"
            "font-size: 16px;"
            "font-weight: bold;"
            "padding: 10px;"
        );

        infoLayout->addWidget(m_gameInfoLabel);

        m_diceLabel = new QLabel("Zar: -");
        m_diceLabel->setStyleSheet(
            "color: white;"
            "font-size: 17px;"
            "padding: 10px;"
        );

        infoLayout->addWidget(m_diceLabel);

        auto* rollDiceButton = new QPushButton("ARUNCA ZARUL");
        rollDiceButton->setMinimumHeight(55);

        rollDiceButton->setStyleSheet(
            "QPushButton {"
            "background-color: #2878D0;"
            "color: white;"
            "border: none;"
            "border-radius: 10px;"
            "font-size: 17px;"
            "font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "background-color: #1F65B5;"
            "}"
            "QPushButton:pressed {"
            "background-color: #174D8A;"
            "}"
        );

        infoLayout->addWidget(rollDiceButton);

        m_statusLabel = new QLabel("Se initializeaza jocul...");
        m_statusLabel->setWordWrap(true);
        m_statusLabel->setStyleSheet(
            "color: #CCCCCC;"
            "font-size: 15px;"
            "padding: 10px;"
        );

        infoLayout->addWidget(m_statusLabel);

        infoLayout->addStretch();
        mainLayout->addWidget(infoPanel, 1);

        m_game->AddListener(this);
        m_listenerRegistered = true;

        m_game->Start(m_selectedPlayerCount);

        const auto players = m_game->GetPlayers();

        auto* playersLayout = qobject_cast<QVBoxLayout*>(
            infoPanel->layout()
        );

        if (playersLayout)
        {
            for (int i = 0; i < static_cast<int>(players.size()); ++i)
            {
                auto* playerLabel = qobject_cast<QLabel*>(
                    playersLayout->itemAt(i + 3)->widget()
                );

                if (playerLabel)
                    playerLabel->setText(colorToString(players[i]));
            }
        }

        m_gameInfoLabel->setText(
            "Jucator curent: " +
            colorToString(m_game->GetCurrentPlayer())
        );

        m_statusLabel->setText("Jocul a inceput!");

        m_pages->addWidget(gamePage);
        m_pages->setCurrentWidget(gamePage);

        connect(
            rollDiceButton,
            &QPushButton::clicked,
            this,
            [this]()
            {
                if (!m_game)
                    return;

                try
                {
                    m_game->RollDice();
                }
                catch (const std::exception& e)
                {
                    QMessageBox::warning(
                        this,
                        "Aruncare zar",
                        QString::fromUtf8(e.what())
                    );
                }
            }
        );

        resize(1100, 850);
    }
    catch (const std::exception& e)
    {
        if (m_game && m_listenerRegistered)
        {
            m_game->RemoveListener(this);
            m_listenerRegistered = false;
        }

        m_game.reset();

        QMessageBox::critical(
            this,
            "Eroare la pornirea jocului",
            QString::fromUtf8(e.what())
        );
    }
}



QString NuTeSuparaFrateUI::colorToString(EColor color) const
{
    switch (color)
    {
    case EColor::Red:
        return "Rosu";

    case EColor::Blue:
        return "Albastru";

    case EColor::Green:
        return "Verde";

    case EColor::Yellow:
        return "Galben";

    default:
        return "Necunoscut";
    }
}



int NuTeSuparaFrateUI::selectedPlayerCount() const
{
    return m_selectedPlayerCount;
}



void NuTeSuparaFrateUI::OnDiceRolled(
    EColor player,
    int diceValue)
{
    if (m_diceLabel)
    {
        m_diceLabel->setText(
            QString("Zar: %1 (%2)")
            .arg(diceValue)
            .arg(colorToString(player))
        );
    }

    if (m_boardWidget)
        m_boardWidget->setDiceValue(diceValue);

    if (m_statusLabel)
    {
        m_statusLabel->setText(
            colorToString(player) + " a aruncat zarul."
        );
    }
}



void NuTeSuparaFrateUI::OnPieceMoved(
    PieceId id,
    int newProgress)
{
    Q_UNUSED(id);
    Q_UNUSED(newProgress);

    if (m_boardWidget)
        m_boardWidget->update();

    if (m_statusLabel)
        m_statusLabel->setText("Pionul a fost mutat.");
}


void NuTeSuparaFrateUI::OnPieceCaptured(PieceId capturedId)
{
    Q_UNUSED(capturedId);

    if (m_boardWidget)
        m_boardWidget->update();

    if (m_statusLabel)
        m_statusLabel->setText("Un pion a fost capturat!");
}


void NuTeSuparaFrateUI::OnTurnChanged(EColor newPlayer)
{
    const QString playerName = colorToString(newPlayer);

    if (m_gameInfoLabel)
    {
        m_gameInfoLabel->setText(
            "RANDUL JUCATORULUI:\n" + playerName
        );
    }

    if (m_statusLabel)
    {
        m_statusLabel->setText(
            "Este randul jucatorului " +
            playerName + ". Arunca zarul!"
        );

        m_statusLabel->setStyleSheet(
            "color: #58D68D;"
            "font-size: 17px;"
            "font-weight: bold;"
            "padding: 10px;"
        );
    }
}


void NuTeSuparaFrateUI::OnGameOver(EColor winner)
{
    const QString winnerName = colorToString(winner);

    if (m_gameInfoLabel)
    {
        m_gameInfoLabel->setText(
            "JOC TERMINAT!"
        );
    }

    if (m_statusLabel)
    {
        m_statusLabel->setText(
            "CASTIGATOR:\n" + winnerName + "!"
        );

        m_statusLabel->setStyleSheet(
            "color: #27AE60;"
            "font-size: 22px;"
            "font-weight: bold;"
            "padding: 15px;"
        );
    }

    QMessageBox::information(
        this,
        "Joc terminat!",
        "Felicitari!\n\nCastigatorul este: " +
        winnerName + "!"
    );
}