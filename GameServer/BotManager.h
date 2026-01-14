#pragma once
#include "stdafx.h"
#include <vector>
#include <queue>

// Bot Türleri
enum BotType {
    BOT_TYPE_PK,
    BOT_TYPE_FARM,
    BOT_TYPE_MERCHANT,
    BOT_TYPE_MINING_FISHING,
    BOT_TYPE_AFK
};

struct BotConfig {
    std::string strUserID;
    BotType type;
    uint8 nation;
};

class BotManager {
public:
    BotManager();
    virtual ~BotManager();

    void Initialize();
    void Update();

    // Bot Ekleme ve Yönetimi
    void AddBotToPendingList(std::string strUserID, BotType type, uint8 nation);
    void LoginBot(const BotConfig& config);
    void LogoutBot(std::string strUserID);

    // Parti Sistemi
    void FormParties();

    // Zamanlayıcı Ayarları
    uint32 m_lastLoginTime;
    uint32 m_loginInterval;
    int m_botsPerInterval;
    uint32 m_lastPartyCheckTime; // Parti kontrol zamanlayıcısı

    // Bot Listeleri
    std::queue<BotConfig> m_pendingBots;
    std::vector<std::string> m_activeBots;

    // İstatistikler
    int GetActiveBotCount(BotType type);
};

extern BotManager g_BotManager;
