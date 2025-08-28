/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

#include "juce_core/unit_tests/juce_UnitTestCategories.h"

//==============================================================================
UnD3athWiderAudioProcessorEditor::UnD3athWiderAudioProcessorEditor (UnD3athWiderAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
depthAttachment(audioProcessor.apvts,"Depth",depthSlider),
smoothAttachment(audioProcessor.apvts,"Smooth",smoothSlider)

{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    for (auto comp : getComps())
    {
        addAndMakeVisible (comp); 
    }
    
    
    setSize (300, 500);
    setResizable (false, false);
    
}

UnD3athWiderAudioProcessorEditor::~UnD3athWiderAudioProcessorEditor()
{
}

//==============================================================================
void UnD3athWiderAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    // g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    // g.fillAll ( juce::Colour::fromHSL(0.7f,0.2f,0.1f,1.0f));
    g.setGradientFill(juce::ColourGradient(juce::Colour::fromHSL(0.6f,0.2f,0.15f,1.0f),
        juce::Point<float>(0.0,0.0),
        juce::Colour::fromHSL(0.55f,0.5f,0.1f,1.0f),
        juce::Point<float>(300,500),
        false));
    g.fillRect(0,0,getWidth(),getHeight());

    depthSlider.setBounds(0,0,getWidth()/1.5,getHeight()/2);
    depthSlider.setCentrePosition(getWidth()/2,getHeight()*2/5);
    
    smoothSlider.setBounds(0,0,getWidth()/4,getHeight()/4);
    smoothSlider.setCentrePosition(getWidth()/2,getHeight()*4/5);
    
    
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (20.0f));
    g.drawFittedText ("Depth",depthSlider.getX(),depthSlider.getY()-depthSlider.getWidth()/1.8,
        depthSlider.getWidth(),depthSlider.getHeight(),
        juce::Justification::centred,1,0);
    g.drawFittedText("Smooth",smoothSlider.getX(),smoothSlider.getY()-smoothSlider.getWidth()/1.8,
        smoothSlider.getWidth(),smoothSlider.getHeight(),
        juce::Justification::centred,1,0);

    g.setColour (juce::Colour::fromHSL(0.0,0.0,1.0,0.01));
    
    juce::Image logo = juce::ImageCache::getFromMemory(BinaryData::UnD3ath_png, BinaryData::UnD3ath_pngSize);
    g.drawImageTransformed(logo,
        juce::AffineTransform().scale(0.14,0.14).rotated(1.5707).translated(300,-50),
        true);
    
    
    
    
    // g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);

}

void UnD3athWiderAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}


std::vector<juce::Component*> UnD3athWiderAudioProcessorEditor::getComps()
{
    return
    {
    &depthSlider,
    &smoothSlider,
    };
}