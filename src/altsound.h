#pragma once

#define ALTSOUND_VERSION_MAJOR 0 // X Digits
#define ALTSOUND_VERSION_MINOR 6 // Max 2 Digits
#define ALTSOUND_VERSION_PATCH 8 // Max 2 Digits

#define _ALTSOUND_STR(x) #x
#define ALTSOUND_STR(x) _ALTSOUND_STR(x)

#define ALTSOUND_VERSION ALTSOUND_STR(ALTSOUND_VERSION_MAJOR) "." ALTSOUND_STR(ALTSOUND_VERSION_MINOR) "." ALTSOUND_STR(ALTSOUND_VERSION_PATCH)
#define ALTSOUND_MINOR_VERSION ALTSOUND_STR(ALTSOUND_VERSION_MAJOR) "." ALTSOUND_STR(ALTSOUND_VERSION_MINOR)

#ifdef _MSC_VER
#define ALTSOUNDAPI extern "C" __declspec(dllexport)
#define ALTSOUNDCALLBACK __stdcall
#else
#define ALTSOUNDAPI extern "C" __attribute__((visibility("default")))
#define ALTSOUNDCALLBACK
#endif

#include <cstdint>
#include <string>

using std::string;

typedef enum : uint64_t {
	ALTSOUND_HARDWARE_GEN_NONE = 0x0000000000000,
	ALTSOUND_HARDWARE_GEN_WPCALPHA_1 = 0x0000000000001,  // Alpha-numeric display S11 sound, Dr Dude 10/90
	ALTSOUND_HARDWARE_GEN_WPCALPHA_2 = 0x0000000000002,  // Alpha-numeric display,  - The Machine BOP 4/91
	ALTSOUND_HARDWARE_GEN_WPCDMD = 0x0000000000004,      // Dot Matrix Display, Terminator 2 7/91 - Party Zone 10/91
	ALTSOUND_HARDWARE_GEN_WPCFLIPTRON = 0x0000000000008, // Fliptronic flippers, Addams Family 2/92 - Twilight Zone 5/93
	ALTSOUND_HARDWARE_GEN_WPCDCS = 0x0000000000010,      // DCS Sound system, Indiana Jones 10/93 - Popeye 3/94
	ALTSOUND_HARDWARE_GEN_WPCSECURITY = 0x0000000000020, // Security chip, World Cup Soccer 3/94 - Jackbot 10/95
	ALTSOUND_HARDWARE_GEN_WPC95DCS = 0x0000000000040,    // Hybrid WPC95 driver + DCS sound, Who Dunnit
	ALTSOUND_HARDWARE_GEN_WPC95 = 0x0000000000080,       // Integrated boards, Congo 3/96 - Cactus Canyon 2/99
	ALTSOUND_HARDWARE_GEN_S11 = 0x0000080000000,         // No external sound board
	ALTSOUND_HARDWARE_GEN_S11X = 0x0000000000100,        // S11C sound board
	ALTSOUND_HARDWARE_GEN_S11B2 = 0x0000000000200,       // Jokerz! sound board
	ALTSOUND_HARDWARE_GEN_S11C = 0x0000000000400,        // No CPU board sound
	ALTSOUND_HARDWARE_GEN_DE = 0x0000000001000,          // DE AlphaSeg
	ALTSOUND_HARDWARE_GEN_DEDMD16 = 0x0000000002000,     // DE 128x16
	ALTSOUND_HARDWARE_GEN_DEDMD32 = 0x0000000004000,     // DE 128x32
	ALTSOUND_HARDWARE_GEN_DEDMD64 = 0x0000000008000,     // DE 192x64
	ALTSOUND_HARDWARE_GEN_BY17 = 0x0000000200000,        // Bally MPU-17
	ALTSOUND_HARDWARE_GEN_BY35 = 0x0000000400000,        // Bally MPU-35
	ALTSOUND_HARDWARE_GEN_GTS80 = 0x0000200000000,       // GTS80 / Gottlieb System 80
	//ALTSOUND_HARDWARE_GEN_GTS80A = ALTSOUND_HARDWARE_GEN_GTS80,
	ALTSOUND_HARDWARE_GEN_WS = 0x0004000000000,          // Whitestar
	ALTSOUND_HARDWARE_GEN_WS_1 = 0x0008000000000,        // Whitestar with extra RAM
	ALTSOUND_HARDWARE_GEN_WS_2 = 0x0010000000000,        // Whitestar with extra DMD
	ALTSOUND_HARDWARE_GEN_SPIKE1 = 0x40000000000000,     // Stern SPIKE 1: the game's 16-bit sound call ids
} ALTSOUND_HARDWARE_GEN;

typedef enum {
	ALTSOUND_LOG_LEVEL_NONE = 0,
	ALTSOUND_LOG_LEVEL_ERROR,
	ALTSOUND_LOG_LEVEL_INFO,
	ALTSOUND_LOG_LEVEL_WARNING,
	ALTSOUND_LOG_LEVEL_DEBUG,
	ALTSOUND_LOG_LEVEL_UNDEFINED,
} ALTSOUND_LOG_LEVEL;

