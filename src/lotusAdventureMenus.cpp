#include "lotusAdventureMenus.h"

int characterStatsBlockNum;
int characterOptionsBlockNum;
int characterOptionsDetailsBlockNum;
int attackPanelBlockNum;
int characterSelectionPanelBlockNum;

void createMenus(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	// MAIN MENU PAGE
	createMainMenu(menuManager, screen);

	// MAIN GAME MENU PAGE
	createMainGameMenu(menuManager, screen);

	// MINI GAME MENU PAGE
	createMiniGameMenu(menuManager, screen, worldData);

	menuManager.mpCurMenuPage = menuManager.mvpMenuPages[EMenuPageType_MAIN_GAME_MENU];

	menuManager.setAllTextBoxTextures();
	menuManager.setUpBlocks();
}

void createMainMenu(MenuManager& menuManager, const ScreenObject& screen)
{
	const char*& fontFileName = StyleManager::fontName;
	const SDL_Color& white		= StyleManager::white;
	const SDL_Color& teal		= StyleManager::teal;
	const SDL_Color& hintBlue	= StyleManager::hintBlue;
	const SDL_Color& clear		= StyleManager::clear;

	const int levelChunkWidth = screen.mGameLevelChunkWidth;
	const int levelChunkHeight = screen.mGameLevelChunkHeight;
	const bool fill = true;

	//MAIN MENU PAGE
	const int blockSize = 600;
	MenuPage* mainMenuPage = new MenuPage();
	mainMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, Hitbox(CoordsX1Y1WidthHeight(0, levelChunkHeight - blockSize, blockSize, blockSize)), Edges()), "Menu/TitleScreenModel.bmp"));


	UIBlock* titleText = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, 0, levelChunkWidth, levelChunkHeight)), EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, !fill, Edges(100, 0, 0, 0), 0, clear, "title text block");
	mainMenuPage->addBox(		new ImageBox(ImageBoxPreset(),																	UIPositionInfo(0,	EUIPositionAlign_CENTER, EUIPositionAlign_TOP, levelChunkWidth, 200,				  Edges()),				"Menu/TitleScreen.bmp"), titleText);
	mainMenuPage->addBox(		new TextBox(StandardTextBoxPreset("PLAY GAME"),			ETextBoxFunction_PLAY_GAME_BOX,			UIPositionInfo(		EUIPositionAlign_CENTER, EUIPositionAlign_TOP, levelChunkWidth, levelChunkHeight / 3, Edges()),				fontFileName, TextBoxSizeInfo(60, 80), TextBoxColorInfo(hintBlue, white, teal, teal, clear, clear)), true, titleText);
	if (DEBUG == 1)
	{
		mainMenuPage->addBox(	new TextBox(StandardTextBoxPreset("PLAY MINI GAME"),	ETextBoxFunction_PLAY_MINI_GAME_BOX,	UIPositionInfo(		EUIPositionAlign_CENTER, EUIPositionAlign_TOP, levelChunkWidth, levelChunkHeight / 3, Edges(8, 0, 0, 0)),	fontFileName, TextBoxSizeInfo(60, 80), TextBoxColorInfo(hintBlue, white, teal, teal, clear, clear)), true, titleText);
	}
	mainMenuPage->mvpElems.push_back(titleText);
	titleText = nullptr;

	//debug HUD
	if (DEBUG == 1)
	{
		mainMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth - levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(hintBlue)), false);
	}

	menuManager.mvpMenuPages.push_back(mainMenuPage);
	mainMenuPage = nullptr;
}

