// batman/soundqueue_unk.cpp: SoundQueue, the thread that streams the music;
// file name unproven.

#include "soundqueue_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nustub.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "wavreader_unk.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

static i32 g_unk009e6c18 = 0;
i32 g_unk009e6c1c = 0;
i32 g_unk009e6c20 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// The Ogg Vorbis seek callback (vorbisfile.h _ov_header_fseek_wrap).
i32 Unk_00539220(FILE *f, __int64 offset, i32 whence) {
    if (f == NULL) {
        return -1;
    }
    return fseek(f, (long)offset, whence);
}

struct Unk539240Format {
    u16 pad00;
    u16 v02; // 0x2
    u32 v04; // 0x4
};

struct Unk539240 {
    u8 pad00[0x1e];
    u16 v1e; // 0x1e
    u32 v20; // 0x20
    i32 Differs(const Unk539240Format *format);
};

i32 Unk539240::Differs(const Unk539240Format *format) {
    if (v20 != format->v04) {
        return 1;
    }
    return v1e != format->v02;
}

extern "C" const GUID IID_IDirectSoundBuffer8;

i32 SoundQueue::CreateBuffer(const SqFormat *format) {
    if (volume_sink != NULL) {
        EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
        volume_sink->Release();
        volume_sink = NULL;
        wave_format.samples_per_sec = format->samples_per_sec;
        wave_format.channels = format->channels;
        wave_format.block_align = format->block_align;
        wave_format.bits_per_sample = format->bits_per_sample;
        wave_format.avg_bytes_per_sec = format->avg_bytes_per_sec;
        buffer_seconds = 4;
        memset(&descriptor, 0, sizeof(descriptor));
        descriptor.size = sizeof(descriptor);
        descriptor.flags = 0x10080;
        descriptor.bytes = buffer_seconds * wave_format.avg_bytes_per_sec;
        descriptor.format = &wave_format;
        SqSoundBuffer *buffer = NULL;
        volume_sink = NULL;
        if (factory->CreateSoundBuffer(&descriptor, &buffer, NULL) >= 0) {
            if (buffer->QueryInterface(&IID_IDirectSoundBuffer8, (void **)&volume_sink) >= 0) {
                volume_sink->SetVolume(requested_volume);
                applied_volume;
                requested_volume;
                applied_volume = requested_volume;
            }
            buffer->Release();
        }
        LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
    }
    return 0;
}

i32 SoundQueue::Push(i32 a, i32 b) {
    i32 r = 0;
    EnterCriticalSection((CRITICAL_SECTION *)lock);
    if (count < 0x20) {
        command[write_index] = a;
        argument[write_index] = b;
        r = 1;
        write_index = (write_index + 1) & 0x1f;
        count++;
    }
    LeaveCriticalSection((CRITICAL_SECTION *)lock);
    if (r) {
        SetEvent((HANDLE)wait_events[1]);
    }
    return r;
}

i32 SoundQueue::Pop(i32 *out) {
    i32 r = 0;
    EnterCriticalSection((CRITICAL_SECTION *)lock);
    if (count > 0) {
        r = command[read_index];
        if (out != NULL) {
            *out = argument[read_index];
        }
        read_index = (read_index + 1) & 0x1f;
        count += -1;
    }
    LeaveCriticalSection((CRITICAL_SECTION *)lock);
    return r;
}

bool SoundQueue::Contains(i32 v) {
    bool found = false;
    EnterCriticalSection((CRITICAL_SECTION *)lock);
    for (i32 i = 0; i != count; i++) {
        if (command[i] == v) {
            found = true;
            break;
        }
    }
    LeaveCriticalSection((CRITICAL_SECTION *)lock);
    return found;
}

