// Copyright 2026 SS44 contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 1000U

// The PCB has no dedicated handedness strap; connect USB to the left half.
#define MASTER_LEFT
