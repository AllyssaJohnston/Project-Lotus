#include "combatManager.h"

CombatManager::~CombatManager()
{
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        delete pCharacter;
    }
    mpAllCombatCharacters.clear();
    mpCurAliveCombatCharacters.clear();
    mpCharctersSpawningNextRound.clear();
    mpCharactersToSpawnInRound.clear();
}

void CombatManager::start()
{
    if (mRounds == 0 && (int)mpAllCombatCharacters.size() == 0)
    {
        createCurCharacterLists();
    }
}

void CombatManager::endRound()
{
    mRounds++;
    if ((int)mpCharctersSpawningNextRound.size() > 0 || (int)mpCharactersToSpawnInRound[mRounds].size() > 0 || (int)mpCharactersToSpawnInRound[mRounds + 1].size() > 0)
    {
        createCurCharacterLists();
    }
}

void CombatManager::setRound(const int round) 
{
    mRounds = round;
    createCurCharacterLists();
}

void CombatManager::postTick()
{    
    // check if the cur alive character list needs to be updated
    for (CombatCharacter* pCharacter : mpCurAliveCombatCharacters)
    {
        if (pCharacter->isDone())
        {
            createCurCharacterLists();
            return;
        }
    }
    for (CombatCharacter* pCharacter : mpCurDeadCombatCharacters)
    {
        if (pCharacter->isAlive())
        {
            createCurCharacterLists();
            return;
        }
    }
}

void CombatManager::addCharacter(const int roundNum, CombatCharacter* pCharacter)
{
    mpAllCombatCharacters.push_back(pCharacter);
    mpCharactersToSpawnInRound[roundNum].push_back(pCharacter);
    CombatMovementManager& movementManager = pCharacter->mCombatMovementManager;
    mPatternsInPlay.emplace(movementManager.mMovePattern);
    mPatternsInPlay.emplace(movementManager.mVisionPattern);
    for (Action& action : movementManager.getActions())
    {
        mPatternsInPlay.emplace(action.mPattern);
    }
}

void CombatManager::createCurCharacterLists()
{
    bool done = false;
    mpCurAliveCombatCharacters.clear();
    mpCurDeadCombatCharacters.clear();
    mpCharctersSpawningNextRound.clear();
    for (int i = 0; i <= mRounds; i++)
    {
        for (CombatCharacter* pCharacter : mpCharactersToSpawnInRound[i])
        {
            if (!pCharacter->isStarted())
            {
                if (isCharacterOnTile(*pCharacter->mCombatMovementManager.getCurTile()) || done)
                {
                    mpCharctersSpawningNextRound.push_back(pCharacter);
                    done = true;
                }
                else
                {
                    pCharacter->start();
                    mpCurAliveCombatCharacters.push_back(pCharacter);
                }
            }
            else if (pCharacter->isAlive())
            {
                mpCurAliveCombatCharacters.push_back(pCharacter);
            }
            else if (pCharacter->isDead())
            {
                mpCurDeadCombatCharacters.push_back(pCharacter);
            }

            if ((int)mpCurAliveCombatCharacters.size() == mMaxCharactersInPlay)
            {
                done = true;
            }
        }
    }

    for (CombatCharacter* pCharacter : mpCharactersToSpawnInRound[mRounds + 1])
    {
        mpCharctersSpawningNextRound.push_back(pCharacter);
    }
}

std::vector <CombatCharacter*> CombatManager::getAllCharacters() const { return mpAllCombatCharacters; }

CombatCharacter* CombatManager::getFromAllCharacters(const int index) const { return mpAllCombatCharacters[index]; }

std::vector <CombatCharacter*> CombatManager::getCurAliveCharacters() const { return mpCurAliveCombatCharacters; }

std::vector <CombatCharacter*> CombatManager::getCurAlivePlayers() const
{
    std::vector <CombatCharacter*> pCurAliveCombatPlayers;
    for (CombatCharacter* pCharacter : mpCurAliveCombatCharacters)
    {
        if (pCharacter->isAlive() && pCharacter->mType == ECombatCharacterType_PLAYER)
        {
            pCurAliveCombatPlayers.push_back(pCharacter);
        }
    }
    return pCurAliveCombatPlayers;
}

