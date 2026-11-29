#pragma once
#include "juce_gui_basics/juce_gui_basics.h"
#include "melatonin_inspector/melatonin/helpers/inspected_root.h"

namespace melatonin
{
    // Unfortunately the DocumentWindow cannot behave as our root component mouse listener
    // without some strange side effects. That's why we are doing the whole lambda dance...
    class OverlayMouseListener : public juce::MouseListener
    {
    public:
        explicit OverlayMouseListener (InspectedRoot& r) : root (r)
        {
        }

        void enable()
        {
            attachment.setAttached (true);
        }

        void disable()
        {
            attachment.setAttached (false);
        }

        void enableDragging (bool enable)
        {
            dragEnabled = enable;
        }

        void mouseEnter (const juce::MouseEvent& event) override
        {
            outlineComponentCallback (event.originalComponent);
        }

        void mouseMove (const juce::MouseEvent& event) override
        {
            if (outlineDistanceCallback && event.mods.isAltDown())
                outlineDistanceCallback (event.originalComponent);
            else
                outlineDistanceCallback (nullptr);
        }

        void mouseUp (const juce::MouseEvent& event) override
        {
            if (event.mods.isLeftButtonDown())
            {
                selectComponentCallback (event.originalComponent);
            }
            isDragging = false;
        }

        void mouseDown (const juce::MouseEvent& event) override
        {
            if (!dragEnabled)
                return;

            if (event.mods.isLeftButtonDown() && event.originalComponent->isMouseOverOrDragging())
            {
                componentStartDraggingCallback (event.originalComponent, event);
            }
        }

        void mouseDrag (const juce::MouseEvent& event) override
        {
            if (!dragEnabled)
                return;

            // takes care of small mouse position drift on selection
            if (event.getDistanceFromDragStart() > 3 && event.originalComponent->isMouseOverOrDragging())
            {
                isDragging = true;
                componentDraggedCallback (event.originalComponent, event);
            }
        }

        void mouseExit (const juce::MouseEvent& event) override
        {
            auto* r = root.get();
            if (r == nullptr)
                return;

            if (event.originalComponent == r)
            {
                // TODO: Sudara is wondering if this callback is needed...
                mouseExitCallback();
            }

            // not sure if there's a better way to ask "is the mouse outside the plugin now?"
            if (!r->contains (event.getEventRelativeTo (r).position))
                outlineComponentCallback (nullptr);
        }

        std::function<void (juce::Component* c)> outlineComponentCallback;
        std::function<void (juce::Component* c)> outlineDistanceCallback;
        std::function<void (juce::Component* c)> selectComponentCallback;
        std::function<void (juce::Component* c, const juce::MouseEvent& e)> componentStartDraggingCallback;
        std::function<void (juce::Component* c, const juce::MouseEvent& e)> componentDraggedCallback;
        std::function<void()> mouseExitCallback;

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OverlayMouseListener)

        InspectedRoot& root;
        InspectedRoot::MouseListenerAttachment attachment { root, *this };
        bool isDragging { false };
        bool dragEnabled { false };
    };
}
