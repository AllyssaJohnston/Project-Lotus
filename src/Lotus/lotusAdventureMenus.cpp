#include "lotusAdventureMenus.h"

int characterStatsBlockNum;
int characterOptionsBlockNum;
int characterOptionsDetailsBlockNum;
int attackPanelBlockNum;
int characterSelectionPanelBlockNum;

void createMenus(MenuManager& menuManager, const ScreenObject& screen, WorldData& worldData, MiniGameWorldData& miniWorldData)
{
	// MAIN MENU PAGE
	createMainMenu(menuManager, screen);

	// MAIN GAME MENU PAGE
	createMainGameMenu(menuManager, screen);

	// MINI GAME MENU PAGE
	createMiniGameMenu(menuManager, screen, miniWorldData);

	// LEVEL SELCTION MENU PAGE
	createLevelSelectionMenu(menuManager, screen, worldData, miniWorldData);

	// KEYBOARD MAPPING MENU
	createKeyboardMappingsMenu(menuManager, screen);

	if (DEMO == 0)
	{
		// TEST MENU
		createTestMenu(menuManager, screen);
	}
	
	menuManager.mpCurMenuPage = menuManager.mvpMenuPages[EMenuPageType_MAIN_GAME_MENU];

	menuManager.setAllTextBoxTextures();
	menuManager.setUpBlocks();
}

void createMainMenu(MenuManager& menuManager, const ScreenObject& screen)
{
	const std::string& fontFileName		= StyleManager::fontName;
	const SDL_Color& clear				= StyleManager::clear;
	const SDL_Color& hintBlue			= StyleManager::hintBlue;
	const TextBoxColorInfo optionBox = TextBoxColorInfo(StyleManager::white, StyleManager::sunYellow, StyleManager::pink, StyleManager::pink, StyleManager::white, StyleManager::sunYellow);


	const int levelChunkWidth	= screen.mGameLevelChunkWidth;
	const int levelChunkHeight	= screen.mGameLevelChunkHeight;
	const bool fill = true;

	//MAIN MENU PAGE
	const int blockSize = 600;
	MenuPage* pMainMenuPage = new MenuPage(menuManager.getAudio());
	pMainMenuPage->setSoundtrack("LotusTheme.wav");
	pMainMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, Hitbox(CoordsX1Y1WidthHeight(0, levelChunkHeight - blockSize, blockSize, blockSize)), Edges()), "Menu/TitleScreenModel.bmp"));

	const int titleImageWidth = 200;
	const TextBoxSizeInfo fontSize = TextBoxSizeInfo(60, 80); 
	const UIPositionInfo posInfo = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, levelChunkWidth, levelChunkHeight / 4, Edges(0, 8, 0, 0));
	UIBlock* pTitleText = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, 0, levelChunkWidth, levelChunkHeight)), EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, !fill, Edges(100, 0, 0, 0), 0, clear, "title text block");
	pMainMenuPage->addBox(		new ImageBox(ImageBoxPreset(),																				UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_TOP, levelChunkWidth, titleImageWidth, Edges(0, 8, 0, 0)),	"Menu/TitleScreen.bmp"),					pTitleText);
	pMainMenuPage->addBox(		new TextBox(StandardTextBoxPreset("PLAY GAME"),				ETextBoxFunction_PLAY_GAME_BOX,						posInfo, fontFileName,	fontSize, optionBox), true,	pTitleText);
	if (DEBUG == 1)
	{
		pMainMenuPage->addBox(	new TextBox(StandardTextBoxPreset("PLAY MINI GAME"),		ETextBoxFunction_PLAY_MINI_GAME_BOX,				posInfo, fontFileName,	fontSize, optionBox), true,	pTitleText);
	}
	pMainMenuPage->addBox(		new TextBox(StandardTextBoxPreset("LEVEL SELECTION"),		ETextBoxFunction_GO_TO_LEVEL_SELECTION_BOX,			posInfo, fontFileName,	fontSize, optionBox), true,	pTitleText);
	pMainMenuPage->addBox(		new TextBox(StandardTextBoxPreset("KEYBOARD MAPPINGS"),		ETextBoxFunction_GO_TO_KEYBOARD_MAPPING_MENU_BOX,	posInfo, fontFileName,	fontSize, optionBox), true,	pTitleText);
	if (DEBUG == 1 and DEMO == 0)
	{
		pMainMenuPage->addBox(	new TextBox(StandardTextBoxPreset("TEST MENU"),				ETextBoxFunction_GO_TO_TEST_MENU_BOX,				posInfo, fontFileName,	fontSize, optionBox), true,	pTitleText);
	
	}
	pMainMenuPage->addBox(		new TextBox(StandardTextBoxPreset("QUIT"),					ETextBoxFunction_QUIT_GAME_BOX,						posInfo, fontFileName,	fontSize, optionBox), true,	pTitleText);


	pMainMenuPage->addBlock(pTitleText);
	pTitleText = nullptr;

	//debug HUD
	if (DEBUG == 1)
	{
		pMainMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(3 * levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(hintBlue)), false);
	}

	menuManager.mvpMenuPages.push_back(pMainMenuPage);
	pMainMenuPage = nullptr;
}