std::vector <CombatCharacter*> CombatManager::getCurDeadPlayers() const
{
    std::vector <CombatCharacter*> pCurDeadCombatPlayers;
    for (CombatCharacter* pCharacter : mpCurDeadCombatCharacters)
    {
        if (pCharacter->isDead() && pCharacter->mType == ECombatCharacterType_PLAYER)
        {
            pCurDeadCombatPlayers.push_back(pCharacter);
        }
    }
    return pCurDeadCombatPlayers;
}

std::vector <CombatCharacter*> CombatManager::getAllPlayers() const
{
    std::vector <CombatCharacter*> pAllCombatPlayers;
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        if (pCharacter->mType == ECombatCharacterType_PLAYER)
        {
            pAllCombatPlayers.push_back(pCharacter);
        }
    }
    return pAllCombatPlayers;
}

std::vector <CombatCharacter*> CombatManager::getCurAliveEnemies() const
{
    std::vector <CombatCharacter*> pCurAliveCombatEnemies;
    for (CombatCharacter* pCharacter : mpCurAliveCombatCharacters)
    {
        if (pCharacter->isAlive() && pCharacter->mType == ECombatCharacterType_ENEMY)
        {
            pCurAliveCombatEnemies.push_back(pCharacter);
        }
    }
    return pCurAliveCombatEnemies;
}

std::vector <CombatCharacter*> CombatManager::getAllEnemies() const
{
    std::vector <CombatCharacter*> pAllCombatEnemies;
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        if (pCharacter->mType == ECombatCharacterType_ENEMY)
        {
            pAllCombatEnemies.push_back(pCharacter);
        }
    }
    return pAllCombatEnemies;
}

std::vector <CombatCharacter*> CombatManager::getGhostEnemies() const { return mpCharctersSpawningNextRound; }

std::vector <CombatCharacter*> CombatManager::getCurDeadEnemies() const
{
    std::vector <CombatCharacter*> pCurDeadCombatEnemies;
    for (CombatCharacter* pCharacter : mpCurDeadCombatCharacters)
    {
        if (pCharacter->isDead() && pCharacter->mType == ECombatCharacterType_ENEMY)
        {
            pCurDeadCombatEnemies.push_back(pCharacter);
        }
    }
    return pCurDeadCombatEnemies;
}

std::vector <CombatCharacter*> CombatManager::getCurCharactersOfType(ECombatCharacterType characterType, ECombatCharacterState state) const
{
    switch (state)
    {
    case ECombatCharacterState_ALIVE:
        switch(characterType)
        {
        case ECombatCharacterType_CHARACTER: return mpCurAliveCombatCharacters;
        case ECombatCharacterType_PLAYER: return getCurAlivePlayers();
        case ECombatCharacterType_ENEMY: return getCurAliveEnemies();
        default:
            SDL_assert(false);
        }
    case ECombatCharacterState_DEAD:
        switch (characterType)
        {
        case ECombatCharacterType_CHARACTER: return mpCurDeadCombatCharacters;
        case ECombatCharacterType_PLAYER: return getCurDeadPlayers();
        case ECombatCharacterType_ENEMY: return getCurDeadEnemies();
        default:
            SDL_assert(false);
        }
    default:
        SDL_assert(false);
    }
    return {};
}


CombatCharacter* CombatManager::returnNextAliveCharacter(const CombatCharacter& curCharacter)
{
    int i = -1;
    return returnNextAliveCharacter(curCharacter, i);
}

// out all index is the index of the new character im the all character list
// find the next alive character, preticking and posticking characters as neccessary
CombatCharacter* CombatManager::returnNextAliveCharacter(const CombatCharacter& curCharacter, int& outAllIndex)
{
    if ((int)getCurAliveCharacters().size() == 0)
    {
        return nullptr;
    }
        
    // figure out the range between the old character and the new
    int indexOfOldCharacter = getCharacterIndex(curCharacter);
    mpAllCombatCharacters[indexOfOldCharacter]->postTick();

    int indexOfNewCharacter = indexOfOldCharacter + 1;
    if (indexOfNewCharacter >= mpAllCombatCharacters.size())
    {
        indexOfNewCharacter = 0;
    }

    while (!mpAllCombatCharacters[indexOfNewCharacter]->isAlive() || !mpAllCombatCharacters[indexOfNewCharacter]->isStarted())
    {
        mpAllCombatCharacters[indexOfNewCharacter]->preTick();
        mpAllCombatCharacters[indexOfNewCharacter]->postTick();
        indexOfNewCharacter++;
        // don't choose a character that is spawned yet
        if (indexOfNewCharacter >= mpAllCombatCharacters.size())
        {
            indexOfNewCharacter = 0;
        }
    }
    mpAllCombatCharacters[indexOfNewCharacter]->preTick();

    outAllIndex = indexOfNewCharacter;
    return mpAllCombatCharacters[indexOfNewCharacter];
}


