#pragma once

#include "helpers/colors.h"
#include "juce_gui_extra/juce_gui_extra.h"

namespace melatonin
{

    class InspectorLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        InspectorLookAndFeel()
        {
            // often the app overrides this
            setColour (juce::Label::outlineWhenEditingColourId, colors::highlight);

            setColour (juce::Label::textColourId, colors::label);
            setColour (juce::TextEditor::textColourId, colors::label);
            setColour (juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
            setColour (juce::TextEditor::highlightColourId, colors::highlightedText);
            setColour (juce::CaretComponent::caretColourId, colors::caret);

            setColour (juce::ToggleButton::ColourIds::textColourId, colors::text);
            setColour (juce::ToggleButton::ColourIds::tickDisabledColourId, colors::text);
            setColour (juce::ToggleButton::ColourIds::tickColourId, colors::highlight);

            setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
            setColour (juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);

            setColour (juce::PropertyComponent::backgroundColourId, juce::Colours::transparentBlack);
            setColour (juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);

            setColour (juce::TextPropertyComponent::backgroundColourId, juce::Colours::transparentBlack);
            setColour (juce::TextPropertyComponent::outlineColourId, juce::Colours::transparentBlack);
            setColour (juce::TextPropertyComponent::textColourId, colors::propertyValue);
            setColour (juce::PropertyComponent::ColourIds::labelTextColourId, colors::propertyName);

            setColour (juce::BooleanPropertyComponent::backgroundColourId, juce::Colours::transparentBlack);
            setColour (juce::BooleanPropertyComponent::outlineColourId, juce::Colours::transparentBlack);

            // this is transparent so that we can paint it in our item
            setColour (juce::TreeView::ColourIds::selectedItemBackgroundColourId, colors::black.withAlpha (0.0f));
            setColour (juce::TreeView::ColourIds::backgroundColourId, juce::Colours::transparentBlack);

            setColour (juce::TooltipWindow::backgroundColourId, colors::panelBackgroundLighter);
            setColour (juce::TooltipWindow::textColourId, colors::propertyValue);
            setColour (juce::TooltipWindow::outlineColourId, colors::iconOff);

            // ColourSelector sliders
            setColour (juce::ColourSelector::backgroundColourId, colors::treeBackgroundDarker);
            setColour (juce::ColourSelector::labelTextColourId, colors::label);

            setColour (juce::Slider::backgroundColourId, colors::treeBackgroundDarker);
            setColour (juce::Slider::thumbColourId, colors::boxModelBoundingBox);
            setColour (juce::Slider::trackColourId, colors::boxModelBoundingBox.withAlpha (0.2f));
            setColour (juce::TextEditor::highlightColourId, colors::highlightedText);
            setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
            setColour (juce::Slider::textBoxHighlightColourId, colors::highlightedText);
            setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        }

        // we don't want our resizer in the overlay to have a fugly border
        void drawResizableFrame (juce::Graphics& g, int w, int h, const juce::BorderSize<int>& border) override
        {
            ignoreUnused (g, w, h, border);
        }

        // For some reason this is actually *needed* which is strange.
        // But we want to adjust the color and size of triangles anyway
        void drawTreeviewPlusMinusBox (juce::Graphics& g, const juce::Rectangle<float>& area, juce::Colour /*backgroundColour*/, bool isOpen, bool /*isMouseOver*/) override
        {
            auto tickBounds = area;

            // root component is larger than 28 because of top padding
            tickBounds = tickBounds.removeFromBottom (28);
            tickBounds.reduce (0, 2);
            auto boxSize = juce::jmin (tickBounds.getHeight(), tickBounds.getWidth());

            juce::Path p;
            p.addTriangle (tickBounds.getX() + 1, tickBounds.getY() + boxSize * 0.5f, tickBounds.getX() + boxSize + 1, tickBounds.getY() + boxSize * 0.5f, tickBounds.getX() + boxSize * 0.5f + 1, tickBounds.getY() + boxSize + boxSize * 0.25f);

            g.setColour (colors::treeViewMinusPlusColor);

            auto transform = juce::AffineTransform::rotation (!isOpen ? juce::degreesToRadians (270.0f) : 0,
                tickBounds.getCentreX(),
                tickBounds.getCentreY());

            // nothing in JUCE's widget library is properly aligned...
            transform = transform.translated (0, 2.0f);

            g.fillPath (p, transform);
        }

        // more friendly scrolling
        int getDefaultScrollbarWidth() override
        {
            return 20;
        }

        // don't use the target app's font
        juce::Font getLabelFont (juce::Label& label) override
        {
            return getInspectorFont (label.getFont().getHeight(), label.getFont().getStyleFlags());
        }

