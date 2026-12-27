// SPDX-License-Identifier: GPL-3.0-or-later
#![no_main]
libfuzzer_sys::fuzz_target!(|data: &[u8]| notepad_core::fuzz_api::text_ops(data));
