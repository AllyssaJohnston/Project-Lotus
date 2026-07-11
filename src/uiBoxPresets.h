#pragma once
#include "uiBoxHelpers.h"
#include "combatHelpers.h"
#include "worldHelpers.h"
#include "helpers.h"

// TEXT BOX
struct TextBoxPreset
{
	UIBoxData mData;
	std::string mMessage = "Invalid";

	TextBoxPreset() { ; }
};

struct StandardTextBoxPreset : public TextBoxPreset { StandardTextBoxPreset(const std::string message); };

struct MiniGameStatBoxPreset : public TextBoxPreset { MiniGameStatBoxPreset(const EUIBoxValueToDisplay gameStateValueToDisplay);  };

struct MiniGameCharacterBoxPreset : public TextBoxPreset
{
	MiniGameCharacterBoxPreset(const int characterIndex,											const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay);
	MiniGameCharacterBoxPreset(const int characterIndex,											const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay,  const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
	MiniGameCharacterBoxPreset(const int characterIndex, const ECombatCharacterType characterType,	const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay,  const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
	MiniGameCharacterBoxPreset(const int characterIndex,											const bool showDuringAllCharacters, const std::string message,							const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
	MiniGameCharacterBoxPreset(const int characterIndex, const ECombatCharacterType characterType,  const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay);
	MiniGameCharacterBoxPreset(const int characterIndex,											const bool showDuringAllCharacters, const std::string message);
};

struct MiniGamePlayerBoxPreset : public TextBoxPreset {	 MiniGamePlayerBoxPreset(const EUIBoxValueToDisplay characterStatToDisplay, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList); };

struct MiniGameCharacterAttackBoxPreset : public TextBoxPreset { MiniGameCharacterAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const int attackNum); };

struct MiniGamePlayerAttackBoxPreset : public TextBoxPreset { MiniGamePlayerAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const int attackNum, 
		const ECombatAttackCategoryType attackCategory, const std::vector <EMiniGameState> miniGameStateWhenToShowList); };

struct MiniGameUnknownAttackBoxPreset : public TextBoxPreset 
{ 
	MiniGameUnknownAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const int attackNum, const ECombatAttackCategoryType attackCategory, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EUIBoxType type);
	MiniGameUnknownAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const std::string message,							const int attackNum, const ECombatAttackCategoryType attackCategory, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EUIBoxType type);
};


struct MiniGameBoxPreset : public TextBoxPreset { MiniGameBoxPreset(const std::string message, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList); };

struct MiniGameDirectionBoxPreset : public TextBoxPreset { MiniGameDirectionBoxPreset(const std::string message, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EDirection direction); };

struct GameStatBoxPreset : public TextBoxPreset { GameStatBoxPreset(const EUIBoxValueToDisplay gameStateValueToDisplay); };

struct LevelBoxPreset : public TextBoxPreset { LevelBoxPreset(const LevelData& levelData); };


// IMAGE BOXES
struct ImageBoxPreset
{
	UIBoxData mData;
};

struct IdImageBoxPreset : public ImageBoxPreset 
{ 
	IdImageBoxPreset(const EUIBoxType id); 
	IdImageBoxPreset(const EUIBoxType id, const int setNumber);
};

struct MiniGameCharacterImageBoxPreset : public ImageBoxPreset 
{
	MiniGameCharacterImageBoxPreset(const int characterIndex,											const bool showDuringAllCharacters);
	MiniGameCharacterImageBoxPreset(const int characterIndex,											const bool showDuringAllCharacters, const EUIBoxType id, const int setNumber);
	MiniGameCharacterImageBoxPreset(const int characterIndex,											const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
	MiniGameCharacterImageBoxPreset(const int characterIndex, const ECombatCharacterType characterType, const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
};


// SHAPE BOXES
struct ShapeBoxPreset
{
	UIBoxData			mData;
	EShapeBoxClass		mType = EShapeBoxClass_INVALID;

	ShapeBoxPreset(const EShapeBoxClass type);
};

struct MiniGameCharacterShapeBoxPreset : public ShapeBoxPreset 
{
	MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const int characterIndex,											const bool showDuringAllCharacters);
	MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const int characterIndex,											const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
	MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const ECombatCharacterType characterType,  const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
	MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type,																											const std::vector <EMiniGameState> vMiniGameStateWhenToShowList);
};

struct MiniGameCharacterAttackShapeBoxPreset : public ShapeBoxPreset { MiniGameCharacterAttackShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const int attackNum); };

struct MiniGamePlayerAttackShapeBoxPreset : public ShapeBoxPreset { MiniGamePlayerAttackShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const int attackNum, const ECombatAttackCategoryType attackCategory, const std::vector <EMiniGameState> miniGameStateWhenToShowList); };

struct MiniGameUnknownAttackShapeBoxPreset : public ShapeBoxPreset { MiniGameUnknownAttackShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const int attackNum, const ECombatAttackCategoryType attackCategory, const std::vector <EMiniGameState> miniGameStateWhenToShowList, const EUIBoxType uiType); };




// HEALTH BOXES
struct HealthBoxPreset
{
	UIBoxData mData;

	HealthBoxPreset(const int characterIndex, const EUIBoxValueToDisplay stat);
};