#include <vector>
#include "combatCharacterHelpers.h"

struct CombatCharacterChunkMemory
{
    // each index holds the turns since that chunk was last seen (0 means currently seen)
    int mSize;
    std::vector<int> mvChunkMemory{};
    CombatCharacterChunkMemorySnapshot mSnapshot;

    // set number of chunks to hold
    void start(int numChunks);

    // set up the chunk memory 
    void resetStats();

    void revertToState(const CombatCharacterChunkMemorySnapshot& snapshot);

    // update the status of when each chunk was last seen
    void preTickRound(std::vector<int> curChunksSeen);

    // return all chunks that have been seen the most number of turns ago
    std::vector<int> getLastChunksSeen() const;

    bool operator==(const CombatCharacterChunkMemory& other) const;

    bool operator!=(const CombatCharacterChunkMemory& other) const;
};