void createMainGameMenu(MenuManager& menuManager, const ScreenObject& screen)
{
	const SDL_Color& hintBlue	= StyleManager::hintBlue;
	const SDL_Color& clear		= StyleManager::clear;
	const char*& fontFileName	= StyleManager::fontName;

	const int levelChunkWidth	= screen.mGameLevelChunkWidth;
	const int levelChunkHeight	= screen.mGameLevelChunkHeight;
	int maxBlockWidth = levelChunkWidth / 2;
	int maxBlockHeight = levelChunkHeight / 2;
	const int maxTextWidth = levelChunkWidth / 4;
	const int maxTextHeight = levelChunkHeight / 8;

	const bool fill = true;

	//MAIN GAME MENU PAGE
	MenuPage* mainGameMenuPage = new MenuPage();

	//Take Damage Screen
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_TAKE_DAMAGE_SCREEN), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(0, 0, levelChunkWidth, levelChunkHeight)), Edges()), "UIElements/takeDamageScreen.bmp"));

	//UPPER HUD
	UIBlock* upperHUDBlock	= new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, 0, maxBlockWidth, maxBlockHeight)),										EUIPositionAlign_LEFT, EUIPositionAlign_TOP,	EDirection_RIGHT, EDirection_DOWN, true, 2, !fill, !fill, Edges(10, 0, 10, 0),	0,	clear, "main game upper hud block");
	UIBlock* uLine1			= new UIBlock(																											EUIPositionAlign_LEFT, EUIPositionAlign_TOP,	EDirection_RIGHT, EDirection_DOWN, true, 1,				  Edges(),				0,	clear, "main game upper hud block line 1");
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(),																		 UIPositionInfo(0,  EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,												      80, 80, Edges()),	"UIElements/HUDUI.bmp"), uLine1);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_LEVEL_NUMBER), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(	EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,								 maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(16), TextBoxColorInfo(hintBlue)), false, uLine1);

	int collectedTextSize = 12;
	UIBlock* uLine2			= new UIBlock(																												EUIPositionAlign_LEFT,	 EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 6,	Edges(6, 0, 1, 0), 3, clear, "main game stats");
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0,																			EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	20,				20,						Edges()), "UIElements/keyUI.bmp"),																uLine2);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYS),				ETextBoxFunction_NO_FUNCTION, UIPositionInfo(	EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	maxTextWidth,	maxTextHeight,			Edges()), fontFileName, TextBoxSizeInfo(collectedTextSize), TextBoxColorInfo(hintBlue)), false,	uLine2);
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0,																			EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	20,				20,						Edges()), "UIElements/targetUI.bmp"),															uLine2);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_TARGETS),			ETextBoxFunction_NO_FUNCTION, UIPositionInfo(	EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	maxTextWidth,	maxTextHeight,			Edges()), fontFileName, TextBoxSizeInfo(collectedTextSize), TextBoxColorInfo(hintBlue)), false,	uLine2);
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0,																			EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	20,				20,						Edges()), "UIElements/collectibleUI.bmp"),														uLine2);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_COLLECTIBLES),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(	EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	maxTextWidth,	maxTextHeight,			Edges()), fontFileName, TextBoxSizeInfo(collectedTextSize), TextBoxColorInfo(hintBlue)), false,	uLine2);
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0,																			EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	20,				20,						Edges()), "UIElements/enemiesUI.bmp"),															uLine2);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_ENEMIES_LEFT),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(	EUIPositionAlign_CENTER, EUIPositionAlign_CENTER,	maxTextWidth,	maxTextHeight,			Edges()), fontFileName, TextBoxSizeInfo(collectedTextSize), TextBoxColorInfo(hintBlue)), false,	uLine2);
	upperHUDBlock->mvpSubElems.push_back(uLine1);
	upperHUDBlock->mvpSubElems.push_back(uLine2);
	mainGameMenuPage->mvpElems.push_back(upperHUDBlock);
	uLine1 = nullptr;
	uLine2 = nullptr;
	upperHUDBlock = nullptr;

	if (DEBUG == 1)
	{
		//debug HUD
		mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth - levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(hintBlue)), false);
	}

	int keyTextSize = 15;
	//LOWER LEFT HUD
	UIBlock* lowerLeftHUDBlock = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, levelChunkHeight, maxBlockWidth, maxBlockHeight)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_UP, false, 2, !fill, !fill, Edges(0, 10, 4, 0), 10, clear, "lower left block");
	// slash
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_SLASH_KEY), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(		EUIPositionAlign_CENTER,	EUIPositionAlign_CENTER,	maxTextWidth, maxTextHeight,	Edges()), fontFileName, TextBoxSizeInfo(keyTextSize), TextBoxColorInfo(hintBlue)), false,	lowerLeftHUDBlock);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_SLASH_UI),									UIPositionInfo(0,	EUIPositionAlign_LEFT,		EUIPositionAlign_CENTER,	40,			  25,				Edges(0, 0, 10, 0)),										"UIElements/slashUI.bmp"),		lowerLeftHUDBlock);

	// double jump
	mainGameMenuPage->addBox(new ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT),												UIPositionInfo(		EUIPositionAlign_LEFT,		EUIPositionAlign_TOP,		10,			  10,				Edges()), clear),																			lowerLeftHUDBlock);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_DOUBLE_JUMP_UI),							UIPositionInfo(0,	EUIPositionAlign_LEFT,		EUIPositionAlign_CENTER,	40,			  30,				Edges(5, 0, 10,  0)),										"UIElements/doubleJumpUI.bmp"),	lowerLeftHUDBlock);
	
	// projectiles
	UIBlock* projectileKeys = new UIBlock(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, EDirection_RIGHT, EDirection_DOWN, true, 2, Edges(),            10, clear, "projectile keys block");
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_PROJECTILE_HORIZONTAL_KEY),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(keyTextSize), TextBoxColorInfo(hintBlue)), false, projectileKeys);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_PROJECTILE_VERTICAL_KEY),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(keyTextSize), TextBoxColorInfo(hintBlue)), false, projectileKeys);
	lowerLeftHUDBlock->mvpSubElems.push_back(projectileKeys);
	projectileKeys = nullptr;

	UIBlock* projectileIcons = new UIBlock(EUIPositionAlign_LEFT,  EUIPositionAlign_CENTER, EDirection_RIGHT, EDirection_DOWN, true, 1, Edges(0, 0, 20, 0), 22, clear, "projectile icons block");
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	mainGameMenuPage->addBox(new ImageBox(DontAutoShowImageBoxPreset(EUIBoxType_PROJECTILE_UI), UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges()), "UIElements/swordUI.bmp"), projectileIcons);
	lowerLeftHUDBlock->mvpSubElems.push_back(projectileIcons);
	projectileIcons = nullptr;

	mainGameMenuPage->mvpElems.push_back(lowerLeftHUDBlock);
	lowerLeftHUDBlock = nullptr;

	//LOWER RIGHT HUD
	UIBlock* lowerRightHUDBlock = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth, levelChunkHeight, maxBlockWidth, maxBlockHeight)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_LEFT, EDirection_UP, true, 2, !fill, !fill, Edges(0, 10, 0, 10), 5, clear, "lower right block");

	int moveKeyTextSize = 12;
	int iconSize = 20;
	//Movement arrow keys icons
	UIBlock* movementArrowIcons = new UIBlock(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, Edges(), 2, clear, "movement arrow icons");
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges(0, 0,  0, 0)),	"UIElements/leftUI.bmp"),		movementArrowIcons);
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges(0, 22, 0, 0)),	"UIElements/upUI.bmp"),			movementArrowIcons);
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges(0, 0,  0, 0)),	"UIElements/rightUI.bmp"),		movementArrowIcons);
	lowerRightHUDBlock->mvpSubElems.push_back(movementArrowIcons);
	movementArrowIcons = nullptr;

	// reset level icon
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges()),				"UIElements/resetLevelUI.bmp"), lowerRightHUDBlock);
	
	// reset checkpoint icon
	mainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges()),				"UIElements/resetCheckpointUI.bmp"), lowerRightHUDBlock);

	
	// movement arrow keys text
	UIBlock* movementArrowTextGrid = new UIBlock(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, Edges(3, 0, 0, 0), 0, clear, "Movement Keys Block");
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MOVEMENT_LEFT_KEY),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(moveKeyTextSize), TextBoxColorInfo(hintBlue)), false, movementArrowTextGrid);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MOVEMENT_UP_KEY),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(moveKeyTextSize), TextBoxColorInfo(hintBlue)), false, movementArrowTextGrid);
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MOVEMENT_RIGHT_KEY),	ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(moveKeyTextSize), TextBoxColorInfo(hintBlue)), false, movementArrowTextGrid);
	lowerRightHUDBlock->mvpSubElems.push_back(movementArrowTextGrid);
	movementArrowTextGrid = nullptr;

	// reset level text
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_LEVEL_RESET_KEY),		ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, 100, 60, Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(moveKeyTextSize), TextBoxColorInfo(hintBlue)), false, lowerRightHUDBlock);

	//reset checkpoint text
	mainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CHECKPOINT_RESET_KEY),	ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, 100, 60, Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(moveKeyTextSize), TextBoxColorInfo(hintBlue)), false, lowerRightHUDBlock);

	mainGameMenuPage->mvpElems.push_back(lowerRightHUDBlock);
	lowerRightHUDBlock = nullptr;

	menuManager.mvpMenuPages.push_back(mainGameMenuPage);
	mainGameMenuPage = nullptr;
}

