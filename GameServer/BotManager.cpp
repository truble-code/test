#include "stdafx.h"
#include "BotManager.h"
#include "DBAgent.h"
#include "BotHandler.h"
#include "GameServerDlg.h"

BotManager g_BotManager;

BotManager::BotManager() {
    m_lastLoginTime = 0;
    m_loginInterval = 60 * 1000;
    m_botsPerInterval = 10;
    m_lastPartyCheckTime = 0;
}

BotManager::~BotManager() {
}

void BotManager::Initialize() {
    // 250 PK Botu
    for(int i=0; i<250; i++) {
        std::string botID = string_format("PK_BOT_%d", i);
        AddBotToPendingList(botID, BOT_TYPE_PK, (i%2)+1);
    }

    // 100 Farm Botu
    for(int i=0; i<100; i++) {
        std::string botID = string_format("FARM_BOT_%d", i);
        AddBotToPendingList(botID, BOT_TYPE_FARM, (i%2)+1);
    }

    m_lastLoginTime = UNIXTIME_MS;
    printf("BotManager Initialized. Pending Bots: %d\n", (int)m_pendingBots.size());
}

void BotManager::Update() {
    // 1. Bot Giriş Kontrolü
    if (UNIXTIME_MS - m_lastLoginTime > m_loginInterval) {
        m_lastLoginTime = UNIXTIME_MS;

        int count = 0;
        while (!m_pendingBots.empty() && count < m_botsPerInterval) {
            BotConfig bot = m_pendingBots.front();
            m_pendingBots.pop();

            LoginBot(bot);
            count++;
        }

        if (count > 0) {
            printf("BotManager: Logged in %d bots. Remaining: %d\n", count, (int)m_pendingBots.size());
        }
    }

    // 2. Parti Kurma Kontrolü (Her 30 saniyede bir)
    if (UNIXTIME_MS - m_lastPartyCheckTime > 30000) {
        m_lastPartyCheckTime = UNIXTIME_MS;
        FormParties();
    }
}

void BotManager::FormParties() {
    std::vector<CBot*> availableKarusBots;
    std::vector<CBot*> availableElmoBots;

    // Aktif botları tarayıp partisiz olanları bul
    foreach(itr, m_activeBots) {
        CBot* pBot = g_pMain->GetBotPtr(*itr, NameType::TYPE_CHARACTER);
        if (pBot && !pBot->isInParty() && pBot->isInGame()) {
            if (pBot->GetNation() == KARUS) availableKarusBots.push_back(pBot);
            else if (pBot->GetNation() == ELMORAD) availableElmoBots.push_back(pBot);
        }
    }

    // Basit Parti Kurma Mantığı (8 kişilik gruplar)
    auto CreatePartyForGroup = [](std::vector<CBot*>& bots) {
        while (bots.size() >= 2) { // En az 2 kişi lazım
            CBot* pLeader = bots.back();
            bots.pop_back();

            // Parti oluştur
            _PARTY_GROUP* pParty = g_pMain->CreateParty(pLeader);
            if (!pParty) continue;

            // 7 kişiyi daha ekle
            for (int i = 0; i < 7 && !bots.empty(); i++) {
                CBot* pMember = bots.back();
                bots.pop_back();

                // Manuel ekleme:
                pMember->m_bInParty = true;
                pMember->m_sPartyIndex = pParty->wIndex;
                pParty->uid[i+1] = pMember->GetID();
            }
        }
    };

    CreatePartyForGroup(availableKarusBots);
    CreatePartyForGroup(availableElmoBots);
}

void BotManager::AddBotToPendingList(std::string strUserID, BotType type, uint8 nation) {
    BotConfig config;
    config.strUserID = strUserID;
    config.type = type;
    config.nation = nation;
    m_pendingBots.push(config);
}

void BotManager::LoginBot(const BotConfig& config) {
    CBot* pBot = new CBot();
    pBot->m_strUserID = config.strUserID;
    pBot->m_bRace = (config.nation == 1) ? 1 : 11;
    pBot->m_bLevel = 83;
    pBot->m_sClass = (config.nation == 1) ? 102 : 202;

    if (pBot->m_pAI) {
        if (config.type == BOT_TYPE_PK)
            pBot->m_pAI->m_currentState = AI_STATE_IDLE;
        else if (config.type == BOT_TYPE_FARM)
            pBot->m_pAI->m_currentState = AI_STATE_PATROL;
    }

    pBot->Initialize();
    pBot->SetZoneID(ZONE_MORADON);
    pBot->SetPosition(300.0f + myrand(0, 10), 0.0f, 300.0f + myrand(0, 10));

    g_pMain->AddMapBotList(pBot);
    pBot->UserInOut(INOUT_IN);
    m_activeBots.push_back(config.strUserID);
}

void BotManager::LogoutBot(std::string strUserID) {
}

int BotManager::GetActiveBotCount(BotType type) {
    return 0;
}