// Where a sound command comes from (same values as SND_CMD_* in PinMAME's snd_cmd.h)
typedef enum {
	ALTSOUND_CMD_SRC_DRIVER = 0, // logged by the driver itself: one byte (or value) per real sound command
	ALTSOUND_CMD_SRC_DATA = 1,   // a data write to the sound board, logged as in PinMAME 3.6 and before
	ALTSOUND_CMD_SRC_LEGACY = 2, // a data write 3.6 and before logged, that the driver now replaces by its own commands
} ALTSOUND_CMD_SRC;

typedef void (*AltSoundAudioCallback)(const float* samples, size_t frameCount, uint32_t sampleRate, uint32_t channels, void* userData);

ALTSOUNDAPI void AltSoundSetLogger(const string& logPath, ALTSOUND_LOG_LEVEL logLevel, bool console);
ALTSOUNDAPI bool AltSoundInit(const string& pinmamePath, const string& gameName,
                              uint32_t sampleRate = 44100, uint32_t channels = 2, uint32_t bufferSizeFrames = 256);
ALTSOUNDAPI void AltSoundSetHardwareGen(ALTSOUND_HARDWARE_GEN hardwareGen);
ALTSOUNDAPI void AltSoundSetAudioCallback(AltSoundAudioCallback callback, void* userData);
ALTSOUNDAPI bool AltSoundProcessCommand(const unsigned int cmd, int attenuation);
ALTSOUNDAPI bool AltSoundProcessBoardCommand(const unsigned int board, const unsigned int cmd, int attenuation);
// Same as AltSoundProcessBoardCommand, with where the command comes from (src, ALTSOUND_CMD_SRC, same values as
// SND_CMD_* in PinMAME's snd_cmd.h) and whether the board also logs its old data writes for the old packs (legacyBoard,
// SNDBRD_DATALOG_LEGACY), as libpinmame passes them on. The commands are then taken as in PinMAME's own AltSound:
// only the stream the pack was made for (new_sound_commands), see altsound_preprocess_commands.
// AltSoundProcessCommand and AltSoundProcessBoardCommand take every command as ALTSOUND_CMD_SRC_DATA
ALTSOUNDAPI bool AltSoundProcessBoardCommandSrc(const unsigned int board, const unsigned int cmd, ALTSOUND_CMD_SRC src, bool legacyBoard, int attenuation);
ALTSOUNDAPI void AltSoundPause(bool pause);
// Linear gain applied to the finished mix (1.0 = as authored, above 1.0 amplifies). It scales
// every stream alike, so the package's per-sample gains and ducking keep their proportions.
// Can be set before AltSoundInit and persists across AltSoundShutdown.
ALTSOUNDAPI void AltSoundSetMasterGain(float gain);
ALTSOUNDAPI float AltSoundGetMasterGain();

// Sample groups a package sorts its samples into. Which ones exist depends on the format:
// AltSound and Legacy packages have MUSIC, JINGLE and SFX; G-Sound packages have MUSIC,
// CALLOUT, SFX, SOLO and OVERLAY. AltSoundGetSampleGroups returns the loaded package's set as
// a bitmask of (1 << group), 0 when nothing is loaded.
typedef enum {
	ALTSOUND_SAMPLE_GROUP_MUSIC = 1,
	ALTSOUND_SAMPLE_GROUP_JINGLE = 2,
	ALTSOUND_SAMPLE_GROUP_SFX = 3,
	ALTSOUND_SAMPLE_GROUP_CALLOUT = 4,
	ALTSOUND_SAMPLE_GROUP_SOLO = 5,
	ALTSOUND_SAMPLE_GROUP_OVERLAY = 6,
} ALTSOUND_SAMPLE_GROUP;

ALTSOUNDAPI unsigned int AltSoundGetSampleGroups();
// Linear gain on one group, multiplied with the master gain and the package's own gains and
// ducking (1.0 = as authored). Applies to streams already playing. Persists like the master gain.
ALTSOUNDAPI void AltSoundSetGroupGain(ALTSOUND_SAMPLE_GROUP group, float gain);
ALTSOUNDAPI float AltSoundGetGroupGain(ALTSOUND_SAMPLE_GROUP group);

// Host rendering: set before AltSoundInit. AltSound then starts no audio thread of its own and mixes only when
// the host calls AltSoundRender, on the host's thread. A host that renders as much as its game time advanced
// keeps AltSound on the game's clock: when the game stands still (paused), what AltSound plays stands still too.
// Off by default: AltSound mixes in real time on its own thread, as before
ALTSOUNDAPI void AltSoundSetHostRendering(bool hostRendering);
// Host rendering only: mixes frameCount frames and hands them to the audio callback before it returns.
// Returns the frames rendered (0 without host rendering or before AltSoundInit). While nothing plays, the
// callback gets no frames, which is silence
ALTSOUNDAPI size_t AltSoundRender(size_t frameCount);
ALTSOUNDAPI void AltSoundShutdown();

