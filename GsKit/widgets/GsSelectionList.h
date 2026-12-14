#ifndef GSSELECTIONLIST_H
#define GSSELECTIONLIST_H

#include "GsScrollingFrame.h"

#include "GsScrollingFrame.h"
#include "GsScrollbar.h"


class GsSelectionList : public GsFrame
{
public:

    GsSelectionList(const GsRect<float> &rect);

    void fitWithHeight(const float padding,
                       const float width,
                       const float height) override;

    void updateScrollBar();

    virtual void updateSelection();

    void processLogic() override;

    void processRenderSimple(const GsRect<float> &RectDispCoordFloat);
    void processRenderTTF(const GsRect<float> &RectDispCoordFloat);
    void processRender(const GsRect<float> &RectDispCoordFloat) override;

    virtual bool sendEvent(const std::shared_ptr<CEvent> &evPtr) override;


    virtual void processPointingStateRel(const GsRect<float> &rect) override;

    virtual void setBackgroundColor(const GsColor &color) override;

    GsScrollingFrame &ScrollingFrame()
    {
        return mScrollingFrame;
    }

    /**
     * @brief getStringList
     * @return Returns a full list of entries of the list control
     */
    std::vector<std::string> getStringList();

protected:

    GsScrollingFrame mScrollingFrame;
    GsScrollbar mScrollbar;

    float mMaxScrollY = 0.0f;
    float mMinScrollY = 0.0f;

    std::unique_ptr<CEvent> mConfirmEvent;
    std::unique_ptr<CEvent> mBackEvent;

    std::function <void ()> mConfirmFunction;
    std::function <void ()> mBackFunction;

    // If enabled, the scroll position follows the selected item.
    // (Useful when browsing the list using keys)
    bool mFollowSelectedItem = false;

    // Added: Keen for iOS. Dragging the list with a finger (or the mouse)
    // scrolls it; a drag doesn't select the item it started on.
    bool mDragDown = false;      // the pointer went down on the list
    bool mWasDown = false;       // the pointer was down last frame
    bool mDragging = false;      // ...and has moved far enough to scroll
    float mDragStartY = 0.0f;    // where it went down (screen, 0..1)
    float mDragStartScroll = 0.0f;
};

#endif // GSSELECTIONLIST_H

std::shared_ptr<GsSelectionList> createSelectionListFrom(const GsKit::ptree &node);