void createMainGameMenu(MenuManager& menuManager, const ScreenObject& screen)
{
	const SDL_Color& hintBlue	= StyleManager::hintBlue;
	const SDL_Color& clear		= StyleManager::clear;
	const std::string& fontFileName	= StyleManager::fontName;

	const int levelChunkWidth	= screen.mGameLevelChunkWidth;
	const int levelChunkHeight	= screen.mGameLevelChunkHeight;
	const int maxBlockWidth  = levelChunkWidth / 2;
	const int maxBlockHeight = levelChunkHeight / 2;
	const int maxTextWidth  = levelChunkWidth / 4;
	const int maxTextHeight = levelChunkHeight / 8;

	const bool fill = true;

	//MAIN GAME MENU PAGE
	MenuPage* pMainGameMenuPage = new MenuPage(menuManager.getAudio());

	//Take Damage Screen
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_TAKE_DAMAGE_SCREEN), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(0, 0, levelChunkWidth, levelChunkHeight)), Edges()), "UIElements/takeDamageScreen.bmp"));

	//UPPER HUD
	const int levelTextSize = 16;
	UIBlock* pUpperHUDBlock	= new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, 0, maxBlockWidth, maxBlockHeight)),											EUIPositionAlign_LEFT, EUIPositionAlign_TOP,	EDirection_RIGHT, EDirection_DOWN, true, 2, !fill, !fill, Edges(10, 0, 10, 0),	0,	clear, "main game upper hud block");
	UIBlock* pULine1			= new UIBlock(																											EUIPositionAlign_LEFT, EUIPositionAlign_TOP,	EDirection_RIGHT, EDirection_DOWN, true, 1,				  Edges(),				0,	clear, "main game upper hud block line 1");
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(),																		UIPositionInfo(0,	EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,												      80, 80, Edges()),	"UIElements/HUDUI.bmp"),															pULine1);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_LEVEL_NUMBER), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(		EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,								 maxTextWidth, maxTextHeight, Edges()), fontFileName, TextBoxSizeInfo(levelTextSize), TextBoxColorInfo(hintBlue)), false,	pULine1);

	const int iconSize = 20;
	const int textSize = 12;
	const UIPositionInfo collectedIconPosition = UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, iconSize, iconSize, Edges());
	const UIPositionInfo collectedTextPosition = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, maxTextWidth, maxTextHeight, Edges());
	UIBlock* pULine2			= new UIBlock(																												EUIPositionAlign_LEFT,	 EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 6,	Edges(6, 0, 1, 0), 3, clear, "main game stats");
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(),																				collectedIconPosition, "UIElements/keyUI.bmp"),																	pULine2);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYS),					ETextBoxFunction_NO_FUNCTION,	collectedTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false,			pULine2);
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(),																				collectedIconPosition, "UIElements/targetUI.bmp"),																pULine2);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_TARGETS),				ETextBoxFunction_NO_FUNCTION,	collectedTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false,			pULine2);
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(),																				collectedIconPosition, "UIElements/collectibleUI.bmp"),															pULine2);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_COLLECTIBLES),			ETextBoxFunction_NO_FUNCTION,	collectedTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false,			pULine2);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_CUR_ENEMIES_LEFT_UI),												collectedIconPosition, std::vector<std::string>{"UIElements/enemiesUI.bmp", "UIElements/enemiesUIFire.bmp"}),	pULine2);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_ENEMIES_LEFT),			ETextBoxFunction_NO_FUNCTION,	collectedTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false,			pULine2);
	pMainGameMenuPage->addBox(new ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT),																collectedIconPosition,											 clear),										pULine2);

	pUpperHUDBlock->mvpSubElems.push_back(pULine1);
	pUpperHUDBlock->mvpSubElems.push_back(pULine2);
	pMainGameMenuPage->addBlock(pUpperHUDBlock);
	pULine1 = nullptr;
	pULine2 = nullptr;
	pUpperHUDBlock = nullptr;

	if (DEBUG == 1)
	{
		//debug HUD
		pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth - levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false);
	}

	const int keyTextSize = 15;
	//LOWER LEFT HUD
	UIBlock* pLowerLeftHUDBlock = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(0, levelChunkHeight, maxBlockWidth, maxBlockHeight)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_UP, false, 2, !fill, !fill, Edges(0, 10, 4, 0), 10, clear, "lower left block");
	// slash
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_SLASH_KEY), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(		EUIPositionAlign_CENTER,	EUIPositionAlign_CENTER,	maxTextWidth, maxTextHeight,	Edges()), fontFileName, TextBoxSizeInfo(keyTextSize), TextBoxColorInfo(hintBlue)), false,	pLowerLeftHUDBlock);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_SLASH_UI),											UIPositionInfo(0,	EUIPositionAlign_LEFT,		EUIPositionAlign_CENTER,	40,			  25,				Edges(0, 0, 10, 0)),										"UIElements/slashUI.bmp"),		pLowerLeftHUDBlock);

	// double jump
	pMainGameMenuPage->addBox(new ShapeBox(ShapeBoxPreset(EShapeBoxClass_RECT),												UIPositionInfo(		EUIPositionAlign_LEFT,		EUIPositionAlign_TOP,		10,			  10,				Edges()), clear),																			pLowerLeftHUDBlock);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_DOUBLE_JUMP_UI),										UIPositionInfo(0,	EUIPositionAlign_LEFT,		EUIPositionAlign_CENTER,	40,			  30,				Edges(5, 0, 10,  0)),										"UIElements/doubleJumpUI.bmp"),	pLowerLeftHUDBlock);
	
	// projectiles
	UIBlock* pProjectileKeys = new UIBlock(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, EDirection_RIGHT, EDirection_DOWN, true, 2, Edges(),            10, clear, "projectile keys block");
	const UIPositionInfo projectionPosition = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges());
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_PROJECTILE_HORIZONTAL_KEY),	ETextBoxFunction_NO_FUNCTION, projectionPosition, fontFileName, TextBoxSizeInfo(keyTextSize), TextBoxColorInfo(hintBlue)), false, pProjectileKeys);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_PROJECTILE_VERTICAL_KEY),		ETextBoxFunction_NO_FUNCTION, projectionPosition, fontFileName, TextBoxSizeInfo(keyTextSize), TextBoxColorInfo(hintBlue)), false, pProjectileKeys);
	pLowerLeftHUDBlock->mvpSubElems.push_back(pProjectileKeys);
	pProjectileKeys = nullptr;

	const UIPositionInfo projectIconPosition = UIPositionInfo(30, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, 80, 90, Edges());
	UIBlock* pProjectileIcons = new UIBlock(EUIPositionAlign_LEFT,  EUIPositionAlign_CENTER, EDirection_RIGHT, EDirection_DOWN, true, 1, Edges(0, 0, 20, 0), 22, clear, "projectile icons block");
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pMainGameMenuPage->addBox(new ImageBox(IdImageBoxPreset(EUIBoxType_PROJECTILE_UI), projectIconPosition, "UIElements/swordUI.bmp"), pProjectileIcons);
	pLowerLeftHUDBlock->mvpSubElems.push_back(pProjectileIcons);
	pProjectileIcons = nullptr;

	pMainGameMenuPage->addBlock(pLowerLeftHUDBlock);
	pLowerLeftHUDBlock = nullptr;

	//LOWER RIGHT HUD
	UIBlock* pLowerRightHUDBlock = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth, levelChunkHeight, maxBlockWidth, maxBlockHeight)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_LEFT, EDirection_UP, true, 2, !fill, !fill, Edges(0, 10, 0, 10), 5, clear, "lower right block");

	//Movement arrow keys icons
	UIBlock* pMovementArrowIcons = new UIBlock(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, Edges(), 2, clear, "movement arrow icons");
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges(0, 0,  0, 0)),	"UIElements/leftUI.bmp"),		pMovementArrowIcons);
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges(0, 22, 0, 0)),	"UIElements/upUI.bmp"),			pMovementArrowIcons);
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges(0, 0,  0, 0)),	"UIElements/rightUI.bmp"),		pMovementArrowIcons);
	pLowerRightHUDBlock->mvpSubElems.push_back(pMovementArrowIcons);
	pMovementArrowIcons = nullptr;

	// reset level icon
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges()), "UIElements/resetLevelUI.bmp"),		pLowerRightHUDBlock);
	
	// reset checkpoint icon
	pMainGameMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_BOTTOM, iconSize, iconSize, Edges()), "UIElements/resetCheckpointUI.bmp"), pLowerRightHUDBlock);

	// main menu text
	pMainGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("menu"), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_BOTTOM, 100, iconSize, Edges()), fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pLowerRightHUDBlock);

	
	// movement arrow keys text
	const UIPositionInfo movementKeyPosition = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxTextWidth, maxTextHeight, Edges());
	UIBlock* pMovementArrowTextGrid = new UIBlock(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, Edges(3, 0, 0, 0), 0, clear, "Movement Keys Block");
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MOVEMENT_LEFT_KEY),	ETextBoxFunction_NO_FUNCTION, movementKeyPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pMovementArrowTextGrid);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MOVEMENT_UP_KEY),		ETextBoxFunction_NO_FUNCTION, movementKeyPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pMovementArrowTextGrid);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MOVEMENT_RIGHT_KEY),	ETextBoxFunction_NO_FUNCTION, movementKeyPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pMovementArrowTextGrid);
	pLowerRightHUDBlock->mvpSubElems.push_back(pMovementArrowTextGrid);
	pMovementArrowTextGrid = nullptr;

	// reset text keys
	const UIPositionInfo resetTextPosition = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, 100, 60, Edges(3, 0, 0, 0));
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_LEVEL_RESET_KEY),		ETextBoxFunction_NO_FUNCTION, resetTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pLowerRightHUDBlock);
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CHECKPOINT_RESET_KEY),	ETextBoxFunction_NO_FUNCTION, resetTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pLowerRightHUDBlock);

	// main menu key
	pMainGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MAIN_MENU_KEY),		ETextBoxFunction_NO_FUNCTION, resetTextPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pLowerRightHUDBlock);


	pMainGameMenuPage->addBlock(pLowerRightHUDBlock);
	pLowerRightHUDBlock = nullptr;

	menuManager.mvpMenuPages.push_back(pMainGameMenuPage);
	pMainGameMenuPage = nullptr;
}