// The compiled-out sprintf leaves only its buffer's security cookie (that there
// was a message is a guess: only the cookie is evidenced).
i32 SoundQueue::FillBuffer(i32 bytes, u32 flags) {
    u32 read_count;
    if (stream_state != 1 && stream_state != 2) {
        return 0;
    }
    if (volume_sink == NULL) {
        return 0;
    }
    u32 play_cursor;
    i32 filled = 0;
    HRESULT result = volume_sink->GetCurrentPosition(&play_cursor, NULL);
    if (result >= 0) {
        i32 total = wave_format.avg_bytes_per_sec * buffer_seconds;
        i32 available = (i32)play_cursor - buffer_write_position;
        if (available < 0) {
            available += total;
        }
        if ((flags & 2) == 0) {
            bytes = MIN(available, 2 * (i32)wave_format.avg_bytes_per_sec);
            i32 &position = buffer_write_position;
            if (bytes + position > total) {
                bytes = total - position;
            }
        }
    }
    if ((flags & 2) == 0 && (i32)play_cursor >= buffer_write_position && (i32)play_cursor < bytes + buffer_write_position) {
        return 0;
    }
    i32 amount = decoder->GetSize() - decoded_bytes;
    i32 decoded;
    if (bytes < amount) {
        decoded = bytes;
    } else {
        decoded = decoder->GetSize() - decoded_bytes;
    }
    void *ptr[2];
    u32 size[2];
    if (0) {
        char message[256];
        sprintf(message, "");
    }
    result = volume_sink->Lock(buffer_write_position, bytes, &ptr[0], &size[0], &ptr[1], &size[1], 0);
    if (result == (HRESULT)0x88780096) {
        if (volume_sink->Restore() >= 0) {
            result = volume_sink->Lock(buffer_write_position, bytes, &ptr[0], &size[0], &ptr[1], &size[1], 0);
        }
    }
    if (result >= 0) {
        if (size[0] < (u32)bytes) {
            volume_sink->Unlock(ptr[0], 0, ptr[1], 0);
        } else {
            if ((flags & 1) != 0) {
                decoded = 0;
            } else if (decoded != 0) {
                if (decoder->Read((u8 *)ptr[0], decoded, &read_count) < 0) {
                    decoded_bytes = decoder->GetSize();
                    decoded = 0;
                    if (volume_sink->Stop() >= 0) {
                        stream_state = 0;
                    }
                } else if (read_count != (u32)decoded) {
                    decoded_bytes = decoder->GetSize();
                    decoded = 0;
                    if (volume_sink->Stop() >= 0) {
                        stream_state = 0;
                    }
                }
            }
            if ((loop_flags & 1) != 0) {
                if (decoded < bytes) {
                    i32 block;
                    do {
                        decoder->ResetFile();
                        decoded_bytes = 0;
                        block = MIN((i32)(decoder->GetSize() - decoded_bytes), bytes - decoded);
                        if (decoder->Read((u8 *)ptr[0] + decoded, block, &read_count) < 0 || read_count != (u32)block) {
                            decoded_bytes = decoder->GetSize();
                            memset(ptr[0], 0, bytes);
                            if (volume_sink->Stop() >= 0) {
                                stream_state = 0;
                            }
                            break;
                        }
                        decoded += block;
                    } while (decoded < bytes);
                    decoded = block;
                }
            } else if (decoded < bytes) {
                memset((u8 *)ptr[0] + decoded, 0, bytes - decoded);
                i32 total = buffer_seconds * wave_format.avg_bytes_per_sec;
                if (decoded != 0) {
                    g_unk009e6c20 = total;
                    g_unk009e6c1c = play_cursor;
                } else {
                    i32 elapsed;
                    if ((i32)play_cursor >= g_unk009e6c1c) {
                        elapsed = (i32)play_cursor - g_unk009e6c1c;
                    } else {
                        elapsed = total - g_unk009e6c1c + play_cursor;
                    }
                    g_unk009e6c20 -= elapsed;
                    g_unk009e6c1c = play_cursor;
                    if (g_unk009e6c20 <= 0) {
                        ++pending_bytes;
                    }
                }
            }
            volume_sink->Unlock(ptr[0], bytes, ptr[1], 0);
        }
        decoded_bytes += decoded;
        buffer_write_position = (u32)(buffer_write_position + bytes) % (u32)(buffer_seconds * wave_format.avg_bytes_per_sec);
        filled = 1;
    }
    return filled;
}

