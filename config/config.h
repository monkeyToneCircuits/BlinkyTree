#ifndef CONFIG_H_
#define CONFIG_H_

/*
 * BlinkyTree Configuration File
 * ATtiny85 Interactive Christmas Tree
 *
 * Copyright (c) 2025 MonkeyToneCircuits
 * Licensed under CC-BY-NC 4.0
 * https://creativecommons.org/licenses/by-nc/4.0/
 *
 * This file contains all hardware and feature configurations
 * for both debug and release builds.
 */

// ============================================================================
// INCLUDE GENERATED CONFIGURATION - Takes precedence over defaults below
// ============================================================================
#include "hardware_config_generated.h"

// ============================================================================
// PROJECT INFORMATION
// ============================================================================
#define PROJECT_NAME "BlinkyTree"
#define PROJECT_VERSION "1.0.0" // First public release
#define PROJECT_AUTHOR "MonkeyToneCircuits"

// ============================================================================
// FEATURE CONFIGURATION - MAIN CONTROL CENTER
// ============================================================================


// Lighting Effects - chose ONE !!!
#define FEATURE_CANDLE_EFFECT 1       // Flickering candle simulation - ACTIVE
#define FEATURE_BREATHING_EFFECT 0    // Smooth breathing animation - Available but disabled
#define FEATURE_CANDLE_EFFECT_KRANZ 0 // Flickering candle simulation (Kranz) - Available but disabled

// Sensor Support
#define FEATURE_MICROPHONE_SENSOR 1 // Breath detection via microphone (enabled for testing)

// Audio System 
#define FEATURE_AUDIO_OUTPUT 1   // Full-featured buzzer/speaker support

// Advanced Features
#define FEATURE_EEPROM_SETTINGS 1     // Persistent settings storage
#define FEATURE_MEMORY_OPTIMIZATION 1 // Aggressive size optimization

// ============================================================================
// PIN ASSIGNMENTS (ATtiny85)
// ============================================================================
/*
 * ATtiny85 Pinout - New HW Variant:
 * Pin 1 (PB5/RESET): Reset/Programming (ALWAYS functional - keeps ISP) [ISP: RESET]
 * Pin 2 (PB3/ADC3):  Microphone + LED_3ER (SHARED - time-multiplexed)
 * Pin 3 (PB4):       Buzzer (dedicated)
 * Pin 4 (GND):       Ground [ISP: GND]
 * Pin 5 (PB0/OC0A):  LED_4ER (hardware PWM) [ISP: MOSI]
 * Pin 6 (PB1/OC0B):  LED_5ER (hardware PWM) [ISP: MISO]
 * Pin 7 (PB2):       LED_1ER (software PWM) [ISP: SCK]
 * Pin 8 (VCC):       +3V Power [ISP: VCC]
 */

// ============================================================================
// PIN ASSIGNMENTS - Conditional based on build type
// ============================================================================

// Debug Pin Assignments - Reset pin reserved for ISP
#define PIN_RESET PB5          // Pin 1 - Reset/Programming (always functional)
#define PIN_LED_1ER PB0        // Pin 5 - LED Ring 1 (hardware PWM) [ISP: MOSI]
#define PIN_LED_3ER PB3        // Pin 2 - LED Ring 3 (SHARED with microphone - time-multiplexed)
#define PIN_LED_4ER PB2        // Pin 7 - LED Ring 4 (software PWM) [ISP: SCK]
#define PIN_LED_5ER PB1        // Pin 6 - LED Ring 5 (hardware PWM) [ISP: MISO]
#define PIN_MIC_INPUT PB3      // Pin 2 - Microphone ADC input (shared with LED_3ER)
#define BUZZER_PIN PB4         // Pin 3 - Buzzer (dedicated, no sharing)

// Shared Pin Configuration for debug builds
#define SHARED_PIN_MIC_LED PB3 // Pin that is time-multiplexed between mic and LED_3ER

// ISP Programming Pin Assignments (6-pin connector) - DEBUG ONLY
#define ISP_PIN_RESET PB5      // Pin 1 - Reset (shared with PIN_RESET)
#define ISP_PIN_SCK PB2        // Pin 7 - Serial Clock (shared with PIN_LED_4ER)
#define ISP_PIN_MISO PB1       // Pin 6 - Master In Slave Out (shared with PIN_LED_5ER)
#define ISP_PIN_MOSI PB0       // Pin 5 - Master Out Slave In (shared with PIN_LED_1ER)
#define ISP_PIN_VCC 8          // Pin 8 - Programming voltage (+3V or +5V)
#define ISP_PIN_GND 4          // Pin 4 - Ground


