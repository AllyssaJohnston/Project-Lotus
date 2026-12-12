#include "uiBoxPresets.h"

// TEXT BOXES
StandardTextBoxPreset::StandardTextBoxPreset(const std::string message) : TextBoxPreset()
{ 
	mMessage = message; 
	mData = UIBoxData();
	mData.mType = EUIBoxType_STANDARD;
}

MiniGameStatBoxPreset::MiniGameStatBoxPreset(const EUIBoxValueToDisplay gameStateValueToDisplay): TextBoxPreset()
{ 
	mData.mGameStatToDisplay = gameStateValueToDisplay; 
	mData.mType = EUIBoxType_MINI_GAME_STAT_BOX;
}

MiniGameCharacterBoxPreset::MiniGameCharacterBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= ECombatCharacterType_CHARACTER;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mvMiniGameStateWhenToShowList	= vAllMiniStates;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
}

MiniGameCharacterBoxPreset::MiniGameCharacterBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= ECombatCharacterType_CHARACTER;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
}

MiniGameCharacterBoxPreset::MiniGameCharacterBoxPreset(const int characterIndex, const ECombatCharacterType characterType, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay,
		const std::vector <EMiniGameState> vMiniGameStateWhenToShowList)
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= characterType;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
}


MiniGameCharacterBoxPreset::MiniGameCharacterBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const std::string message, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= ECombatCharacterType_CHARACTER;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mMessage							= message;
}

MiniGameCharacterBoxPreset::MiniGameCharacterBoxPreset(const int characterIndex, const ECombatCharacterType characterType, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay)
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= characterType;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mvMiniGameStateWhenToShowList	= vAllMiniStates;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
}

MiniGameCharacterBoxPreset::MiniGameCharacterBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const std::string message)
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= ECombatCharacterType_CHARACTER;
	mData.mvMiniGameStateWhenToShowList	= vAllMiniStates;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mMessage							= message;
}


MiniGamePlayerBoxPreset::MiniGamePlayerBoxPreset(const EUIBoxValueToDisplay characterStatToDisplay, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : TextBoxPreset()
{
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_PLAYER_BOX;
}

MiniGamePlayerAttackBoxPreset::MiniGamePlayerAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const int attackNum,
	const ECombatActionCategoryType attackCategory, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mActionNum					= attackNum;
	mData.mActionCategory				= attackCategory;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX;
}

MiniGameCharacterAttackBoxPreset::MiniGameCharacterAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const int attackNum) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mActionNum					= attackNum;
	mData.mvMiniGameStateWhenToShowList = vAllMiniStates;
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX;
}

MiniGameUnknownAttackBoxPreset::MiniGameUnknownAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxValueToDisplay characterStatToDisplay, const int attackNum, const ECombatActionCategoryType attackCategory, 
		const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EUIBoxType type) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mGameStatToDisplay			= characterStatToDisplay;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mActionNum					= attackNum;
	mData.mActionCategory				= attackCategory;
	mData.mvMiniGameStateWhenToShowList = vMiniGameStateWhenToShowList;
	mData.mType							= type;
}

MiniGameUnknownAttackBoxPreset::MiniGameUnknownAttackBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const std::string message, const int attackNum, const ECombatActionCategoryType attackCategory, 
	const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EUIBoxType type) : TextBoxPreset()
{
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mActionNum					= attackNum;
	mData.mActionCategory				= attackCategory;
	mData.mvMiniGameStateWhenToShowList = vMiniGameStateWhenToShowList;
	mData.mType							= type;
	mMessage							= message;
}

MiniGameBoxPreset::MiniGameBoxPreset(const std::string message, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : TextBoxPreset()
{
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_BOX;
	mMessage							= message;
}

MiniGameDirectionBoxPreset::MiniGameDirectionBoxPreset(const std::string message, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EDirection direction) : TextBoxPreset()
{
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
	mData.mType							= EUIBoxType_MINI_GAME_DIRECTION_BOX;
	mData.mActionDirection				= direction;
	mMessage							= message;
}


GameStatBoxPreset::GameStatBoxPreset(const EUIBoxValueToDisplay gameStateValueToDisplay) : TextBoxPreset()
{
	mData.mGameStatToDisplay	= gameStateValueToDisplay;
	mData.mType					= EUIBoxType_GAME_STAT_BOX;
}

LevelBoxPreset::LevelBoxPreset(const LevelData& levelData) : TextBoxPreset()
{
	mData.mLevelData = levelData;
	mData.mType		 = EUIBoxType_LEVEL_BOX;
	mMessage		 = std::to_string(levelData.mLevelNumber);
}


// IMAGE BOXES
IdImageBoxPreset::IdImageBoxPreset(const EUIBoxType id) : ImageBoxPreset() { mData.mType = id; }

IdImageBoxPreset::IdImageBoxPreset(const EUIBoxType id, const int setNumber) : ImageBoxPreset()
{
	mData.mType = id;
	mData.mSetNumber = setNumber;
}

MiniGameCharacterImageBoxPreset::MiniGameCharacterImageBoxPreset(const int characterIndex, const bool showDuringAllCharacters) : ImageBoxPreset()
{
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex			= characterIndex; 
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList	= vAllMiniStates;
}

MiniGameCharacterImageBoxPreset::MiniGameCharacterImageBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const EUIBoxType id, const int setNumber) : ImageBoxPreset()
{
	mData.mType = id;
	mData.mSetNumber = setNumber;
	mData.mCombatCharacterIndex = characterIndex;
	mData.mShowDuringAllCharacters = showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList = vAllMiniStates;
}

