#include "menuDataController.h"

MenuDataController::MenuDataController(MenuManager& menuManager, WorldData& worldData, MiniGameStateManagerData& miniGameStateManagerData,
	MiniGameWorldData& miniWorldData, ScreenObject& screen, KeyboardData& keyboardData) : mMenuManager(menuManager), mWorldData(worldData), mMiniGameStateManagerData(miniGameStateManagerData),
	mMiniGameWorldData(miniWorldData), mScreen(screen), mKeyboardData(keyboardData) { ; }


void MenuDataController::getUpdatedMenuBoxes(const EGameState curState, const bool forceUpdate)
{
	SDL_Renderer* pRenderer = mScreen.mpRenderer;

	bool updated = false;
	if (shouldUpdateTextBoxShowState(curState, forceUpdate))
	{
		updated = true;
		updateShowStateForCurPageUIBoxes();
	}
	if (mMenuManager.mpCurMenuPage->getCurTextBox() == nullptr)
	{
		mMenuManager.mpCurMenuPage->setDefaultSelectedBox();
	}
	if (mMenuManager.mpCurMenuPage->curTextBoxChange())
	{
		updated = true;
	}

	std::vector<TextBox*> vpTextboxes;
	if (mMenuManager.mpCurMenuPage->mSetUp)
	{
		vpTextboxes = mMenuManager.mpCurMenuPage->getCurTextBoxes();
	}
	else
	{
		// set up all textboxes this time
		vpTextboxes = mMenuManager.mpCurMenuPage->getAllTextBoxes();
		mMenuManager.mpCurMenuPage->mSetUp = true;
	}

	for (TextBox* pCurTextBox : vpTextboxes)
	{
		std::string updatedMessage = pCurTextBox->mMessage;
		switch (pCurTextBox->mData.mType)
		{
		case EUIBoxType_GAME_STAT_BOX:
			updatedMessage = updateGameStatBoxCurTextBoxMessage(*pCurTextBox);
			break;
		case EUIBoxType_MINI_GAME_STAT_BOX:
			updatedMessage = updateMiniGameStatBoxCurTextBoxMessage(*pCurTextBox);
			break;
		case EUIBoxType_MINI_GAME_PLAYER_BOX:
		case EUIBoxType_MINI_GAME_CHARACTER_BOX:
		case EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX:
			updatedMessage = updateCharacterStatBoxCurTextBoxMessage(*pCurTextBox);
			break;
		case EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX:
			updatedMessage = updateCharacterStatBoxCurTextBoxMessage(*pCurTextBox);
			updateUIBoxDisable(*pCurTextBox);
			break;
		default:
			break;
		}

		if ((pCurTextBox->mMessage != updatedMessage) or !pCurTextBox->mSetUp)
		{
			pCurTextBox->updateMessage(pRenderer, updatedMessage);
			updated = true;
		}
	}

	for (HealthBox* pHealthBox : mMenuManager.mpCurMenuPage->mvpHealthBoxes)
	{
		std::string updatedMessage = updateHealthStatBoxCurTextBoxMessage(*pHealthBox);
		if ((pHealthBox->mHealthText.mMessage != updatedMessage) or !pHealthBox->mHealthText.mSetUp)
		{
			float ratio = updateHealthStatBoxCurTextBoxRatio(*pHealthBox);
			pHealthBox->updateMessage(pRenderer, updatedMessage, ratio);
			updated = true;
		}
		else
		{
			float ratio = updateHealthStatBoxCurTextBoxRatio(*pHealthBox);
			pHealthBox->updateRatio(ratio);
		}
	}

	if (SettingsManager::lastTextScale != SettingsManager::textScale)
	{
		mMenuManager.mpCurMenuPage->updateTextScaling(mScreen.mpRenderer);
	}

	if (updated)
	{
		mMenuManager.mpCurMenuPage->adjustBlocks();
	}
	if (mMenuManager.mpCurMenuPage->getToolTip() != nullptr)
	{
		mMenuManager.mpCurMenuPage->getToolTip()->updateBlocks();
	}
}