void createMiniGameMenu(MenuManager& menuManager, const ScreenObject& screen,  MiniGameWorldData& worldData)
{
	const std::string& headingFileName = StyleManager::headingFontName;
	const std::string& fontFileName = StyleManager::fontName;

	MenuPage* pMiniGameMenuPage = new MenuPage(menuManager.getAudio());
	menuManager.mvpMenuPages.push_back(pMiniGameMenuPage);

	characterStatsBlockNum = (int)pMiniGameMenuPage->mvpElems.size();
	createMiniGameCharacterStatsMenu(menuManager, screen, worldData);

	const TextBoxColorInfo black			= TextBoxColorInfo(StyleManager::black);
	const TextBoxColorInfo darkPink			= TextBoxColorInfo(StyleManager::pink);
	const TextBoxColorInfo optionBox		= TextBoxColorInfo(StyleManager::white,	StyleManager::sunYellow, StyleManager::pink, StyleManager::pink, StyleManager::white, StyleManager::sunYellow);
	const SDL_Color& white					= StyleManager::white;
	const SDL_Color& clear					= StyleManager::clear;
	const SDL_Color& highlightPanelColor	= StyleManager::sunYellow;
	const SDL_Color& standardPanelColor		= StyleManager::lightPink;
	const int& levelChunkWidth				= screen.mGameLevelChunkWidth;
	const int& levelChunkHeight				= screen.mGameLevelChunkHeight;

	const int& x1			= StyleManager::panelX1;
	const int& y1			= StyleManager::panelY1;
	const int& headingText	= StyleManager::headingText;
	const int& optionText	= StyleManager::optionText;
	const int& detailText	= StyleManager::detailText;
	const int& bullet		= StyleManager::bullet;

	const bool fill = true;
	if (DEBUG == 1)
	{
		// keyboard debug HUD
		pMiniGameMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(levelChunkWidth - levelChunkWidth / 4, 0, levelChunkWidth / 4, 20)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(white)), false);
	}

	const int& panelWidth			= StyleManager::panelWidth;
	const int& panelHeight			= StyleManager::panelHeight;
	const int& panelHeadingHeight	= StyleManager::panelHeadingHeight;
	const int& panelBodyHeight		= StyleManager::panelBodyHeight;

	std::vector <EMiniGameState> vWhenToShow{};
	UIBlock* characterOptionsBlock					= new UIBlock(Hitbox(CoordsX1Y1WidthHeight(x1, y1,			panelWidth, panelHeight)),			EUIPositionAlign_LEFT,		EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN,				false, 1, fill, fill,	Edges(), 0, standardPanelColor,  "character panel box");
	UIBlock* characterOptionsHeadingBlock			= new UIBlock(												panelWidth, panelHeadingHeight,		EUIPositionAlign_CENTER,	EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN,				false, 1, fill, fill,	Edges(), 0,	highlightPanelColor, "character panel heading box");
	UIScrollBlock* pCharacterOptionsDetailsBlock	= new UIScrollBlock(										panelWidth, panelBodyHeight,		EUIPositionAlign_LEFT,		EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, EDirection_UP, false, 1, fill, fill,	Edges(), 0,	standardPanelColor,  "character panel details box");
	characterOptionsBlock->mvpSubElems.push_back(characterOptionsHeadingBlock);
	characterOptionsBlock->mvpSubElems.push_back(pCharacterOptionsDetailsBlock);
	pMiniGameMenuPage->addBlock(characterOptionsBlock);
	characterOptionsBlockNum = (int)pMiniGameMenuPage->mvpElems.size() - 1;
	characterOptionsDetailsBlockNum = (int)characterOptionsBlock->mvpSubElems.size() - 1;

	const int characterNameText = 18;
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT, EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_NAME, vWhenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 2 - 20, Edges(18, 8, 0, 0)), headingFileName, TextBoxSizeInfo(characterNameText), black), false, characterOptionsHeadingBlock);

	// undo
	pMiniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("UNDO"),  ETextBoxFunction_MINI_GAME_UNDO_BOX, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, Hitbox(CoordsX1Y1WidthHeight(x1 + 445, 377, 150, 50)), Edges()), fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true);
	pMiniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("RESET"), ETextBoxFunction_MINI_GAME_RESET_BOX, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, Hitbox(CoordsX1Y1WidthHeight(x1 + 550, 377, 150, 50)), Edges()), fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true);


	const int boxAfterBulletWidth = panelWidth - bullet - 15;
	const UIPositionInfo headingPosInfo = UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 2 - 15, Edges(0, 10, 0, 0));
	// SELECT TILE TO MOVE TO
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_MOVE_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Select a Tile to Move To",	vWhenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, fontFileName, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);

	UIBlock* pMoveRowBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(10, 0, 0, 0), 0, standardPanelColor, "movement block");
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,			vWhenToShow),								UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,						Edges(0, 0,  10, 5)),											 white),		pMoveRowBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Move Style:",									vWhenToShow), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 2 - 5,	Edges(0, 0,  0,  0)), fontFileName, TextBoxSizeInfo(optionText), white), false,	pMoveRowBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_MOVE_TYPE,	vWhenToShow), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth,	panelBodyHeight / 2 - 5,	Edges(0, 0,  0,  5)), fontFileName, TextBoxSizeInfo(optionText), white), false,	pMoveRowBlock);
	pCharacterOptionsDetailsBlock->mvpSubElems.push_back(pMoveRowBlock);
	pMoveRowBlock = nullptr;

	// CHOOSE ACTION
	UIPositionInfo bulletPosition = UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet, bullet, Edges());
	UIPositionInfo optionPosition = UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth, panelBodyHeight / 5 - 10, Edges());
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ACTION_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Select an Action",			vWhenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, fontFileName, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	
	UIBlock* pActionsBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(10, 0, 10, 0), 7, clear, "actions block");
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),														bulletPosition, white),																			pActionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("ATTACK",								vWhenToShow), ETextBoxFunction_ATTACK_CUR_COMBAT_CHARACTER_BOX,		optionPosition, fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	pActionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),														bulletPosition, white),																			pActionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("SUPPORT",								vWhenToShow), ETextBoxFunction_SUPPORT_CUR_COMBAT_CHARACTER_BOX,	optionPosition, fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	pActionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),														bulletPosition, white),																			pActionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("DEFEND",								vWhenToShow), ETextBoxFunction_DEFEND_CUR_COMBAT_CHARACTER_BOX,		optionPosition, fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	pActionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),														bulletPosition, white),																			pActionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("HEAL",									vWhenToShow), ETextBoxFunction_HEAL_CUR_COMBAT_CHARACTER_BOX,		optionPosition, fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	pActionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),														bulletPosition, white),																			pActionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("PASS TURN",							vWhenToShow), ETextBoxFunction_PASS_CUR_COMBAT_CHARACTER_TURN_BOX,	optionPosition, fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	pActionsBlock);
	pCharacterOptionsDetailsBlock->mvpSubElems.push_back(pActionsBlock);
	pActionsBlock = nullptr;

	// CHOOSE ATTACK
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Choose an Attack", vWhenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, fontFileName, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	attackPanelBlockNum = (int)pCharacterOptionsDetailsBlock->mvpSubElems.size();
	createMiniGameCharacterAttackPanel(menuManager, screen, worldData); 

	// CHOOSE ATTACK DIRECTION
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_DIRECTION_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Choose Attack Direction",						vWhenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 3 - 5,	Edges()),			fontFileName, TextBoxSizeInfo(headingText - 8),	darkPink),	false, characterOptionsHeadingBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("All tiles in the direction will be attacked",	vWhenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, panelWidth, panelHeadingHeight / 3 - 8,	Edges(0, 8, 0, 0)), fontFileName, TextBoxSizeInfo(detailText - 6),	black),			false, characterOptionsHeadingBlock);

	UIBlock* pAttackDirectionBlock	= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(10, 0, 10, 0),	0, clear, "attack direction");
	UIBlock* pAttackNameBlock		= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true,  1, !fill, !fill, Edges(),				0, clear, "attack name");
	pMiniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_CUR_ATTACK_NAME, vWhenToShow), ETextBoxFunction_NO_FUNCTION,		UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	panelWidth,	panelBodyHeight / 5 - 10, Edges()), fontFileName, TextBoxSizeInfo(optionText),						white),		false,	pAttackNameBlock);
	UIBlock* pDirectionOptionsBlock	= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(),				7, clear, "directions options");
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),															bulletPosition,																 white),				pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("LEFT",						vWhenToShow, EDirection_LEFT),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	optionPosition, fontFileName, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),															bulletPosition,																 white),				pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("RIGHT",						vWhenToShow, EDirection_RIGHT),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	optionPosition, fontFileName, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),															bulletPosition,																 white),				pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("UP",							vWhenToShow, EDirection_UP),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	optionPosition, fontFileName, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	vWhenToShow),															bulletPosition,																 white),				pDirectionOptionsBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameDirectionBoxPreset("DOWN",						vWhenToShow, EDirection_DOWN),	ETextBoxFunction_ATTACK_DIRECTION_BOX,	optionPosition, fontFileName, TextBoxSizeInfo(optionText,	optionText + 5, 2),	optionBox), true,	pDirectionOptionsBlock);
	pAttackDirectionBlock->mvpSubElems.push_back(pAttackNameBlock);
	pAttackDirectionBlock->mvpSubElems.push_back(pDirectionOptionsBlock);
	pCharacterOptionsDetailsBlock->mvpSubElems.push_back(pAttackDirectionBlock);
	pAttackNameBlock = nullptr;
	pDirectionOptionsBlock = nullptr;
	pAttackDirectionBlock = nullptr;

	// SELECT TILE TO ATTACK
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_TILE_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Select a Tile to Attack",	vWhenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, fontFileName, TextBoxSizeInfo(headingText),	darkPink), false, characterOptionsHeadingBlock);
	
	UIBlock* pAttackTilesBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(10, 0, 10, 0), 7, standardPanelColor, "tile to attack description");
	pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,					vWhenToShow),								UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,				 bullet,			Edges()),												white),			pAttackTilesBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGamePlayerBoxPreset(EUIBoxValueToDisplay_CHARACTER_CUR_ATTACK_NAME,	vWhenToShow), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,  boxAfterBulletWidth, panelBodyHeight,	Edges()), fontFileName, TextBoxSizeInfo(optionText),	white),	false,	pAttackTilesBlock);
	pCharacterOptionsDetailsBlock->mvpSubElems.push_back(pAttackTilesBlock);
	pAttackTilesBlock = nullptr;

	// SELECT CHARACTER TO ATTACK
	vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset("Choose a Character",		vWhenToShow), ETextBoxFunction_NO_FUNCTION, headingPosInfo, fontFileName, TextBoxSizeInfo(headingText), darkPink), false, characterOptionsHeadingBlock);
	characterSelectionPanelBlockNum = (int)pCharacterOptionsDetailsBlock->mvpSubElems.size();
	createMiniGameCharacterSelectionMenu(menuManager, screen, worldData);

	// in between states, show the box
	vWhenToShow = { EMiniGameState_BUFFER, EMiniGameState_CHARACTER_STUNNED, EMiniGameState_ENEMY_MOVE_CHARACTER, EMiniGameState_ENEMY_TAKE_ACTION, EMiniGameState_PLAYER_COMPLETE_ACTION_ATTACK };
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset(" ", vWhenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER,	EUIPositionAlign_TOP,		panelWidth, panelHeadingHeight, Edges(0, 10, 0, 0)), fontFileName, TextBoxSizeInfo(headingText),	darkPink),	false, characterOptionsHeadingBlock);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameBoxPreset(" ", vWhenToShow), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT,		EUIPositionAlign_CENTER,	panelWidth, panelBodyHeight,	Edges(10, 0, 0, 0)), fontFileName, TextBoxSizeInfo(optionText),	white),		false, pCharacterOptionsDetailsBlock);

	// LOG
	UIScrollBlock* pDebugStatLine = new UIScrollBlock(Hitbox(CoordsX1Y1WidthHeight(0, levelChunkHeight, levelChunkWidth - 40, 50)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_UP, EDirection_DOWN, true, 1, fill, !fill, Edges(0, 15, 20, 0), 0, highlightPanelColor, "log line");
	pMiniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDisplay_MINI_GAME_DEBUG_LINE), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth - 15, INT_MAX, Edges()), fontFileName, TextBoxSizeInfo(detailText , detailText), darkPink), false, pDebugStatLine);
	pMiniGameMenuPage->addBlock(pDebugStatLine);
	pDebugStatLine = nullptr;

	// hover boxes
	createTileHover(menuManager, screen);
	createCharacterHover(menuManager, screen, worldData);

	pMiniGameMenuPage = nullptr;
	characterOptionsBlock = nullptr;
	characterOptionsHeadingBlock = nullptr;
	pCharacterOptionsDetailsBlock = nullptr;
}

