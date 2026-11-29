#pragma once

#include "melatonin_inspector/melatonin/components/fps_meter.h"

namespace melatonin
{
    class Overlay;

    class ComponentTreeViewItem
        : public juce::TreeViewItem,
          public juce::ComponentListener
    {
    public:
        bool hasTabbedComponent = false;

        explicit ComponentTreeViewItem (juce::Component* c,
            std::function<void (juce::Component* c)> outline,
            std::function<void (juce::Component* c)> select)
            : outlineComponentCallback (outline), selectComponentCallback (select), component (c)
        {
            auto tabs = dynamic_cast<juce::TabbedComponent*> (c);
            hasTabbedComponent = tabs != nullptr;
            addItemsForChildComponents();

            setDrawsInLeftMargin (true);

            // Without this, getItemWidth cuts the selection highlight off after the text
            setDrawsInRightMargin (true);

            // Make our tree self-aware
            component->addComponentListener (this);

            tabBar = findTabBar (tabs);
            if (tabBar)
                tabBar->addComponentListener (this);
        }

        ~ComponentTreeViewItem() override
        {
            // The component can be deleted before this tree view item
            if (component)
                component->removeComponentListener (this);
            if (tabBar)
                tabBar->removeComponentListener (this);
        }

        static juce::Path getKeyboardIcon()
        {
            static juce::Path p = [] {
                static const unsigned char pathData[] = { 110, 109, 0, 0, 128, 66, 0, 0, 128, 66, 98, 154, 153, 229, 65, 0, 0, 128, 66, 0, 0, 0, 0, 102, 102, 185, 66, 0, 0, 0, 0, 0, 0, 0, 67, 108, 0, 0, 0, 0, 0, 0, 192, 67, 98, 0, 0, 0, 0, 102, 166, 209, 67, 154, 153, 229, 65, 0, 0, 224, 67, 0, 0, 128, 66, 0, 0, 224, 67, 108, 0, 0, 0, 68, 0, 0, 224, 67, 98, 51, 211, 8, 68, 0, 0, 224, 67, 0, 0, 16, 68, 102, 166, 209, 67, 0, 0, 16, 68, 0, 0, 192, 67, 108, 0, 0, 16, 68, 0, 0, 0, 67, 98, 0, 0, 16, 68, 102, 102, 185, 66, 51, 211, 8, 68, 0, 0, 128, 66, 0, 0, 0, 68, 0, 0, 128, 66, 108, 0, 0, 128, 66, 0, 0, 128, 66, 99, 109, 0, 0, 160, 66, 0, 0, 0, 67, 108, 0, 0, 224, 66, 0, 0, 0, 67, 98, 154, 153, 241, 66, 0, 0, 0, 67, 0, 0, 0, 67, 51, 51, 7, 67, 0, 0, 0, 67, 0, 0, 16, 67, 108, 0, 0, 0, 67, 0, 0, 48, 67, 98, 0, 0, 0, 67, 205, 204, 56, 67, 154, 153, 241, 66, 0, 0, 64, 67, 0, 0, 224, 66, 0, 0, 64, 67, 108, 0, 0, 160, 66, 0, 0, 64, 67, 98, 102, 102, 142, 66, 0, 0, 64, 67, 0, 0, 128, 66, 205, 204, 56, 67, 0, 0, 128, 66, 0, 0, 48, 67, 108, 0, 0, 128, 66, 0, 0, 16, 67, 98, 0, 0, 128, 66, 51, 51, 7, 67, 102, 102, 142, 66, 0, 0, 0, 67, 0, 0, 160, 66, 0, 0, 0, 67, 99, 109, 0, 0, 128, 66, 0, 0, 112, 67, 98, 0, 0, 128, 66, 51, 51, 103, 67, 102, 102, 142, 66, 0, 0, 96, 67, 0, 0, 160, 66, 0, 0, 96, 67, 108, 0, 0, 224, 66, 0, 0, 96, 67, 98, 154, 153, 241, 66, 0, 0, 96, 67, 0, 0, 0, 67, 51, 51, 103, 67, 0, 0, 0, 67, 0, 0, 112, 67, 108, 0, 0, 0, 67, 0, 0, 136, 67, 98, 0, 0, 0, 67, 102, 102, 140, 67, 154, 153, 241, 66, 0, 0, 144, 67, 0, 0, 224, 66, 0, 0, 144, 67, 108, 0, 0, 160, 66, 0, 0, 144, 67, 98, 102, 102, 142, 66, 0, 0, 144, 67, 0, 0, 128, 66, 102, 102, 140, 67, 0, 0, 128, 66, 0, 0, 136, 67, 108, 0, 0, 128, 66, 0, 0, 112, 67, 99, 109, 0, 0, 160, 66, 0, 0, 160, 67, 108, 0, 0, 224, 66, 0, 0, 160, 67, 98, 154, 153, 241, 66, 0, 0, 160, 67, 0, 0, 0, 67, 154, 153, 163, 67, 0, 0, 0, 67, 0, 0, 168, 67, 108, 0, 0, 0, 67, 0, 0, 184, 67, 98, 0, 0, 0, 67, 102, 102, 188, 67, 154, 153, 241, 66, 0, 0, 192, 67, 0, 0, 224, 66, 0, 0, 192, 67, 108, 0, 0, 160, 66, 0, 0, 192, 67, 98, 102, 102, 142, 66, 0, 0, 192, 67, 0, 0, 128, 66, 102, 102, 188, 67, 0, 0, 128, 66, 0, 0, 184, 67, 108, 0, 0, 128, 66, 0, 0, 168, 67, 98, 0, 0, 128, 66, 154, 153, 163, 67, 102, 102, 142, 66, 0, 0, 160, 67, 0, 0, 160, 66, 0, 0, 160, 67, 99, 109, 0, 0, 32, 67, 0, 0, 16, 67, 98, 0, 0, 32, 67, 51, 51, 7, 67, 51, 51, 39, 67, 0, 0, 0, 67, 0, 0, 48, 67, 0, 0, 0, 67, 108, 0, 0, 80, 67, 0, 0, 0, 67, 98, 205, 204, 88, 67, 0, 0, 0, 67, 0, 0, 96, 67, 51, 51, 7, 67, 0, 0, 96, 67, 0, 0, 16, 67, 108, 0, 0, 96, 67, 0, 0, 48, 67, 98, 0, 0, 96, 67, 205, 204, 56, 67, 205, 204, 88, 67, 0, 0, 64, 67, 0, 0, 80, 67, 0, 0, 64, 67, 108, 0, 0, 48, 67, 0, 0, 64, 67, 98, 51, 51, 39, 67, 0, 0, 64, 67, 0, 0, 32, 67, 205, 204, 56, 67, 0, 0, 32, 67, 0, 0, 48, 67, 108, 0, 0, 32, 67, 0, 0, 16, 67, 99, 109, 0, 0, 48, 67, 0, 0, 96, 67, 108, 0, 0, 80, 67, 0, 0, 96, 67, 98, 205, 204, 88, 67, 0, 0, 96, 67, 0, 0, 96, 67, 51, 51, 103, 67, 0, 0, 96, 67, 0, 0, 112, 67, 108, 0, 0, 96, 67, 0, 0, 136, 67, 98, 0, 0, 96, 67, 102, 102, 140, 67, 205, 204, 88, 67, 0, 0, 144, 67, 0, 0, 80, 67, 0, 0, 144, 67, 108, 0, 0, 48, 67, 0, 0, 144, 67, 98, 51, 51, 39, 67, 0, 0, 144, 67, 0, 0, 32, 67, 102, 102, 140, 67, 0, 0, 32, 67, 0, 0, 136, 67, 108, 0, 0, 32, 67, 0, 0, 112, 67, 98, 0, 0, 32, 67, 51, 51, 103, 67, 51, 51, 39, 67, 0, 0, 96, 67, 0, 0, 48, 67, 0, 0, 96, 67, 99, 109, 0, 0, 32, 67, 0, 0, 168, 67, 98, 0, 0, 32, 67, 154, 153, 163, 67, 51, 51, 39, 67, 0, 0, 160, 67, 0, 0, 48, 67, 0, 0, 160, 67, 108, 0, 0, 200, 67, 0, 0, 160, 67, 98, 102, 102, 204, 67, 0, 0, 160, 67, 0, 0, 208, 67, 154, 153, 163, 67, 0, 0, 208, 67, 0, 0, 168, 67, 108, 0, 0, 208, 67, 0, 0, 184, 67, 98, 0, 0, 208, 67, 102, 102, 188, 67, 102, 102, 204, 67, 0, 0, 192, 67, 0, 0, 200, 67, 0, 0, 192, 67, 108, 0, 0, 48, 67, 0, 0, 192, 67, 98, 51, 51, 39, 67, 0, 0, 192, 67, 0, 0, 32, 67, 102, 102, 188, 67, 0, 0, 32, 67, 0, 0, 184, 67, 108, 0, 0, 32, 67, 0, 0, 168, 67, 99, 109, 0, 0, 136, 67, 0, 0, 0, 67, 108, 0, 0, 152, 67, 0, 0, 0, 67, 98, 102, 102, 156, 67, 0, 0, 0, 67, 0, 0, 160, 67, 51, 51, 7, 67, 0, 0, 160, 67, 0, 0, 16, 67, 108, 0, 0, 160, 67, 0, 0, 48, 67, 98, 0, 0, 160, 67, 205, 204, 56, 67, 102, 102, 156, 67, 0, 0, 64, 67, 0, 0, 152, 67, 0, 0, 64, 67, 108, 0, 0, 136, 67, 0, 0, 64, 67, 98, 154, 153, 131, 67, 0, 0, 64, 67, 0, 0, 128, 67, 205, 204, 56, 67, 0, 0, 128, 67, 0, 0, 48, 67, 108, 0, 0, 128, 67, 0, 0, 16, 67, 98, 0, 0, 128, 67, 51, 51, 7, 67, 154, 153, 131, 67, 0, 0, 0, 67, 0, 0, 136, 67, 0, 0, 0, 67, 99, 109, 0, 0, 128, 67, 0, 0, 112, 67, 98, 0, 0, 128, 67, 51, 51, 103, 67, 154, 153, 131, 67, 0, 0, 96, 67, 0, 0, 136, 67, 0, 0, 96, 67, 108, 0, 0, 152, 67, 0, 0, 96, 67, 98, 102, 102, 156, 67, 0, 0, 96, 67, 0, 0, 160, 67, 51, 51, 103, 67, 0, 0, 160, 67, 0, 0, 112, 67, 108, 0, 0, 160, 67, 0, 0, 136, 67, 98, 0, 0, 160, 67, 102, 102, 140, 67, 102, 102, 156, 67, 0, 0, 144, 67, 0, 0, 152, 67, 0, 0, 144, 67, 108, 0, 0, 136, 67, 0, 0, 144, 67, 98, 154, 153, 131, 67, 0, 0, 144, 67, 0, 0, 128, 67, 102, 102, 140, 67, 0, 0, 128, 67, 0, 0, 136, 67, 108, 0, 0, 128, 67, 0, 0, 112, 67, 99, 109, 0, 0, 184, 67, 0, 0, 0, 67, 108, 0, 0, 200, 67, 0, 0, 0, 67, 98, 102, 102, 204, 67, 0, 0, 0, 67, 0, 0, 208, 67, 51, 51, 7, 67, 0, 0, 208, 67, 0, 0, 16, 67, 108, 0, 0, 208, 67, 0, 0, 48, 67, 98, 0, 0, 208, 67, 205, 204, 56, 67, 102, 102, 204, 67, 0, 0, 64, 67, 0, 0, 200, 67, 0, 0, 64, 67, 108, 0, 0, 184, 67, 0, 0, 64, 67, 98, 154, 153, 179, 67, 0, 0, 64, 67, 0, 0, 176, 67, 205, 204, 56, 67, 0, 0, 176, 67, 0, 0, 48, 67, 108, 0, 0, 176, 67, 0, 0, 16, 67, 98, 0, 0, 176, 67, 51, 51, 7, 67, 154, 153, 179, 67, 0, 0, 0, 67, 0, 0, 184, 67, 0, 0, 0, 67, 99, 109, 0, 0, 176, 67, 0, 0, 112, 67, 98, 0, 0, 176, 67, 51, 51, 103, 67, 154, 153, 179, 67, 0, 0, 96, 67, 0, 0, 184, 67, 0, 0, 96, 67, 108, 0, 0, 200, 67, 0, 0, 96, 67, 98, 102, 102, 204, 67, 0, 0, 96, 67, 0, 0, 208, 67, 51, 51, 103, 67, 0, 0, 208, 67, 0, 0, 112, 67, 108, 0, 0, 208, 67, 0, 0, 136, 67, 98, 0, 0, 208, 67, 102, 102, 140, 67, 102, 102, 204, 67, 0, 0, 144, 67, 0, 0, 200, 67, 0, 0, 144, 67, 108, 0, 0, 184, 67, 0, 0, 144, 67, 98, 154, 153, 179, 67, 0, 0, 144, 67, 0, 0, 176, 67, 102, 102, 140, 67, 0, 0, 176, 67, 0, 0, 136, 67, 108, 0, 0, 176, 67, 0, 0, 112, 67, 99, 109, 0, 0, 232, 67, 0, 0, 0, 67, 108, 0, 0, 248, 67, 0, 0, 0, 67, 98, 102, 102, 252, 67, 0, 0, 0, 67, 0, 0, 0, 68, 51, 51, 7, 67, 0, 0, 0, 68, 0, 0, 16, 67, 108, 0, 0, 0, 68, 0, 0, 48, 67, 98, 0, 0, 0, 68, 205, 204, 56, 67, 102, 102, 252, 67, 0, 0, 64, 67, 0, 0, 248, 67, 0, 0, 64, 67, 108, 0, 0, 232, 67, 0, 0, 64, 67, 98, 154, 153, 227, 67, 0, 0, 64, 67, 0, 0, 224, 67, 205, 204, 56, 67, 0, 0, 224, 67, 0, 0, 48, 67, 108, 0, 0, 224, 67, 0, 0, 16, 67, 98, 0, 0, 224, 67, 51, 51, 7, 67, 154, 153, 227, 67, 0, 0, 0, 67, 0, 0, 232, 67, 0, 0, 0, 67, 99, 109, 0, 0, 224, 67, 0, 0, 112, 67, 98, 0, 0, 224, 67, 51, 51, 103, 67, 154, 153, 227, 67, 0, 0, 96, 67, 0, 0, 232, 67, 0, 0, 96, 67, 108, 0, 0, 248, 67, 0, 0, 96, 67, 98, 102, 102, 252, 67, 0, 0, 96, 67, 0, 0, 0, 68, 51, 51, 103, 67, 0, 0, 0, 68, 0, 0, 112, 67, 108, 0, 0, 0, 68, 0, 0, 136, 67, 98, 0, 0, 0, 68, 102, 102, 140, 67, 102, 102, 252, 67, 0, 0, 144, 67, 0, 0, 248, 67, 0, 0, 144, 67, 108, 0, 0, 232, 67, 0, 0, 144, 67, 98, 154, 153, 227, 67, 0, 0, 144, 67, 0, 0, 224, 67, 102, 102, 140, 67, 0, 0, 224, 67, 0, 0, 136, 67, 108, 0, 0, 224, 67, 0, 0, 112, 67, 99, 109, 0, 0, 232, 67, 0, 0, 160, 67, 108, 0, 0, 248, 67, 0, 0, 160, 67, 98, 102, 102, 252, 67, 0, 0, 160, 67, 0, 0, 0, 68, 154, 153, 163, 67, 0, 0, 0, 68, 0, 0, 168, 67, 108, 0, 0, 0, 68, 0, 0, 184, 67, 98, 0, 0, 0, 68, 102, 102, 188, 67, 102, 102, 252, 67, 0, 0, 192, 67, 0, 0, 248, 67, 0, 0, 192, 67, 108, 0, 0, 232, 67, 0, 0, 192, 67, 98, 154, 153, 227, 67, 0, 0, 192, 67, 0, 0, 224, 67, 102, 102, 188, 67, 0, 0, 224, 67, 0, 0, 184, 67, 108, 0, 0, 224, 67, 0, 0, 168, 67, 98, 0, 0, 224, 67, 154, 153, 163, 67, 154, 153, 227, 67, 0, 0, 160, 67, 0, 0, 232, 67, 0, 0, 160, 67, 99, 101, 0, 0 };

                juce::Path path;
                path.loadPathFromData (pathData, sizeof (pathData));
                return path;
            }();

            return p;
        }

        bool mightContainSubItems() override
        {
            return component != nullptr && (component->getNumChildComponents() > 0);
        }

        // naive but functional...
        void openTreeAndSelect (juce::Component* target)
        {
            TRACE_COMPONENT();

            // don't let us select something already selected
            if (component == target && !isSelected())
            {
                forceSelectAndOpen (juce::dontSendNotification);
            }
            else if (component != nullptr && component->isParentOf (target))
            {
                jassert (target);
                setOpen (true);
                // recursively open up tree to get at target
                for (int i = 0; i < getNumSubItems(); ++i)
                {
                    dynamic_cast<ComponentTreeViewItem*> (getSubItem (i))->openTreeAndSelect (target);
                }
            }
        }

        void paintItem (juce::Graphics& g, int /*w*/, int /*h*/) override
        {
            TRACE_COMPONENT();

            if (!component)
                return;

            // the root component is larger, so we want to clip it
            // because we need to hack some padding in
            auto itemArea = g.getClipBounds().removeFromBottom (28);

            if (isSelected())
            {
                g.setColour (colors::black);
                g.fillRect (itemArea);
            }

            // we can't add padding to the viewport
            // without screwing up the highlight style
            // so we have to add to indent to make sure close/open still works
            int textIndent = additionalTextIndent + 7;

            if (component->hasKeyboardFocus (false))
            {
                auto iconBounds = juce::Rectangle<int> (textIndent, itemArea.getY(), additionalTextIndent, itemArea.getHeight()).toFloat();

                auto p = getKeyboardIcon();
                g.setColour (colors::highlight);
                g.fillPath (p, p.getTransformToScaleToFit (iconBounds, true));
                textIndent += int (iconBounds.getWidth()) + 3;
            }

            g.setColour (colors::text);

            if (isSelected())
                g.setColour (colors::treeItemTextSelected);

            if (!component->isVisible())
                g.setColour (colors::treeItemTextDisabled);

            auto name = componentString (component);
            auto font = InspectorLookAndFeel::getInspectorFont (15, juce::Font::FontStyleFlags::plain);
            auto width = widthFor (font, name);

            // Measured here, not in getItemWidth, because a new ListBox row has no row number yet and its title can crash the app
            if (width != measuredWidth)
            {
                measuredWidth = width;
                treeHasChanged();
            }

            g.setFont (font);

            g.drawText (name, textIndent, itemArea.getY(), width - textIndent, itemArea.getHeight(), juce::Justification::left, true);
        }

        // must override to set the disclosure triangle color
        void paintOpenCloseButton (juce::Graphics& g, const juce::Rectangle<float>& area, juce::Colour /*backgroundColour*/, bool isMouseOver) override
        {
            // need to add 18px of indent here too since we can't add viewport padding
            disclosureRect = area.translated (additionalTextIndent, 0);
            getOwnerView()->getLookAndFeel().drawTreeviewPlusMinusBox (g, disclosureRect, colors::treeViewMinusPlusColor, isOpen(), isMouseOver);
        }

        // yet another hack to make sure the disclosure triangle is properly clickable
        // even though it's inset due to text indent
        bool onlyTogglesDisclosure (const juce::MouseEvent& e)
        {
            // Convert the event back to its original form and then relative to our component
            auto originalEvent = e.withNewPosition (e.position + getItemPosition (false).getPosition().toFloat());
            auto localEvent = originalEvent.getEventRelativeTo (getOwnerView()->getItemComponent (this));

            if (mightContainSubItems() && localEvent.position.x < disclosureRect.getRight() + 7)
            {
                setOpen (!isOpen());
                return true;
            }

            return false;
        }

        // overriding this lets us decide when to select/note
        // we modify the positioning of disclosure/item
        // so we need manually handle to toggle disclosure without setting selected
        // this is queried by TreeViewItem's setSelected
        [[nodiscard]] bool canBeSelected() const override
        {
            return selectable;
        }

        // by default we guard selection to be precise about hit boxes in the UI
        void forceSelectAndOpen (juce::NotificationType notificationType = juce::sendNotification)
        {
            selectable = true;
            setSelected (true, true, notificationType);
            selectable = false;
            setOpen (true);
        }

        void itemClicked (const juce::MouseEvent& event) override
        {
            TRACE_COMPONENT();

            if (onlyTogglesDisclosure (event))
                return;

            forceSelectAndOpen();
            selectComponentCallback (component);
            if (mightContainSubItems())
                setOpen (true);

            selectTabbedComponentChildIfNeeded();
        }

        void recursivelyCloseSubItems()
        {
            TRACE_COMPONENT ("name", getComponentName().toStdString());

            for (int i = 0; i < getNumSubItems(); ++i)
            {
                // optimization: only recurse when item is open
                if (getSubItem (i)->isOpen())
                {
                    getSubItem (i)->setOpen (false);
                    dynamic_cast<ComponentTreeViewItem*> (getSubItem (i))->recursivelyCloseSubItems();
                }
            }
        }

        [[nodiscard]] int countItemsRecursively() const noexcept
        {
            int total = 1;

            for (int i = 0; i < getNumSubItems(); ++i)
            {
                auto item = dynamic_cast<ComponentTreeViewItem*> (getSubItem (i));
                total += item->countItemsRecursively();
            }

            return total;
        }

        void filterNodesRecursively (const juce::String& searchString)
        {
            TRACE_COMPONENT();

            // Iterate over the child nodes of the current node
            for (int i = getNumSubItems() - 1; i >= 0; --i)
            {
                // Recursively call the function on the current child node
                if (auto* ct = dynamic_cast<ComponentTreeViewItem*> (getSubItem (i)))
                {
                    ct->filterNodesRecursively (searchString);
                }
            }
            // Check if the current node's name does not contain the search string
            if (!getComponentName().containsIgnoreCase (searchString))
            {
                // Remove the subtree rooted at the current node
                if (getParentItem() != nullptr && getNumSubItems() == 0)
                {
                    getParentItem()->removeSubItem (getIndexInParent());
                }
                else
                    setOpen (true);
            }
            else if (getComponentName().startsWithIgnoreCase (searchString))
            {
                outlineComponentCallback (component);
                forceSelectAndOpen();
                setOpen (true);
            }
            else
            {
                setOpen (true);
            }
        }

        // Callback from the component listener. Reconstruct children when component is deleted
        void componentChildrenChanged (juce::Component& /*changedComponent*/) override
        {
            if (!subItemsMatch (getComponentsToDisplay()))
                validateSubItems();
        }

        void validateSubItems()
        {
            // Ideally we'd just re-render the sub-items branch:
            // auto subItemToValidate = dynamic_cast<ComponentTreeViewItem*> (getSubItem (i));

            // However, that wasn't working so the scorched earth strategy is
            // if any child has a deleted component, we re-render the whole branch
            // (we don't explicitly know if things were added or removed)
            clearSubItems();
            addItemsForChildComponents();
        }

        juce::String getComponentName()
        {
            juce::String res = "";
            if (component && !component->getName().isEmpty())
            {
                return component->getName();
            }
            else if (component)
            {
                return type (*component);
            }
            return res;
        }

        int getItemHeight() const override
        {
            auto normalItemHeight = 28;

            // root has top padding
            return (getParentItem() == nullptr) ? normalItemHeight + 12 : normalItemHeight;
        }

        // Return the full width this item needs, including the text indent and
        // a little breathing room. TreeView uses this to size its content, so
        // returning a width wider than the viewport makes JUCE show its
        // horizontal scrollbar automatically.
        int getItemWidth() const override
        {
            return measuredWidth;
        }

        static int widthFor (const juce::Font& font, const juce::String& text)
        {
            // Matches paintItem(): additionalTextIndent + 7 before the text.
            // Reserve space for the keyboard-focus icon even when it's hidden,
            // so focusing an item doesn't clip its text.
            constexpr int textIndent = additionalTextIndent + 7;
            constexpr int keyboardIconSpace = additionalTextIndent + 3;
            constexpr int rightPadding = 16;

            return textIndent + keyboardIconSpace + juce::roundToInt (InspectorLookAndFeel::getStringWidth (font, text)) + rightPadding;
        }

        std::function<void (juce::Component* c)> outlineComponentCallback;
        std::function<void (juce::Component* c)> selectComponentCallback;

    private:
        juce::Component::SafePointer<juce::Component> component;
        juce::Component::SafePointer<juce::Component> tabBar;
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ComponentTreeViewItem)
        constexpr static int additionalTextIndent = 18;
        int measuredWidth = 0;
        bool selectable = false;
        juce::Rectangle<float> disclosureRect;