void MenuDataController::updateUIElements()
{
	const Level& curLevel = *mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber];

	int curProjectileBoxIndex = -1;
	for (int count = 0; count < mMenuManager.mpCurMenuPage->mvpImageBoxes.size(); count++)
	{
		ImageBox& curImageBox = *mMenuManager.mpCurMenuPage->mvpImageBoxes[count];
		switch (curImageBox.mData.mType)
		{
		case EUIBoxType_TAKE_DAMAGE_SCREEN:
			curImageBox.mShow = mWorldData.mPlayer.takingDamage();
			break;
		case EUIBoxType_CUR_ENEMIES_LEFT_UI:
			curImageBox.updateCurImage(curLevel.mMustKillAllEnemies ? 1 : 0);
			break;
		case EUIBoxType_PROJECTILE_UI:
			if (curProjectileBoxIndex == -1)
			{
				curProjectileBoxIndex = count;
			}
			break;
		case EUIBoxType_DOUBLE_JUMP_UI:
			curImageBox.mShow = curLevel.mDoubleJumpAllowed;
			break;
		case EUIBoxType_SLASH_UI:
			curImageBox.mShow = curLevel.mSlashAllowed;
			break;
		default:
			break;
		}
	}

	// draw available player projectiles
	if (curLevel.mThrowProjectileAllowed)
	{
		for (int count = 0; count < mWorldData.mProjectileLimit - mWorldData.getNumPlayerProjectiles(); count++)
		{
			ImageBox& curImageBox = *mMenuManager.mpCurMenuPage->mvpImageBoxes[curProjectileBoxIndex];
			curImageBox.mShow = true;
			curProjectileBoxIndex++;
		}
		for (int count = mWorldData.mProjectileLimit - mWorldData.getNumPlayerProjectiles(); count < mWorldData.mMaxProjectileLimit; count++)
		{
			ImageBox& curImageBox = *mMenuManager.mpCurMenuPage->mvpImageBoxes[curProjectileBoxIndex];
			curImageBox.mShow = false;
			curProjectileBoxIndex++;
		}
	}
	else
	{
		for (int count = 0; count < mWorldData.mMaxProjectileLimit; count++)
		{
			ImageBox& curImageBox = *mMenuManager.mpCurMenuPage->mvpImageBoxes[curProjectileBoxIndex];
			curImageBox.mShow = false;
			curProjectileBoxIndex++;
		}
	}

}

bool MenuDataController::shouldUpdateTextBoxShowState(const EGameState curState, const bool forceUpdate)
{
	// Mini Game Option Boxes have a whenToShowList 
	bool didMiniGameStateChange = (mMiniGameStateManagerData.mLastFrameStateEnum != mMiniGameStateManagerData.mCurStateEnum) || (mMiniGameStateManagerData.mTicksSinceUndo <= 2);
	bool isMiniGame = curState == EGameState_PLAY_MINI_GAME;
	bool tooltipChange = mMenuManager.mpCurMenuPage->getToolTipChange();

	return (isMiniGame and (didMiniGameStateChange or tooltipChange)) or forceUpdate;
}