i32 SoundQueue::Load(const char *path, f32 offset) {
    if (this == 0) {
        return 0;
    }
    if (active == 0) {
        return 0;
    }
    NuStrNCpy(stream_path, path, 0x104);
    start_offset = offset;
    return Push(1, 0);
}

i32 SoundQueue::Play(i32 flags) {
    if (this == 0) {
        return 0;
    }
    if (active == 0) {
        return 0;
    }
    return Push(2, flags);
}

i32 SoundQueue::Stop() {
    if (this == 0) {
        return 0;
    }
    if (active == 0) {
        return 0;
    }
    return Push(3, 0);
}

i32 SoundQueue::Pause() {
    if (this == 0) {
        return 0;
    }
    if (active == 0) {
        return 0;
    }
    return Push(4, 0);
}

i32 SoundQueue::Unpause() {
    if (this == 0) {
        return 0;
    }
    if (active == 0) {
        return 0;
    }
    return Push(5, 0);
}

// IDirectSoundBuffer as its C vtable: SetVolume below reads the table through
// one load of the pointer and passes a second.
struct SqBufferCVtbl {
    void *slots[15];
    void(__stdcall *SetVolume)(SqSoundBuffer *self, i32 volume);
};

struct SqBufferC {
    SqBufferCVtbl *vtbl;
};

int SoundQueue::SetVolume(i32 v) {
    if (this == NULL) {
        return 0;
    }
    applied_volume;
    EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
    SqBufferC *s = (SqBufferC *)volume_sink;
    requested_volume = v;
    if (s != NULL) {
        s->vtbl->SetVolume(volume_sink, requested_volume);
        applied_volume = requested_volume;
    }
    LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
    return 1;
}

int SoundQueue::Check() {
    if (this == NULL) {
        return 1;
    }
    if (count == 0) {
        if (stream_state == 0) {
            return 1;
        }
        if (stream_state == 3) {
            return 1;
        }
    }
    return 0;
}

int SoundQueue::GetStatus() {
    if (this == NULL) {
        return 0;
    }
    if (Contains(3)) {
        return 2;
    }
    if (stream_state == 2 || (stream_state == 3 && stream_flags != 0)) {
        return 1;
    }
    return Check() ? 0 : 2;
}

void SoundQueue::Suspend() {
    if (this != NULL) {
        EnterCriticalSection((CRITICAL_SECTION *)operation_lock);
        EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
        if (stream_state == 2 && volume_sink != NULL) {
            volume_sink->Stop();
        }
        LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
        stream_running = 1;
    }
}

void SoundQueue::Resume() {
    if (this != NULL && stream_running != 0) {
        EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
        if (stream_state == 2 && volume_sink != NULL) {
            volume_sink->Play(0, 0, 1);
        }
        LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
        stream_running = 0;
        LeaveCriticalSection((CRITICAL_SECTION *)operation_lock);
    }
}

void SoundQueue::StartTimer() {
    if (timer_id) {
        timeKillEvent(timer_id);
    }
    timer_id = timeSetEvent(0x1f4, 0x64, (LPTIMECALLBACK)wait_events[0], 0, 0x21);
}

void SoundQueue::StopTimer() {
    if (timer_id) {
        timeKillEvent(timer_id);
    }
    timer_id = 0;
}

