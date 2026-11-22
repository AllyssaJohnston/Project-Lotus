#include "combatCharacterChunkMemory.h"

// set number of chunks to hold
void CombatCharacterChunkMemory::start(int numChunks)
{
    mSize = numChunks;
    mvChunkMemory.assign(numChunks, INT_MAX);
    mSnapshot.mvChunkMemory = mvChunkMemory;
}

// set up the chunk memory 
void CombatCharacterChunkMemory::resetStats()
{
    mvChunkMemory.assign(mSize, INT_MAX);
    mSnapshot.mvChunkMemory = mvChunkMemory;
}

void CombatCharacterChunkMemory::revertToState(const CombatCharacterChunkMemorySnapshot& snapshot)
{
    mvChunkMemory = snapshot.mvChunkMemory;
    mSnapshot.mvChunkMemory = mvChunkMemory;
}

// update the status of when each chunk was last seen
void CombatCharacterChunkMemory::preTickRound(std::vector<int> curChunksSeen)
{
    for (int& lastSeen : mvChunkMemory)
    {
        if (lastSeen != INT_MAX)
        {
            lastSeen++;
        }
    }
    for (int& i : curChunksSeen)
    {
        mvChunkMemory[i] = 0;
    }
    mSnapshot.mvChunkMemory = mvChunkMemory;
}

// return all chunks that have been seen the most number of turns ago
std::vector<int> CombatCharacterChunkMemory::getLastChunksSeen() const
{
    int latestSeen = -1;
    std::vector<int> lastChunksSeen{ };
    for (int i = 0; i < mSize; i++)
    {
        if (mvChunkMemory[i] > latestSeen)
        {
            latestSeen = mvChunkMemory[i];
            lastChunksSeen.push_back(i);
        }
        else if (mvChunkMemory[i] == latestSeen)
        {
            lastChunksSeen.push_back(i);
        }
    }
    return lastChunksSeen;
}

bool CombatCharacterChunkMemory::operator==(const CombatCharacterChunkMemory& other) const { return mSize == other.mSize && mvChunkMemory == other.mvChunkMemory && mSnapshot == other.mSnapshot; }

bool CombatCharacterChunkMemory::operator!=(const CombatCharacterChunkMemory& other) const { return !(*this == other); }