        // oh i dream of css resets...
        juce::BorderSize<int> getLabelBorderSize (juce::Label&) override
        {
            return juce::BorderSize<int> (0);
        }

        // boolean properties and the main "enable inspector" checkbox
        void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool /*shouldDrawButtonAsHighlighted*/, bool /*shouldDrawButtonAsDown*/) override
        {
            float toggleWidth = 14;
            float leftPadding = 2;

            juce::Rectangle<float> bounds (leftPadding, (float) button.getHeight() / 2 - toggleWidth / 2.f, toggleWidth, toggleWidth);

            if (button.getToggleState())
            {
                g.setColour (colors::highlight);
                g.fillRoundedRectangle (bounds, 1.5f);
            }
            else
            {
                g.setColour (colors::text);
                g.drawRoundedRectangle (bounds, 1, 1.5f);
            }

            if (button.getToggleState())
            {
                juce::Path tickPath;
                tickPath.startNewSubPath (bounds.getX() + 3.5f, bounds.getCentreY() + 1.0f);
                tickPath.lineTo (bounds.getCentreX() - 1.0f, bounds.getBottom() - 4.0f);
                tickPath.lineTo (bounds.getRight() - 3.5f, bounds.getY() + 4.0f);

                g.setColour (colors::checkboxCheck);
                g.strokePath (tickPath, juce::PathStrokeType (2.0f, juce::PathStrokeType::mitered, juce::PathStrokeType::rounded));
            }

            g.setColour (button.findColour (button.getToggleState() ? juce::TextButton::textColourOnId : juce::TextButton::textColourOffId));

            g.setFont (g.getCurrentFont().withPointHeight (13));

            g.drawText (button.getButtonText(),
                button.getLocalBounds().withTrimmedLeft (juce::roundToInt (toggleWidth) + (int) leftPadding + 12).withTrimmedRight (2),
                juce::Justification::centredLeft,
                false);
        }

        void drawPropertyComponentLabel (juce::Graphics& g, int, int, juce::PropertyComponent& component) override
        {
            g.setColour (component.findColour (juce::PropertyComponent::labelTextColourId)
                             .withMultipliedAlpha (component.isEnabled() ? 1.0f : 0.6f));

            g.setFont (g.getCurrentFont().withPointHeight (13));

            auto r = getPropertyComponentContentPosition (component);

            g.drawText (component.getName(),
                3,
                r.getY(),
                r.getX() - 5,
                r.getHeight(),
                juce::Justification::centredLeft,
                true);

            if (component.getProperties().getWithDefault ("isUserProperty", false))
            {
                auto textWidth = getStringWidth (g.getCurrentFont(), component.getName());
                auto tagBounds = juce::Rectangle<float> (3 + textWidth + 3, 7, 40, 14).toFloat();
                g.setColour (colors::panelBackgroundDarker);
                g.fillRoundedRectangle (tagBounds, 3);
                g.setColour (colors::highlight);
                g.setFont (g.getCurrentFont().withPointHeight (9));
                g.drawText ("PROPS", tagBounds, juce::Justification::centred, false);
            }
        }

        void drawTextEditorOutline (juce::Graphics& g, int width, int height, juce::TextEditor& textEditor) override
        {
            if (dynamic_cast<juce::AlertWindow*> (textEditor.getParentComponent()) == nullptr)
            {
                if (textEditor.isEnabled())
                {
                    juce::Rectangle<int> b { 0, 0, width, height };
                    if (textEditor.hasKeyboardFocus (true) && !textEditor.isReadOnly())
                    {
                        g.setColour (textEditor.findColour (juce::TextEditor::focusedOutlineColourId));
                        g.drawRoundedRectangle (b.reduced (1).toFloat(), 0, 1);
                    }
                    else
                    {
                        g.setColour (textEditor.findColour (juce::TextEditor::outlineColourId));
                        g.drawRoundedRectangle (b.reduced (1).toFloat(), 0, 1);
                    }
                }
            }
        }

        void drawScrollbar (juce::Graphics& g, juce::ScrollBar&, int x, int y, int /*width*/, int /*height*/, bool isScrollbarVertical, int thumbStartPosition, int thumbSize, bool, bool) override
        {
            g.fillAll (colors::scrollbarBackground);

            juce::Rectangle<int> thumbBounds;
            if (isScrollbarVertical)
                thumbBounds = juce::Rectangle<int> (x + 5, thumbStartPosition, 10, thumbSize);
            else
                thumbBounds = juce::Rectangle<int> (thumbStartPosition, y + 5, thumbSize, 10);

            g.setColour (colors::scrollbar);
            g.fillRoundedRectangle (thumbBounds.toFloat(), 2);
        }

