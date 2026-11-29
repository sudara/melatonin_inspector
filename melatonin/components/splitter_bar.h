#pragma once

#include "../helpers/colors.h"
#include "inspector_tooltip.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace melatonin
{
    // A thin vertical handle that resizes the tree/main-column split.
    // The actual layout logic stays in InspectorComponent via these callbacks.
    class SplitterBar : public juce::Component,
                        public InspectorTooltipClient
    {
    public:
        SplitterBar()
        {
            setOpaque (true);
            setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
            setRepaintsOnMouseActivity (true);
            setTooltip ("Drag to resize the component tree");
        }

        // Returns the current width of the component being resized.
        std::function<int()> getTargetWidth;

        // Called with the requested new width while dragging.
        std::function<void (int)> setTargetWidth;

        std::function<void()> onDragEnd;

        int headerHeight = 0;

        void paint (juce::Graphics& g) override
        {
            auto bounds = getLocalBounds();
            g.setColour (colors::headerBackground);
            g.fillRect (bounds.removeFromTop (headerHeight));
            g.setColour (colors::panelBackgroundDarker);
            g.fillRect (bounds);

            if (isMouseOverOrDragging())
            {
                g.setColour (isMouseButtonDown() ? colors::highlight : colors::disclosure);
                g.fillRect (getLocalBounds().withWidth (1).withX (getWidth() / 2));
            }
        }

        void mouseDown (const juce::MouseEvent& e) override
        {
            dragStartScreenX = e.getScreenX();
            dragStartWidth = getTargetWidth != nullptr ? getTargetWidth() : 0;
        }

        void mouseDrag (const juce::MouseEvent& e) override
        {
            if (setTargetWidth != nullptr)
                setTargetWidth (dragStartWidth - (e.getScreenX() - dragStartScreenX));
        }

        void mouseUp (const juce::MouseEvent&) override
        {
            if (onDragEnd != nullptr)
                onDragEnd();
        }

    private:
        int dragStartScreenX = 0;
        int dragStartWidth = 0;
    };
}
