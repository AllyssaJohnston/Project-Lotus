#include "combatCharacterChunkMemory.h"

// set number of chunks to hold
void CombatCharacterChunkMemory::start(int numChunks)
{
    mSize = numChunks;
    mvChunkMemory.assign(numChunks, INT_MAX);
    mSnapshot.mvChunkMemory = mvChunkMemory;
}

int CombatCharacterChunkMemory::getMemSize() const { return mSize; }

std::vector<int> CombatCharacterChunkMemory::getChunkMemory() const { return mvChunkMemory; }

void CombatCharacterChunkMemory::setChunkMemory(std::vector<int>& chunkMemory) 
{ 
    mvChunkMemory = chunkMemory; 
    mSnapshot.mvChunkMemory = chunkMemory;
}

CombatCharacterChunkMemorySnapshot CombatCharacterChunkMemory::getSnapshot() { return mSnapshot; }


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
            lastChunksSeen.clear();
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