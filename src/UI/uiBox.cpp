#include "uiBox.h"

UIBox::UIBox(const UIBoxData data) : mData(data) { mClassType = EUIClass_BOX; }

UIBox::~UIBox() { mpCurHitbox = nullptr; }

Hitbox& UIBox::getHitbox() { return *mpCurHitbox; }

// cropbox is the whole hitbox
Hitbox& UIBox::getCropbox() { return *mpCurHitbox; }

bool UIBox::isActive() { return mShow; }