void SoundQueue::Shutdown() {
    if (this != NULL) {
        if (active != 0) {
            if (stream_running != 0) {
                Resume();
            }
            if (active != 0) {
                Push(3, 0);
            }
            Push(6, 0);
            if (thread != 0) {
                do {
                    Sleep(10);
                } while (thread != 0);
            }
        }
        if (decoder != NULL) {
            delete decoder;
        }
        decoder = NULL;
        DeleteCriticalSection((CRITICAL_SECTION *)volume_lock);
        DeleteCriticalSection((CRITICAL_SECTION *)operation_lock);
        DeleteCriticalSection((CRITICAL_SECTION *)lock);
        if (wait_events[1] != -1) {
            CloseHandle((HANDLE)wait_events[1]);
        }
        if (wait_events[0] != -1) {
            CloseHandle((HANDLE)wait_events[0]);
        }
        u32 t = timer_id;
        wait_events[1] = -1;
        wait_events[0] = -1;
        if (t != 0) {
            timeKillEvent(t);
        }
        SqSoundBuffer *sink = volume_sink;
        timer_id = 0;
        if (sink != NULL) {
            sink->Release();
        }
        volume_sink = NULL;
        active = 0;
    }
}

// Debug log, compiled out except for its arguments.

u32 SoundQueue::Run() {
    i32 quitting = 0;
    i32 command_arg;
    do {
        u32 wait = WaitForMultipleObjects(2, (HANDLE *)wait_events, FALSE, INFINITE);
        switch (wait) {
            case 1: {
                ResetEvent((HANDLE)wait_events[1]);
                i32 cmd = Pop(&command_arg);
                while (cmd != 0) {
                    EnterCriticalSection((CRITICAL_SECTION *)operation_lock);
                    switch (cmd) {
                        case 1: {
                            NuStrNCpy(current_path, stream_path, 0x104);
                            current_offset = start_offset;
                            if (stream_state == 2) {
                                if (timer_id != 0) {
                                    timeKillEvent(timer_id);
                                }
                                timer_id = 0;
                                SqSoundBuffer *buffer = volume_sink;
                                if (buffer != NULL) {
                                    buffer->Stop();
                                }
                                Unk_005391f0();
                            }
                            stream_flags = 0;
                            stream_state = 0;
                            pending_bytes = 0;
                            decoded_bytes = 0;
                            buffer_write_position = 0;
                            decoder_state = -1;
                            decoder->Close();
                            WAVEFORMATEX format;
                            if (decoder->Open(NULL, current_path, &format) >= 0) {
                                if (wave_format.samples_per_sec != format.nSamplesPerSec || wave_format.channels != format.nChannels) {
                                    CreateBuffer((SqFormat *)&format);
                                }
                                decoder_state = 1;
                                Unk_005391f0();
                            }
                            break;
                        }
                        case 2:
                            if ((i32)decoder_state >= 0) {
                                if (stream_state == 2) {
                                    break;
                                }
                                Unk_005391f0(current_path);
                                pending_bytes = 0;
                                stream_flags = 0;
                                decoded_bytes = 0;
                                buffer_write_position = 0;
                                loop_flags = 0;
                                decoder->ResetFile();
                                i32 duration = buffer_seconds * 1000;
                                if (duration < 2000) {
                                    duration = 2000;
                                }
                                u32 preload = (u32)(wave_format.avg_bytes_per_sec * duration) / 1000;
                                stream_state = 1;
                                decoded_bytes = decoder->SetOffset(current_offset);
                                SqSoundBuffer *buffer = volume_sink;
                                if (buffer != NULL) {
                                    buffer->SetCurrentPosition(0);
                                }
                                FillBuffer(preload, 2);
                                buffer = volume_sink;
                                if (buffer != NULL && buffer->SetCurrentPosition(0) >= 0) {
                                    if ((command_arg & 2) != 0) {
                                        stream_state = 3;
                                        loop_flags = command_arg;
                                        Unk_005391f0(this);
                                        StartTimer();
                                        break;
                                    }
                                    buffer = volume_sink;
                                    if (buffer->Play(0, 0, 1) >= 0) {
                                        stream_flags = 1;
                                        stream_state = 2;
                                        loop_flags = command_arg;
                                        Unk_005391f0(this);
                                        StartTimer();
                                        break;
                                    }
                                }
                                Unk_005391f0();
                                if (timer_id != 0) {
                                    timeKillEvent(timer_id);
                                }
                                timer_id = 0;
                            } else {
                                if (timer_id != 0) {
                                    timeKillEvent(timer_id);
                                }
                                timer_id = 0;
                                Unk_005391f0(this);
                            }
                            break;
                        case 3: {
                            if (timer_id != 0) {
                                timeKillEvent(timer_id);
                            }
                            timer_id = 0;
                            SqSoundBuffer *buffer = volume_sink;
                            if (buffer != NULL && buffer->Stop() >= 0) {
                                Unk_005391f0();
                                buffer_write_position = 0;
                                FillBuffer(buffer_seconds * wave_format.avg_bytes_per_sec, 3);
                            }
                            stream_state = 0;
                            break;
                        }
                        case 4:
                            if (stream_state == 2) {
                                if (timer_id != 0) {
                                    timeKillEvent(timer_id);
                                }
                                timer_id = 0;
                                SqSoundBuffer *buffer = volume_sink;
                                if (buffer != NULL && buffer->Stop() >= 0) {
                                    stream_state = 3;
                                    Unk_005391f0(this);
                                }
                            }
                            break;
                        case 5:
                            if (stream_state == 3 && volume_sink != NULL && volume_sink->Play(0, 0, 1) >= 0) {
                                stream_state = 2;
                                stream_flags = 1;
                                Unk_005391f0(this);
                                if (timer_id != 0) {
                                    timeKillEvent(timer_id);
                                }
                                timer_id = timeSetEvent(500, 100, (LPTIMECALLBACK)wait_events[0], 0, 0x21);
                            }
                            break;
                        case 6:
                            thread = 0;
                            quitting = 1;
                            break;
                    }
                    LeaveCriticalSection((CRITICAL_SECTION *)operation_lock);
                    cmd = Pop(&command_arg);
                    i32 volume = applied_volume;
                    if (volume != requested_volume || applied_volume == 1) {
                        EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
                        if (volume_sink != NULL) {
                            volume_sink->SetVolume(requested_volume);
                            Unk_005391f0(serial, requested_volume, applied_volume);
                            applied_volume = requested_volume;
                        }
                        LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
                    }
                }
                break;
            }
            case 0:
                if ((i32)decoder_state >= 0) {
                    FillBuffer((u32)(buffer_seconds * wave_format.avg_bytes_per_sec) >> 2, 0);
                    if (pending_bytes > 0 && stream_state == 2) {
                        if (volume_sink != NULL) {
                            volume_sink->Stop();
                        }
                        stream_state = 0;
                        Unk_005391f0();
                        if (timer_id != 0) {
                            timeKillEvent(timer_id);
                        }
                        timer_id = 0;
                    }
                }
                break;
        }
        i32 volume = applied_volume;
        if (volume != requested_volume || applied_volume == 1) {
            EnterCriticalSection((CRITICAL_SECTION *)volume_lock);
            if (volume_sink != NULL) {
                volume_sink->SetVolume(requested_volume);
                Unk_005391f0(serial, requested_volume, applied_volume);
                applied_volume = requested_volume;
            }
            LeaveCriticalSection((CRITICAL_SECTION *)volume_lock);
        }
    } while (quitting == 0);
    return 0;
}

