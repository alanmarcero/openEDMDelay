#pragma once

#include "MidiCcMapping.h"
#include <type_traits>

// Match JUCE's host attachment behavior while allowing a user edit to take priority
// when the control returns to a host value JUCE already holds.
template <typename Control>
class MidiCcDiscreteAttachment final : private juce::Button::Listener, private juce::ComboBox::Listener {
public:
    MidiCcDiscreteAttachment(juce::AudioProcessorValueTreeState& state, MidiCcMapping& mapping,
                             const juce::String& id, Control& control)
        : control_(control), mapping_(mapping), parameter_(*state.getParameter(id)),
          attachment_(parameter_, [this](float value) { setControl(value); }, state.undoManager)
    {
        attachment_.sendInitialUpdate();
        control_.addListener(this);
    }

    ~MidiCcDiscreteAttachment() override { control_.removeListener(this); }

private:
    void setControl(float value)
    {
        const juce::ScopedValueSetter<bool> updating(updatingFromHost_, true);
        if constexpr (std::is_same_v<Control, juce::Button>) {
            control_.setToggleState(value >= 0.5f, juce::sendNotificationSync);
        } else {
            const auto position = parameter_.convertTo0to1(value) * static_cast<float>(control_.getNumItems() - 1);
            control_.setSelectedItemIndex(juce::roundToInt(position), juce::sendNotificationSync);
        }
    }

    void buttonClicked(juce::Button* button) override
    {
        commit(button->getToggleState() ? 1.0f : 0.0f);
    }

    void comboBoxChanged(juce::ComboBox* combo) override
    {
        const int steps = combo->getNumItems() - 1;
        const float position = steps > 0 ? static_cast<float>(combo->getSelectedItemIndex()) / static_cast<float>(steps) : 0.0f;
        commit(parameter_.convertFrom0to1(position));
    }

    void commit(float value)
    {
        if (updatingFromHost_) return;
        mapping_.clearOverride(parameter_.paramID);
        attachment_.setValueAsCompleteGesture(value);
    }

    Control& control_;
    MidiCcMapping& mapping_;
    juce::RangedAudioParameter& parameter_;
    bool updatingFromHost_ = false;
    juce::ParameterAttachment attachment_;
};

using MidiCcButtonAttachment = MidiCcDiscreteAttachment<juce::Button>;
using MidiCcComboBoxAttachment = MidiCcDiscreteAttachment<juce::ComboBox>;

inline void refreshMidiCcControl(juce::Component& control, const juce::String& id,
                                 const juce::AudioProcessorValueTreeState& state, const MidiCcMapping& mapping)
{
    const auto* raw = state.getRawParameterValue(id);
    if (raw == nullptr || control.isMouseButtonDown(true))
        return;

    const float host = raw->load(std::memory_order_relaxed);
    const float effective = mapping.valueFor(raw);
    const bool showingMidi = std::abs(host - effective) > 0.0f;
    const juce::Identifier mirrorProperty("midiCcMirror");
    auto& properties = control.getProperties();
    if (!showingMidi && !properties.contains(mirrorProperty))
        return;

    if (auto* slider = dynamic_cast<juce::Slider*>(&control)) {
        for (auto* child : slider->getChildren())
            if (auto* label = dynamic_cast<juce::Label*>(child); label != nullptr && label->isBeingEdited())
                return;
        slider->setValue(effective, juce::dontSendNotification);
    } else if (auto* combo = dynamic_cast<juce::ComboBox*>(&control)) {
        const auto* parameter = state.getParameter(id);
        const float selected = parameter->convertTo0to1(effective) * static_cast<float>(combo->getNumItems() - 1);
        combo->setSelectedItemIndex(juce::roundToInt(selected), juce::dontSendNotification);
    } else if (auto* button = dynamic_cast<juce::Button*>(&control)) {
        button->setToggleState(effective > 0.5f, juce::dontSendNotification);
    } else {
        return;
    }

    if (showingMidi)
        properties.set(mirrorProperty, true);
    else
        properties.remove(mirrorProperty);
}

class MidiCcControlBindings final : private juce::MouseListener {
public:
    MidiCcControlBindings(const juce::AudioProcessorValueTreeState& state, MidiCcMapping& mapping)
        : state_(state), mapping_(mapping) {}

    ~MidiCcControlBindings() override
    {
        for (const auto& binding : bindings_)
            if (binding.control != nullptr && binding.showPopup)
                binding.control->removeMouseListener(this);
    }

    void bind(juce::Component& control, juce::String id, bool showPopup = true)
    {
        bindings_.push_back({&control, std::move(id), showPopup});
        if (showPopup)
            control.addMouseListener(this, true);
    }

    void refresh() const
    {
        for (const auto& binding : bindings_)
            if (binding.control != nullptr)
                refreshMidiCcControl(*binding.control, binding.id, state_, mapping_);
    }

private:
    void mouseDown(const juce::MouseEvent& event) override
    {
        if (!event.mods.isPopupMenu()) return;
        for (const auto& binding : bindings_) {
            auto* control = binding.control.getComponent();
            if (control != nullptr && binding.showPopup
                && (event.originalComponent == control || control->isParentOf(event.originalComponent))) {
                mapping_.showMenu(binding.id, *control);
                return;
            }
        }
    }

    struct Binding {
        juce::Component::SafePointer<juce::Component> control;
        juce::String id;
        bool showPopup;
    };

    const juce::AudioProcessorValueTreeState& state_;
    MidiCcMapping& mapping_;
    std::vector<Binding> bindings_;
};