        // A few JUCE component types need massaging to get their child components
        [[nodiscard]] juce::Array<juce::Component*> getComponentsToDisplay() const
        {
            juce::Array<juce::Component*> result;

            auto addIfValid = [&result] (juce::Component* child) {
                // Components such as Labels can have a nullptr component child
                // Rather than display empty placeholders in the tree view, we will hide them
                if (child != nullptr && dynamic_cast<Overlay*> (child) == nullptr && dynamic_cast<FPSMeter*> (child) == nullptr)
                    result.add (child);
            };

            auto multiPanel = dynamic_cast<juce::MultiDocumentPanel*> (component.getComponent());
            auto tabs = dynamic_cast<juce::TabbedComponent*> (component.getComponent());

            auto bar = findTabBar (tabs);

            // On libstdc++ and MSVC the panel still returns its tab component while the unique_ptr deletes it
            auto panelTabs = multiPanel != nullptr ? multiPanel->getCurrentTabbedComponent() : nullptr;

            if (panelTabs != nullptr && panelTabs->getParentComponent() == multiPanel)
            {
                addIfValid (panelTabs);
            }
            else if (bar != nullptr)
            {
                // Inactive pages aren't children, so their rows outlive a page the app deletes and keeps the tab
                for (int i = 0; i < bar->getNumTabs(); ++i)
                    addIfValid (tabs->getTabContentComponent (i));
            }
            else
            {
                for (auto* child : component->getChildren())
                    addIfValid (child);
            }

            return result;
        }