// ============================================================================
// BUILD TYPE DETECTION
// ============================================================================
#ifdef PRODUCTION_BUILD
#define IS_PRODUCTION_BUILD 1
#define IS_DEBUG_BUILD 0
#else // DEBUG_BUILD
#define IS_PRODUCTION_BUILD 0
#define IS_DEBUG_BUILD 1
#endif

// ============================================================================
// DEFAULT CONFIGURATION - Fallback values if not overridden by generated config
// ============================================================================

// LED System Configuration
#define LED_COUNT 4
#ifndef LED_BRIGHTNESS_DEFAULT
#define LED_BRIGHTNESS_DEFAULT 30 // Fallback: dimmer baseline for better breath visibility
#endif
#define LED_BRIGHTNESS_MIN 10     // Minimum brightness (not configurable via YAML)

// Audio System Configuration - Fallback values
#ifndef AUDIO_MAX_FREQUENCY
#define AUDIO_MAX_FREQUENCY 4000 // Hz
#endif
#ifndef AUDIO_MIN_FREQUENCY
#define AUDIO_MIN_FREQUENCY 100  // Hz
#endif
#ifndef AUDIO_DEFAULT_VOLUME
#define AUDIO_DEFAULT_VOLUME 128 // 0-255
#endif
#ifndef AUDIO_NOTE_GAP_MS
#define AUDIO_NOTE_GAP_MS 50 // Milliseconds of silence between notes
#endif

// ============================================================================
// AUDIO SYSTEM CONFIGURATION
// ============================================================================

// Song Selection (Compile-time configuration)
// Enable/disable individual songs to save Flash memory
// Set to 0 to disable songs and save Flash memory

// Christmas Songs - Traditional/Public Domain
#define ENABLE_OH_CHRISTMAS_TREE 1 // Classic German Christmas carol (public domain)
#define ENABLE_SILENT_NIGHT 1      // Traditional Christmas favorite (public domain)
#define ENABLE_JINGLE_BELLS 1      // Fun Christmas tune (public domain)
#define ENABLE_NOEL 1              // Christmas carol "The First Noel" (public domain)
#define ENABLE_GLING_KLOECKCHEN 1  // German Christmas song "Kling, Glöckchen" (public domain)
#define ENABLE_KOMMET_IHR_HIRTEN 1 // German Christmas carol "Kommet, ihr Hirten" (public domain)
#define ENABLE_SCHNEEFLOECKCHEN 1  // German Christmas song "Schneeflöckchen, Weißröckchen" (public domain)

#define ENABLE_TEST_TONE 0         // Single 5-second test tone for frequency calibration

// Song Rotation Configuration
#define ENABLE_SONG_ROTATION 1      // Enable automatic song rotation through enabled songs
#define SONG_ROTATION_MODE 1        // 0=random selection, 1=sequential order

// Startup Configuration
#define PLAY_STARTUP_MELODY 0 // Play current rotation song at startup (1=enabled, 0=disabled)
#define ENABLE_STARTUP_ANIMATION 1 // Visual startup animation - bottom to top LED sequence (1=enabled, 0=disabled)

// ============================================================================
// PERSISTENT STORAGE CONFIGURATION
// ============================================================================

// EEPROM Storage Addresses
#define EEPROM_ADDR_SONG_ROTATION_INDEX 0x00 // Persistent song rotation index (1 byte)

// ============================================================================
// SENSOR SYSTEM CONFIGURATION - Fallback values
// ============================================================================

// PWM-Based Microphone Sampling for PB3 (LED_3ER + Microphone sharing in DEBUG builds)
// Samples microphone during natural LOW periods of LED_3ER's PWM cycle
// This allows very frequent sampling (potentially hundreds of times per second) without visible LED impact
#define MIC_SAMPLE_INTERVAL_MIN 1     // Sample every Nth PWM cycle during LOW periods (higher = less frequent sampling)

