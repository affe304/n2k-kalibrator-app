// sdfs.h – SD-kortet som filsystem: SPI-modul (DevKit, T-CAN485) eller kortplatsen med SDIO (skärmkortet FNK0104S).
// Resten av koden skriver SDX i stället för SD, så fungerar båda.
#pragma once
#if defined(SD_MMC_CLK)
#include <SD_MMC.h>
#define SDX SD_MMC
#else
#include <SD.h>
#define SDX SD
#endif