        [[nodiscard]] static juce::TabbedButtonBar* findTabBar (const juce::TabbedComponent* tabs)
        {
            if (tabs == nullptr)
                return nullptr;

            for (auto* child : tabs->getChildren())
                if (auto bar = dynamic_cast<juce::TabbedButtonBar*> (child))
                    return bar;

            return nullptr;
        }

        [[nodiscard]] bool subItemsMatch (const juce::Array<juce::Component*>& components) const
        {
            if (getNumSubItems() != components.size())
                return false;

            for (int i = 0; i < getNumSubItems(); ++i)
            {
                auto item = dynamic_cast<ComponentTreeViewItem*> (getSubItem (i));
                if (item == nullptr || item->component.getComponent() != components[i])
                    return false;
            }

            return true;
        }

        void addItemsForChildComponents()
        {
            for (auto* child : getComponentsToDisplay())
                addSubItem (new ComponentTreeViewItem (child, outlineComponentCallback, selectComponentCallback));
        }

        void selectTabbedComponentChildIfNeeded()
        {
            if (!getParentItem() || component == nullptr)
                return;

            auto parent = dynamic_cast<ComponentTreeViewItem*> (getParentItem());
            if (parent->hasTabbedComponent && !component->isVisible())
            {
                // Tabs deleted while hidden don't rebuild the tree, so this row can outlive them
                if (auto tabs = dynamic_cast<juce::TabbedComponent*> (parent->component.getComponent()))
                    tabs->setCurrentTabIndex (getIndexInParent());
            }
        }
    };
}