#ifndef SENSOR_UPDATE_RATE_MS
#define SENSOR_UPDATE_RATE_MS 5  // How often sensors_update() reads microphone (lower = more responsive, 1-50ms recommended)
#endif

// Breath Detection Thresholds - Fallback values
// Lower values = more sensitive, higher values = less sensitive
// Note: Baseline is now dynamically calibrated, only thresholds are static
#ifndef BREATH_SENSITIVITY
#define BREATH_SENSITIVITY 10       // Unified breath sensitivity (replaces separate thresholds)
#endif

#define BREATH_LIGHT_THRESHOLD 1       // Light breath threshold for LED response
#define BREATH_STRONG_THRESHOLD 1     // Strong breath threshold for audio trigger (lower = more sensitive)
#define BREATH_STRONG_MIN_DURATION 2   // Number of consecutive readings above strong threshold (very fast sampling = 1 is enough)

#ifndef SONG_COOLDOWN_MS
#define SONG_COOLDOWN_MS 3000    // Cooldown period (ms) after song ends - prevents rapid re-triggering
#endif

// LED Breath Response - Simple linear mapping for consistent behavior
#define LED_BREATH_MIN_BOOST 40  // Minimum LED boost (0-255) for barely detectable breath
#define LED_BREATH_MAX_BOOST 200 // Maximum LED boost (0-255) for strong breath (below audio trigger)

// ============================================================================
// LIGHTING SYSTEM CONFIGURATION - Fallback values
// ============================================================================

// Candle Effect Base Brightness - Percentage values that scale with LED_BRIGHTNESS_DEFAULT
// These percentages are multiplied by LED_BRIGHTNESS_DEFAULT to get actual brightness values
#define CANDLE_TIP_BRIGHTNESS_PCT 100   // Tip LED brightness as % of LED_BRIGHTNESS_DEFAULT
#define CANDLE_UPPER_BRIGHTNESS_PCT 60  // 60 in debug - Upper LED brightness as % of LED_BRIGHTNESS_DEFAULT
#define CANDLE_MIDDLE_BRIGHTNESS_PCT 40 // Middle LED brightness as % of LED_BRIGHTNESS_DEFAULT
#define CANDLE_BASE_BRIGHTNESS_PCT 20   // Base LED brightness as % of LED_BRIGHTNESS_DEFAULT


// Note thresholds for LED ring activation (using note definitions from audio.h)
// LED rings light up when played note frequency falls in their range
//
// 4-LED MAPPING (optimized for Silent Night coverage):
// LED_3ER used during songs (microphone inactive during audio output)
// LED_1ER (Top/Tip):    Highest notes C5 and above (C5, D5+)
// LED_3ER (Upper):      High-mid notes GS4 to B4 (GS4, A4, AS4, B4)
// LED_4ER (Middle):     Mid notes F4 to G4 (F4, FS4, G4)
// LED_5ER (Base/Bottom): Low notes E4 and below (E4 and lower)
//
#define AUDIO_NOTE_LED_1ER_MIN NOTE_C5  // LED_1ER (tip): C5 (344 Hz) and above - highest notes (C5, D5+)
#define AUDIO_NOTE_LED_3ER_MIN NOTE_GS4 // LED_3ER (upper): GS4 (273 Hz) to B4 (326 Hz) - high-mid notes (GS4, A4, AS4, B4)
#define AUDIO_NOTE_LED_3ER_MAX NOTE_B4
#define AUDIO_NOTE_LED_4ER_MIN NOTE_F4  // LED_4ER (middle): F4 (229 Hz) to G4 (257 Hz) - mid notes (F4, FS4, G4)
#define AUDIO_NOTE_LED_4ER_MAX NOTE_G4
#define AUDIO_NOTE_LED_5ER_MAX NOTE_E4  // LED_5ER (base): E4 (216 Hz) and below - bass notes (E4 and lower)

// Candle Flicker Configuration - Fallback values
#ifndef CANDLE_FLICKER_SPEED
#define CANDLE_FLICKER_SPEED 150 // Candle flicker update frequency in milliseconds (lower = faster, more visible flicker)
#endif
#ifndef CANDLE_FLICKER_INTENSITY
#define CANDLE_FLICKER_INTENSITY 70      // Percentage of normal flicker intensity (100% = full dramatic flicker for realistic candle effect)
#endif

#endif // CONFIG_H_