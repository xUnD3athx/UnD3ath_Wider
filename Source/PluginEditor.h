/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"


struct UnD3athSlider : juce::Slider
{
    juce::LookAndFeel_V4 defaultLAF;
    juce::LookAndFeel_V4 hoverLAF;
    juce::LookAndFeel_V4 dragLAF;

    juce::Colour defaultC = juce::Colour::fromHSL(0.45,0.5,0.7,0.3);
    juce::Colour hoverC = juce::Colour::fromHSL(0.45,0.5,0.7,1.0);
    juce::Colour defaultBackgroundC = juce::Colour::fromHSL(0,0,1,0.05);
    juce::Colour hoverBackgroundC = juce::Colour::fromHSL(0,0,1,0.1);
    
    UnD3athSlider() : juce::Slider (juce::Slider::SliderStyle::RotaryVerticalDrag,
        juce::Slider::NoTextBox)
    {
        defaultLAF.setColour(thumbColourId,juce::Colours::transparentBlack);
        hoverLAF.setColour(thumbColourId,juce::Colours::transparentBlack);
        
        defaultLAF.setColour(rotarySliderOutlineColourId,defaultBackgroundC);
        hoverLAF.setColour(rotarySliderOutlineColourId,hoverBackgroundC);
        
        defaultLAF.setColour(rotarySliderFillColourId,defaultC);
        hoverLAF.setColour(rotarySliderFillColourId,hoverC);
        dragLAF.setColour(rotarySliderFillColourId,juce::Colours::red);

        
        setLookAndFeel(&defaultLAF);
        
    }
    void mouseEnter(const juce::MouseEvent& event) override
    {
        setLookAndFeel(&hoverLAF);
    }
    void mouseExit(const juce::MouseEvent& event) override
    {
        setLookAndFeel(&defaultLAF);
    }
};

//==============================================================================
/**
*/
class UnD3athWiderAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    UnD3athWiderAudioProcessorEditor (UnD3athWiderAudioProcessor&);
    ~UnD3athWiderAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    UnD3athWiderAudioProcessor& audioProcessor;
    
    
    UnD3athSlider depthSlider;
    UnD3athSlider smoothSlider;

    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    Attachment depthAttachment;
    Attachment smoothAttachment;
    
    std::vector<juce::Component*> getComps();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UnD3athWiderAudioProcessorEditor)
};