// character icon banner
void createMiniGameCharacterStatsMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	MenuPage* pMiniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];

	const std::string& fontFileName = StyleManager::fontName;
	const std::string& headingFileName = StyleManager::headingFontName;
	const TextBoxColorInfo colors = TextBoxColorInfo(StyleManager::pink);
	const SDL_Color& panelColor				= StyleManager::sunYellow;
	const SDL_Color& healthColor			= StyleManager::lightYellow;
	const SDL_Color& healthTextColor		= StyleManager::gold;
	const SDL_Color& healthBackgroundColor	= StyleManager::pink;
	const SDL_Color& clear					= StyleManager::clear;


	const bool fill = true;

	const int& levelChunkWidth = screen.mGameLevelChunkWidth;
	const int maxHeight = 400;
	const int iconWidth  = 85;
	const int iconHeight = 85;
	const int spacing = 10;
	const int padding = 5;

	const int headingSize = 25;
	const int detailSize = 15;

	// level
	// round num
	// character icon, hp, defense, stuns
	UIBlock* pStatBlock	= new UIBlock(Hitbox(CoordsX1Y1WidthHeight(20, 20, levelChunkWidth, maxHeight)),	EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true,  2, !fill, !fill, Edges(), 2, panelColor, "head stats block");
	UIBlock* pLevelStats = new UIBlock(levelChunkWidth, maxHeight / 4,										EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(), 2, panelColor, "level stats");
	pMiniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDisplay_CUR_LEVEL_NUMBER), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth / 2, maxHeight / 4, Edges()), fontFileName, TextBoxSizeInfo(headingSize), colors), false, pLevelStats);
	pMiniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDisplay_COMBAT_ROUND_NUM), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth / 2, maxHeight / 4, Edges()), fontFileName, TextBoxSizeInfo(headingSize), colors), false, pLevelStats);
	pStatBlock->mvpSubElems.push_back(pLevelStats);

	UIBlock* pCharacterStatsLine = new UIBlock(levelChunkWidth, 3 * maxHeight / 4, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(), 0, panelColor, "character stats line");
	CombatManager& combatManager = worldData.getStage()->mCombatManager;
	const int numCharacters = (int)combatManager.getAllCharacters().size();
	for (int count = 0; count < numCharacters; count++)
	{
		int maxWidth = levelChunkWidth / std::min(numCharacters, 5) - 24;
		CombatCharacter* pCurChar = combatManager.getFromAllCharacters(count);

		UIBlock* pCurCharacterPortraitBlock = new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 2, Edges(), 0, clear, "character portrait block");
		pMiniGameMenuPage->addBox(new ImageBox(MiniGameCharacterImageBoxPreset(count, true),				  UIPositionInfo(0, EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, iconWidth, iconHeight, Edges()), pCurChar->mIconFileName), pCurCharacterPortraitBlock);
		const int stunIconWidth = 20;
		const int stunIconHeight = 35;
		UIBlock* pCurCharacterStunsBlock = new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, Edges(), 0, clear, "character stun block");
		pMiniGameMenuPage->addBox(new ImageBox(MiniGameCharacterImageBoxPreset(count, true, EUIBoxType_STUN, 0), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, stunIconWidth, stunIconHeight, Edges(0, 0, 0, 2)), "UIElements/LightningBoltPink.bmp"), pCurCharacterStunsBlock);
		pMiniGameMenuPage->addBox(new ImageBox(MiniGameCharacterImageBoxPreset(count, true, EUIBoxType_STUN, 1), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, stunIconWidth, stunIconHeight, Edges(0, 0, 0, 2)), "UIElements/LightningBoltPink.bmp"), pCurCharacterStunsBlock);
		pMiniGameMenuPage->addBox(new ImageBox(MiniGameCharacterImageBoxPreset(count, true, EUIBoxType_STUN, 2), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, stunIconWidth, stunIconHeight, Edges(0, 0, 0, 2)), "UIElements/LightningBoltPink.bmp"), pCurCharacterStunsBlock);
		pCurCharacterPortraitBlock->mvpSubElems.push_back(pCurCharacterStunsBlock);
		pCharacterStatsLine->mvpSubElems.push_back(pCurCharacterPortraitBlock);

		UIBlock* pCurCharacterInfoBlock	= new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true,  2, Edges(0, 0, 0, 20),	0, clear, "character stat info block");
		pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, EUIBoxValueToDisplay_CHARACTER_NAME),	ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth, maxHeight, Edges(padding,	8, 0, 0)), headingFileName, TextBoxSizeInfo(headingSize), colors), false, pCurCharacterInfoBlock);

		const int maxHealthWidth = 130;
		maxWidth += (-iconWidth - maxHealthWidth);
		const UIPositionInfo statTextPosition		= UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxWidth,			maxHeight / 8, Edges(0, 3, 0, 0));
		const UIPositionInfo statValuePosition		= UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, maxHealthWidth,	maxHeight / 8, Edges(0, 3, 0, 0));
		UIBlock* pCurTextBarBlock = new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, Edges(0, padding, 0, 0), 0, clear, "character stat text/bar block");
		pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "HP: "),													ETextBoxFunction_NO_FUNCTION,	statTextPosition, fontFileName, TextBoxSizeInfo(detailSize), colors), false,							pCurTextBarBlock);
		pMiniGameMenuPage->addBox(new HealthBox(HealthBoxPreset(		count,		  EUIBoxValueToDisplay_CHARACTER_HEALTH),													statValuePosition, fontFileName, detailSize, healthColor, healthBackgroundColor, healthTextColor),	pCurTextBarBlock);
			
		if (pCurChar->mType == ECombatCharacterType_ENEMY) 
		{
			pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "RAGE: "),	 ETextBoxFunction_NO_FUNCTION,			statTextPosition, fontFileName, TextBoxSizeInfo(detailSize), colors), false,							pCurTextBarBlock);
			pMiniGameMenuPage->addBox(new HealthBox(HealthBoxPreset(		count,						 EUIBoxValueToDisplay_CHARACTER_RAGE),  statValuePosition, fontFileName, detailSize, healthColor, healthBackgroundColor, healthTextColor),	pCurTextBarBlock);
		}
			

		pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(count, true, "DEF: "),													ETextBoxFunction_NO_FUNCTION,	statTextPosition, fontFileName, TextBoxSizeInfo(detailSize), colors), false,							pCurTextBarBlock);
		pMiniGameMenuPage->addBox(new HealthBox(HealthBoxPreset(		count,		  EUIBoxValueToDisplay_CHARACTER_DEFENSE),													statValuePosition, fontFileName, detailSize, healthColor, healthBackgroundColor, healthTextColor),	pCurTextBarBlock);
		
		pCurCharacterInfoBlock->mvpSubElems.push_back(pCurTextBarBlock);

		pCharacterStatsLine->mvpSubElems.push_back(pCurCharacterInfoBlock);
		pCurCharacterInfoBlock	= nullptr;
		pCurTextBarBlock		= nullptr;
		pCurChar				= nullptr;
	}

	pStatBlock->mvpSubElems.push_back(pCharacterStatsLine);
	pCharacterStatsLine = nullptr;
	
	if (pMiniGameMenuPage->mvpElems.size() > characterStatsBlockNum && pMiniGameMenuPage->mvpElems[characterStatsBlockNum])
	{
		//replace the character stat block
		pStatBlock->setUpTexture(screen.mpRenderer);
		pStatBlock->setMaxSize();
		pMiniGameMenuPage->deleteBlock((UIBlock*)pMiniGameMenuPage->mvpElems[characterStatsBlockNum]);
		pMiniGameMenuPage->mvpElems[characterStatsBlockNum] = pStatBlock;
	}
	else
	{
		//first time through, place the block
		pMiniGameMenuPage->addBlock(pStatBlock);
	}
	
	pStatBlock = nullptr;
	pMiniGameMenuPage = nullptr;
}

