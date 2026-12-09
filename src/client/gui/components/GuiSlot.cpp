#include "client/gui/components/GuiSlot.h"

#include "client/gui/Gui.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiButton.h"
#include "client/renderer/Tessellator.h"

#include "client/Minecraft.h"
#include "platform/GL.h"
#include "client/renderer/RenderEngine.h"
#include "client/GameSettings.h"

#include <chrono>
#include <cmath>

namespace RevisionEngine
{

GuiSlot::GuiSlot(client::Minecraft* minecraft, int width, int height, int top, int bottom, int slotHeight) : mc(minecraft), width(width), height(height), top(top), bottom(bottom), slotHeight(slotHeight), field_35409_k(0), field_35408_l(0), left(0), right(width), scrollUpButtonID(-1), scrollDownButtonID(-1), initialClickY(-2.0f), scrollMultiplier(0.0f), amountScrolled(0.0f), scrollVelocity(0.0f), scrollDragging(false), touchActive(false), touchMoved(false), touchFling(false), touchStartY(0), touchStartScrolled(0.0f), touchVelocity(0.0f), selectedElement(-1), lastClicked(0LL), enableSelectionHighlight(true), hasHeader(false), headerHeight(0)
{
}

int GuiSlot::getScrollBarX() const
{
    return width / 2 + 124;
}

void GuiSlot::setAllowSelectionHighlight(bool flag)
{
    enableSelectionHighlight = flag;
}

void GuiSlot::setHasHeader(bool flag, int headerHeight_)
{
    hasHeader = flag;
    headerHeight = headerHeight_;
    if (!flag)
    {
        headerHeight = 0;
    }
}

int GuiSlot::getSlotIndexFromScreenCoords(int mouseX, int mouseY)
{
    int k = width / 2 - 110;
    int l = width / 2 + 110;
    int i1 = ((mouseY - top - headerHeight) + static_cast<int>(amountScrolled)) - 4;
    int j1 = i1 / slotHeight;
    if (mouseX >= k && mouseX <= l && j1 >= 0 && i1 >= 0 && j1 < getSize())
    {
        return j1;
    }
    return -1;
}

void GuiSlot::registerScrollButtons(int upButtonID, int downButtonID)
{
    scrollUpButtonID = upButtonID;
    scrollDownButtonID = downButtonID;
}

void GuiSlot::bindAmountScrolled()
{
    int i = getContentHeight() - (bottom - top - 4);
    if (i < 0)
    {
        i /= 2;
    }
    if (amountScrolled < 0.0f)
    {
        amountScrolled = 0.0f;
    }
    if (amountScrolled > static_cast<float>(i))
    {
        amountScrolled = static_cast<float>(i);
    }
}

void GuiSlot::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == scrollUpButtonID)
    {
        amountScrolled -= (slotHeight * 2) / 3;
        initialClickY = -2.0f;
        scrollVelocity = 0.0f;
        touchFling = false;
        touchVelocity = 0.0f;
        bindAmountScrolled();
    }
    else if (guibutton->id == scrollDownButtonID)
    {
        amountScrolled += (slotHeight * 2) / 3;
        initialClickY = -2.0f;
        scrollVelocity = 0.0f;
        touchFling = false;
        touchVelocity = 0.0f;
        bindAmountScrolled();
    }
}

int GuiSlot::getContentHeight()
{
    return getSize() * slotHeight + headerHeight;
}

void GuiSlot::drawHeader(int, int, Tessellator*)
{
}

void GuiSlot::scrollBy(float amount)
{
    if (amount == 0.0f)
    {
        return;
    }
    amountScrolled -= amount * static_cast<float>(slotHeight);
    scrollVelocity = 0.0f;
    touchFling = false;
    bindAmountScrolled();
}

void GuiSlot::func_27255_a(int, int)
{
}

void GuiSlot::func_27257_b(int, int)
{
}

void GuiSlot::touchDown(int, int y)
{
    const bool controllerClick = mc != nullptr && mc->isControllerPointerClick();
    if (mc == nullptr || mc->gameSettings == nullptr || (!mc->gameSettings->touchscreen && !controllerClick) || y < top || y > bottom)
    {
        return;
    }
    touchActive = true;
    touchMoved = false;
    touchFling = false;
    touchStartY = y;
    touchStartScrolled = amountScrolled;
    touchVelocity = 0.0f;
    initialClickY = -2.0f; // Do not leave the legacy mouse-drag state armed while a touch gesture owns the list.
    scrollDragging = false;
    scrollVelocity = 0.0f;
}

