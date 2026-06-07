// Copyright 2019 Manna Harbour
// https://github.com/manna-harbour/miryoku

// This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 2 of the License, or (at your option) any later version. This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with this program. If not, see <http://www.gnu.org/licenses/>.

#pragma once

// ===========================================================================
// Local customizations for Miryoku on the BastardKB Skeletyl
// (Splinky v3 / RP2040, mainline QMK).
//
// Upstream Miryoku files are left untouched; all personal tuning lives here.
// This header is #included at the top of users/manna-harbour_miryoku/config.h,
// so anything defined here applies unless config.h force-redefines it
// (e.g. TAPPING_TERM is pinned to 200 there because Auto Shift depends on it).
// ===========================================================================

// --- Split handedness ------------------------------------------------------
// Mainline QMK's skeletyl/promicro target sets no handedness, so it defaults to
// MASTER_LEFT (USB half = left). The BastardKB convention (and the old frozen
// build) is MASTER_RIGHT: plug the USB cable into the RIGHT half. Without this
// the halves come out mirrored.
#define MASTER_RIGHT

// --- Compatibility: renamed lighting keycodes ------------------------------
// Mainline QMK renamed the RGB lighting keycodes (RGB_* -> UG_*, "underglow"
// generic lighting that drives whichever lighting feature is enabled). The
// Miryoku MEDIA layer still uses the old names; alias them rather than editing
// upstream babel. These five are the only ones Miryoku references.
#define RGB_TOG UG_TOGG
#define RGB_MOD UG_NEXT
#define RGB_HUI UG_HUEU
#define RGB_SAI UG_SATU
#define RGB_VAI UG_VALU

// Mainline QMK also renamed the mousekey keycodes (KC_MS_*/KC_BTN*/KC_WH_* ->
// MS_*). Alias the ones the Miryoku MOUSE layer and mouse combos use.
#define KC_MS_U MS_UP
#define KC_MS_D MS_DOWN
#define KC_MS_L MS_LEFT
#define KC_MS_R MS_RGHT
#define KC_BTN1 MS_BTN1
#define KC_BTN2 MS_BTN2
#define KC_BTN3 MS_BTN3
#define KC_WH_U MS_WHLU
#define KC_WH_D MS_WHLD
#define KC_WH_L MS_WHLL
#define KC_WH_R MS_WHLR

// --- Home row mods: Chordal Hold -------------------------------------------
// "Opposite-hands rule" tap-hold (QMK core feature, supersedes Achordion).
// A home-row mod-tap only resolves as a *hold* when chorded with a key on the
// OTHER hand. Same-hand rolls (e.g. "sd", "as") that used to misfire a mod now
// resolve as taps. Thumb keys are excluded via the handedness map ('*') so
// layer-taps keep working with either hand. The handedness map itself lives in
// manna-harbour_miryoku.c (chordal_hold_layout[]), guarded by this define.
#define CHORDAL_HOLD

// --- Home row mods: Flow Tap -----------------------------------------------
// Suppresses holds during fast typing streaks: if a key is pressed within
// FLOW_TAP_TERM ms of the previous key, mod-/layer-taps act as taps.
// Complements Chordal Hold for fast rolling on the alphas. 150 ms is a good
// starting point; lower it if mods feel too eager, raise it if taps slip
// through when you mean to hold.
#define FLOW_TAP_TERM 150

// --- Home row mods: Permissive Hold ----------------------------------------
// QMK's recommended companion to Chordal Hold. When a mod-tap is held and
// another key is pressed AND released inside the tapping term, the mod-tap
// resolves as a hold immediately instead of waiting out TAPPING_TERM. Makes
// cross-hand shortcuts and capitals fire faster and more reliably.
#define PERMISSIVE_HOLD

// --- Home row mods: Speculative Hold ---------------------------------------
// Sends the modifier eagerly on press (then corrects if it turns out to be a
// tap), cutting perceived HRM latency. Coordinates with FLOW_TAP_TERM above.
#define SPECULATIVE_HOLD

// ===========================================================================
// Optional knobs (build flags, not config defines) -- left as documentation.
//
//   Clipboard scheme for cut/copy/paste/undo/redo on the NAV layer.
//   Default (no flag) uses Ins-based combos that also work in terminals.
//   For app-standard Ctrl+C/V on Linux/Windows build with:
//       MIRYOKU_CLIPBOARD=win
//
//   Alternative alpha layout (e.g. Colemak-DH instead of QWERTY):
//       MIRYOKU_ALPHAS=COLEMAKDH
//
//   Extra thumb-reachable keys via combos:
//       MIRYOKU_KLUDGE_THUMBCOMBOS=yes
//
// Pass these on the make/qmk command line, or set them in custom_rules.mk.
// Full list of options: users/manna-harbour_miryoku/readme.org
// ===========================================================================