MiniGameCharacterImageBoxPreset::MiniGameCharacterImageBoxPreset(const int characterIndex, const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : ImageBoxPreset()
{
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList = vMiniGameStateWhenToShowList;
}

MiniGameCharacterImageBoxPreset::MiniGameCharacterImageBoxPreset(const int characterIndex, const ECombatCharacterType characterType, const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : ImageBoxPreset()
{
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= characterType;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList = vMiniGameStateWhenToShowList;
}


// SHAPE BOXES
ShapeBoxPreset::ShapeBoxPreset(const EShapeBoxClass type) : mType(type) { ; }

MiniGameCharacterShapeBoxPreset::MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters) : ShapeBoxPreset(type)
{
	mData.mType						= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex		= characterIndex;
	mData.mCombatCharacterType		= ECombatCharacterType_CHARACTER;
	mData.mShowDuringAllCharacters	= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList = vAllMiniStates;
}

MiniGameCharacterShapeBoxPreset::MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : ShapeBoxPreset(type)
{
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= ECombatCharacterType_CHARACTER;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
}

MiniGameCharacterShapeBoxPreset::MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const ECombatCharacterType characterType, const bool showDuringAllCharacters,
	const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : ShapeBoxPreset(type)
{
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mCombatCharacterType			= characterType;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
}

MiniGameCharacterShapeBoxPreset::MiniGameCharacterShapeBoxPreset(const EShapeBoxClass type, const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : ShapeBoxPreset(type)
{
	mData.mType							= EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterType			= ECombatCharacterType_CHARACTER;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
}

MiniGameCharacterAttackShapeBoxPreset::MiniGameCharacterAttackShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const int attackNum) : ShapeBoxPreset(type)
{
	mData.mType						= EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX;
	mData.mCombatCharacterIndex		= characterIndex;
	mData.mShowDuringAllCharacters	= showDuringAllCharacters;
	mData.mActionNum				= attackNum;
}

MiniGamePlayerAttackShapeBoxPreset::MiniGamePlayerAttackShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const int attackNum, const ECombatActionCategoryType attackCategory, 
		const std::vector <EMiniGameState> vMiniGameStateWhenToShowList) : ShapeBoxPreset(type)
{
	mData.mType							= EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX;
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mActionNum					= attackNum;
	mData.mActionCategory				= attackCategory;
	mData.mvMiniGameStateWhenToShowList	= vMiniGameStateWhenToShowList;
}

MiniGameUnknownAttackShapeBoxPreset::MiniGameUnknownAttackShapeBoxPreset(const EShapeBoxClass type, const int characterIndex, const bool showDuringAllCharacters, const int attackNum, const ECombatActionCategoryType attackCategory, 
		const std::vector <EMiniGameState> vMiniGameStateWhenToShowList, const EUIBoxType uiType) : ShapeBoxPreset(type)
{
	mData.mType							= uiType;
	mData.mCombatCharacterIndex			= characterIndex;
	mData.mShowDuringAllCharacters		= showDuringAllCharacters;
	mData.mActionNum					= attackNum;
	mData.mActionCategory				= attackCategory;
	mData.mvMiniGameStateWhenToShowList = vMiniGameStateWhenToShowList;
}


// HEALTH BOXES
HealthBoxPreset::HealthBoxPreset(const int characterIndex, const EUIBoxValueToDisplay stat)
{
	mData.mType = EUIBoxType_MINI_GAME_CHARACTER_BOX;
	mData.mCombatCharacterIndex			= characterIndex; 
	mData.mGameStatToDisplay			= stat;
	mData.mShowDuringAllCharacters		= true;
	mData.mvMiniGameStateWhenToShowList	= vAllMiniStates;
}