#pragma once

#include <fstream>

#include "pch.h"

#include <string>
#include <vector>
#include <xaudio2.h>

#pragma pack(push, 1)
struct RIFFHeader
{
    char    ckID[4];        // "RIFF"
    uint32  ckSize;
    char    WAVEID[4];      // "WAVE"
};

struct FmtChunk
{
    char    ckID[4];        // "fmt "
    uint32  ckSize;
    uint16  wFormatTag;
    uint16  nChannels;
    uint32  nSamplesPerSec;
    uint32  nAvgBytesPerSec;
    uint16  nBlockAlign;
    uint16  wBitsPerSample;
};
#pragma pack(pop)

class SoundStream
{
public:
    SoundStream() = default;
    explicit SoundStream(std::string const& path);
    SoundStream(SoundStream&& other) noexcept = default;
    ~SoundStream();

    SoundStream& operator=(SoundStream&& other) noexcept = default;

    bool                    Open(std::string const& path);
    std::vector<byte>       Stream(int32 startFrame, int32 frameToStream, int32 channel = 0);
    void                    StreamInterlaced(char* outBuff, int32 startFrame, int32 frameToStream);
    std::vector<byte>       StreamFromEnd(int32 startFrame, int32 frameToStream, int32 channel = 0);
    void                    StreamInterlacedFromEnd(char* outBuff, int32 startFrame, int32 frameToStream);

    WAVEFORMATEX&           GetWaveFormat() { return m_waveFormatEx; }
    uint32                  GetDataSize();

private:
    RIFFHeader              m_header{};
    FmtChunk                m_fmt{};
    bool                    m_fmtValid{false};
    WAVEFORMATEX            m_waveFormatEx{};

    std::ifstream           m_file;
    uint32                  m_dataSize{0};
    std::streampos          m_dataStartPos{0};

    bool                    ReadRIFFHeader();
    bool                    FindChunk(const char id[4], uint32& chunkSize);
    bool                    ReadFmtChunk(uint32 chunkSize);
    bool                    LocateDataChunk();

    int32                   GetValidFrameCount(int32 startFrame, int32 requestedCount) const;

    void                    Display() const;
};
