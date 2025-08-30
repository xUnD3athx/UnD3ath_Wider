/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
UnD3athWiderAudioProcessor::UnD3athWiderAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

UnD3athWiderAudioProcessor::~UnD3athWiderAudioProcessor()
{
}

//==============================================================================
const juce::String UnD3athWiderAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool UnD3athWiderAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool UnD3athWiderAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool UnD3athWiderAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double UnD3athWiderAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int UnD3athWiderAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int UnD3athWiderAudioProcessor::getCurrentProgram()
{
    return 0;
}

void UnD3athWiderAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String UnD3athWiderAudioProcessor::getProgramName (int index)
{
    return {};
}

void UnD3athWiderAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void UnD3athWiderAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void UnD3athWiderAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool UnD3athWiderAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif
double smoothRand(double smoothFactor, double minVal, double maxVal, bool reset = false) {
    // 静态变量保存上一次的随机值
    static double lastValue = 0.0;
    static bool isFirstCall = true;
    
    // 重置状态
    if (reset) {
        isFirstCall = true;
        return 0.0;
    }
    
    // 生成0到1之间的随机数
    double rawRand = static_cast<double>(std::rand()) / RAND_MAX;
    // 将随机数映射到指定范围
    double currentRand = minVal + rawRand * (maxVal - minVal);
    
    // 第一次调用时直接使用当前随机值作为初始值
    if (isFirstCall) {
        lastValue = currentRand;
        isFirstCall = false;
        return lastValue;
    }
    
    // 应用平滑算法：指数移动平均
    double smoothed = currentRand * smoothFactor + lastValue * (1.0 - smoothFactor);
    lastValue = smoothed;
    
    return smoothed;
}


void UnD3athWiderAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    float currentDepth = *apvts.getRawParameterValue("Depth");
    float currentSmooth = *apvts.getRawParameterValue("Smooth");
    
    
    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            float randomValue = smoothRand(0.11-0.1*currentSmooth,-0.5,0.5,false);
            // float randomValue = std::rand() / (float)RAND_MAX;
            channelData[sample] *= 1+randomValue*currentDepth;
        }
        // ..do something to the data...
    }
}

//==============================================================================
bool UnD3athWiderAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* UnD3athWiderAudioProcessor::createEditor()
{
    return new UnD3athWiderAudioProcessorEditor (*this);
    // return new juce::GenericAudioProcessorEditor (*this);
}


//==============================================================================
void UnD3athWiderAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    juce::MemoryOutputStream stream(destData,false);
    apvts.state.writeToStream(stream);
}

void UnD3athWiderAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    juce::ValueTree tree = juce::ValueTree::readFromData (data, sizeInBytes);

    if (tree.isValid())
    {
        apvts.state = tree;
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new UnD3athWiderAudioProcessor();
}

juce::AudioProcessorValueTreeState::ParameterLayout UnD3athWiderAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("Depth",
        "Depth",
        juce::NormalisableRange<float> (0.f,1.f,0.1f, 1.f),
        0.0));
    layout.add(std::make_unique<juce::AudioParameterFloat>("Smooth",
        "Smooth",
        juce::NormalisableRange<float> (0.f,1.f,0.1f, 1.f),
        1.0));
    return layout;
}