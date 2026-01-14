#pragma once
#include "stdafx.h"
#include "User.h"

class CBot; // Forward declaration

// AI Durumları (States)
enum AIState {
    AI_STATE_IDLE,          // Boşta
    AI_STATE_COMBAT,        // Savaşta
    AI_STATE_SURVIVAL,      // Can derdinde (Kaçıyor/Pot basıyor)
    AI_STATE_SUPPORT,       // Destek (Heal/Buff)
    AI_STATE_PATROL,        // Devriye
    AI_STATE_CHASE          // Kovalama
};

// Savaş Mesafesi Tercihi
enum CombatRange {
    RANGE_MELEE,    // Yakın dövüş (Warrior, Asas)
    RANGE_RANGED    // Uzak dövüş (Mage, Okçu)
};

class BotAI {
public:
    CBot* m_pBot;           // Botun kendisi
    Unit* m_pTarget;        // Mevcut hedef
    AIState m_currentState; // Şu anki zeka durumu
    CombatRange m_combatRange;

    // Reaksiyon Zamanlaması
    uint32 m_nextDecisionTime; // Bir sonraki kararı ne zaman verecek?
    uint32 m_reactionDelay;    // İnsansı gecikme süresi (ms)

    BotAI(CBot* bot);
    virtual ~BotAI();

    // Ana Döngü
    void Update();

    // Algılama (Senses)
    void ScanEnvironment();
    Unit* FindBestTarget();
    bool IsInDanger();

    // Karar Verme (Decision Making)
    void DecideNextAction();
    void ChangeState(AIState newState);

    // Aksiyonlar (Actions)
    void ExecuteCombat();
    void ExecuteSurvival();
    void ExecuteSupport();

    // Hareket (Movement)
    void KiteTarget();      // Vur-Kaç yap
    void ChaseTarget();     // Hedefi kovala
    void Strafe();          // Yan yan git (Zikzak)

    // Kombo Sistemi
    void PerformCombo();    // Sınıfa özel kombo yap
};
