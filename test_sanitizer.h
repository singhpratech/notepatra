// SPDX-License-Identifier: GPL-3.0-or-later
//
// NP_UNDER_ASAN is 1 in an AddressSanitizer build (the crash-hunt job), where
// memory figures include the sanitizer's own shadow, redzones and quarantine.
#pragma once

#if defined(__SANITIZE_ADDRESS__)
#define NP_UNDER_ASAN 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define NP_UNDER_ASAN 1
#endif
#endif
