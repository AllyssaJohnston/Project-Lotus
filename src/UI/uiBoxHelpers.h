#pragma once
#include "helpers.h"
#include "hitbox.h"
#include "combatHelpers.h"
#include "styleManager.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <string>
#include <map>
#include "worldHelpers.h"

enum EUIClass
{
	EUIClass_INVALID = -1,
	EUIClass_ELEMENT,
	EUIClass_BLOCK,
	EUIClass_BOX,
	EUIClass_MAX
};

enum EUIBoxClass
{
	EUIBoxClass_INVALID = -1,
	EUIBoxClass_TEXTBOX,
	EUIBoxClass_IMAGEBOX,
	EUIBoxClass_SHAPEBOX,
	EUIBoxClass_HEALTHBOX,
	EUIBoxClass_MAX
};

enum EUIBoxType
{
	EUIBoxType_INVALID = -1,
	EUIBoxType_STANDARD,
	EUIBoxType_LEVEL_BOX,
	EUIBoxType_GAME_STAT_BOX,
	EUIBoxType_MINI_GAME_BOX,
	EUIBoxType_MINI_GAME_DIRECTION_BOX,
	EUIBoxType_MINI_GAME_STAT_BOX,
	EUIBoxType_MINI_GAME_CHARACTER_BOX,
	EUIBoxType_MINI_GAME_PLAYER_BOX,
	EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX,
	EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX,
	EUIBoxType_PROJECTILE_UI,
	EUIBoxType_CUR_ENEMIES_LEFT_UI,
	EUIBoxType_DOUBLE_JUMP_UI,
	EUIBoxType_SLASH_UI,
	EUIBoxType_TAKE_DAMAGE_SCREEN,
	EUIBoxType_POISONED,
	EUIBoxType_STUN,
	EUIBoxType_MAX
};

enum EUIBoxValueToDisplay
{
	EUIBoxValueToDisplay_INVALID = -1,
	EUIBoxValueToDisplay_CUR_LEVEL_NUMBER,
	EUIBoxValueToDisplay_CUR_KEYS,
	EUIBoxValueToDisplay_CUR_TARGETS,
	EUIBoxValueToDisplay_CUR_COLLECTIBLES,
	EUIBoxValueToDisplay_CUR_ENEMIES_LEFT,
	EUIBoxValueToDisplay_LEVEL_RESET_KEY,
	EUIBoxValueToDisplay_CHECKPOINT_RESET_KEY,
	EUIBoxValueToDisplay_MOVEMENT_LEFT_KEY,
	EUIBoxValueToDisplay_MOVEMENT_UP_KEY,
	EUIBoxValueToDisplay_MOVEMENT_RIGHT_KEY,
	EUIBoxValueToDisplay_PROJECTILE_HORIZONTAL_KEY,
	EUIBoxValueToDisplay_PROJECTILE_VERTICAL_KEY,
	EUIBoxValueToDisplay_SLASH_KEY,
	EUIBoxValueToDisplay_MAIN_MENU_KEY,

	EUIBoxValueToDisplay_SKIP_LEVEL_KEY,
	EUIBoxValueToDisplay_TOGGLE_COMBAT_RUSH_MODE_KEY,
	EUIBoxValueToDisplay_TOGGLE_COMBAT_VISION_MODE_KEY,
	EUIBoxValueToDisplay_SET_TEXT_FACTOR_NORMAL_KEY,
	EUIBoxValueToDisplay_SET_TEXT_FACTOR_2X_KEY,
	EUIBoxValueToDisplay_TOGGLE_MUTE_AUDIO_MODE_KEY,

	EUIBoxValueToDisplay_CUR_TEXT_SIZE_FACTOR,
	EUIBoxValueToDisplay_CUR_KEYBOARD,

