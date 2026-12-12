#include "combatManager.h"

CombatManager::~CombatManager()
{
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        delete pCharacter;
    }
    mpAllCombatCharacters.clear();
    mpCurAliveCombatCharacters.clear();
    mpCurDeadCombatCharacters.clear();
    mpCharctersSpawningNextRound.clear();
    mpCharactersToSpawnInRound.clear();
}

void CombatManager::start(int numChunks)
{
    if (mRounds == 0)
    {
        for (CombatCharacter* pCharacter : mpAllCombatCharacters)
        {
            pCharacter->mCombatCharacterChunkMemory.start(numChunks);
        }
        createCurCharacterLists({}); // spawn the first round of characters regardless of vision range
    }
}

void CombatManager::endRound(const std::vector<Tile*>& vpCombinedPlayerVisionTiles)
{
    mRounds++;
    if ((int)mpCharctersSpawningNextRound.size() > 0 || (int)mpCharactersToSpawnInRound[mRounds].size() > 0 || (int)mpCharactersToSpawnInRound[mRounds + 1].size() > 0)
    {
        createCurCharacterLists(vpCombinedPlayerVisionTiles);
    }
}

void CombatManager::setRound(const int round, const std::vector<Tile*>& vpCombinedPlayerVisionTiles)
{
    mRounds = round;
    createCurCharacterLists(vpCombinedPlayerVisionTiles);
}

// gets called each time character switches
void CombatManager::postTick(const std::vector<Tile*>& vpCombinedPlayerVisionTiles)
{    
    // check if the cur alive character list needs to be updated
    for (CombatCharacter* pCharacter : mpCurAliveCombatCharacters)
    {
        if (pCharacter->isDone())
        {
            createCurCharacterLists(vpCombinedPlayerVisionTiles);
            return;
        }
    }
    for (CombatCharacter* pCharacter : mpCurDeadCombatCharacters)
    {
        if (pCharacter->isAlive())
        {
            createCurCharacterLists(vpCombinedPlayerVisionTiles);
            return;
        }
    }
}


