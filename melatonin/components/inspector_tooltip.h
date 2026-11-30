#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace melatonin
{
    // Not a juce::TooltipClient, so an app's own TooltipWindow doesn't show a second tip
    class InspectorTooltipClient
    {
    public:
        virtual ~InspectorTooltipClient() = default;

        void setTooltip (const juce::String& newTooltip) { tooltip = newTooltip; }
        const juce::String& getTooltip() const { return tooltip; }

    private:
        juce::String tooltip;
    };

    class InspectorTooltipWindow : public juce::TooltipWindow
    {
    public:
        explicit InspectorTooltipWindow (juce::Component* parent) : juce::TooltipWindow (parent, 600)
        {
            // Tips sit over the bottom of their button and have round corners
            setInterceptsMouseClicks (false, false);
            setOpaque (false);
        }

        juce::String getTipFor (juce::Component& c) override
        {
            auto* client = dynamic_cast<InspectorTooltipClient*> (&c);

            if (client == nullptr
                || !juce::Process::isForegroundProcess()
                || juce::ModifierKeys::getCurrentModifiers().isAnyMouseButtonDown()
                || c.isCurrentlyBlockedByAnotherModalComponent())
                return {};

            return client->getTooltip();
        }

        // JUCE's tooltip timer skips other windows, so a tip would stay up after a quick move into the app
        void mouseMove (const juce::MouseEvent& e) override
        {
            if (isVisible() && e.eventComponent->getPeer() != getPeer())
                hideTip();
        }
    };
}