	EUIBoxValueToDisplay_CHARACTER_NAME,
	EUIBoxValueToDisplay_CHARACTER_ATTACK,
	EUIBoxValueToDisplay_CHARACTER_HEALTH,
	EUIBoxValueToDisplay_CHARACTER_HEALTH_MODIFIER_AMOUNT,
	EUIBoxValueToDisplay_CHARACTER_HEAL_CAPACITY,
	EUIBoxValueToDisplay_CHARACTER_RAGE,
	EUIBoxValueToDisplay_CHARACTER_RAGE_CAPACITY,
	EUIBoxValueToDisplay_CHARACTER_DEFENSE,
	EUIBoxValueToDisplay_CHARACTER_DEFENSE_CAPACITY,
	EUIBoxValueToDisplay_CHARACTER_STUN,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NAME,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_TYPE,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_TARGET_TYPE,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_DAMAGE,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_CUR_COOLDOWN,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_COOLDOWN_AMOUNT,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_LIMIT,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NUM_USES,
	EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_SPECIAL_EFFECTS_AND_NOTES,
	EUIBoxValueToDisplay_CHARACTER_CUR_ATTACK_NAME,
	EUIBoxValueToDisplay_CHARACTER_MOVE_TYPE,
	EUIBoxValueToDisplay_MINI_GAME_DEBUG_LINE,
	EUIBoxValueToDisplay_COMBAT_ROUND_NUM,
	EUIBoxValueToDipslay_TILE_DESCRIPTION,

	EUIBoxValueToDisplay_MAX
};

enum EUIPositionAlign
{
	EUIPositionAlign_INVALID = -1,
	EUIPositionAlign_CENTER,
	EUIPositionAlign_LEFT,
	EUIPositionAlign_TOP,
	EUIPositionAlign_RIGHT,
	EUIPositionAlign_BOTTOM,
	EUIPositionAlign_MAX
};


enum ETextBoxFunction
{
	ETextBoxFunction_INVALID = -1,

	// main game
	ETextBoxFunction_PLAY_GAME_BOX,
	ETextBoxFunction_PLAY_MINI_GAME_BOX,
	ETextBoxFunction_GO_TO_MAIN_MENU_BOX,
	ETextBoxFunction_GO_TO_LEVEL_SELECTION_BOX,
	ETextBoxFunction_PLAY_LEVEL_BOX,
	ETextBoxFunction_GO_TO_KEYBOARD_MAPPING_MENU_BOX,
	ETextBoxFunction_GO_TO_TEST_MENU_BOX,
	ETextBoxFunction_QUIT_GAME_BOX,

	ETextBoxFunction_NO_FUNCTION,

	// For mini game
	ETextBoxFunction_MINI_GAME_UNDO_BOX,
	ETextBoxFunction_MINI_GAME_RESET_BOX,

	ETextBoxFunction_ATTACK_CUR_COMBAT_CHARACTER_BOX,
	ETextBoxFunction_SUPPORT_CUR_COMBAT_CHARACTER_BOX,
	ETextBoxFunction_DEFEND_CUR_COMBAT_CHARACTER_BOX,
	ETextBoxFunction_HEAL_CUR_COMBAT_CHARACTER_BOX,
	ETextBoxFunction_PASS_CUR_COMBAT_CHARACTER_TURN_BOX,

	ETextBoxFunction_ATTACK_STYLE_BOX,
	ETextBoxFunction_ATTACK_CHARACTER_BOX,
	ETextBoxFunction_ATTACK_DIRECTION_BOX,

	ETextBoxFunction_MAX
};

enum ETextBoxState 
{
	ETextBoxState_INVALID = -1,
	ETextBoxState_HIGHLIGHTED,
	ETextBoxState_NORMAL,
	ETextBoxState_DISABLED,
	ETextBoxState_DISABLED_AND_HIGHLIGHTED,
	ETextBoxState_MAX
};

enum EShapeBoxClass
{
	EShapeBoxClass_INVALID = -1,
	EShapeBoxClass_CIRCLE,
	EShapeBoxClass_RECT,
	EShapeBoxClass_MAX
};