void CombatManager::updateAllCharacterLocs()
{
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        pCharacter->mCombatMovementManager.updateHitboxLoc();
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

void CombatManager::createCurCharacterLists(const std::vector<Tile*>& vpCombinedPlayerVisionTiles)
{
    mpCurAliveCombatCharacters.clear();
    mpCurDeadCombatCharacters.clear();
    mpCharctersSpawningNextRound.clear();
    bool done = false;
    for (int i = 0; i <= mRounds; i++)
    {
        for (CombatCharacter* pCharacter : mpCharactersToSpawnInRound[i])
        {
            if (!pCharacter->isStarted())
            {
                if (done || isCharacterOnTile(*pCharacter->mCombatMovementManager.getCurTile()) 
                    || ((std::find(vpCombinedPlayerVisionTiles.begin(), vpCombinedPlayerVisionTiles.end(), pCharacter->mCombatMovementManager.getCurTile()) == vpCombinedPlayerVisionTiles.end()) && (i != 0)))
                {
                    // can't spawn due to something being on the tile or being out of vision range
                    // note the first round of characters to spawn bypasses vision range
                    mpCharctersSpawningNextRound.push_back(pCharacter);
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


// out all index is the index of the new character im the all character list
// find the next alive character, preticking and posticking characters as neccessary
CombatCharacter* CombatManager::tickToNextAliveCharacter(const CombatCharacter& curCharacter, int& outAllIndex) { return returnNextAliveCharacterInternal(curCharacter, outAllIndex, true); }

// finds and returns the next alive character, without ticking characters
CombatCharacter* CombatManager::returnNextAliveCharacter(const CombatCharacter& curCharacter)
{
    int i = 0;
    return returnNextAliveCharacterInternal(curCharacter, i, false);
}

CombatCharacter* CombatManager::returnPrevAliveCharacter(const CombatCharacter& curCharacter)
{
    if ((int)getCurAliveCharacters().size() == 0)
    {
        return nullptr;
    }

    int indexOfOldCharacter = getCharacterIndex(curCharacter);

    int indexOfNewCharacter = indexOfOldCharacter - 1;
    if (indexOfNewCharacter < 0)
    {
        indexOfNewCharacter = (int)mpAllCombatCharacters.size() - 1;
    }

    while (!mpAllCombatCharacters[indexOfNewCharacter]->isAlive() || !mpAllCombatCharacters[indexOfNewCharacter]->isStarted())
    {
        indexOfNewCharacter--;
        // don't choose a character that isn't spawned yet
        if (indexOfNewCharacter < 0)
        {
            indexOfNewCharacter = (int)mpAllCombatCharacters.size() - 1;
        }
    }

    return mpAllCombatCharacters[indexOfNewCharacter];
}

CombatCharacter* CombatManager::returnNextAliveCharacterInternal(const CombatCharacter& curCharacter, int& outAllIndex, const bool tickTurns)
{
    if ((int)getCurAliveCharacters().size() == 0)
    {
        return nullptr;
    }

    int indexOfOldCharacter = getCharacterIndex(curCharacter);
    if (tickTurns)
    {
        mpAllCombatCharacters[indexOfOldCharacter]->postTickTurn();
    }
   

    int indexOfNewCharacter = indexOfOldCharacter + 1;
    if (indexOfNewCharacter >= mpAllCombatCharacters.size())
    {
        indexOfNewCharacter = 0;
    }

    while (!mpAllCombatCharacters[indexOfNewCharacter]->isAlive() || !mpAllCombatCharacters[indexOfNewCharacter]->isStarted())
    {
        if (tickTurns)
        {
            mpAllCombatCharacters[indexOfNewCharacter]->preTickTurn();
            mpAllCombatCharacters[indexOfNewCharacter]->postTickTurn();
        }
        indexOfNewCharacter++;
        // don't choose a character that isn't spawned yet
        if (indexOfNewCharacter >= mpAllCombatCharacters.size())
        {
            indexOfNewCharacter = 0;
        }
    }
    if (tickTurns)
    {
        mpAllCombatCharacters[indexOfNewCharacter]->preTickTurn();
    }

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

void CombatManager::preAttack(const CombatCharacter& attackingCharacter, const Tile& givenTile, const Action& attack, PreAttackResults& results) const
{
    for (CombatCharacter* pCurCharacter : mpAllCombatCharacters)
    {
        if (pCurCharacter->mCombatMovementManager.getCurTile() == &givenTile)
        {
            preAttackInternal(attackingCharacter, *pCurCharacter, attack, results);
            getNumCharacterTileSpecialEffectsSucceed(attackingCharacter, *pCurCharacter, attack, results);
        }
    }
    getNumGenericSpecialEffectsSucceed(attackingCharacter, attack, results);
}

void CombatManager::preAttack(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack, PreAttackResults& results) const
{
    preAttackInternal(attackingCharacter, attackedCharacter, attack, results);
    getNumCharacterTileSpecialEffectsSucceed(attackingCharacter, attackedCharacter, attack, results);
    getNumGenericSpecialEffectsSucceed(attackingCharacter, attack, results);
}

void CombatManager::preAttackMultipleTiles(const CombatCharacter& attackingCharacter, const std::vector <Tile*>& vpTilesToAttack, const Action& attack, PreAttackResults& results) const
{
    for (Tile* pTile : vpTilesToAttack)
    {
        for (CombatCharacter* pCurCharacter : mpAllCombatCharacters)
        {
            if (pCurCharacter->mCombatMovementManager.getCurTile() == pTile)
            {
                preAttackInternal(attackingCharacter, *pCurCharacter, attack, results);
                getNumCharacterTileSpecialEffectsSucceed(attackingCharacter, *pCurCharacter, attack, results);
            }
        }
    }
    getNumGenericSpecialEffectsSucceed(attackingCharacter, attack, results);
}

void CombatManager::preAttackInternal(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack, PreAttackResults& results) const
{
    if (!characterTypeFit(attack.mActionTargetType, attack.mActionTargetState, attackedCharacter.mType, attackedCharacter.getState()))
    {
        return;
    }
    results.mDamageOutput = getAttackDamageOutputInternal(attackingCharacter, attackedCharacter, attack);
}



void CombatManager::attack(CombatCharacter& attackingCharacter, const Tile& givenTile, Action& attack)
{
    for (CombatCharacter* pCurCharacter : mpAllCombatCharacters)
    {
        if (pCurCharacter->mCombatMovementManager.getCurTile() == &givenTile)
        {
            attackInternal(attackingCharacter, *pCurCharacter, attack);
            characterTileSpecialEffect(attackingCharacter, *pCurCharacter, attack);
        }
    }
    genericSpecialEffect(attackingCharacter, attack);
    attack.use();
}

void CombatManager::attack(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, Action& attack)
{
    attackInternal(attackingCharacter, attackedCharacter, attack);
    characterTileSpecialEffect(attackingCharacter, attackedCharacter, attack);
    genericSpecialEffect(attackingCharacter, attack);
    attack.use();
}

void CombatManager::attackMultipleTiles(CombatCharacter& attackingCharacter, const std::vector <Tile*>& vpTilesToAttack, Action& characterAttack)
{
    for (Tile* pTile : vpTilesToAttack)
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

void CombatManager::attackInternal(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, const Action& attack)
{
    if (!characterTypeFit(attack.mActionTargetType, attack.mActionTargetState, attackedCharacter.mType, attackedCharacter.getState()))
    {
        return;
    }
    int damageToTake = getAttackDamageOutputInternal(attackingCharacter, attackedCharacter, attack);
    if (damageToTake > 0)
    {
        attackingCharacter.attack();
    }
    attackedCharacter.takeDamage(damageToTake);
    if (attackedCharacter.isDead() && attackedCharacter.mType == ECombatCharacterType_ENEMY)
    {
        for (CombatCharacter* pEnemy : getCurAliveEnemies())
        {
            if (pEnemy->isAlive() && pEnemy != &attackedCharacter)
            {
                pEnemy->friendDied();
            }
        }
    }
}

int CombatManager::getAttackDamageOutputInternal(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack) const
{
    const float attributeModifier = attackingCharacter.mCombatMovementManager.getCurTile()->getAttributeModifier() == ECombatTileAttributeModifier_ATTACK ? attackingCharacter.getTileAttackModifier() : 1.0f;
    const float elementalModifier = getElementalModifier(attackingCharacter.mCombatMovementManager.getCurTile()->getElementType(), attack.mElementModifier);
    const float damageOutput = getDamageOutput(attack, attackingCharacter.getCurDamage());
    int damageToTake = int(elementalModifier * attributeModifier * damageOutput);
    if (damageToTake > 0 && attack.mDamageDropOff > 0)
    {
        const Tile* pAttackingCharacterTile = attackingCharacter.mCombatMovementManager.getCurTile();
        const float distance = getDistanceBetweenTiles(*attackedCharacter.mCombatMovementManager.getCurTile(), *pAttackingCharacterTile);

        damageToTake -= int(attack.mDamageDropOff * distance);
        damageToTake = std::max(damageToTake, 0);
        pAttackingCharacterTile = nullptr;
    }
    return damageToTake;
}



void CombatManager::getNumCharacterTileSpecialEffectsSucceed(const CombatCharacter& attackingCharacter, const CombatCharacter& attackedCharacter, const Action& attack, PreAttackResults& results) const
{
    
    for (const SpecialEffect& specialEffect : attack.mvCharacterTileSpecialEffects)
    {
        if (!characterTypeFit(specialEffect.mActionTargetType, attack.mActionTargetState, attackedCharacter.mType, attackedCharacter.getState()))
        {
            continue;
        }

        switch (specialEffect.mType)
        {
        case ECombatSpecialEffectTypes_STUN:        results.mGoodSpecialEffectBonus++; break;
        case ECombatSpecialEffectTypes_POISON:      results.mGoodSpecialEffectBonus++; break;
        case ECombatSpecialEffectTypes_HEAL:
        case ECombatSpecialEffectTypes_FULL_HEAL:
            if (!attackedCharacter.returnIsFullHealth())
            {
                results.mGoodSpecialEffectBonus++;
            } 
        break;
        case ECombatSpecialEffectTypes_REVIVE: 
            if (mpCurAliveCombatCharacters.size() < mMaxCharactersInPlay && !isCharacterOnTile(*attackedCharacter.mCombatMovementManager.getCurTile()))
            {
                results.mGoodSpecialEffectBonus++;
            }
            break;
        default: SDL_assert(false); break;
        }
    }
}

void CombatManager::characterTileSpecialEffect(CombatCharacter& attackingCharacter, CombatCharacter& attackedCharacter, const Action& attack)
{
    if (attackingCharacter.mCombatMovementManager.getCurTile()->getAttributeModifier() == ECombatTileAttributeModifier_STUN)
    {
        attackedCharacter.stun(1);
    }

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
        case ECombatSpecialEffectTypes_REVIVE:     
            if ((int)mpCurAliveCombatCharacters.size() < mMaxCharactersInPlay && !isCharacterOnTile(*attackedCharacter.mCombatMovementManager.getCurTile()))
            {
                attackedCharacter.revive();
            }                                                  
        break;
        default: SDL_assert(false); break;
        }
    }
}

void CombatManager::getNumGenericSpecialEffectsSucceed(const CombatCharacter& attackingCharacter, const Action& attack, PreAttackResults& results) const
{
    int numCharacters = 0;
    for (const SpecialEffect& specialEffect : attack.mvGenericSpecialEffects)
    {
        switch (specialEffect.mType)
        {
        case ECombatSpecialEffectTypes_LOSE_TURN: /*self stun*/ results.mBadSpecialEffectPenalty++; break;

        default:
            switch (specialEffect.mActionTargetType)
            {
            case ECombatCharacterType_CHARACTER:    numCharacters = (int)getCurAliveCharacters().size(); break;
            case ECombatCharacterType_PLAYER:       numCharacters = (int)getCurAlivePlayers().size();    break;
            case ECombatCharacterType_ENEMY:        numCharacters = (int)getCurAliveEnemies().size();    break;
            default: SDL_assert(false); break;
            }
            results.mGoodSpecialEffectBonus += numCharacters;
            break;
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



std::vector<FullCharacterSnapshot> CombatManager::createCombatCharacterSnapShots()
{
    std::vector<FullCharacterSnapshot> vSnapShots;
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        FullCharacterSnapshot snapshot;
        snapshot.mCharacterSnapshot       = pCharacter->getSnapshot();
        snapshot.mChunkMemorySnapshot     = pCharacter->mCombatCharacterChunkMemory.getSnapshot();
        snapshot.mMovementManagerSnapshot = pCharacter->mCombatMovementManager.getSnapshot();
        for (const Action& action : pCharacter->mCombatMovementManager.getActions())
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
    createCurCharacterLists({}); // spawn the first round of characters regardless of vision range
    updateAllCharacterLocs();
}

void CombatManager::resetAllSnapshots()
{
    for (CombatCharacter* pCharacter : mpAllCombatCharacters)
    {
        pCharacter->resetSnapshot();
    }
}