void createMiniGameMenu(MenuManager& menuManager, const ScreenObject& screen,  MiniGameWorldData& worldData)
{
	const char*& font = StyleManager::fontName;

	MenuPage* miniGameMenuPage = new MenuPage();
	menuManager.mvpMenuPages.push_back(miniGameMenuPage);

	characterStatsBlockNum = (int)miniGameMenuPage->mvpElems.size();
	createMiniGameCharacterStatsMenu(menuManager, screen, worldData);

	const TextBoxColorInfo black			= TextBoxColorInfo(StyleManager::black);
	const TextBoxColorInfo darkPink			= TextBoxColorInfo(StyleManager::pink);
	const TextBoxColorInfo optionBox		= TextBoxColorInfo(StyleManager::white,	StyleManager::sunYellow,	StyleManager::pink,			StyleManager::pink,		StyleManager::white, StyleManager::sunYellow);
	const SDL_Color& white					= StyleManager::white;
	const SDL_Color& clear					= StyleManager::clear;
	const SDL_Color& highlightPanelColor	= StyleManager::sunYellow;
	const SDL_Color& standardPanelColor		= StyleManager::lightPink;
	const int levelChunkWidth = screen.mGameLevelChunkWidth;
	const int levelChunkHeight = screen.mGameLevelChunkHeight;

	const int& headingText	= StyleManager::headingText;
	const int& optionText	= StyleManager::optionText;
	const int& detailText	= StyleManager::detailText;
	const int& bullet		= StyleManager::bullet;

	const bool fill = true;
	
	if (DEBUG == 1)
	{
		// keyboard debug HUD
		miniGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth - levelChunkWidth / 4, 0, levelChunkWidth / 4, 20)), Edges(3, 0, 0, 0)), font, TextBoxSizeInfo(12), TextBoxColorInfo(white)), false);
	}

	const int& panelWidth			= StyleManager::panelWidth;
	const int& panelHeight			= StyleManager::panelHeight;
	const int& panelHeadingHeight	= StyleManager::panelHeadingHeight;
	const int& panelBodyHeight		= StyleManager::panelBodyHeight;

	std::vector <EMiniGameState> whenToShow;
	UIBlock* characterOptionsBlock			= new UIBlock(Hitbox(CoordsX1Y1WidthHeight(700, 375, panelWidth, panelHeight)),		 EUIPositionAlign_LEFT,		EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, fill,	Edges(), 0, standardPanelColor,  "character panel box");
	UIBlock* characterOptionsHeadingBlock	= new UIBlock(										 panelWidth, panelHeadingHeight, EUIPositionAlign_CENTER,	EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, fill,	Edges(), 0,	highlightPanelColor, "character panel heading box");
	UIBlock* characterOptionsDetailsBlock	= new UIBlock(										 panelWidth, panelBodyHeight,	 EUIPositionAlign_LEFT,		EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, fill,	Edges(), 0,	standardPanelColor,  "character panel details box");
	characterOptionsBlock->mvpSubElems.push_back(characterOptionsHeadingBlock);
	characterOptionsBlock->mvpSubElems.push_back(characterOptionsDetailsBlock);
	miniGameMenuPage->mvpElems.push_back(characterOptionsBlock);
	characterOptionsBlockNum = (int)miniGameMenuPage->mvpElems.size() - 1;
	characterOptionsDetailsBlockNum = (int)characterOptionsBlock->mvpSubElems.size() - 1;

	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_NAME, whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 2 - 20, Edges(18, 8, 0, 0)), font, TextBoxSizeInfo(18), black), false, characterOptionsHeadingBlock);

	// undo
	miniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("UNDO"), ETextBoxFunction_MINI_GAME_UNDO_BOX, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, Hitbox(CoordsX1Y1WidthHeight(1250, 377, 150, 50)), Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true);

	int boxAfterBulletWidth = panelWidth - bullet - 15;
	UIPositionInfo headingPosInfo = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 2 - 15, Edges(0, 10, 0, 0));
	// SELECT TILE TO MOVE TO
	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Select a Tile to Move To",	whenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, font, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	
	UIBlock* moveRowBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(10, 0, 0, 0), 0, standardPanelColor, "movement block");
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,			whenToShow),								UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,						Edges(0, 0,  10, 5)),									 white),		moveRowBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Move Style:",									whenToShow), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 2 - 5,	Edges(0, 0,  0,  0)), font, TextBoxSizeInfo(optionText), white), false,	moveRowBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_MOVE_TYPE,	whenToShow), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 2 - 5,	Edges(0, 0,  0,  5)), font, TextBoxSizeInfo(optionText), white), false,	moveRowBlock);
	characterOptionsDetailsBlock->mvpSubElems.push_back(moveRowBlock);
	moveRowBlock = nullptr;

	// CHOOSE ACTION
	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Select an Action",			whenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, font, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	
	UIBlock* actionsBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(10, 0, 10, 0), 7, clear, "actions block");
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,						Edges()), white),																	actionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("ATTACK",								whenToShow), ETextBoxFunction_ATTACK_CUR_COMBAT_CHARACTER_BOX,		UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	actionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,						Edges()), white),																	actionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("SUPPORT",								whenToShow), ETextBoxFunction_SUPPORT_CUR_COMBAT_CHARACTER_BOX,		UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	actionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,						Edges()), white),																	actionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("DEFEND",								whenToShow), ETextBoxFunction_DEFEND_CUR_COMBAT_CHARACTER_BOX,		UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	actionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,						Edges()), white),																	actionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("HEAL",									whenToShow), ETextBoxFunction_HEAL_CUR_COMBAT_CHARACTER_BOX,		UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	actionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,						Edges()), white),																	actionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("PASS TURN",								whenToShow), ETextBoxFunction_PASS_CUR_COMBAT_CHARACTER_TURN_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	actionsBlock);
	characterOptionsDetailsBlock->mvpSubElems.push_back(actionsBlock);
	actionsBlock = nullptr;

	// CHOOSE ATTACK
	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Choose an Attack",			whenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, font, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	attackPanelBlockNum = (int)characterOptionsDetailsBlock->mvpSubElems.size();
	createMiniGameCharacterAttackPanel(menuManager, screen, worldData); 

	// CHOOSE ATTACK DIRECTION
	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Choose Attack Direction",						whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 3 - 5,	Edges()),			font, TextBoxSizeInfo(headingText - 8),	darkPink),	false, characterOptionsHeadingBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("All tiles in the direction will be attacked",	whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 3 - 8,	Edges(0, 8, 0, 0)), font, TextBoxSizeInfo(detailText - 6),	black),		false, characterOptionsHeadingBlock);

	UIBlock* attackDirectionBlock	= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(10, 0, 10, 0),	0, clear, "attack direction");
	UIBlock* attackNameBlock		= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true,  1, !fill, !fill, Edges(),				0, clear, "attack name");
	miniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_CUR_ATTACK_NAME, whenToShow), ETextBoxFunction_NO_FUNCTION,		UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	panelWidth,	panelBodyHeight / 5 - 10, Edges()), font, TextBoxSizeInfo(optionText),						white),		false,	attackNameBlock);
	UIBlock* directionOptionsBlock	= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(),				7, clear, "directions options");
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,						Edges()),														white),				directionOptionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("LEFT",							whenToShow, EDirection_LEFT),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	directionOptionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,						Edges()),														white),				directionOptionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("RIGHT",						whenToShow, EDirection_RIGHT),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	directionOptionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,						Edges()),														white),				directionOptionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("UP",							whenToShow, EDirection_UP),		ETextBoxFunction_ATTACK_DIRECTION_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	directionOptionsBlock);
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	whenToShow),															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,						Edges()),														white),				directionOptionsBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("DOWN",							whenToShow, EDirection_DOWN),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 5 - 10,	Edges()), font, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	directionOptionsBlock);
	attackDirectionBlock->mvpSubElems.push_back(attackNameBlock);
	attackDirectionBlock->mvpSubElems.push_back(directionOptionsBlock);
	characterOptionsDetailsBlock->mvpSubElems.push_back(attackDirectionBlock);
	attackNameBlock = nullptr;
	directionOptionsBlock = nullptr;
	attackDirectionBlock = nullptr;

	// SELECT TILE TO ATTACK
	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Select a Tile to Attack",	whenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo,	font, TextBoxSizeInfo(headingText),	darkPink), false, characterOptionsHeadingBlock);
	
	UIBlock* attackTilesBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(10, 0, 10, 0), 7, standardPanelColor, "tile to attack description");
	miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,					whenToShow),								UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,				 bullet,			Edges()),										white),			attackTilesBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_CUR_ATTACK_NAME,	whenToShow), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth, panelBodyHeight,	Edges()),	font, TextBoxSizeInfo(optionText),	white),	false,	attackTilesBlock);
	characterOptionsDetailsBlock->mvpSubElems.push_back(attackTilesBlock);
	attackTilesBlock = nullptr;

	// SELECT CHARACTER TO ATTACK
	whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Choose a Character",		whenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo,	font, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	characterSelectionPanelBlockNum = (int)characterOptionsDetailsBlock->mvpSubElems.size();
	createMiniGameCharacterSelectionMenu(menuManager, screen, worldData);

	// in between states, show the box
	whenToShow = { EMiniGameState_BUFFER, EMiniGameState_CHARACTER_STUNNED, EMiniGameState_ENEMY_MOVE_CHARACTER, EMiniGameState_ENEMY_TAKE_ACTION, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK };
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset(" ", whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER,	EUIPositionAlign_TOP,		panelWidth, panelHeadingHeight, Edges(0, 10, 0, 0)), font, TextBoxSizeInfo(headingText),	darkPink),	false, characterOptionsHeadingBlock);
	miniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset(" ", whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_CENTER,	panelWidth, panelBodyHeight,	Edges(10, 0, 0, 0)), font, TextBoxSizeInfo(optionText),		white),		false, characterOptionsDetailsBlock);

	// LOG
	UIBlock* debugStatLine = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, levelChunkHeight, levelChunkWidth, 50)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_UP, true, 1, !fill, !fill, Edges(0, 15, 20, 0), 0, highlightPanelColor, "log line");
	miniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDisplay_MINI_GAME_DEBUG_LINE), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth - 15, 50, Edges()), font, TextBoxSizeInfo(detailText , detailText), darkPink), false, debugStatLine);
	miniGameMenuPage->mvpElems.push_back(debugStatLine);
	debugStatLine = nullptr;

	// hover boxes
	createCharacterHover(menuManager, screen, worldData);

	miniGameMenuPage = nullptr;
	characterOptionsBlock = nullptr;
	characterOptionsHeadingBlock = nullptr;
	characterOptionsDetailsBlock = nullptr;
}

void createMiniGameCharacterStatsMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	MenuPage* miniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];

	const char*& font = StyleManager::fontName;
	const TextBoxColorInfo colors = TextBoxColorInfo(StyleManager::pink);
	const SDL_Color& panelColor				= StyleManager::sunYellow;
	const SDL_Color& healthColor			= StyleManager::lightYellow;
	const SDL_Color& healthTextColor		= StyleManager::gold;
	const SDL_Color& healthBackgroundColor	= StyleManager::pink;
	const SDL_Color& clear					= StyleManager::clear;


	const bool fill = true;

	int levelChunkWidth = screen.mGameLevelChunkWidth;
	int maxHeight = 400;
	int curX = 20;
	int curY = 20;
	const int iconWidth  = 85;
	const int iconHeight = 85;
	const int spacing = 10;
	const int padding = 5;

	const int headingSize = 20;
	const int detailSize = 15;

	// level
	// round num
	// character icon, hp, defense, stuns
	UIBlock* statBlock	= new UIBlock(Hitbox(CoordsX1Y1WidthHeight(curX, curY, levelChunkWidth, maxHeight)),	EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true,  2, !fill, !fill, Edges(), 2, panelColor, "head stats block");
	UIBlock* levelStats = new UIBlock(levelChunkWidth, maxHeight / 4,											EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(), 2, panelColor, "level stats");
	miniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDisplay_CUR_LEVEL_NUMBER), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth / 2, maxHeight / 4, Edges()), font, TextBoxSizeInfo(headingSize), colors), false, levelStats);
	miniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDisplay_COMBAT_ROUND_NUM), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth / 2, maxHeight / 4, Edges()), font, TextBoxSizeInfo(headingSize), colors), false, levelStats);
	statBlock->mvpSubElems.push_back(levelStats);

	UIBlock* characterStatsLine	= new UIBlock(levelChunkWidth, 3 * maxHeight / 4, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(), 0, panelColor, "character stats line");
	if (worldData.getStage()->mGrid.isSetUp())
	{
		CombatManager& combatManager = worldData.getStage()->mCombatManager;
		const int numCharacters = (int)combatManager.getAllCharacters().size();
		for (int count = 0; count < numCharacters; count++)
		{
			int maxWidth = levelChunkWidth / std::min(numCharacters, 5) - 24;
			CombatCharacter* pCurChar = combatManager.getFromAllCharacters(count);

			miniGameMenuPage->addBox(new ImageBox(MiniGameCharacterImageBoxPreset(count, true), UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, iconWidth, iconHeight, Edges()), pCurChar->mIconFileName), characterStatsLine);

			UIBlock* curCharacterInfoBlock	= new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true,  2, Edges(0, 0, 0, 20),	0, clear, "character stat info block");
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, EUIBoxValueToDisplay_CHARACTER_NAME),	ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth, maxHeight, Edges(padding,	8, 0, 0)), font, TextBoxSizeInfo(headingSize), colors), false, curCharacterInfoBlock);

			const int maxHealthWidth = 130;
			maxWidth += (-iconWidth - maxHealthWidth);
			UIBlock* curTextBarBlock		= new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, Edges(),			0, clear, "character stat text/bar block");
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "HP: "),													ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth,		maxHeight / 8, Edges(0,	3,			0, 0)), font, TextBoxSizeInfo(detailSize),  colors), false, curTextBarBlock);
			miniGameMenuPage->addBox(new HealthBox(HealthBoxPreset(			count,		 EUIBoxValueToDisplay_CHARACTER_HEALTH),													UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxHealthWidth,	maxHeight / 8, Edges(0,	3,			0, 0)), font, detailSize, healthColor, healthBackgroundColor, healthTextColor), curTextBarBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "DEF: "),													ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth,		maxHeight / 8, Edges(0,	3,			0, 0)), font, TextBoxSizeInfo(detailSize),  colors), false, curTextBarBlock);
			miniGameMenuPage->addBox(new HealthBox(HealthBoxPreset(			count,		 EUIBoxValueToDisplay_CHARACTER_DEFENSE),													UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxHealthWidth,	maxHeight / 8, Edges(0,	3,			0, 0)), font, detailSize, healthColor, healthBackgroundColor, healthTextColor), curTextBarBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "POISON: "),												ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth,		maxHeight / 8, Edges(0,	3,			0, 0)), font, TextBoxSizeInfo(detailSize),  colors), false, curTextBarBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, EUIBoxValueToDisplay_CHARACTER_HEALTH_MODIFIER_AMOUNT),	ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxHealthWidth,	maxHeight / 8, Edges(0,	3,			0, 0)), font, TextBoxSizeInfo(detailSize),	colors), false, curTextBarBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "STUNS: "),												ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth,		maxHeight / 8, Edges(0,	padding,	0, 0)), font, TextBoxSizeInfo(detailSize),  colors), false, curTextBarBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, EUIBoxValueToDisplay_CHARACTER_STUN),						ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxHealthWidth,	maxHeight / 8, Edges(0,	padding,	0, 0)), font, TextBoxSizeInfo(detailSize),	colors), false, curTextBarBlock);
			curCharacterInfoBlock->mvpSubElems.push_back(curTextBarBlock);

			characterStatsLine->mvpSubElems.push_back(curCharacterInfoBlock);
			curCharacterInfoBlock = nullptr;
			curTextBarBlock = nullptr;
			pCurChar = nullptr;
		}
	}
	
	statBlock->mvpSubElems.push_back(characterStatsLine);
	characterStatsLine = nullptr;
	
	if (miniGameMenuPage->mvpElems.size() > characterStatsBlockNum && miniGameMenuPage->mvpElems[characterStatsBlockNum])
	{
		//replace the character stat block
		statBlock->setTexture(screen.mpRenderer);
		statBlock->setMaxSize();
		miniGameMenuPage->deleteBlock((UIBlock*)miniGameMenuPage->mvpElems[characterStatsBlockNum]);
		miniGameMenuPage->mvpElems[characterStatsBlockNum] = statBlock;
	}
	else
	{
		//first time through, place the block
		miniGameMenuPage->mvpElems.push_back(statBlock);
	}
	
	statBlock = nullptr;
	miniGameMenuPage = nullptr;
}

void createMiniGameCharacterSelectionMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	MenuPage* miniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const char*& font = StyleManager::fontName;

	const TextBoxColorInfo optionBox	= TextBoxColorInfo(StyleManager::white, StyleManager::sunYellow, StyleManager::pink, StyleManager::pink, StyleManager::white, StyleManager::sunYellow);
	const SDL_Color& clear = StyleManager::clear;
	const SDL_Color& white = StyleManager::white;

	const int& panelWidth			= StyleManager::panelWidth;
	const int& panelBodyHeight		= StyleManager::panelBodyHeight;

	const int& optionText	= StyleManager::optionText;
	const int& bullet		= StyleManager::bullet;

	const bool fill = true;

	UIBlock* characterOptionsBlock			= (UIBlock*)miniGameMenuPage->mvpElems[characterOptionsBlockNum];
	UIBlock* characterOptionsDetailsBlock	= (UIBlock*)characterOptionsBlock->mvpSubElems[characterOptionsDetailsBlockNum];

	UIBlock* pCharacterSelectionPanel		= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(10, 0, 10, 0), 7, clear, "character selection panel block");
	std::vector <EMiniGameState> whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT };

	if (worldData.getStage()->mGrid.isSetUp())
	{
		const int boxAfterBulletWidth = panelWidth - bullet - 15;
		CombatManager& combatManager = worldData.getStage()->mCombatManager;
		int numCharacters = (int)combatManager.getAllCharacters().size();
		for (int countCharacter = 0; countCharacter < numCharacters; countCharacter++)
		{
			ECombatCharacterType characterType = combatManager.getFromAllCharacters(countCharacter)->mType;
			miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	countCharacter, characterType, true,										whenToShow),										UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,											Edges()), white), pCharacterSelectionPanel);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(								countCharacter, characterType, true, EUIBoxValueToDisplay_CHARACTER_NAME,	whenToShow), ETextBoxFunction_ATTACK_CHARACTER_BOX, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / std::min(numCharacters, 3),	Edges()), font, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true, pCharacterSelectionPanel);
		}
	}

	if ((int)characterOptionsDetailsBlock->mvpSubElems.size() > characterSelectionPanelBlockNum && characterOptionsDetailsBlock->mvpSubElems[characterSelectionPanelBlockNum])
	{
		// replace the attack panel block
		pCharacterSelectionPanel->setTexture(screen.mpRenderer);
		pCharacterSelectionPanel->setMaxSize();
		miniGameMenuPage->deleteBlock((UIBlock*)characterOptionsDetailsBlock->mvpSubElems[characterSelectionPanelBlockNum]);
		characterOptionsDetailsBlock->mvpSubElems[characterSelectionPanelBlockNum] = pCharacterSelectionPanel;
	}
	else
	{
		// first time through, place the block
		characterOptionsDetailsBlock->mvpSubElems.push_back(pCharacterSelectionPanel);
	}

	pCharacterSelectionPanel = nullptr;
	characterOptionsBlock = nullptr;
	characterOptionsDetailsBlock = nullptr;
	miniGameMenuPage = nullptr;
}