        void drawCallOutBoxBackground (juce::CallOutBox& box, juce::Graphics& g, const juce::Path& path, juce::Image& cachedImage) override
        {
            if (cachedImage.isNull())
            {
                cachedImage = { juce::Image::ARGB, box.getWidth(), box.getHeight(), true };
                juce::Graphics g2 (cachedImage);

                juce::DropShadow (colors::highlight.withAlpha (0.3f), 12, { 0, 2 }).drawForPath (g2, path);
            }

            g.setColour (colors::black);
            g.drawImageAt (cachedImage, 0, 0);

            g.setColour (colors::treeBackgroundDarker);
            g.fillPath (path);

            g.setColour (colors::highlight.withAlpha (0.7f));
            g.strokePath (path, juce::PathStrokeType (2.0f));
        }

        juce::Rectangle<int> getTooltipBounds (const juce::String& text, juce::Point<int> pos, juce::Rectangle<int> parentArea) override
        {
            auto layout = layoutTooltip (text, juce::Colours::black);
            auto bounds = juce::Rectangle<int> ((int) std::ceil (layout.getWidth()) + tooltipPaddingX * 2,
                (int) std::ceil (layout.getHeight()) + tooltipPaddingY * 2);

            // JUCE only passes the mouse position, so find the hovered icon ourselves
            auto mouse = juce::Desktop::getInstance().getMainMouseSource();
            auto* hovered = mouse.getComponentUnderMouse();

            // A tip centred under a tall thing like the splitter would land far from the mouse
            if (hovered == nullptr || hovered->getHeight() > 48)
                return bounds.withPosition (pos.x > parentArea.getCentreX() ? pos.x - (bounds.getWidth() + 12) : pos.x + 24,
                                 pos.y > parentArea.getCentreY() ? pos.y - (bounds.getHeight() + 6) : pos.y + 6)
                    .constrainedWithin (parentArea);

            auto icon = hovered->getScreenBounds() + (pos - mouse.getScreenPosition().roundToInt());

            // Header buttons are 48px tall but their icons are about 24px, so measure from the middle
            auto iconBottom = juce::jmin (icon.getBottom(), icon.getCentreY() + 12);

            return bounds.withCentre ({ icon.getCentreX(), 0 })
                .withY (iconBottom + 4)
                .constrainedWithin (parentArea);
        }

        void drawTooltip (juce::Graphics& g, const juce::String& text, int width, int height) override
        {
            auto bounds = juce::Rectangle<int> (width, height).toFloat();

            g.setColour (findColour (juce::TooltipWindow::backgroundColourId));
            g.fillRoundedRectangle (bounds, 4.0f);

            g.setColour (findColour (juce::TooltipWindow::outlineColourId));
            g.drawRoundedRectangle (bounds.reduced (0.5f), 4.0f, 1.0f);

            layoutTooltip (text, findColour (juce::TooltipWindow::textColourId))
                .draw (g, bounds.reduced ((float) tooltipPaddingX, (float) tooltipPaddingY));
        }

        static juce::Font getInspectorFont(float fontHeight, int styleFlags) {
            static juce::String inspectorFont;
            if (inspectorFont.isEmpty ()) {
               #if JUCE_MAJOR_VERSION >= 8
                juce::Font testFont = juce::FontOptions { "Verdana", 12, juce::Font::FontStyleFlags::plain };
               #else
                juce::Font testFont = { "Verdana", 12, juce::Font::FontStyleFlags::plain };
               #endif
                if (juce::Typeface::createSystemTypefaceFor (testFont)) {
                    inspectorFont = "Verdana";
                } else {
                    inspectorFont = juce::Font::getDefaultSansSerifFontName ();
                }
            }
           #if JUCE_MAJOR_VERSION >= 8
            return juce::FontOptions { inspectorFont, fontHeight, styleFlags };
           #else
            return { inspectorFont, fontHeight, styleFlags };
           #endif

        }

        static float getStringWidth (const juce::Font& font, const juce::String& text)
        {
#if JUCE_MAJOR_VERSION >= 9 || (JUCE_MAJOR_VERSION == 8 && JUCE_BUILDNUMBER >= 2)
            return juce::GlyphArrangement::getStringWidth (font, text);
#else
            return font.getStringWidthFloat (text);
#endif
        }

    private:
        static constexpr int tooltipPaddingX = 10;
        static constexpr int tooltipPaddingY = 7;

        static juce::TextLayout layoutTooltip (const juce::String& text, juce::Colour colour)
        {
            juce::AttributedString s;
            s.setWordWrap (juce::AttributedString::WordWrap::byWord);
            s.setJustification (juce::Justification::topLeft);
            s.setLineSpacing (3.0f);
            s.append (text, getInspectorFont (13.0f, juce::Font::plain), colour);

            juce::TextLayout layout;
            layout.createLayoutWithBalancedLineLengths (s, 260.0f);
            return layout;
        }
    };
}