void GuiSlot::touchDrag(int, int y)
{
    if (!touchActive)
    {
        return;
    }
    if (!touchMoved && std::abs(y - touchStartY) > 5)
    {
        touchMoved = true;
    }
    if (!touchMoved)
    {
        return;
    }
    const float before = amountScrolled;
    amountScrolled = touchStartScrolled - static_cast<float>(y - touchStartY);
    touchVelocity = amountScrolled - before;
    bindAmountScrolled();
}

bool GuiSlot::touchUp(int x, int y)
{
    if (!touchActive)
    {
        return false;
    }
    touchActive = false;
    if (touchMoved)
    {
        touchFling = std::abs(touchVelocity) > 0.01f;
        return false;
    }

    const int slot = getSlotIndexFromScreenCoords(x, y);
    if (slot < 0)
    {
        return false;
    }
    const long long now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    const bool doubleClick = slot == selectedElement && now - lastClicked < 250LL;
    selectedElement = slot;
    lastClicked = now;
    elementClicked(slot, doubleClick);
    return true;
}

void GuiSlot::drawScreen(int mouseX, int mouseY, float)
{
    field_35409_k = mouseX;
    field_35408_l = mouseY;
    drawBackground();
    const bool touchMode = mc->gameSettings->touchscreen;

    // Inertia from a touch drag continues while the finger is lifted.
    if (mc->gameSettings->touchscreen && touchFling && !touchActive)
    {
        amountScrolled += touchVelocity;
        touchVelocity *= 0.75f;
        if (std::abs(touchVelocity) <= 0.01f)
        {
            touchVelocity = 0.0f;
            touchFling = false;
        }
        bindAmountScrolled();
    }
    int k = getSize();
    int scrollBarLeft = getScrollBarX();
    int scrollBarRight = scrollBarLeft + 6;

    if (!touchMode && mc->isMouseButtonDown(0))
    {
        if (initialClickY == -1.0f)
        {
            bool flag = true;
            if (mouseY >= top && mouseY <= bottom)
            {
                int k1 = width / 2 - 110;
                int l1 = width / 2 + 110;
                int j2 = ((mouseY - top - headerHeight) + static_cast<int>(amountScrolled)) - 4;
                int l2 = j2 / slotHeight;
                if (mouseX >= k1 && mouseX <= l1 && l2 >= 0 && j2 >= 0 && l2 < k)
                {
                    bool flag1 = l2 == selectedElement && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count() - lastClicked < 250LL;
                    elementClicked(l2, flag1);
                    selectedElement = l2;
                    lastClicked = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
                }
                else if (mouseX >= k1 && mouseX <= l1 && j2 < 0)
                {
                    func_27255_a(mouseX - k1, ((mouseY - top) + static_cast<int>(amountScrolled)) - 4);
                    flag = false;
                }
                if (mouseX >= scrollBarLeft && mouseX <= scrollBarRight)
                {
                    scrollMultiplier = -1.0f;
                    int j3 = getContentHeight() - (bottom - top - 4);
                    if (j3 < 1)
                    {
                        j3 = 1;
                    }
                    int i4 = static_cast<int>(static_cast<float>((bottom - top) * (bottom - top)) / static_cast<float>(getContentHeight()));
                    if (i4 < 32)
                    {
                        i4 = 32;
                    }
                    if (i4 > bottom - top - 8)
                    {
                        i4 = bottom - top - 8;
                    }
                    scrollMultiplier /= static_cast<float>(bottom - top - i4) / static_cast<float>(j3);
                }
                else
                {
                    scrollMultiplier = 1.0f;
                }
                if (flag)
                {
                    initialClickY = static_cast<float>(mouseY);
                    scrollVelocity = 0.0f;
                    scrollDragging = true;
                }
                else
                {
                    initialClickY = -2.0f;
                    scrollDragging = false;
                }
            }
            else
            {
                initialClickY = -2.0f;
            }
        }
        else if (initialClickY >= 0.0f)
        {
            const float delta = static_cast<float>(mouseY) - initialClickY;
            amountScrolled -= delta * scrollMultiplier;
            // Remember the last drag delta and let it coast after release.
            scrollVelocity = -delta * scrollMultiplier;
            initialClickY = static_cast<float>(mouseY);
        }
    }
    else if (!touchMode)
    {
        // LWJGL Mouse.next()/getEventDWheel() drains the event queue.
        // Our SDL port accumulates the delta per frame via getMouseDWheel().
        // Java: while (!touchscreen && Mouse.next()) — touchscreen mode has no scroll-wheel handling.
        int j1 = mc->getMouseDWheel();
        if (j1 != 0)
        {
            if (j1 > 0)
            {
                j1 = -1;
            }
            else if (j1 < 0)
            {
                j1 = 1;
            }
            amountScrolled += static_cast<float>((j1 * slotHeight) / 2);
            scrollVelocity = 0.0f;
        }
        // Touch inertia is handled above by touchFling/touchVelocity.
        // This branch is reachable only when touchscreen input is off.
        scrollVelocity = 0.0f;
        scrollDragging = false;
        initialClickY = -1.0f;
    }

    bindAmountScrolled();

    glDisable(2896);
    glDisable(2912);
    Tessellator& tessellator = Tessellator::instance;
    const bool consoleBackground = usesConsoleBackground(mc);
    if (!consoleBackground)
    {
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/background.png"));
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        float f1 = 32.0f;
        tessellator.startDrawingQuads();
        tessellator.setColorOpaque_I(0x202020);
        tessellator.addVertexWithUV(left, bottom, 0.0, static_cast<float>(left) / f1, static_cast<float>(bottom + static_cast<int>(amountScrolled)) / f1);
        tessellator.addVertexWithUV(right, bottom, 0.0, static_cast<float>(right) / f1, static_cast<float>(bottom + static_cast<int>(amountScrolled)) / f1);
        tessellator.addVertexWithUV(right, top, 0.0, static_cast<float>(right) / f1, static_cast<float>(top + static_cast<int>(amountScrolled)) / f1);
        tessellator.addVertexWithUV(left, top, 0.0, static_cast<float>(left) / f1, static_cast<float>(top + static_cast<int>(amountScrolled)) / f1);
        tessellator.draw();
    }

    int i2 = width / 2 - 92 - 16;
    int k2 = (top + 4) - static_cast<int>(amountScrolled);
    if (hasHeader)
    {
        drawHeader(i2, k2, &tessellator);
    }

    for (int i3 = 0; i3 < k; i3++)
    {
        int k3 = k2 + i3 * slotHeight + headerHeight;
        int j4 = slotHeight - 4;
        if (k3 > bottom || k3 + j4 < top)
        {
            continue;
        }
        if (enableSelectionHighlight && isSelected(i3))
        {
            int l4 = width / 2 - 110;
            int j5 = width / 2 + 110;
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            glDisable(3553);
            tessellator.startDrawingQuads();
            tessellator.setColorOpaque_I(0x808080);
            tessellator.addVertexWithUV(l4, k3 + j4 + 2, 0.0, 0.0, 1.0);
            tessellator.addVertexWithUV(j5, k3 + j4 + 2, 0.0, 1.0, 1.0);
            tessellator.addVertexWithUV(j5, k3 - 2, 0.0, 1.0, 0.0);
            tessellator.addVertexWithUV(l4, k3 - 2, 0.0, 0.0, 0.0);
            tessellator.setColorOpaque_I(0);
            tessellator.addVertexWithUV(l4 + 1, k3 + j4 + 1, 0.0, 0.0, 1.0);
            tessellator.addVertexWithUV(j5 - 1, k3 + j4 + 1, 0.0, 1.0, 1.0);
            tessellator.addVertexWithUV(j5 - 1, k3 - 1, 0.0, 1.0, 0.0);
            tessellator.addVertexWithUV(l4 + 1, k3 - 1, 0.0, 0.0, 0.0);
            tessellator.draw();
            glEnable(3553);
        }
        drawSlot(i3, i2, k3, j4, &tessellator);
    }

    glDisable(2929);
    int byte0 = 4;
    if (!consoleBackground)
    {
        overlayBackground(0, top, 255, 255);
        overlayBackground(bottom, height, 255, 255);
    }
    glEnable(3042);
    glBlendFunc(770, 771);
    glDisable(3008);
    glShadeModel(7425);
    glDisable(3553);
    if (!consoleBackground)
    {
        tessellator.startDrawingQuads();
        tessellator.setColorRGBA_I(0, 0);
        tessellator.addVertexWithUV(left, top + byte0, 0.0, 0.0, 1.0);
        tessellator.addVertexWithUV(right, top + byte0, 0.0, 1.0, 1.0);
        tessellator.setColorRGBA_I(0, 255);
        tessellator.addVertexWithUV(right, top, 0.0, 1.0, 0.0);
        tessellator.addVertexWithUV(left, top, 0.0, 0.0, 0.0);
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setColorRGBA_I(0, 255);
        tessellator.addVertexWithUV(left, bottom, 0.0, 0.0, 1.0);
        tessellator.addVertexWithUV(right, bottom, 0.0, 1.0, 1.0);
        tessellator.setColorRGBA_I(0, 0);
        tessellator.addVertexWithUV(right, bottom - byte0, 0.0, 1.0, 0.0);
        tessellator.addVertexWithUV(left, bottom - byte0, 0.0, 0.0, 0.0);
        tessellator.draw();
    }

    int l3 = getContentHeight() - (bottom - top - 4);
    if (l3 > 0)
    {
        int k4 = ((bottom - top) * (bottom - top)) / getContentHeight();
        if (k4 < 32)
        {
            k4 = 32;
        }
        if (k4 > bottom - top - 8)
        {
            k4 = bottom - top - 8;
        }
        int i5 = (static_cast<int>(amountScrolled) * (bottom - top - k4)) / l3 + top;
        if (i5 < top)
        {
            i5 = top;
        }
        // Scrollbar track (dark)
        tessellator.startDrawingQuads();
        tessellator.setColorRGBA_I(0, 255);
        tessellator.addVertexWithUV(scrollBarLeft, bottom, 0.0, 0.0, 1.0);
        tessellator.addVertexWithUV(scrollBarRight, bottom, 0.0, 1.0, 1.0);
        tessellator.addVertexWithUV(scrollBarRight, top, 0.0, 1.0, 0.0);
        tessellator.addVertexWithUV(scrollBarLeft, top, 0.0, 0.0, 0.0);
        tessellator.draw();
        // Scrollbar thumb (gray)
        tessellator.startDrawingQuads();
        tessellator.setColorRGBA_I(0x808080, 255);
        tessellator.addVertexWithUV(scrollBarLeft, i5 + k4, 0.0, 0.0, 1.0);
        tessellator.addVertexWithUV(scrollBarRight, i5 + k4, 0.0, 1.0, 1.0);
        tessellator.addVertexWithUV(scrollBarRight, i5, 0.0, 1.0, 0.0);
        tessellator.addVertexWithUV(scrollBarLeft, i5, 0.0, 0.0, 0.0);
        tessellator.draw();
        // Scrollbar thumb highlight
        tessellator.startDrawingQuads();
        tessellator.setColorRGBA_I(0xc0c0c0, 255);
        tessellator.addVertexWithUV(scrollBarLeft, (i5 + k4) - 1, 0.0, 0.0, 1.0);
        tessellator.addVertexWithUV(scrollBarRight - 1, (i5 + k4) - 1, 0.0, 1.0, 1.0);
        tessellator.addVertexWithUV(scrollBarRight - 1, i5, 0.0, 1.0, 0.0);
        tessellator.addVertexWithUV(scrollBarLeft, i5, 0.0, 0.0, 0.0);
        tessellator.draw();
    }

    func_27257_b(mouseX, mouseY);

    glEnable(3553);
    glShadeModel(7424);
    glEnable(3008);
    glDisable(3042);
}

void GuiSlot::overlayBackground(int yTop, int yBottom, int alphaTop, int alphaBottom)
{
    Tessellator& tessellator = Tessellator::instance;
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/background.png"));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    float f = 32.0f;
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_I(0x404040, alphaBottom);
    tessellator.addVertexWithUV(0.0, yBottom, 0.0, 0.0, static_cast<float>(yBottom) / f);
    tessellator.addVertexWithUV(width, yBottom, 0.0, static_cast<float>(width) / f, static_cast<float>(yBottom) / f);
    tessellator.setColorRGBA_I(0x404040, alphaTop);
    tessellator.addVertexWithUV(width, yTop, 0.0, static_cast<float>(width) / f, static_cast<float>(yTop) / f);
    tessellator.addVertexWithUV(0.0, yTop, 0.0, 0.0, static_cast<float>(yTop) / f);
    tessellator.draw();
}

} // namespace RevisionEngine

