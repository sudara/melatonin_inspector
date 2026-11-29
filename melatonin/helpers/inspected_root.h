#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace melatonin
{
    // One owner for the root, because parts that kept their own copy went stale or left listeners behind
    class InspectedRoot : private juce::ComponentListener
    {
    public:
        struct Listener
        {
            virtual ~Listener() = default;

            // oldRoot is still safe to use here, even while it is being deleted
            virtual void rootChanged (juce::Component* oldRoot, juce::Component* newRoot) = 0;
            virtual void rootDeleted() {}
        };

        // A listener left on the app's root after the inspector is gone crashes the app on the next mouse move
        class MouseListenerAttachment
        {
        public:
            MouseListenerAttachment (InspectedRoot& r, juce::MouseListener& l) : owner (r), listener (l) {}

            ~MouseListenerAttachment()
            {
                setAttached (false);
            }

            void setAttached (bool shouldBeAttached)
            {
                if (shouldBeAttached == attached)
                    return;

                attached = shouldBeAttached;

                if (attached)
                    owner.attachments.add (this);
                else
                    owner.attachments.removeFirstMatchingValue (this);

                if (auto* current = owner.get())
                {
                    if (attached)
                        current->addMouseListener (&listener, true);
                    else
                        current->removeMouseListener (&listener);
                }
            }

        private:
            friend class InspectedRoot;
            InspectedRoot& owner;
            juce::MouseListener& listener;
            bool attached = false;

            JUCE_DECLARE_NON_COPYABLE (MouseListenerAttachment)
        };

        InspectedRoot() = default;

        ~InspectedRoot() override
        {
            jassert (attachments.isEmpty());

            if (root != nullptr)
                root->removeComponentListener (this);
        }

        juce::Component* get() const
        {
            return root.getComponent();
        }

        void set (juce::Component* newRoot)
        {
            auto* oldRoot = get();
            if (newRoot == oldRoot)
                return;

            if (oldRoot != nullptr)
            {
                oldRoot->removeComponentListener (this);
                for (auto* attachment : attachments)
                    oldRoot->removeMouseListener (&attachment->listener);
            }

            root = newRoot;

            if (newRoot != nullptr)
            {
                newRoot->addComponentListener (this);
                for (auto* attachment : attachments)
                    newRoot->addMouseListener (&attachment->listener, true);
            }

            listeners.call ([oldRoot, newRoot] (Listener& l) { l.rootChanged (oldRoot, newRoot); });
        }

        void addListener (Listener* l)
        {
            listeners.add (l);
        }

        void removeListener (Listener* l)
        {
            listeners.remove (l);
        }

    private:
        juce::Component::SafePointer<juce::Component> root;
        juce::Array<MouseListenerAttachment*> attachments;
        juce::ListenerList<Listener> listeners;

        void componentBeingDeleted (juce::Component&) override
        {
            set (nullptr);
            listeners.call ([] (Listener& l) { l.rootDeleted(); });
        }

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InspectedRoot)
    };
}