void createMiniGameCharacterAttackPanel(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData) 
{
	MenuPage* miniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const char*& font = StyleManager::fontName;

	const TextBoxColorInfo	black		= TextBoxColorInfo(StyleManager::black);
	const TextBoxColorInfo	optionBox	= TextBoxColorInfo(StyleManager::white, StyleManager::sunYellow, StyleManager::pink, StyleManager::pink, StyleManager::white, StyleManager::sunYellow);
	const SDL_Color&		white		= StyleManager::white;
	const SDL_Color&		clear		= StyleManager::clear;

	const int& panelWidth			= StyleManager::panelWidth;
	const int& panelBodyHeight		= StyleManager::panelBodyHeight;

	const int& optionText			= StyleManager::optionText;
	const int& detailText			= StyleManager::detailText;
	const int& bullet				= StyleManager::bullet;

	const bool fill = true;

	UIBlock* characterOptionsBlock			= (UIBlock*)miniGameMenuPage->mvpElems[characterOptionsBlockNum];
	UIBlock* characterOptionsDetailsBlock	= (UIBlock*)characterOptionsBlock->mvpSubElems[characterOptionsDetailsBlockNum];

	const int boxAfterBulletWidth = panelWidth - bullet - 15;
	UIBlock* pAttackBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(10, 0, 10, 0), 0, clear, "Attack block");
	std::vector <EMiniGameState> whenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT };
	if (worldData.mCurLevelNumber != -1)
	{
		CombatManager& combatManager = worldData.getStage()->mCombatManager;
		for (int countCharacter = 0; countCharacter < (int)combatManager.getAllCharacters().size(); countCharacter++)
		{
			CombatCharacter& character = *combatManager.getFromAllCharacters(countCharacter);
			if (character.mType != ECombatCharacterType_PLAYER)
			{
				continue;
			}

			//CHARACTER
			//CHOOSE ATTACK
			//OPTION NAME, DIAGRAM
			//TARGET TYPE
			//DAMAGE
			//SPECIAL EFFECTS / NOTES
			const std::vector<Attack>& attacks = character.mCombatMovementManager.getAttacks();
			int attackBodyHeight = panelBodyHeight / 3 - 9;
			for (int countAttack = 0; countAttack < (int)attacks.size(); countAttack++)
			{
				const Attack& curAttack = attacks[countAttack];
				ECombatAttackCategoryType category = curAttack.mCategory;

				// bullet, name
				// spacer, details
				UIBlock* bulletAndAttackDetails	= new UIBlock(panelWidth, attackBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(0, 9, 0, 0), 0, clear, "Attack bullet and details block");
				miniGameMenuPage->addBox(new ShapeBox(MiniGamePlayerAttackShapeBoxPreset(EShapeBoxClass_CIRCLE,	countCharacter, false,														countAttack, category, whenToShow),										UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_CENTER,	bullet,					bullet,						Edges(0, 0, 0, 7)), white),															bulletAndAttackDetails);
				miniGameMenuPage->addBox(new TextBox(MiniGamePlayerAttackBoxPreset(								countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NAME,	countAttack, category, whenToShow), ETextBoxFunction_ATTACK_STYLE_BOX,	UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_CENTER,	boxAfterBulletWidth,    2 * attackBodyHeight / 5,	Edges()), font, TextBoxSizeInfo(optionText,  optionText + 5, 2), optionBox), true,	bulletAndAttackDetails);
				miniGameMenuPage->addBox(new ShapeBox(MiniGamePlayerAttackShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, false,														countAttack, category, whenToShow),										UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_TOP,		bullet,					bullet,						Edges()), clear),																	bulletAndAttackDetails);

				int curAttackBodyLineHeight = 3 * attackBodyHeight / 5;
				UIBlock* pAttackDetailBlock		= new UIBlock(boxAfterBulletWidth, 3 * attackBodyHeight / 5, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(5, 0, 0, 0), 0, clear, "attack details");
				if (curAttack.mDamagePercent != 0)  { miniGameMenuPage->addBox(	new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_DAMAGE,						countAttack, category, whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, boxAfterBulletWidth, curAttackBodyLineHeight / 3,	Edges()), font, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += attackBodyHeight / 3; }
				if (curAttack.mCooldownAmount != 0) { miniGameMenuPage->addBox(	new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_CUR_COOLDOWN,					countAttack, category, whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, boxAfterBulletWidth, curAttackBodyLineHeight / 3,	Edges()), font, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += attackBodyHeight / 3; }
				miniGameMenuPage->addBox(										new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_SPECIAL_EFFECTS_AND_NOTES,	countAttack, category, whenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, boxAfterBulletWidth, curAttackBodyLineHeight / 3,	Edges()), font, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock);
				bulletAndAttackDetails->mvpSubElems.push_back(pAttackDetailBlock);

				pAttackBlock->mvpSubElems.push_back(bulletAndAttackDetails);
				createBlockDiagram(curAttack, countCharacter, countAttack, miniGameMenuPage, pAttackBlock, whenToShow, menuManager, true);

				pAttackDetailBlock = nullptr;
				bulletAndAttackDetails = nullptr;
			}
		}
	}

	if ((int)characterOptionsDetailsBlock->mvpSubElems.size() > attackPanelBlockNum && characterOptionsDetailsBlock->mvpSubElems[attackPanelBlockNum])
	{
		//replace the attack panel block
		pAttackBlock->setTexture(screen.mpRenderer);
		pAttackBlock->setMaxSize();
		miniGameMenuPage->deleteBlock((UIBlock*)characterOptionsDetailsBlock->mvpSubElems[attackPanelBlockNum]);
		characterOptionsDetailsBlock->mvpSubElems[attackPanelBlockNum] = pAttackBlock;
	}
	else
	{
		//first time through, place the block
		characterOptionsDetailsBlock->mvpSubElems.push_back(pAttackBlock);
	}

	pAttackBlock = nullptr;
	characterOptionsBlock = nullptr;
	characterOptionsDetailsBlock = nullptr;
	miniGameMenuPage = nullptr;
}