// for attacking characters
void createMiniGameCharacterSelectionMenu(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	MenuPage* pMiniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const std::string& fontFileName = StyleManager::fontName;

	const TextBoxColorInfo optionBox = TextBoxColorInfo(StyleManager::white, StyleManager::sunYellow, StyleManager::pink, StyleManager::pink, StyleManager::white, StyleManager::sunYellow);
	const SDL_Color& clear = StyleManager::clear;
	const SDL_Color& white = StyleManager::white;

	const int& panelWidth			= StyleManager::panelWidth;
	const int& panelBodyHeight		= StyleManager::panelBodyHeight;

	const int& optionText	= StyleManager::optionText;
	const int& bullet		= StyleManager::bullet;

	const bool fill = true;

	UIBlock* pCharacterOptionsBlock			= (UIBlock*)pMiniGameMenuPage->mvpElems[characterOptionsBlockNum];
	UIBlock* pCharacterOptionsDetailsBlock	= (UIBlock*)pCharacterOptionsBlock->mvpSubElems[characterOptionsDetailsBlockNum];

	UIBlock* pCharacterSelectionPanel		= new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(10, 0, 10, 0), 7, clear, "character selection panel block");
	std::vector <EMiniGameState> vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_CHARACTER_INPUT };

	if (worldData.getStage()->mGrid.isSetUp())
	{
		const int boxAfterBulletWidth = panelWidth - bullet - 15;
		CombatManager& combatManager = worldData.getStage()->mCombatManager;
		const int numCharacters = (int)combatManager.getAllCharacters().size();
		for (int countCharacter = 0; countCharacter < numCharacters; countCharacter++)
		{
			ECombatCharacterType characterType = combatManager.getFromAllCharacters(countCharacter)->mType;
			pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE,	countCharacter, characterType, true,										vWhenToShow),											UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				bullet,											Edges()), white),																			pCharacterSelectionPanel);
			pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(								countCharacter, characterType, true, EUIBoxValueToDisplay_CHARACTER_NAME,	vWhenToShow), ETextBoxFunction_ATTACK_CHARACTER_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth,	panelBodyHeight / std::min(numCharacters, 3),	Edges()), fontFileName, TextBoxSizeInfo(optionText, optionText + 5, 2), optionBox), true,	pCharacterSelectionPanel);
		}
	}

	if ((int)pCharacterOptionsDetailsBlock->mvpSubElems.size() > characterSelectionPanelBlockNum && pCharacterOptionsDetailsBlock->mvpSubElems[characterSelectionPanelBlockNum])
	{
		// replace the attack panel block
		pCharacterSelectionPanel->setUpTexture(screen.mpRenderer);
		pCharacterSelectionPanel->setMaxSize();
		pMiniGameMenuPage->deleteBlock((UIBlock*)pCharacterOptionsDetailsBlock->mvpSubElems[characterSelectionPanelBlockNum]);
		pCharacterOptionsDetailsBlock->mvpSubElems[characterSelectionPanelBlockNum] = pCharacterSelectionPanel;
	}
	else
	{
		// first time through, place the block
		pCharacterOptionsDetailsBlock->mvpSubElems.push_back(pCharacterSelectionPanel);
	}

	pCharacterSelectionPanel = nullptr;
	pCharacterOptionsBlock = nullptr;
	pCharacterOptionsDetailsBlock = nullptr;
	pMiniGameMenuPage = nullptr;
}

// for choosing attack option
void createMiniGameCharacterAttackPanel(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData) 
{
	MenuPage* pMiniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const std::string& fontFileName = StyleManager::fontName;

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

	UIBlock* pCharacterOptionsBlock			= (UIBlock*)pMiniGameMenuPage->mvpElems[characterOptionsBlockNum];
	UIBlock* pCharacterOptionsDetailsBlock	= (UIBlock*)pCharacterOptionsBlock->mvpSubElems[characterOptionsDetailsBlockNum];

	const int boxAfterBulletWidth = panelWidth - bullet - 15;
	UIBlock* pAttackBlock = new UIBlock(panelWidth, panelBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(10, 0, 10, 0), 0, clear, "Attack block");
	std::vector <EMiniGameState> vWhenToShow = { EMiniGameState_PLAYER_WAIT_FOR_ATTACK_OPTION_INPUT };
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
			const std::vector<Action>& vAttacks = character.mCombatMovementManager.getActions();
			int attackBodyHeight = panelBodyHeight / 3 - 9;
			for (int countAttack = 0; countAttack < (int)vAttacks.size(); countAttack++)
			{
				const Action& curAttack = vAttacks[countAttack];
				const ECombatActionCategoryType category = curAttack.mCategory;

				// bullet, name
				// spacer, details
				UIBlock* pBulletAndAttackDetails	= new UIBlock(panelWidth, attackBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(0, 9, 0, 0), 0, clear, "Attack bullet and details block");
				pMiniGameMenuPage->addBox(new ShapeBox(MiniGamePlayerAttackShapeBoxPreset(EShapeBoxClass_CIRCLE,	countCharacter, false,														countAttack, category, vWhenToShow),									UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_CENTER,	bullet,					bullet,						Edges(0, 0, 0, 7)),															white),				pBulletAndAttackDetails);
				pMiniGameMenuPage->addBox(new TextBox(MiniGamePlayerAttackBoxPreset(								countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NAME,	countAttack, category, vWhenToShow), ETextBoxFunction_ATTACK_STYLE_BOX,	UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_CENTER,	boxAfterBulletWidth,    2 * attackBodyHeight / 5,	Edges()), fontFileName, TextBoxSizeInfo(optionText,  optionText + 5, 2),	optionBox), true,	pBulletAndAttackDetails);
				pMiniGameMenuPage->addBox(new ShapeBox(MiniGamePlayerAttackShapeBoxPreset(EShapeBoxClass_CIRCLE,	countCharacter, false,														countAttack, category, vWhenToShow),									UIPositionInfo(EUIPositionAlign_LEFT,	EUIPositionAlign_TOP,		bullet,					bullet,						Edges()), clear),																				pBulletAndAttackDetails);

				int curAttackBodyLineHeight = 3 * attackBodyHeight / 5;
				UIPositionInfo attackDetailsPosition = UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, boxAfterBulletWidth, curAttackBodyLineHeight / 3, Edges());
				UIBlock* pAttackDetailBlock		= new UIBlock(boxAfterBulletWidth, 3 * attackBodyHeight / 5, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(5, 0, 0, 0), 0, clear, "attack details");
				if (curAttack.mDamagePercent != 0)  {	pMiniGameMenuPage->addBox(	new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_DAMAGE,						countAttack, category, vWhenToShow), ETextBoxFunction_NO_FUNCTION, attackDetailsPosition, fontFileName, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += attackBodyHeight / 3; }
				if (curAttack.mCooldownAmount != 0) {	pMiniGameMenuPage->addBox(	new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_CUR_COOLDOWN,					countAttack, category, vWhenToShow), ETextBoxFunction_NO_FUNCTION, attackDetailsPosition, fontFileName, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += attackBodyHeight / 3; }
				if (curAttack.mLimit > 0) {				pMiniGameMenuPage->addBox(	new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NUM_USES,						countAttack, category, vWhenToShow), ETextBoxFunction_NO_FUNCTION, attackDetailsPosition, fontFileName, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock); }
				else { curAttackBodyLineHeight += attackBodyHeight / 3; }

				pMiniGameMenuPage->addBox(											new TextBox(MiniGamePlayerAttackBoxPreset(countCharacter, false, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_SPECIAL_EFFECTS_AND_NOTES,	countAttack, category, vWhenToShow), ETextBoxFunction_NO_FUNCTION, attackDetailsPosition, fontFileName, TextBoxSizeInfo(detailText), black), false, pAttackDetailBlock);
				pBulletAndAttackDetails->mvpSubElems.push_back(pAttackDetailBlock);

				pAttackBlock->mvpSubElems.push_back(pBulletAndAttackDetails);
				createBlockDiagram(curAttack.mPattern, curAttack.mCategory, countCharacter, countAttack, pMiniGameMenuPage, pAttackBlock, vWhenToShow, menuManager, true);

				pAttackDetailBlock = nullptr;
				pBulletAndAttackDetails = nullptr;
			}
		}
	}

	if ((int)pCharacterOptionsDetailsBlock->mvpSubElems.size() > attackPanelBlockNum && pCharacterOptionsDetailsBlock->mvpSubElems[attackPanelBlockNum])
	{
		//replace the attack panel block
		pAttackBlock->setUpTexture(screen.mpRenderer);
		pAttackBlock->setMaxSize();
		pMiniGameMenuPage->deleteBlock((UIBlock*)pCharacterOptionsDetailsBlock->mvpSubElems[attackPanelBlockNum]);
		pCharacterOptionsDetailsBlock->mvpSubElems[attackPanelBlockNum] = pAttackBlock;
	}
	else
	{
		//first time through, place the block
		pCharacterOptionsDetailsBlock->mvpSubElems.push_back(pAttackBlock);
	}

	pAttackBlock = nullptr;
	pCharacterOptionsBlock = nullptr;
	pCharacterOptionsDetailsBlock = nullptr;
	pMiniGameMenuPage = nullptr;
}