static u32 __stdcall SoundQueueThread(void *context) {
    return ((SoundQueue *)context)->Run();
}

SoundQueue::SoundQueue(SqSound *factory_value, i32 mode) {
    i32 counter = g_unk009e6c18;
    serial = counter;
    g_unk009e6c18 = counter + 1;
    factory = factory_value;
    active = 0;
    format_mode = mode;
    memset(&wave_format, 0, sizeof(wave_format));
    memset(stream_path, 0, 0x105);
    memset(current_path, 0, 0x105);
    wave_format.tag = 1;
    switch (format_mode) {
        case 1:
            wave_format.channels = 1;
            wave_format.samples_per_sec = 22050;
            wave_format.block_align = 1;
            wave_format.bits_per_sample = 8;
            buffer_seconds = 4;
            break;
        case 2:
            wave_format.channels = 1;
            wave_format.samples_per_sec = 22050;
            wave_format.block_align = 2;
            wave_format.bits_per_sample = 16;
            buffer_seconds = 3;
            break;
        case 3:
            wave_format.channels = 2;
            wave_format.samples_per_sec = 22050;
            wave_format.block_align = 2;
            wave_format.bits_per_sample = 8;
            buffer_seconds = 3;
            break;
        case 4:
            wave_format.channels = 2;
            wave_format.samples_per_sec = 22050;
            wave_format.block_align = 4;
            wave_format.bits_per_sample = 16;
            buffer_seconds = 3;
            break;
        case 5:
            wave_format.channels = 1;
            wave_format.samples_per_sec = 44100;
            wave_format.block_align = 2;
            wave_format.bits_per_sample = 16;
            buffer_seconds = 3;
            break;
        case 6:
            wave_format.channels = 2;
            wave_format.samples_per_sec = 44100;
            wave_format.block_align = 4;
            wave_format.bits_per_sample = 16;
            buffer_seconds = 4;
            break;
        case 7:
            wave_format.channels = 1;
            wave_format.samples_per_sec = 48000;
            wave_format.block_align = 2;
            wave_format.bits_per_sample = 16;
            buffer_seconds = 3;
            break;
        case 8:
            wave_format.channels = 2;
            wave_format.samples_per_sec = 48000;
            wave_format.block_align = 4;
            wave_format.bits_per_sample = 16;
            buffer_seconds = 3;
            break;
    }
    wave_format.avg_bytes_per_sec = wave_format.block_align * wave_format.samples_per_sec;
    memset(&descriptor, 0, sizeof(descriptor));
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 0x10080;
    descriptor.bytes = buffer_seconds * wave_format.avg_bytes_per_sec;
    descriptor.format = &wave_format;
    SqSoundBuffer *temporary = NULL;
    volume_sink = NULL;
    wait_events[0] = wait_events[1] = -1;
    count = read_index = write_index = 0;
    decoder_state = -1;
    loop_flags = 0;
    stream_running = 0;
    requested_volume = 0;
    applied_volume = 1;
    decoder = new OggReader;
    if (decoder == NULL) {
        Unk_005391f0();
    }
    stream_state = 0;
    InitializeCriticalSection((CRITICAL_SECTION *)lock);
    InitializeCriticalSection((CRITICAL_SECTION *)operation_lock);
    InitializeCriticalSection((CRITICAL_SECTION *)volume_lock);
    if (factory_value->CreateSoundBuffer(&descriptor, &temporary, NULL) >= 0) {
        if (temporary->QueryInterface(&IID_IDirectSoundBuffer8, (void **)&volume_sink) >= 0) {
            wait_events[0] = (i32)CreateEventA(NULL, FALSE, FALSE, NULL);
            wait_events[1] = (i32)CreateEventA(NULL, TRUE, FALSE, NULL);
            if (wait_events[0] != -1 && wait_events[1] != -1) {
                thread = (i32)CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)SoundQueueThread, this, CREATE_SUSPENDED, (LPDWORD)&thread_id);
                if (thread != 0) {
                    ResumeThread((HANDLE)thread);
                    Unk_005391f0();
                    active = 1;
                }
            }
        }
        temporary->Release();
    }
    if (active == 0) {
        Unk_005391f0();
    }
}
