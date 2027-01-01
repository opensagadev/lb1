// The two readers of sound files: WavReader (RTTI .?AVWavReader@@, vtable
// 0x8675c4, wavreader_unk.cpp) and OggReader, which adds Ogg Vorbis (RTTI
// .?AVOggReader@@, vtable 0x8675fc, pc/oggreader.cpp).
#pragma once

#include "../nu2api/nucore/common.h"
#include <windows.h>

struct nudathdr_s;

// The 8-byte base at 0x10 does not pad the vfptr: 4-byte packing.
#pragma pack(push, 4)

class WavReader {
  public:
    WavReader();
    virtual ~WavReader();
    virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Close();
    virtual WAVEFORMATEX *GetFormat();
    virtual u32 GetSize();
    virtual HRESULT ResetFile();
    virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
    virtual i32 SetOffset(f32 offset);

    struct CHUNKINFO {
        u32 id;     // 0x00
        u32 size;   // 0x04
        u32 offset; // 0x08, data start relative to base
    };

    u32 MakeFourCC(char *s);
    BOOL FindChunk(HANDLE file, char *id, CHUNKINFO *ck);
    BOOL LeaveChunk(HANDLE file, CHUNKINFO *ck);
    BOOL SetFilePointer64(HANDLE file, LONGLONG distance, LONGLONG *new_pos, DWORD method);

    u32 u04;     // 0x04
    HANDLE file; // 0x08
    // Not a byte array: a WavReader on the stack would then be laid out as a
    // buffer (/GS), and 0x534160's is not.
    u32 pad0c;
    LARGE_INTEGER base;  // 0x10, start of the wave data in the file
    WAVEFORMATEX format; // 0x18
    i32 data_start;      // 0x2c
    i32 data_end;        // 0x30
    i32 position;        // 0x34
    i32 data_offset;     // 0x38
    u32 data_size;       // 0x3c
};

#pragma pack(pop)

// A .ogg file in memory; the reader keeps the last five.
struct OGGMEM_s {
    char name[0x104]; // 0x0
    u8 *data;         // 0x104
    u32 size;         // 0x108
    u32 time;         // 0x10c, of the last use
};

class OggReader : public WavReader {
  public:
    OggReader();
    virtual ~OggReader();
    virtual HRESULT Open(char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Close();
    virtual WAVEFORMATEX *GetFormat();
    virtual u32 GetSize();
    virtual HRESULT ResetFile();
    virtual HRESULT Read(u8 *buf, u32 size, u32 *read);
    virtual i32 SetOffset(f32 offset);

    u8 is_ogg; // 0x40
    u8 pad41[0x48 - 0x41];
    u8 vf[0x318 - 0x48];     // 0x48, OggVorbis_File
    OGGMEM_s *mem;           // 0x318, the file being decoded
    u32 mem_pos;             // 0x31c
    WAVEFORMATEX ogg_format; // 0x320, of the decoded sound
    u32 unk334;              // 0x334
};