int CombatManager::getCharacterIndex(const CombatCharacter& givenCharacter) const
{
    for (int count = 0; count < mpAllCombatCharacters.size(); count++)
    {
        if (mpAllCombatCharacters[count] == &givenCharacter)
        {
            return count;
        }
    }
    return -1;
}

void CombatManager::attackMultipleTiles(CombatCharacter& attackingCharacter, const std::vector <Tile*>& pTilesToAttack, Action& characterAttack)
{
    for (Tile* pTile : pTilesToAttack)
    {
        for (CombatCharacter* pCurCharacter : mpAllCombatCharacters)
        {
            if (pCurCharacter->mCombatMovementManager.getCurTile() == pTile)
            {
                attackInternal(attackingCharacter, *pCurCharacter, characterAttack);
                characterTileSpecialEffect(attackingCharacter, *pCurCharacter, characterAttack);
            }
        }
    }
    genericSpecialEffect(attackingCharacter, characterAttack);
    characterAttack.use();
}

void CombatManager::attack(CombatCharacter& attackingCharacter, const Tile& givenTile, Action& characterAttack)
{
    for (CombatCharacter* pCurCharacter : mpAllCombatCharacters)
    {
        if (pCurCharacter->mCombatMovementManager.getCurTile() == &givenTile)
        {
            attackInternal(attackingCharacter, *pCurCharacter, characterAttack);
            characterTileSpecialEffect(attackingCharacter, *pCurCharacter, characterAttack);
        }
    }
    genericSpecialEffect(attackingCharacter, characterAttack);
    characterAttack.use();
}

void CombatManager::attack(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, Action& characterAttack)
{
    attackInternal(attackingCharacter, attackedCharacter, characterAttack);
    characterTileSpecialEffect(attackingCharacter, attackedCharacter, characterAttack);
    genericSpecialEffect(attackingCharacter, characterAttack);
    characterAttack.use();
}

void CombatManager::attackInternal(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, const Action& attack)
{
    if (!characterTypeFit(attack.mActionTargetType, attack.mActionTargetState, attackedCharacter.mType, attackedCharacter.getState()))
    {
        return;
    }
    int damageToTake = (int)getDamageOutput(attack, attackingCharacter.getCurDamage()); 
    if (damageToTake > 0 && attack.mDamageDropOff > 0)
    {
        const Tile* pAttackingCharacterTile = attackingCharacter.mCombatMovementManager.getCurTile();
        const float distance = getDistanceBetweenTiles(*attackedCharacter.mCombatMovementManager.getCurTile(), *pAttackingCharacterTile);

        damageToTake -= int(attack.mDamageDropOff * distance);
        damageToTake = std::max(damageToTake, 0);
    }
    if (damageToTake > 0)
    {
        attackingCharacter.attack();
    }
    attackedCharacter.takeDamage(damageToTake);
}

void CombatManager::characterTileSpecialEffect(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, const Action& attack)
{
    for (const SpecialEffect& specialEffect : attack.mvCharacterTileSpecialEffects)
    {
        if (!characterTypeFit(specialEffect.mActionTargetType, attack.mActionTargetState, attackedCharacter.mType, attackedCharacter.getState()))
        {
            continue;
        }

        switch (specialEffect.mType)
        {
        case ECombatSpecialEffectTypes_STUN:        attackedCharacter.stun(specialEffect.mTurns);                                               break;
        case ECombatSpecialEffectTypes_POISON:      attackedCharacter.addHealthModifier(((int)specialEffect.mAmount), specialEffect.mTurns);    break;
        case ECombatSpecialEffectTypes_HEAL:        attackedCharacter.heal((int)specialEffect.mAmount);                                         break;
        case ECombatSpecialEffectTypes_FULL_HEAL:   attackedCharacter.fullHeal();                                                               break;
        case ECombatSpecialEffectTypes_REVIVE:      attackedCharacter.revive();                                                                 break;
        default: SDL_assert(false); break;
        }
    }
}

