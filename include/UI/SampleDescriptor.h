#pragma once
#include <string>

#include "SampleUI.h"

struct SampleDescriptor {

    float               Duration;
    std::string         Name;

    unsigned short      FormatTag;         /* format type */
    unsigned short      Channels;          /* number of channels (i.e. mono, stereo...) */
    unsigned long       SamplesPerSec;     /* sample rate */
    unsigned long       AvgBytesPerSec;    /* for buffer estimation */
    unsigned short      BlockAlign;        /* block size of data */
    unsigned short      BitsPerSample;     /* number of bits per sample of mono data */
    unsigned short      ByteSize;          /* the count in bytes of the size of */

    SoundDescriptorID* id;
    SoundStream* SoundStream;
    SampleUI* SampleUI;

};