// for attack/ move diagrams
void createBlockDiagram(const Pattern& pattern, ECombatActionCategoryType category, const int characterIndex, const int attackNum, MenuPage* pPage, UIBlock* pBlock, const std::vector<EMiniGameState>& vWhenToShow, MenuManager& menuManager, const bool playerBlock)
{
	const SDL_Color& clear = StyleManager::clear;
	const bool fill = true;
	const int maxBlockWidth		= playerBlock ? 200 : 80;
	const int& maxBlockHeight	= StyleManager::panelBodyHeight;
	const bool showDuringAllChars = !playerBlock;
	const EUIBoxType uiPreset = playerBlock ? EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX : EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX;
	UIBlock* pDiagramBlock = nullptr;
	if (pattern.mPatternType == ECombatActionGridPattern_WHOLE_GRID)
	{
		const int fontSize = playerBlock ? StyleManager::detailText : 10;
		pDiagramBlock = new UIBlock(maxBlockWidth, maxBlockHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(0, 9, 5, 0), 0, clear, "block diagram");
		pPage->addBox(new TextBox(MiniGameUnknownAttackBoxPreset(characterIndex, showDuringAllChars, "All Tiles", attackNum, category, (playerBlock ? vWhenToShow : vAllMiniStates), uiPreset), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, maxBlockWidth, maxBlockHeight, Edges()), StyleManager::fontName.c_str(), TextBoxSizeInfo(fontSize), TextBoxColorInfo(StyleManager::white)), false, pDiagramBlock);
	}
	else
	{
		int blockSize = 12;
		int spacing = 5;
		const int size = 2 * (pattern.mPatternSize + pattern.mPatternOut) + 1;
		const int num = pattern.mPatternSize;
		const int out = pattern.mPatternOut;

		int leftBlockMargin = 20;
		if (!playerBlock)
		{
			category = ECombatActionCategoryType_INVALID;
			blockSize = 4;
			spacing = 1;
			leftBlockMargin = 10;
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
				switch (pattern.mPatternType)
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
				case ECombatActionGridPattern_CIRCLE:
					if (i == (num + out) && j == (num + out))
					{
						// middle dot
						curShape = EShapeBoxClass_CIRCLE;
					}
					else if (((i >= num && i < (size - num)) && (j >= num && j < (size - num))) || (getDistanceBetweenTiles(i, j, num + out, num + out) > pattern.mPatternSize))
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
				pPage->addBox(new ShapeBox(MiniGameUnknownAttackShapeBoxPreset(curShape, characterIndex, showDuringAllChars, attackNum, category, (playerBlock ? vWhenToShow : vAllMiniStates), uiPreset), UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_CENTER, blockSize, blockSize, Edges(spacing, spacing, spacing, spacing)), curColor), pDiagramBlock);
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

// tooltip bar
void createCharacterHover(MenuManager& menuManager, const ScreenObject& screen, MiniGameWorldData& worldData)
{
	MenuPage* pMiniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const char* vFont = StyleManager::fontName.c_str();

	const TextBoxColorInfo textWhite = TextBoxColorInfo(StyleManager::white);
	const SDL_Color& white = StyleManager::white;
	const SDL_Color& clear = StyleManager::clear;

	const int wholePanelWidth	= 300;
	const int textPanelWidth	= 235;
	const int panelHeight		= 300;

	const int headingSize	= 18;
	const int h2Text		= 15;
	const int detailText	= 10;
	const int bullet		= 10;

	const int boxAfterBulletWidth = textPanelWidth - bullet;

	const TextBoxColorInfo colors		= TextBoxColorInfo(StyleManager::pink, StyleManager::sunYellow);
	const TextBoxColorInfo accColors	= TextBoxColorInfo(StyleManager::white, StyleManager::lightPink);

	const bool fill = true;
	UIBlock* pTileHover = pMiniGameMenuPage->mvpHoverBlocks[0];
	for (int i = ((int)pMiniGameMenuPage->mvpHoverBlocks.size()) - 1; i > 0; i--) // slot 0 is tile hover
	{
		//delete old block
		pMiniGameMenuPage->deleteBlock((UIBlock*)pMiniGameMenuPage->mvpHoverBlocks[i]);
	}
	pMiniGameMenuPage->mvpHoverBlocks.clear();
	pMiniGameMenuPage->mvpHoverBlocks.push_back(pTileHover);

	if (worldData.mCurLevelNumber != -1)
	{
		CombatManager& combatManager = worldData.getStage()->mCombatManager;
		for (int countCharacter = 0; countCharacter < (int)combatManager.getAllCharacters().size(); countCharacter++)
		{
			CombatCharacter& character = *combatManager.getFromAllCharacters(countCharacter);
			UIBlock* pHoverBlock = new UIBlock(wholePanelWidth, panelHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(), 0, StyleManager::pink, character.mName + " hover block");
			
			//CHARACTER
			const int characterHeight = 80;
			UIBlock* pHeaderBlock = new UIBlock(wholePanelWidth, characterHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, fill, !fill, Edges(), 0, StyleManager::sunYellow, character.mName + " heading block");
			pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_NAME), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, wholePanelWidth, characterHeight, Edges(0, 3, 0, 3)), vFont, TextBoxSizeInfo(headingSize), colors), false, pHeaderBlock);
			pMiniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDipslay_TILE_DESCRIPTION), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, wholePanelWidth, characterHeight, Edges()), vFont, TextBoxSizeInfo(headingSize), colors), false, pHeaderBlock);

			pHoverBlock->mvpSubElems.push_back(pHeaderBlock);
			pHeaderBlock = nullptr;

			UIScrollBlock* pBodyBlock = new UIScrollBlock(wholePanelWidth, panelHeight - characterHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, EDirection_UP, false, 1, fill, !fill, Edges(), 0, clear, character.mName + " body block");
			
			//MOVE
			const int moveHeight = 150;
			UIBlock* pMoveBlock			= new UIBlock(wholePanelWidth, moveHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(2, 0, 0, 0), 0, clear, "Move block");
			UIBlock* pMoveBulletBlock	= new UIBlock(textPanelWidth,  moveHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(0, 0, 1, 0), 0, clear, "Move bullet block");
			pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true), UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,				 bullet,		Edges(0, 0, 0, 5)), white),									 pMoveBulletBlock);
			pMiniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Move Style:"), ETextBoxFunction_NO_FUNCTION,			 UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth, moveHeight,	Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pMoveBulletBlock);
			pMoveBlock->mvpSubElems.push_back(pMoveBulletBlock);
			pMoveBulletBlock = nullptr;
			createBlockDiagram(character.mCombatMovementManager.mMovePattern, ECombatActionCategoryType_INVALID, countCharacter, -1, pMiniGameMenuPage, pMoveBlock, vAllMiniStates, menuManager, false);
			pBodyBlock->mvpSubElems.push_back(pMoveBlock);
			pMoveBlock = nullptr;

			//ATTACK NAME, DIAGRAM
			//TARGET TYPE
			//DAMAGE
			//SPECIAL EFFECTS / NOTES
			const int attackHeight = 600;
			UIBlock* pAttackBlock = new UIBlock(wholePanelWidth, attackHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(), 0, clear, "Attack block");
			for (int countAttack = 0; countAttack < (int)character.mCombatMovementManager.getActions().size(); countAttack++)
			{
				const Action& curAttack = character.mCombatMovementManager.getActions()[countAttack];
				const int curAttackBodyHeight = attackHeight / 3;

				// bullet, name
				// spacer, details
				UIBlock* pBulletAndAttackDetails = new UIBlock(textPanelWidth, curAttackBodyHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(0, 9, 1, 0), 0, clear, "Attack bullet and details block");
				pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterAttackShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true, countAttack),																UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	bullet,					bullet,							Edges(0, 0, 0, 5)), white), pBulletAndAttackDetails);
				pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NAME, countAttack), ETextBoxFunction_ATTACK_STYLE_BOX,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER,	boxAfterBulletWidth,	3 * curAttackBodyHeight / 7,	Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pBulletAndAttackDetails);
				pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterAttackShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true, countAttack),																UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP,		bullet,					bullet,							Edges()), clear), pBulletAndAttackDetails);

				int curAttackBodyLineHeight = 4 * curAttackBodyHeight / 7;
				UIBlock* pAttackDetailBlock = new UIBlock(textPanelWidth, panelHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(2, 0, 0, 0), 0, clear, "attack details");
				if (curAttack.mDamagePercent != 0)  { pMiniGameMenuPage->addBox(	new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_DAMAGE,						countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 6, Edges()), vFont, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += curAttackBodyHeight / 6; }
				if (curAttack.mCooldownAmount != 0) { pMiniGameMenuPage->addBox(	new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_CUR_COOLDOWN,				countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 6, Edges()), vFont, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += curAttackBodyHeight / 6; }
				if (curAttack.mLimit > 0) {			pMiniGameMenuPage->addBox(	new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NUM_USES,					countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 6, Edges()), vFont, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock); } else { curAttackBodyLineHeight += curAttackBodyHeight / 6; }
				pMiniGameMenuPage->addBox(											new TextBox(MiniGameCharacterAttackBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_SPECIAL_EFFECTS_AND_NOTES,	countAttack), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, textPanelWidth, curAttackBodyLineHeight / 2, Edges()), vFont, TextBoxSizeInfo(detailText), textWhite), false, pAttackDetailBlock);
				pBulletAndAttackDetails->mvpSubElems.push_back(pAttackDetailBlock);

				pAttackBlock->mvpSubElems.push_back(pBulletAndAttackDetails);
				createBlockDiagram(curAttack.mPattern, curAttack.mCategory, countCharacter, countAttack, pMiniGameMenuPage, pAttackBlock, vAllMiniStates, menuManager, false);
				
				pAttackDetailBlock = nullptr;
				pBulletAndAttackDetails = nullptr;
			}
			pBodyBlock->mvpSubElems.push_back(pAttackBlock);
			pAttackBlock = nullptr;

			
			//DEFENSE
			const int rowHeight = 100;
			UIBlock* pDefenseBlock = new UIBlock(wholePanelWidth, rowHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(), 0, clear, "Defense block");
			pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true),														UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,						bullet,		Edges(0, 0, 0, 5)), white),									pDefenseBlock);
			pMiniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Defense Capacity:"), ETextBoxFunction_NO_FUNCTION,															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth - 50,	rowHeight,	Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pDefenseBlock);
			pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_DEFENSE_CAPACITY), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, 50,							rowHeight,	Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pDefenseBlock);
			pBodyBlock->mvpSubElems.push_back(pDefenseBlock);

			//HEAL
			UIBlock* pHealBlock = new UIBlock(wholePanelWidth, rowHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 3, !fill, !fill, Edges(), 0, clear, "Heal block");
			pMiniGameMenuPage->addBox(new ShapeBox(MiniGameCharacterShapeBoxPreset(EShapeBoxClass_CIRCLE, countCharacter, true),													UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, bullet,						bullet,		Edges(0, 0, 0, 5)), white),									pHealBlock);
			pMiniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Heal Capacity:"), ETextBoxFunction_NO_FUNCTION,															UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, boxAfterBulletWidth - 50,	rowHeight,	Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pHealBlock);
			pMiniGameMenuPage->addBox(new TextBox(MiniGameCharacterBoxPreset(countCharacter, true, EUIBoxValueToDisplay_CHARACTER_HEAL_CAPACITY), ETextBoxFunction_NO_FUNCTION,	UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_CENTER, 50,							rowHeight,	Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pHealBlock);
			pBodyBlock->mvpSubElems.push_back(pHealBlock);

			pHoverBlock->mvpSubElems.push_back(pBodyBlock);
			pBodyBlock = nullptr;
			//add block
			pHoverBlock->setUpTexture(screen.mpRenderer);
			pHoverBlock->setMaxSize();
			pMiniGameMenuPage->mvpHoverBlocks.push_back(pHoverBlock);
			pHoverBlock = nullptr;
		}
	}
	pMiniGameMenuPage = nullptr;
}