void CombatManager::genericSpecialEffect(CombatCharacter& attackingCharacter, const Action& attack)
{
    std::vector<CombatCharacter*> vpCharacters;
    for (const SpecialEffect& specialEffect : attack.mvGenericSpecialEffects)
    {
        switch (specialEffect.mType)
        {
        case ECombatSpecialEffectTypes_LOSE_TURN: // self stun
            attackingCharacter.stun(specialEffect.mTurns + 1);
            break;

        default:
            switch (specialEffect.mActionTargetType)
            {
            case ECombatCharacterType_CHARACTER:    vpCharacters = getCurAliveCharacters(); break;
            case ECombatCharacterType_PLAYER:       vpCharacters = getCurAlivePlayers();    break;
            case ECombatCharacterType_ENEMY:        vpCharacters = getCurAliveEnemies();    break;
            default: SDL_assert(false); break;
            }
            for (CombatCharacter* pCharacter : vpCharacters)
            {
                switch (specialEffect.mType)
                {
                case ECombatSpecialEffectTypes_ATTACK_MULTIPLIER:
                    pCharacter->addDamageModifier(specialEffect.mAmount, specialEffect.mTurns);
                    break;
                case ECombatSpecialEffectTypes_DEFENSE_CAPACITY_MULTIPLIER:
                    pCharacter->addDefenseCapacityModifier(specialEffect.mAmount, specialEffect.mTurns);
                    break;
                default:
                    SDL_assert(false);
                    break;
                }
            }
            break;
        }
    }
}



// return copy of all characters
std::vector<CombatCharacter> CombatManager::createCombatCharacterSnapShots()
{
    std::vector<CombatCharacter> vSnapShots;
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        vSnapShots.push_back(*pCharacter);
    }
    return vSnapShots;
}

std::vector<FullCharacterSnapshot> CombatManager::createCombatCharacterSnapShots2()
{
    std::vector<FullCharacterSnapshot> vSnapShots;
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        FullCharacterSnapshot snapshot;
        snapshot.mCharacterSnapshot       = pCharacter->getSnapshot();
        snapshot.mMovementManagerSnapshot = pCharacter->mCombatMovementManager.getSnapshot();
        for (Action& action : pCharacter->mCombatMovementManager.getActions())
        {
            snapshot.mvActionSnapshots.push_back(action.getSnapshot());
        }
        vSnapShots.push_back(snapshot);
    }
    return vSnapShots;
}



bool CombatManager::isCharacterOnTile(const Tile& tile) const
{
    for (CombatCharacter* pCurCharacterToTest : mpCurAliveCombatCharacters)
    {
        if (pCurCharacterToTest->mCombatMovementManager.getCurTile() == &tile)
        {
            // someone on this tile
            return true;
        }
    }
    return false;
}

CombatCharacter* CombatManager::returnMouseCharacter(const Hitbox& mouseHitbox, int& outIndex)
{
    for (int i = 0; i < (int) mpAllCombatCharacters.size(); i++)
    {
        if (mpAllCombatCharacters[i]->isAlive() && mpAllCombatCharacters[i]->isStarted() && mpAllCombatCharacters[i]->mCombatMovementManager.mHitbox.overlap(mouseHitbox))
        {
            outIndex = i;
            return mpAllCombatCharacters[i];
        }
    }
    outIndex = -1;
    return nullptr;
}


int CombatManager::getRoundNum() const { return mRounds; }

GameOverStats CombatManager::getGameOverStats() const
{
    GameOverStats stats = GameOverStats();
    int numPlayers = 0;
    int numEnemies = 0;
    for (CombatCharacter* pCurCharacter : mpCurAliveCombatCharacters)
    {
        switch (pCurCharacter->mType)
        {
        case ECombatCharacterType_PLAYER:
            numPlayers += 1;
            break;
        case ECombatCharacterType_ENEMY:
            numEnemies += 1;
            break;
        default:
            SDL_assert(false);
            break;
        }
    }

    if (numPlayers == 0)
    {
        stats.mGameOver = true;
        stats.mWonGame = false;
    }
    else if (numEnemies == 0)
    {
        stats.mGameOver = true;
        stats.mWonGame = true;
    }
    return stats;
}

std::set<Pattern> CombatManager::getPatternsInPlay() const { return mPatternsInPlay; }

void CombatManager::resetStats()
{
    mRounds = 0;
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        pCharacter->resetStats();
    }
    createCurCharacterLists();
}

void CombatManager::resetAllSnapshots()
{
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        pCharacter->resetSnapshot();
    }
}