struct UIBoxData 
{
	EUIBoxValueToDisplay			mGameStatToDisplay			= EUIBoxValueToDisplay_INVALID;
	int								mCombatCharacterIndex		= -1;
	ECombatCharacterType			mCombatCharacterType		= ECombatCharacterType_CHARACTER;
	bool							mShowDuringAllCharacters	= false;
	int								mActionNum					= -1;
	ECombatActionCategoryType		mActionCategory				= ECombatActionCategoryType_INVALID;
	EDirection						mActionDirection			= EDirection_INVALID;
	EUIBoxType						mType						= EUIBoxType_INVALID;
	int								mSetNumber					= 0;
	std::vector <EMiniGameState>	mvMiniGameStateWhenToShowList = {};
	LevelData						mLevelData					= LevelData(-1, -1, -1);

	UIBoxData() { ; }
	UIBoxData(EUIBoxValueToDisplay gameStatToDisplay, int combatCharacterIndex, bool showDuringAllCharacters, int attackNum, ECombatActionCategoryType attackCategory, 
			EUIBoxType mType, std::vector <EMiniGameState>& vMiniGameStateWhenToShowList, LevelData levelData);
};

struct UIPositionInfo
{
	const int mRotation = 0;

	Vect2 mPosition;
	const EUIPositionAlign mPositionAlignH;
	const EUIPositionAlign mPositionAlignV;

	const int mMaxWidth;
	const int mMaxHeight;
	const Edges mMargins;

	UIPositionInfo(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const Hitbox hitbox, const Edges margins);
	UIPositionInfo(const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const int maxWidth, const int maxHeight, const Edges margins);

	UIPositionInfo(const int rotation, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const Hitbox hitbox, const Edges margins);
	UIPositionInfo(const int rotation, const EUIPositionAlign positionAlignH, const EUIPositionAlign positionAlignV, const int maxWidth, const int maxHeight, const Edges margins);
};

struct TextBoxSizeInfo
{
	const int	mStandardFontSize;
	const int	mHighlightedFontSize;
	const int	mOutlineWidth = 0;

	TextBoxSizeInfo(int standardSize, int highlightSize, int outlineWidth);
	TextBoxSizeInfo(int standardSize, int highlightSize);
	TextBoxSizeInfo(int standardSize);
};

struct TextBoxColorInfo
{
	const SDL_Color mStandardTextColor;
	const SDL_Color mHighlightedTextColor;
	const SDL_Color mDisabledTextColor					= StyleManager::black;

	const SDL_Color mStandardTextBoxColor;
	const SDL_Color mHighlightedTextBoxColor;
	const SDL_Color mDisabledTextBoxColor				= StyleManager::darkSlate;
	const SDL_Color mHighlightedDisabledTextBoxColor	= StyleManager::slate;

	const SDL_Color mOutlineColor						= StyleManager::black;
	const SDL_Color mHighlightedOutlineColor			= StyleManager::black;
	const SDL_Color mDisabledOutlineColor				= StyleManager::black;
	
	// selectable box
	TextBoxColorInfo(const SDL_Color standardTextColor, const SDL_Color highlightedTextColor, const SDL_Color standardTextBoxColor, const SDL_Color highlightedTextBoxColor, 
			const SDL_Color outlineColor, const SDL_Color highlightedOutlineColor);
	// non selectable boxes
	TextBoxColorInfo(const SDL_Color standardTextColor, const SDL_Color standardTextBoxColor);
	TextBoxColorInfo(const SDL_Color standardTextColor);
};

struct FontSizeChart
{
	const static int mMinFontSize = 6;
	const static int mMaxFontSize = 150;

	// can't easily make static, since all values would have to be provided at start
	// font name maps to a map of font sizes paired with actual sizing details
	static std::map <const std::string, std::map<int, SDL_Point >> mFontChart;

	void createFontChart(const std::string& font, SDL_Renderer* pRenderer);
};