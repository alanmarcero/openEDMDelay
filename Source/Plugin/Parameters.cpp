#include "Parameters.h"
#include "suite/MidiCcMapping.h"
namespace oed {
const juce::StringArray& rateNames() {static const juce::StringArray names{"1/32","1/16 T","1/16","1/8 T","1/8","1/8 D","1/4 T","1/4","1/4 D","1/2","1/32 D","1/16 D","1/2 T","1/2 D","1/1","1/1 D"};return names;}
const std::array<ParameterSpec,parameterCount>& parameterSpecs() {
    static const auto specs=[] {
        const juce::String rates=rateNames().joinIntoString("|");
        std::array<ParameterSpec,parameterCount> a{{
            {"rate","Grid",0,15,2,1,rates,""},
            {"routing","Routing",0,2,1,1,"Stereo|Ping Pong|Mono",""},
            {"character","Character",0,3,1,1,"Digital|Tape|BBD|Lo-fi",""},
            {"feedback","Feedback",0,97,38,1,"","%"},
            {"decay","Decay",0,100,28,1,"","%"},
            {"highPass","High pass",20,20000,180,.25f,"","Hz"},
            {"hpSlope","HP slope",0,4,2,1,"Off|6 dB/oct|12 dB/oct|24 dB/oct|48 dB/oct",""},
            {"lowPass","Low pass",20,20000,8500,.25f,"","Hz"},
            {"lpSlope","LP slope",0,4,3,1,"Off|6 dB/oct|12 dB/oct|24 dB/oct|48 dB/oct",""},
            {"drive","Drive",0,100,22,1,"","%"},
            {"motion","Motion",0,100,18,1,"","%"},
            {"duck","Duck",0,100,25,1,"","%"},
            {"duckMode","Duck source",0,2,0,1,"Beat|Input|Sidechain",""},
            {"duckRate","Duck rate",0,15,7,1,rates,""},
            {"glitch","Glitch",0,3,0,1,"Off|Gate|Stutter|Reverse",""},
            {"glitchRate","Glitch rate",0,15,2,1,rates,""},
            {"glitchAmount","Glitch mix",0,100,45,1,"","%"},
            {"mix","Mix",0,100,32,1,"","%"},
            {"width","Width",0,100,100,1,"","%"},
            {"output","Output",-24,12,0,1,"","dB"},
            {"tempo","Internal BPM",20,400,120,1,"","BPM"},
            {"bypass","Bypass",0,1,0,1,"Off|On",""}
        }};
        constexpr int steps[]{3,5,8,11,13,14,15,16};
        for(int i=0;i<tapCount;++i) {
            const auto prefix="tap"+juce::String(i+1);const auto title="Tap "+juce::String(i+1)+" ";
            const auto index=static_cast<std::size_t>(baseCount+i*4);
            a[index]={prefix+"Enabled",title+"enabled",0,1,i<4?1.f:0.f,1,"Off|On",""};
            a[index+1]={prefix+"Step",title+"step",1,16,static_cast<float>(steps[i]),1,"",""};
            a[index+2]={prefix+"Level",title+"level",0,100,i==0?100.f:80.f,1,"","%"};
            a[index+3]={prefix+"Pan",title+"pan",-100,100,i%2?65.f:-65.f,1,"",""};
        }
        a[swing]={"swing","Swing",0,100,0,1,"","%"};
        a[groove]={"groove","Groove",0,2,0,1,"Manual swing|Shuffle|Broken",""};
        a[freeze]={"freeze","Feedback hold",0,1,0,1,"Off|On",""};
        a[patternMorph]={"patternMorph","Pattern morph",0,100,0,1,"","%"};
        for(int i=0;i<tapCount;++i) {
            const auto prefix="tap"+juce::String(i+1);const auto title="Tap "+juce::String(i+1)+" ";
            const auto p=static_cast<std::size_t>(tapExtraStart+i*tapExtraCount);
            a[p]={prefix+"Probability",title+"chance",0,100,100,1,"","%"};
            a[p+1]={prefix+"Ratchets",title+"ratchets",0,7,0,1,"1|2|3|4|5|6|7|8",""};
            a[p+2]={prefix+"Filter",title+"filter",0,1,0,1,"Off|On",""};
            a[p+3]={prefix+"HighPass",title+"HP",20,20000,20,.25f,"","Hz"};
            a[p+4]={prefix+"LowPass",title+"LP",20,20000,20000,.25f,"","Hz"};
            a[p+5]={prefix+"Character",title+"color",0,3,0,1,"Digital|Tape|BBD|Lo-fi",""};
            a[p+6]={prefix+"Drive",title+"drive",0,100,25,1,"","%"};
            a[p+7]={prefix+"MorphStep",title+"target",1,16,static_cast<float>(steps[i]),1,"",""};
        }
        a[diffusion]={"diffusion","Diffusion",0,100,0,1,"","%"};
        a[diffusionSize]={"diffusionSize","Diffusion size",2,30,12,1,"","ms"};
        a[wobbleRate]={"wobbleRate","Wobble rate",.05f,8,.5f,.4f,"","Hz"};
        a[wobbleShape]={"wobbleShape","Wobble shape",0,4,0,1,"Sine|Triangle|Square|Random walk|Sample & hold",""};
        a[shimmer]={"shimmer","Shimmer",0,100,0,1,"","%"};
        a[stereoOffset]={"stereoOffset","Stereo offset",-20,20,0,1,"","ms"};
        a[duckHold]={"duckHold","Duck hold",0,100,0,1,"","%"};
        a[reverse]={"reverse","Reverse",0,100,0,1,"","%"};
        a[reverseRate]={"reverseRate","Reverse length",0,15,7,1,rates,""};
        return a;
    }();return specs;
}
juce::AudioProcessorValueTreeState::ParameterLayout makeLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for(std::size_t i=0;i<parameterSpecs().size();++i) {
        const auto& s=parameterSpecs()[i];const juce::ParameterID id{s.id,1};
        if(i==bypass|| (i>=baseCount&&i<swing&&(i-baseCount)%4==0))layout.add(std::make_unique<juce::AudioParameterBool>(id,s.name,s.initial>.5f));
        else if(s.choices.isNotEmpty())layout.add(std::make_unique<juce::AudioParameterChoice>(id,s.name,juce::StringArray::fromTokens(s.choices,"|",""),static_cast<int>(s.initial)));
        else {
            const float interval=(s.id.endsWith("Step"))?1.f:.01f;
            juce::NormalisableRange<float> range{s.min,s.max,interval,s.skew};
            const auto text=[unit=s.unit,isPan=s.id.endsWith("Pan"),isLfo=s.max<20,isBipolar=s.min<0](float value,int)->juce::String {
                if(isPan) {
                    const int amount=juce::roundToInt(value);
                    if(amount==0) return "C";
                    return juce::String(std::abs(amount))+(amount<0?" L":" R");
                }
                if(unit=="%") return juce::String(juce::roundToInt(value))+"%";
                if(unit=="BPM") return juce::String(juce::roundToInt(value))+" BPM";
                const int tenths=juce::roundToInt(value*10);
                if(unit=="dB"&&tenths==0) return "0.0 dB";
                if(unit=="dB") return (tenths>0?"+":"")+juce::String(static_cast<float>(tenths)/10,1)+" dB";
                if(unit=="Hz"&&isLfo) return juce::String(value,2)+" Hz";
                if(unit=="Hz"&&value>=999.5f) return juce::String(value/1000,2)+" kHz";
                if(unit=="Hz") return juce::String(juce::roundToInt(value))+" Hz";
                if(unit=="ms") {
                    if(tenths==0) return "0.0 ms";
                    const auto sign=isBipolar&&tenths>0?"+":"";
                    if(std::abs(tenths)<100) return sign+juce::String(static_cast<float>(tenths)/10,1)+" ms";
                    return sign+juce::String(juce::roundToInt(value))+" ms";
                }
                return juce::String(juce::roundToInt(value));
            };
            const auto parse=[unit=s.unit,isPan=s.id.endsWith("Pan")](const juce::String& typed) {
                const auto trimmed=typed.trim();
                if(isPan) {
                    if(trimmed.equalsIgnoreCase("C")||trimmed.equalsIgnoreCase("center")||trimmed.equalsIgnoreCase("centre")) return 0.f;
                    const float mag=trimmed.trimCharactersAtStart("LlRr \t").getFloatValue();
                    return trimmed.containsIgnoreCase("L")?-std::abs(mag):mag;
                }
                const float number=trimmed.getFloatValue();
                if(unit=="Hz"&&trimmed.containsIgnoreCase("k")) return number*1000;
                if(unit=="ms"&&trimmed.endsWithIgnoreCase("s")&&!trimmed.endsWithIgnoreCase("ms")) return number*1000;
                return number;
            };
            layout.add(std::make_unique<juce::AudioParameterFloat>(id,s.name,range,s.initial,juce::AudioParameterFloatAttributes{}.withStringFromValueFunction(text).withValueFromStringFunction(parse)));
        }
    }return layout;
}
Settings readSettings(const ParameterValues& v, const MidiCcMapping& midiCc) {
    const auto get=[&](int p){return midiCc.valueFor(v[static_cast<std::size_t>(p)]);};
    Settings s;s.swing=get(swing)*.01f;s.groove=static_cast<int>(get(groove));s.freeze=get(freeze)>.5f;s.morph=get(patternMorph)*.01f;s.rate=static_cast<int>(get(gridRate));s.routing=static_cast<Routing>(static_cast<int>(get(routing)));s.character=static_cast<Character>(static_cast<int>(get(character)));
    s.feedback=get(feedback)*.01f;s.decay=get(decay)*.01f;s.highPass=get(highPass);s.lowPass=get(lowPass);s.hpSlope=static_cast<int>(get(hpSlope));s.lpSlope=static_cast<int>(get(lpSlope));
    s.drive=get(drive)*.01f;s.motion=get(motion)*.01f;s.wobbleRate=get(wobbleRate);s.wobbleShape=static_cast<WobbleShape>(static_cast<int>(get(wobbleShape)));
    s.diffusion=get(diffusion)*.01f;s.diffusionSize=get(diffusionSize);s.shimmer=get(shimmer)*.01f;s.stereoOffset=get(stereoOffset);s.duckHold=get(duckHold)*.01f;s.reverse=get(reverse)*.01f;s.reverseRate=static_cast<int>(get(reverseRate));s.duck=get(duck)*.01f;
    const int duckIndex=juce::jlimit(0,2,juce::roundToInt(get(duckMode)));s.duckSource=static_cast<DuckSource>(duckIndex);s.inputDuck=duckIndex==1;s.duckRate=static_cast<int>(get(duckRate));
    s.glitch=static_cast<Glitch>(static_cast<int>(get(glitch)));s.glitchRate=static_cast<int>(get(glitchRate));s.glitchAmount=get(glitchAmount)*.01f;
    s.mix=get(mix)*.01f;s.width=get(width)*.01f;s.outputDb=get(output);
    for(int i=0;i<tapCount;++i){const int p=baseCount+i*4;s.taps[static_cast<std::size_t>(i)]={get(p)>.5f,static_cast<int>(get(p+1)),get(p+2)*.01f,get(p+3)*.01f};}
    for(int i=0;i<tapCount;++i) {
        const int p=tapExtraStart+i*tapExtraCount;auto& tap=s.taps[static_cast<std::size_t>(i)];
        tap.probability=get(p)*.01f;tap.ratchets=static_cast<int>(get(p+1))+1;tap.filter=get(p+2)>.5f;
        tap.highPass=get(p+3);tap.lowPass=get(p+4);tap.character=static_cast<int>(get(p+5));tap.drive=get(p+6)*.01f;tap.morphStep=static_cast<int>(get(p+7));
    }
    return s;
}
}