bool MenuDataController::shouldShowUIBox(const UIBoxData& data)
{
	CombatManager& combatManager = mMiniGameWorldData.getStage()->mCombatManager;
	CombatCharacter* pCombatCharacter = mMiniGameStateManagerData.mStateData.getCharacter();
	const std::vector<EMiniGameState>& vMiniGameStateWhenToShowList = data.mvMiniGameStateWhenToShowList;
	switch (data.mType)
	{
	case EUIBoxType_MINI_GAME_CHARACTER_BOX:
		if (data.mCombatCharacterIndex != -1 && !data.mShowDuringAllCharacters && data.mCombatCharacterIndex != mMiniGameStateManagerData.mStateData.getCharacterIndex())
		{
			return false; // supposed to show for a specific character who is not the current character
		}
		if (data.mCombatCharacterIndex != -1 && !combatManager.getFromAllCharacters(data.mCombatCharacterIndex)->isAlive() || data.mCombatCharacterIndex != -1 && !combatManager.getFromAllCharacters(data.mCombatCharacterIndex)->isStarted())
		{
			return false; // supposed to show for a specific character who is not in play
		}
		if (data.mCombatCharacterType != ECombatCharacterType_CHARACTER && !(mMiniGameStateManagerData.mStateData.mTargetCharacterType == ECombatCharacterType_INVALID || data.mCombatCharacterType == mMiniGameStateManagerData.mStateData.mTargetCharacterType))
		{
			return false; // supposed to show for a specific character type that doesn't match the current character type
		}
		return std::find(vMiniGameStateWhenToShowList.begin(), vMiniGameStateWhenToShowList.end(), mMiniGameStateManagerData.mCurStateEnum) != vMiniGameStateWhenToShowList.end();
	case EUIBoxType_MINI_GAME_CHARACTER_ATTACK_BOX:
		if (data.mCombatCharacterIndex != -1 && !data.mShowDuringAllCharacters && data.mCombatCharacterIndex != mMiniGameStateManagerData.mStateData.getCharacterIndex())
		{
			return false; // supposed to show for a specific character who is not the current character
		}
		return true;
	case EUIBoxType_MINI_GAME_PLAYER_BOX:
		if (pCombatCharacter == nullptr or pCombatCharacter->mType != ECombatCharacterType_PLAYER)
		{
			return false; // supposed to show only for players
		}
		return std::find(vMiniGameStateWhenToShowList.begin(), vMiniGameStateWhenToShowList.end(), mMiniGameStateManagerData.mCurStateEnum) != vMiniGameStateWhenToShowList.end();
	case EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX:
		if (data.mCombatCharacterIndex != -1 && !data.mShowDuringAllCharacters && data.mCombatCharacterIndex != mMiniGameStateManagerData.mStateData.getCharacterIndex())
		{
			return false; // supposed to show for a specific character who is not the current character
		}
		if (std::find(vMiniGameStateWhenToShowList.begin(), vMiniGameStateWhenToShowList.end(), mMiniGameStateManagerData.mCurStateEnum) != vMiniGameStateWhenToShowList.end())
		{
			return data.mAttackCategory == mMiniGameStateManagerData.mStateData.mAttackCategory;
		}
		return false;
	case EUIBoxType_MINI_GAME_BOX:
	case EUIBoxType_MINI_GAME_DIRECTION_BOX:
		return std::find(vMiniGameStateWhenToShowList.begin(), vMiniGameStateWhenToShowList.end(), mMiniGameStateManagerData.mCurStateEnum) != vMiniGameStateWhenToShowList.end();
	case EUIBoxType_STUN: 
		if (data.mCombatCharacterIndex != -1 && !combatManager.getFromAllCharacters(data.mCombatCharacterIndex)->isAlive() || data.mCombatCharacterIndex != -1 && !combatManager.getFromAllCharacters(data.mCombatCharacterIndex)->isStarted())
		{
			return false; // supposed to show for a specific character who is not in play
		}
		return (combatManager.getFromAllCharacters(data.mCombatCharacterIndex)->getStuns() > data.mSetNumber);
	default:
		break;
	}

	return true;
}

