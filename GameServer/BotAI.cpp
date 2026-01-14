#include "stdafx.h"
#include "BotAI.h"
#include "BotHandler.h"
#include "GameServerDlg.h"

BotAI::BotAI(CBot* bot) : m_pBot(bot) {
    m_currentState = AI_STATE_IDLE;
    m_pTarget = nullptr;
    m_nextDecisionTime = 0;
    m_reactionDelay = 200;

    if (m_pBot->isRogue() || m_pBot->isWarrior()) {
        m_combatRange = RANGE_MELEE;
    } else {
        m_combatRange = RANGE_RANGED;
    }
}

BotAI::~BotAI() {
}

void BotAI::Update() {
    if (m_pBot->isDead()) return;

    if (UNIXTIME_MS < m_nextDecisionTime) return;

    ScanEnvironment();

    if (IsInDanger()) {
        ChangeState(AI_STATE_SURVIVAL);
    }
    else if (m_pTarget == nullptr || m_pTarget->isDead() || !m_pBot->isInRange(m_pTarget, 50.0f)) {
        m_pTarget = FindBestTarget();
        if (m_pTarget) {
            ChangeState(AI_STATE_CHASE);
        } else {
            ChangeState(AI_STATE_IDLE);
        }
    }
    else {
        ChangeState(AI_STATE_COMBAT);
    }

    DecideNextAction();

    m_nextDecisionTime = UNIXTIME_MS + m_reactionDelay + myrand(0, 100);
}

void BotAI::ScanEnvironment() {
    // FindBestTarget içinde dinamik yapılıyor
}

Unit* BotAI::FindBestTarget() {
    std::vector<uint16> unitList;
    g_pMain->GetUnitListFromSurroundingRegions(m_pBot, &unitList);

    Unit* pBestTarget = nullptr;
    float fBestDist = 50.0f;

    foreach(itr, unitList) {
        Unit* pTarget = g_pMain->GetUnitPtr(*itr, m_pBot->GetZoneID());

        if (pTarget == nullptr || pTarget == m_pBot || pTarget->isDead())
            continue;

        if (pTarget->GetNation() == m_pBot->GetNation())
            continue;

        if (!pTarget->isAttackable())
            continue;

        float fDist = m_pBot->GetDistanceSqrt(pTarget);
        if (fDist < fBestDist) {
            fBestDist = fDist;
            pBestTarget = pTarget;
        }
    }

    return pBestTarget;
}

bool BotAI::IsInDanger() {
    if (m_pBot->GetHealth() < (m_pBot->GetMaxHealth() * 0.3)) return true;
    return false;
}

void BotAI::ChangeState(AIState newState) {
    if (m_currentState == newState) return;
    m_currentState = newState;
}

void BotAI::DecideNextAction() {
    switch (m_currentState) {
        case AI_STATE_SURVIVAL:
            ExecuteSurvival();
            break;
        case AI_STATE_COMBAT:
            ExecuteCombat();
            break;
        case AI_STATE_CHASE:
            ChaseTarget();
            break;
        case AI_STATE_SUPPORT:
            ExecuteSupport();
            break;
        case AI_STATE_IDLE:
            if (myrand(0, 100) < 5) {
                float x = m_pBot->GetX() + myrand(-5, 5);
                float z = m_pBot->GetZ() + myrand(-5, 5);
                m_pBot->MoveProcess(m_pBot->GetX(), m_pBot->GetY(), m_pBot->GetZ(), x * 10, m_pBot->GetY() * 10, z * 10, 10.0f, 1);
            }
            break;
    }
}

void BotAI::ExecuteSurvival() {
    if (m_pBot->GetHealth() < (m_pBot->GetMaxHealth() * 0.5)) {
         m_pBot->HpChange(720);
    }

    if (m_pBot->isRogue()) {
        m_pBot->HpChange(60);
        m_pBot->MSpChange(-15);
    }
}

void BotAI::ExecuteCombat() {
    if (!m_pTarget) return;

    float dist = m_pBot->GetDistance(m_pTarget);
    float attackRange = (m_combatRange == RANGE_RANGED) ? 30.0f : 2.0f;

    if (dist <= attackRange) {
        PerformCombo();

        if (m_combatRange == RANGE_RANGED && dist < 5.0f) {
            KiteTarget();
        }
    } else {
        ChaseTarget();
    }
}

void BotAI::ExecuteSupport() {
}

void BotAI::KiteTarget() {
}

void BotAI::ChaseTarget() {
    if (!m_pTarget) return;

    float x = m_pTarget->GetX();
    float z = m_pTarget->GetZ();
    // MoveProcess çağrılmalı
}

void BotAI::Strafe() {
}

void BotAI::PerformCombo() {
    if (!m_pTarget) return;

    int16 tid = m_pTarget->GetID();
    float x = m_pTarget->GetX();
    float y = m_pTarget->GetY();
    float z = m_pTarget->GetZ();

    if (m_pBot->isRogue()) {
        m_pBot->GetAssasinDamageMagic(tid, x, y, z, 0, 0, 0, 0, 0);
    }
    else if (m_pBot->isWarrior()) {
        m_pBot->GetWarriorDamageMagic(tid, x, y, z, 0, 0, 0, 0, 0);
    }
    else if (m_pBot->isMage()) {
        m_pBot->GetFlameMageDamageMagic(tid, x, y, z, 0, 0, 0, 0, 0);
    }
    else if (m_pBot->isPriest()) {
        m_pBot->GetPriestDamageMagic(tid, x, y, z, 0, 0, 0, 0, 0);
    }
}
