#include <vector>
#include "combatCharacterHelpers.h"

class CombatCharacterChunkMemory
{
    // each index holds the turns since that chunk was last seen (0 means currently seen)
    int mSize;
    std::vector<int> mvChunkMemory{};
    CombatCharacterChunkMemorySnapshot mSnapshot;


public:
    // set number of chunks to hold
    void start(int numChunks);

    int getMemSize() const;

    std::vector<int> getChunkMemory() const;

    void setChunkMemory(std::vector<int>& chunkMemory);

    CombatCharacterChunkMemorySnapshot getSnapshot();

    // set up the chunk memory 
    void resetStats();

    void revertToState(const CombatCharacterChunkMemorySnapshot& snapshot);

    // return all chunks that have been seen the most number of turns ago
    std::vector<int> getLastChunksSeen() const;

    bool operator==(const CombatCharacterChunkMemory& other) const;

    bool operator!=(const CombatCharacterChunkMemory& other) const;
};