void MenuDataController::updateShowStateForCurPageUIBoxes()
{
	// update show state for all textboxes
	for (TextBox* pCurTextBox : mMenuManager.mpCurMenuPage->mvpAllSelectableTextBoxes)
	{
		pCurTextBox->mShow = shouldShowUIBox(pCurTextBox->mData);
	}

	for (TextBox* pCurTextBox : mMenuManager.mpCurMenuPage->mvpAllDisplayOnlyTextBoxes)
	{
		pCurTextBox->mShow = shouldShowUIBox(pCurTextBox->mData);
	}

	for (ImageBox* pImageBox : mMenuManager.mpCurMenuPage->mvpImageBoxes)
	{
		pImageBox->mShow = shouldShowUIBox(pImageBox->mData);
	}

	for (ShapeBox* pShapeBox : mMenuManager.mpCurMenuPage->mvpShapeBoxes)
	{
		pShapeBox->mShow = shouldShowUIBox(pShapeBox->mData);
	}

	for (HealthBox* pHealthBox : mMenuManager.mpCurMenuPage->mvpHealthBoxes)
	{
		pHealthBox->mShow = shouldShowUIBox(pHealthBox->mData);
	}
}


std::string MenuDataController::updateGameStatBoxCurTextBoxMessage(const TextBox& textBox)
{
	switch (textBox.mData.mGameStatToDisplay)
	{
	case EUIBoxValueToDisplay_CUR_LEVEL_NUMBER:			return "CUR LEVEL: " + std::to_string(mWorldData.mCurWorldNumber) + " - " + std::to_string(mWorldData.mCurLevelNumber);
	case EUIBoxValueToDisplay_CUR_ENEMIES_LEFT:			return std::to_string(mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber]->mvpActiveEnemies.size());
	case EUIBoxValueToDisplay_CUR_KEYS:					return std::to_string(mWorldData.mPlayer.mKeys);
	case EUIBoxValueToDisplay_CUR_TARGETS:				return std::to_string(mWorldData.mPlayer.mTargets);
	case EUIBoxValueToDisplay_CUR_COLLECTIBLES:			return std::to_string(mWorldData.mNumLotusCollectibles);
	case EUIBoxValueToDisplay_MOVEMENT_LEFT_KEY:		return createStringFromKeyboardList(SettingsManager::vLeftKeys);
	case EUIBoxValueToDisplay_MOVEMENT_RIGHT_KEY:		return createStringFromKeyboardList(SettingsManager::vRightKeys);
	case EUIBoxValueToDisplay_MOVEMENT_UP_KEY:			return createStringFromKeyboardList(SettingsManager::vUpKeys);
	case EUIBoxValueToDisplay_LEVEL_RESET_KEY:			return keyboardToStringMap.at(SettingsManager::resetLevel);
	case EUIBoxValueToDisplay_CHECKPOINT_RESET_KEY:		return keyboardToStringMap.at(SettingsManager::resetCheckpoint);
	case EUIBoxValueToDisplay_MAIN_MENU_KEY:			return keyboardToStringMap.at(SettingsManager::mainMenu);
	case EUIBoxValueToDisplay_PROJECTILE_HORIZONTAL_KEY:
		if (mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber]->mThrowProjectileAllowed)
		{
			return keyboardToStringMap.at(SettingsManager::shootProjectileHorizontal);
		}
		return " ";
	case EUIBoxValueToDisplay_PROJECTILE_VERTICAL_KEY:
		if (mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber]->mThrowDownwardProjectileAllowed)
		{
			return keyboardToStringMap.at(SettingsManager::shootProjectileVertical);
		}
		return " ";
	case EUIBoxValueToDisplay_SLASH_KEY:
		if (mWorldData.mvpWorlds[mWorldData.mCurWorldNumber]->mvpLevels[mWorldData.mCurLevelNumber]->mSlashAllowed)
		{
			return keyboardToStringMap.at(SettingsManager::slash);
		}
		return " ";
	case EUIBoxValueToDisplay_CUR_KEYBOARD:					return mKeyboardData.mCurKeysString;
	case EUIBoxValueToDisplay_SKIP_LEVEL_KEY:				return keyboardToStringMap.at(SettingsManager::skipLevel);
	case EUIBoxValueToDisplay_TOGGLE_COMBAT_RUSH_MODE_KEY:	return keyboardToStringMap.at(SettingsManager::toggleRushMode);
	case EUIBoxValueToDisplay_SET_TEXT_FACTOR_NORMAL_KEY:	return keyboardToStringMap.at(SettingsManager::switchToNormalTextScale);
	case EUIBoxValueToDisplay_SET_TEXT_FACTOR_2X_KEY:		return keyboardToStringMap.at(SettingsManager::switchTo2XTextScale);
	case EUIBoxValueToDisplay_CUR_TEXT_SIZE_FACTOR:			return std::to_string(SettingsManager::textScale);
	default:
		SDL_assert(false);
		break;
	}
	return "error";
}