void createBlockDiagram(const Attack& attack, const int characterIndex, const int attackNum, MenuPage* pPage, UIBlock* pBlock, const std::vector<EMiniGameState>& whenToShow, MenuManager& menuManager, const bool playerBlock)
		{ createBlockDiagram(attack.mNum, attack.mOut, attack.mType, attack.mCategory, characterIndex, attackNum, pPage, pBlock, whenToShow, menuManager, playerBlock); }

void createBlockDiagram(int num, int out, const ECombatActionGridPattern type, ECombatAttackCategoryType category, const int characterIndex, const int attackNum, MenuPage* pPage, UIBlock* pBlock, const std::vector<EMiniGameState>& whenToShow, MenuManager& menuManager, const bool playerBlock)
{
	SDL_Color clear = StyleManager::clear;
	bool fill = true;
	int maxBlockWidth = 200;
	int maxBlockHeight = StyleManager::panelBodyHeight;
	const bool showDuringAllChars = !playerBlock;
	const EUIBoxType uiPreset = playerBlock ? EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX : EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX;
	UIBlock* pDiagramBlock = nullptr;
	if (type == ECombatActionGridPattern_WHOLE_GRID)
	{
		pDiagramBlock = new UIBlock(maxBlockWidth, maxBlockHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(0, 9, 5, 0), 0, clear, "block diagram");
		pPage->addBox(new TextBox(MiniGameUnknownAttackBoxPreset(characterIndex, showDuringAllChars, "All Tiles", attackNum, category, (playerBlock ? whenToShow : vAllMiniStates), uiPreset), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxBlockWidth, maxBlockHeight, Edges()), StyleManager::fontName, TextBoxSizeInfo(StyleManager::detailText), TextBoxColorInfo(StyleManager::white)), false, pDiagramBlock);
	}
	else
	{
		int blockSize = 12;
		int spacing = 5;
		const int size = 2 * (num + out) + 1;

		int leftBlockMargin = 20;
		if (!playerBlock)
		{
			category = ECombatAttackCategoryType_INVALID;
			blockSize /= 2;
			spacing /= 2;
			leftBlockMargin /= 2;
		}

		const int maxWidth = (2 * num + 1) * (blockSize + spacing);
		const int maxHeight = maxWidth;

		
		pDiagramBlock = new UIBlock(maxBlockWidth, maxBlockHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, size, !fill, !fill, Edges(0, 9, leftBlockMargin, 0), 0, clear, "block diagram");
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				EShapeBoxClass curShape = EShapeBoxClass_RECT;
				SDL_Color curColor = StyleManager::white;
				switch (type)
				{
				case ECombatActionGridPattern_SQUARE:
				case ECombatActionGridPattern_WHOLE_GRID:
					if (i == (num + out) && j == (num + out))
					{
						// middle dot
						curShape = EShapeBoxClass_CIRCLE;
					}
					else if ((i >= num && i < (size - num)) && (j >= num && j < (size - num)))
					{
						// spacer 
						curColor = clear;
					}
					break;
				case ECombatActionGridPattern_CROSS:
					if (i == (num + out) && j == (num + out))
					{
						// middle dot
						curShape = EShapeBoxClass_CIRCLE;
					}
					else if ((i == (num + out) && (j >= num && j < (size - num))) || (j == (num + out) && (i >= num && i < (size - num))))
					{
						// internal cross spacer block 
						curColor = clear;
					}
					else if (i == (num + out) || j == (num + out))
					{
						// valid block
					}
					else
					{
						// spacer block
						curColor = clear;
					}
					break;
				case ECombatActionGridPattern_CHECKERBOARD:
					if (i == (num + out) && j == (num + out))
					{
						// middle dot
						curShape = EShapeBoxClass_CIRCLE;
					}
					else if (i % 2 == j % 2)
					{
						// invisible block 
						curColor = clear;
					}
					break;
				default:
					SDL_assert(false);
					break;
				}
				pPage->addBox(new ShapeBox(MiniGameUnknownAttackShapeBoxPreset(curShape, characterIndex, showDuringAllChars, attackNum, category, (playerBlock ? whenToShow : vAllMiniStates), uiPreset), UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, blockSize, blockSize, Edges(spacing, spacing, spacing, spacing)), curColor), pDiagramBlock);
			}
		}
	}

	if ((int)pDiagramBlock->mvpSubElems.size() > 0)
	{
		pBlock->mvpSubElems.push_back(pDiagramBlock);
	}
	else
	{
		delete pDiagramBlock;
	}
	pDiagramBlock = nullptr;
}