// tooltip bar
void createTileHover(MenuManager& menuManager, const ScreenObject& screen)
{
	MenuPage* pMiniGameMenuPage = menuManager.mvpMenuPages[EMenuPageType_MINI_GAME_MENU];
	const char* vFont = StyleManager::fontName.c_str();

	const TextBoxColorInfo textWhite = TextBoxColorInfo(StyleManager::white);
	const SDL_Color& white = StyleManager::white;
	const SDL_Color& clear = StyleManager::clear;

	const int wholePanelWidth = 200;
	const int headingHeight = 50;
	const int panelHeight = 150;

	const int headingSize = 18;
	const int h2Text = 15;
	const int detailText = 10;
	const int bullet = 10;

	const TextBoxColorInfo colors = TextBoxColorInfo(StyleManager::pink, StyleManager::sunYellow);
	const TextBoxColorInfo accColors = TextBoxColorInfo(StyleManager::white, StyleManager::lightPink);

	const bool fill = true;

	UIBlock* pHoverBlock = new UIBlock(wholePanelWidth, panelHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(), 0, StyleManager::pink, "tile hover block");
	UIBlock* pHeaderBlock = new UIBlock(wholePanelWidth, headingHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, fill, !fill, Edges(), 0, StyleManager::sunYellow, "tile heading block");
	pMiniGameMenuPage->addBox(new TextBox(StandardTextBoxPreset("Tile"), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, wholePanelWidth, headingHeight, Edges(0, 3, 0, 0)), vFont, TextBoxSizeInfo(headingSize), colors), false, pHeaderBlock);
	pHoverBlock->mvpSubElems.push_back(pHeaderBlock);
	pHeaderBlock = nullptr;

	UIScrollBlock* pBodyBlock = new UIScrollBlock(wholePanelWidth, panelHeight - headingHeight, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, EDirection_UP, false, 1, fill, !fill, Edges(), 0, clear, "tile body block");
	pMiniGameMenuPage->addBox(new TextBox(MiniGameStatBoxPreset(EUIBoxValueToDipslay_TILE_DESCRIPTION), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, wholePanelWidth, panelHeight, Edges()), vFont, TextBoxSizeInfo(h2Text), accColors), false, pBodyBlock);
	pHoverBlock->mvpSubElems.push_back(pBodyBlock);
	pBodyBlock = nullptr;
	pMiniGameMenuPage->mvpHoverBlocks.push_back(pHoverBlock);
	pHoverBlock = nullptr;
}

void createLevelSelectionMenu(MenuManager& menuManager, const ScreenObject& screen, WorldData& worldData, MiniGameWorldData& miniGameWorldData)
{
	MenuPage* pLevelSelectionPage = new MenuPage(menuManager.getAudio());
	pLevelSelectionPage->setSoundtrack("LotusTheme.wav");
	menuManager.mvpMenuPages.push_back(pLevelSelectionPage);
	const std::string& fontFileName = StyleManager::fontName;
	const bool fill = true;
	const SDL_Color& hintBlue = StyleManager::hintBlue;
	const SDL_Color& clear = StyleManager::clear;

	const int& levelChunkWidth = screen.mGameLevelChunkWidth;
	const int& levelChunkHeight = screen.mGameLevelChunkHeight;
	//debug HUD
	if (DEBUG == 1)
	{
		pLevelSelectionPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(3 * levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(hintBlue)), false);
	}

	const int blockWidth = 200;
	const int blockHeight = 90;
	const int fontSize = 40;
	const int spacing = 50;
	UIBlock* pMenuBlock = new UIBlock(Hitbox(spacing, screen.mGameLevelChunkWidth - spacing, spacing, screen.mGameLevelChunkHeight - spacing), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(), 0, StyleManager::clear, "level selection block");
	for (World* pWorld : worldData.mvpWorlds)
	{
		const SDL_Color worldColor = worldTypeToColor(EWorldType(pWorld->mWorldNumber));
		const TextBoxColorInfo levelBoxColor			= TextBoxColorInfo(StyleManager::white, StyleManager::hintBlue,	worldColor,												blendColors(&worldColor, &StyleManager::white, .50f), StyleManager::white, StyleManager::hintBlue);
		const TextBoxColorInfo miniGameLevelBoxColor	= TextBoxColorInfo(worldColor,			StyleManager::white,	blendColors(&worldColor, &StyleManager::white, .50f),	blendColors(&worldColor, &StyleManager::white, .75f), StyleManager::white, StyleManager::hintBlue);
		UIBlock* pWorldBlock = new UIBlock(screen.mGameLevelChunkWidth, blockHeight * 3, EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, !fill, !fill, Edges(0, spacing / 2, 0, 0), 0, StyleManager::clear, "world " + std::to_string(pWorld->mWorldNumber) + " block");
		static const UIBlock colTemplate = UIBlock(blockWidth, blockHeight * 3, EUIPositionAlign_CENTER, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 1, !fill, !fill, Edges(), 0, StyleManager::clear, "col block");
		UIBlock* pCurCol	= new UIBlock(colTemplate);
		UIBlock* pNextCol	= new UIBlock(colTemplate);

		for (const Level* pLevel : pWorld->mvpLevels)
		{
			LevelData curLevelData = LevelData(pWorld->mWorldNumber, pLevel->mLevelNumber);
			// insert cur level to beginning of column list
			TextBox* pCurBox = new TextBox(LevelBoxPreset(curLevelData), ETextBoxFunction_PLAY_LEVEL_BOX, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, blockWidth, blockHeight, Edges(0, 5, 2, 2)), fontFileName, fontSize, levelBoxColor);
			pCurCol->mvpSubElems.insert(pCurCol->mvpSubElems.begin(), pCurBox);
			pLevelSelectionPage->mvpAllSelectableTextBoxes.push_back(pCurBox);
			
			// insert mini game levels to next column list
			const std::vector<LevelData> vNextPossibleMiniGameLevels = pLevel->getNextPossibleMiniGameLevels();
			for (const LevelData& levelData : vNextPossibleMiniGameLevels)
			{
				pLevelSelectionPage->addBox(new TextBox(LevelBoxPreset(levelData), ETextBoxFunction_PLAY_LEVEL_BOX, UIPositionInfo(EUIPositionAlign_CENTER, EUIPositionAlign_TOP, blockWidth - 30, blockHeight, Edges(0, 5, 2, 2)), fontFileName, fontSize, miniGameLevelBoxColor), true, pNextCol);
			}

			// swap cur col and next col
			pWorldBlock->mvpSubElems.push_back(pCurCol);
			pCurCol = pNextCol;
			if (pLevel != pWorld->mvpLevels[(int)pWorld->mvpLevels.size() - 1])
			{
				pNextCol = new UIBlock(colTemplate);
			}
			else
			{
				pWorldBlock->mvpSubElems.push_back(pNextCol);
			}
		}
		pMenuBlock->mvpSubElems.push_back(pWorldBlock);
		pWorldBlock = nullptr;
	}
	pLevelSelectionPage->addBlock(pMenuBlock);
	pMenuBlock = nullptr;
	pLevelSelectionPage = nullptr;
}