std::string MenuDataController::updateMiniGameStatBoxCurTextBoxMessage(const TextBox& textBox)
{
	switch (textBox.mData.mGameStatToDisplay)
	{
	case EUIBoxValueToDisplay_CUR_LEVEL_NUMBER:
		return "CUR LEVEL: " + std::to_string(mMiniGameWorldData.mCurWorldNumber) + " - " + std::to_string(mMiniGameWorldData.mCurLevelNumber) + " - " + std::to_string(mMiniGameWorldData.mCurStageNumber);
	case EUIBoxValueToDisplay_COMBAT_ROUND_NUM:
		return "ROUND: " + std::to_string(mMiniGameWorldData.getStage()->mCombatManager.getRoundNum());
	case EUIBoxValueToDisplay_MINI_GAME_DEBUG_LINE:
		return mMiniGameStateManagerData.mStateData.mDebugLine;
	default:
		SDL_assert(false);
		return "UNKNOWN TYPE";
	}
}

std::string MenuDataController::updateCharacterStatBoxCurTextBoxMessage(const TextBox& textBox)
{
	CombatManager& combatManager = mMiniGameWorldData.getStage()->mCombatManager;
	CombatCharacter* pCharacter = textBox.mData.mCombatCharacterIndex == -1 ? mMiniGameStateManagerData.mStateData.getCharacter() /*default*/ : combatManager.getFromAllCharacters(textBox.mData.mCombatCharacterIndex); // requested a specific character
	if (pCharacter == nullptr)
	{
		return "null character";
	}

	switch (textBox.mData.mGameStatToDisplay)
	{
	case EUIBoxValueToDisplay_CHARACTER_NAME:						return pCharacter->mName;
	case EUIBoxValueToDisplay_CHARACTER_HEALTH:						return std::to_string(pCharacter->getCurHealth());
	case EUIBoxValueToDisplay_CHARACTER_HEALTH_MODIFIER_AMOUNT:		return std::to_string(pCharacter->getCurHealthModifier());
	case EUIBoxValueToDisplay_CHARACTER_HEAL_CAPACITY:				return std::to_string(pCharacter->getHealAmount());
	case EUIBoxValueToDisplay_CHARACTER_DEFENSE:					return std::to_string(pCharacter->getCurDefense());
	case EUIBoxValueToDisplay_CHARACTER_DEFENSE_CAPACITY:			return std::to_string(pCharacter->getCurDefenseCapacity());
	case EUIBoxValueToDisplay_CHARACTER_ATTACK:						return std::to_string(pCharacter->getCurDamage());
	case EUIBoxValueToDisplay_CHARACTER_STUN:						return std::to_string(pCharacter->getStuns());
	case EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_NAME:			return pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum].mName;
	case EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_TYPE:			return getAttackType(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum]);
	case EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_CUR_COOLDOWN:
		if (pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum].mCurCooldown > 0)
		{
			return getAttackCooldownAmount(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum]) + " TURN COOLDOWN. Currently on " + getAttackCurCooldown(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum]) + " turn cooldown";
		}
		else
		{
			return getAttackCooldownAmount(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum]) + " TURN COOLDOWN";
		}
	case EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_COOLDOWN_AMOUNT:				return getAttackCooldownAmount(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum]) + " TURN COOLDOWN";
	case EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_DAMAGE:						return getAttackDamage(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum], pCharacter->getBaseDamage());
	case EUIBoxValueToDisplay_CHARACTER_ATTACK_OPTION_SPECIAL_EFFECTS_AND_NOTES:	return getSpecialEffectAndNotes(pCharacter->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum]);

	case EUIBoxValueToDisplay_CHARACTER_CUR_ATTACK_NAME:	return (mMiniGameStateManagerData.mStateData.mpCurAttack == nullptr) ? "null" : mMiniGameStateManagerData.mStateData.mpCurAttack->mName;
	case EUIBoxValueToDisplay_CHARACTER_MOVE_TYPE:			return returnDescriptionOfGridPattern(pCharacter->mCombatMovementManager.getMoveType(), pCharacter->mCombatMovementManager.getMoveNum(), pCharacter->mCombatMovementManager.getMoveOut());
	case EUIBoxValueToDisplay_INVALID:						return textBox.mMessage;
	default:
		SDL_assert(false);
	}

	return "error";
}