void createCharacterHover(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	MenuPage* miniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const char*& font = StyleManager::fontName;

	const TextBoxColorInfo textWhite = TextBoxColorInfo(StyleManager::white);
	const SDL_Color& white = StyleManager::white;
	const SDL_Color& clear = StyleManager::clear;

	const int wholePanelWidth	= 350;
	const int textPanelWidth	= 300;
	const int panelHeight		= 650;

	const int headingSize	= 18;
	const int h2Text		= 15;
	const int detailText	= 10;
	const int bullet		= 10;

	const int boxAfterBulletWidth = textPanelWidth - bullet;

	const TextBoxColorInfo colors		= TextBoxColorInfo(StyleManager::pink, StyleManager::sunYellow);
	const TextBoxColorInfo accColors	= TextBoxColorInfo(StyleManager::white, StyleManager::lightPink);

	const bool fill = true;
	for (int i = ((int)miniGameMenuPage->mvpHoverBlocks.size()) - 1; i > -1; i--)
	{
		//delete old block
		miniGameMenuPage->deleteBlock((UIBlock*)miniGameMenuPage->mvpHoverBlocks[i]);
	}
	miniGameMenuPage->mvpHoverBlocks.clear();

	if (worldData.mCurLevelNumber != -1)
	{
		CombatManager& combatManager = worldData.getStage()->mCombatManager;
		for (int countCharacter = 0; countCharacter < (int)combatManager.getAllCharacters().size(); countCharacter++)
		{
			CombatCharacter& character = *combatManager.getFromAllCharacters(countCharacter);
			UIBlock* pHoverBlock = new UIBlock(wholePanelWidth, panelHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(), 0, StyleManager::pink, character.mName + " hover block");
			
			//CHARACTER
			const int characterHeight = 80;
			UIBlock* pHeaderBlock = new UIBlock(wholePanelWidth, characterHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, !fill, Edges(), 0, StyleManager::sunYellow, character.mName + " heading block");
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_NAME), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, wholePanelWidth, characterHeight, Edges(0, 3, 0, 0)), font, TextBoxSizeInfo(headingSize), colors), false, pHeaderBlock);
			pHoverBlock->mvpSubElems.push_back(pHeaderBlock);
			pHeaderBlock = nullptr;

			//MOVE
			const int moveHeight = 100;
			UIBlock* pMoveBlock			= new UIBlock(wholePanelWidth, moveHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(2, 0, 0, 0), 0, clear, "Attack block");
			UIBlock* pMoveBulletBlock	= new UIBlock(textPanelWidth,  moveHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(0, 0, 1, 0), 0, clear, "Attack block");
			miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true), UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,		Edges(0, 0, 0, 5)), white),										pMoveBulletBlock);
			miniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Move Style:"), ETextBoxFunction_NO_FUNCTION,			UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth, moveHeight,	Edges()), font, TextBoxSizeInfo(h2Text), accColors), false, pMoveBulletBlock);
			pMoveBlock->mvpSubElems.push_back(pMoveBulletBlock);
			pMoveBulletBlock = nullptr;
			createBlockDiagram(character.mCombatMovementManager.getMoveNum(), character.mCombatMovementManager.getMoveOut(), character.mCombatMovementManager.getMoveType(), ECombatAttackCategoryType_INVALID, countCharacter, -1, miniGameMenuPage, pMoveBlock, vAllMiniStates, menuManager, false);
			pHoverBlock->mvpSubElems.push_back(pMoveBlock);
			pMoveBlock = nullptr;

			//ATTACK NAME, DIAGRAM
			//TARGET TYPE
			//DAMAGE
			//SPECIAL EFFECTS / NOTES
			const int attackHeight = 350;
			UIBlock* pAttackBlock = new UIBlock(wholePanelWidth, attackHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(), 0, clear, "Attack block");
			const std::vector<Attack>& attacks = character.mCombatMovementManager.getAttacks();
			for (int countAttack = 0; countAttack < (int)attacks.size(); countAttack++)
			{
				const Attack& curAttack = attacks[countAttack];
				const int curAttackBodyHeight = attackHeight / 3;

				// bullet, name
				// spacer, details
				UIBlock* bulletAndAttackDetails = new UIBlock(textPanelWidth, curAttackBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(0, 9, 1, 0), 0, clear, "Attack bullet and details block");
				miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterAttackShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true, countAttack),															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,							Edges(0, 0, 0, 5)), white), bulletAndAttackDetails);
				miniGameMenuPage->addBox(new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NAME, countAttack), ETextBoxFunction_ATTACK_STYLE_BOX, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	boxAfterBulletWidth,	3 * curAttackBodyHeight / 7,	Edges()), font, TextBoxSizeInfo(h2Text), accColors), false, bulletAndAttackDetails);
				miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterAttackShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true, countAttack),															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP,		bullet,					bullet,							Edges()), clear), bulletAndAttackDetails);

				int curAttackBodyLineHeight = 4 * curAttackBodyHeight / 7;
				UIBlock* pAttackDetailBlock = new UIBlock(textPanelWidth, panelHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(2, 0, 0, 0), 0, clear, "attack details");
				if (curAttack.mDamagePercent != 0)  { miniGameMenuPage->addBox(	new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_DAMAGE,						countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 4, Edges()), font, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += curAttackBodyHeight / 4; }
				if (curAttack.mCooldownAmount != 0) { miniGameMenuPage->addBox(	new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_CUR_COOLDOWN,				countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 4, Edges()), font, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += curAttackBodyHeight / 4; }
				miniGameMenuPage->addBox(										new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_SPECIAL_EFFECTS_AND_NOTES,	countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 2, Edges()), font, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock);
				bulletAndAttackDetails->mvpSubElems.push_back(pAttackDetailBlock);

				pAttackBlock->mvpSubElems.push_back(bulletAndAttackDetails);
				createBlockDiagram(curAttack, countCharacter, countAttack, miniGameMenuPage, pAttackBlock, vAllMiniStates, menuManager, false);
				
				pAttackDetailBlock = nullptr;
				bulletAndAttackDetails = nullptr;
			}
			pHoverBlock->mvpSubElems.push_back(pAttackBlock);
			pAttackBlock = nullptr;

			
			//DEFENSE
			const int rowHeight = 60;
			UIBlock* pDefenseBlock = new UIBlock(wholePanelWidth, rowHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(), 0, clear, "Defense block");
			miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,						bullet,		Edges(0, 0, 0, 5)), white),									pDefenseBlock);
			miniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Defense Capacity:"), ETextBoxFunction_NO_FUNCTION,															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth - 50,	rowHeight,	Edges()), font, TextBoxSizeInfo(h2Text), accColors), false, pDefenseBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_DEFENSE_CAPACITY), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, 50,							rowHeight,	Edges()), font, TextBoxSizeInfo(h2Text), accColors), false, pDefenseBlock);
			pHoverBlock->mvpSubElems.push_back(pDefenseBlock);

			//HEAL
			UIBlock* pHealBlock = new UIBlock(wholePanelWidth, rowHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(), 0, clear, "Heal block");
			miniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true),													UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,						bullet,		Edges(0, 0, 0, 5)), white),									pHealBlock);
			miniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Heal Capacity:"), ETextBoxFunction_NO_FUNCTION,															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth - 50,	rowHeight,	Edges()), font, TextBoxSizeInfo(h2Text), accColors), false, pHealBlock);
			miniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_HEAL_CAPACITY), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, 50,							rowHeight,	Edges()), font, TextBoxSizeInfo(h2Text), accColors), false, pHealBlock);
			pHoverBlock->mvpSubElems.push_back(pHealBlock);

			//add block
			pHoverBlock->setTexture(screen.mpRenderer);
			pHoverBlock->setMaxSize();
			miniGameMenuPage->mvpHoverBlocks.push_back(pHoverBlock);
			pHoverBlock = nullptr;
		}
	}

	miniGameMenuPage = nullptr;
}

void setUpFontSizeChart(FontSizeChart& fontSizeChart, SDL_Renderer* pRenderer)  { fontSizeChart.createFontChart(StyleManager::fontName, pRenderer); }