void createKeyboardMappingsMenu(MenuManager& menuManager, const ScreenObject& screen)
{
	const SDL_Color& hintBlue = StyleManager::hintBlue;
	const SDL_Color& clear = StyleManager::clear;
	const std::string& fontFileName = StyleManager::fontName;

	const int levelChunkWidth = screen.mGameLevelChunkWidth;
	const int levelChunkHeight = screen.mGameLevelChunkHeight;

	const bool fill = true;

	//MAIN GAME MENU PAGE
	MenuPage* pKeyboardMappingMenuPage = new MenuPage(menuManager.getAudio());
	pKeyboardMappingMenuPage->setSoundtrack("LotusTheme.wav");

	if (DEBUG == 1)
	{
		pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(3 * levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(hintBlue)), false);
	}

	const int textSize = 16;
	const UIPositionInfo textPosition = UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, levelChunkWidth - 100, 60, Edges(3, 0, 0, 0));

	UIBlock* pBlock = new UIBlock(Hitbox(CoordsX1Y1WidthHeight(20, 20, levelChunkWidth - 40, levelChunkHeight - 40)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, false, 2, !fill, !fill, Edges(), 0, clear, "keyboard mapping block");
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Go To main menu"),								ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_MAIN_MENU_KEY),					ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Reset level"),									ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_LEVEL_RESET_KEY),				ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Reset to checkpoint"),							ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CHECKPOINT_RESET_KEY),			ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Shoot sword horizontal"),						ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_PROJECTILE_HORIZONTAL_KEY),		ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Shoot sword vertical"),							ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_PROJECTILE_VERTICAL_KEY),		ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Slash"),										ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_SLASH_KEY),						ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Skip level"),									ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_SKIP_LEVEL_KEY),				ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Toggle mute audio"),							ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_TOGGLE_MUTE_AUDIO_MODE_KEY),	ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	if (!DEMO)
	{
		pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Toggle combat rush mode"), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_TOGGLE_COMBAT_RUSH_MODE_KEY), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Toggle combat vision mode"), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_TOGGLE_COMBAT_VISION_MODE_KEY), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Set text scale factor to 1x"), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_SET_TEXT_FACTOR_NORMAL_KEY), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(StandardTextBoxPreset("Set text scale factor to 2x"), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
		pKeyboardMappingMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_SET_TEXT_FACTOR_2X_KEY), ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);

	}
	pKeyboardMappingMenuPage->addBlock(pBlock);
	pBlock = nullptr;

	menuManager.mvpMenuPages.push_back(pKeyboardMappingMenuPage);
	pKeyboardMappingMenuPage = nullptr;
}

void createTestMenu(MenuManager& menuManager, const ScreenObject& screen)
{
	//EMenuPageType_TEST_MENU
	const SDL_Color& hintBlue = StyleManager::hintBlue;
	const SDL_Color& clear = StyleManager::clear;
	const SDL_Color& darkPink = StyleManager::pink;
	const std::string& fontFileName = StyleManager::fontName;

	const int levelChunkWidth = screen.mGameLevelChunkWidth;
	const int levelChunkHeight = screen.mGameLevelChunkHeight;

	const bool fill = true;

	//MAIN GAME MENU PAGE
	MenuPage* pTestMenuPage = new MenuPage(menuManager.getAudio());

	if (DEBUG == 1)
	{
		pTestMenuPage->addBox(new TextBox(GameStatBoxPreset(EUIBoxValueToDisplay_CUR_KEYBOARD), ETextBoxFunction_NO_FUNCTION, UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, Hitbox(CoordsX1Y1WidthHeight(3 * levelChunkWidth / 4, 0, levelChunkWidth / 4, levelChunkHeight / 2)), Edges(3, 0, 0, 0)), fontFileName, TextBoxSizeInfo(12), TextBoxColorInfo(hintBlue)), false);
	}

	const int textSize = 16;
	const UIPositionInfo textPosition = UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, 200, levelChunkHeight - 40, Edges(5, 0, 5, 5));

	/*UIScrollBlock* pBlock = new UIScrollBlock(Hitbox(CoordsX1Y1WidthHeight(20, 20, 700, 200)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, EDirection_UP, true, 1, !fill, !fill, Edges(), 0, darkPink, "upper scroll block");
	pTestMenuPage->addBox(new TextBox(StandardTextBoxPreset("Here is a very long text block to test out the scrolling mechanics. Here is a gap to test spacing. \n \n Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics."), 
			ETextBoxFunction_NO_FUNCTION, textPosition, vFontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pTestMenuPage->addBox(new TextBox(StandardTextBoxPreset("Here is a second textbox with lots of text to test out multi text box scrolling."),
		ETextBoxFunction_NO_FUNCTION, textPosition, vFontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	UIBlock* pSubBlock = new UIBlock(EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_DOWN, true, 1, Edges(), 0, clear, "sub scroll block");
	pTestMenuPage->addBox(new ShapeBox(ShapeBoxPreset(EShapeBoxClass_CIRCLE), UIPositionInfo(EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, 20, 20, Edges(5, 0, 5, 0)), StyleManager::white), pSubBlock);
	pTestMenuPage->addBox(new ImageBox(ImageBoxPreset(), UIPositionInfo(0, EUIPositionAlign_LEFT, EUIPositionAlign_BOTTOM, 80, 80, Edges(5, 0, 5, 0)), "UIElements/HUDUI.bmp"), pSubBlock);
	pBlock->mvpSubElems.push_back(pSubBlock);
	pTestMenuPage->addBlock(pBlock);
	pBlock = nullptr;*/


	UIScrollBlock* pBlock = new UIScrollBlock(Hitbox(CoordsX1Y1WidthHeight(20, levelChunkHeight, 200, 200)), EUIPositionAlign_LEFT, EUIPositionAlign_TOP, EDirection_RIGHT, EDirection_UP, EDirection_DOWN, true, 1, !fill, !fill, Edges(), 0, darkPink, "lower scroll block");
	pTestMenuPage->addBox(new TextBox(StandardTextBoxPreset("Here is a very long text block to test out the scrolling mechanics. Here is a gap to test spacing. \n \n Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics. Here is a very long text block to test out the scrolling mechanics."),
		ETextBoxFunction_NO_FUNCTION, textPosition, fontFileName, TextBoxSizeInfo(textSize), TextBoxColorInfo(hintBlue)), false, pBlock);
	pTestMenuPage->addBlock(pBlock);
	pBlock = nullptr;


	menuManager.mvpMenuPages.push_back(pTestMenuPage);
	pTestMenuPage = nullptr;
}

void setUpFontSizeChart(FontSizeChart& vFontSizeChart, SDL_Renderer* pRenderer)  
{ 
	vFontSizeChart.createFontChart(StyleManager::fontName, pRenderer);
	vFontSizeChart.createFontChart(StyleManager::headingFontName, pRenderer);
}