std::string MenuDataController::updateHealthStatBoxCurTextBoxMessage(const HealthBox& healthBox)
{
	CombatManager& combatManager = mMiniGameWorldData.getStage()->mCombatManager;
	CombatCharacter& combatCharacter = *combatManager.getFromAllCharacters(healthBox.mData.mCombatCharacterIndex);
	switch (healthBox.mData.mGameStatToDisplay)
	{
	case EUIBoxValueToDisplay_CHARACTER_HEALTH:
		if (combatCharacter.getCurHealthModifier() == 0)
		{
			return std::to_string(combatCharacter.getCurHealth());
		}
		else if (combatCharacter.getCurHealthModifier() > 0)
		{
			return std::to_string(combatCharacter.getCurHealth()) + ", +" + std::to_string(combatCharacter.getCurHealthModifier());
		}
		else
		{
			return std::to_string(combatCharacter.getCurHealth()) + ", " + std::to_string(combatCharacter.getCurHealthModifier());
		}
	case EUIBoxValueToDisplay_CHARACTER_RAGE:
		return combatCharacter.getIsEnraged() ? "ENRAGED!" : std::to_string(combatCharacter.getCurRage());
	case EUIBoxValueToDisplay_CHARACTER_DEFENSE:
		return std::to_string(combatCharacter.getCurDefense());
	default:
		SDL_assert(false);
		break;
	}
	return "invalid";
}

void MenuDataController::updateUIBoxDisable(TextBox& textBox)
{
	CombatManager& combatManager = mMiniGameWorldData.getStage()->mCombatManager;
	if (textBox.mShow && textBox.mData.mType == EUIBoxType_MINI_GAME_PLAYER_ATTACK_BOX)
	{
		textBox.changeIsDisabled(!combatManager.getFromAllCharacters(textBox.mData.mCombatCharacterIndex)->mCombatMovementManager.getAttacks()[textBox.mData.mAttackNum].canUse());
	}
}

float MenuDataController::updateHealthStatBoxCurTextBoxRatio(const HealthBox& healthBox)
{
	CombatManager& combatManager = mMiniGameWorldData.getStage()->mCombatManager;
	switch (healthBox.mData.mGameStatToDisplay)
	{
	case EUIBoxValueToDisplay_CHARACTER_HEALTH:  return combatManager.getFromAllCharacters(healthBox.mData.mCombatCharacterIndex)->getHealthRatio();
	case EUIBoxValueToDisplay_CHARACTER_RAGE:	 return combatManager.getFromAllCharacters(healthBox.mData.mCombatCharacterIndex)->getRageRatio();
	case EUIBoxValueToDisplay_CHARACTER_DEFENSE: return combatManager.getFromAllCharacters(healthBox.mData.mCombatCharacterIndex)->getDefenseRatio();
	default:
		SDL_assert(false);
		break;
	}
	return -1.0f;
}